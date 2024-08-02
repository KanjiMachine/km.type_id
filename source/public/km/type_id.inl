//!
//! \file   km/type_id.inl
//! \author KanjiMachine
//! \brief  Type identifier.
//!

#pragma once

#include "type_id.h"

// C++
#include <array>
#include <cstddef>
#include <type_traits>
#include <utility>

// km.common
#include <km/class_utils.h>
#include <km/constexpr_utils.h>
#include <km/platform.h>
#include <km/string_view_utils.h>
#include <km/traits.h>

namespace km
{

namespace detail_type_id
{

template<std::size_t ...Indices>
constexpr auto to_char_array(const_string_view t_string, std::index_sequence<Indices...>)
{
	return std::array{ t_string[Indices]... };
}

}

template<typename T>
class type_id::info : namespace_class
{
	static constexpr auto get_name()
	{
		constexpr std::size_t name_index = 0;
		constexpr std::size_t prefix_index = 1;
		constexpr std::size_t suffix_index = 2;
		constexpr const_string_view strings[3] = {
#if KM_COMPILER_MSVC
			to_string_view(__FUNCSIG__),
			to_string_view("auto __cdecl km::type_id::info<"),
			to_string_view(">::get_name(void)")
#elif KM_COMPILER_GNU
			to_string_view(__PRETTY_FUNCTION__),
			to_string_view("static constexpr auto km::type_id::info<T>::get_name() [with T = "),
			to_string_view("]")
#else
#error "Compiler not supported."
#endif
		};
		constexpr std::size_t name_length = strings[name_index].get_length();
		constexpr std::size_t prefix_length = strings[prefix_index].get_length();
		constexpr std::size_t length = name_length - prefix_length - strings[suffix_index].get_length();
		return detail_type_id::to_char_array(strings[name_index].substring(prefix_length, length), std::make_index_sequence<length>{});
	}

	static constexpr auto name = get_name();

public:
	static void const* get_handle()
	{
		static void const* handle = type_id::type_name_to_handle({ name.data(), name.size() });
		return handle;
	}
};

constexpr type_id::type_id() noexcept :
	m_handle{ nullptr }
{
}

constexpr type_id::type_id(void const* t_handle) noexcept :
	m_handle{ t_handle }
{
}

constexpr type_id::type_id(type_id&& t_other) noexcept :
	m_handle{ km::exchange(t_other.m_handle, nullptr) }
{
}

constexpr type_id type_id::invalid() noexcept
{
	return {};
}

template<typename T>
type_id type_id::of() noexcept
{
	return type_id{ info<traits::remove_cvref_t<T>>::get_handle() };
}

constexpr bool type_id::is_valid() const noexcept
{
	return m_handle != nullptr;
}

template<typename T>
bool type_id::is() const noexcept
{
	return operator==(of<T>());
}

inline const_string_view type_id::to_string() const noexcept
{
	return handle_to_type_name(m_handle);
}

inline void type_id::swap(type_id& t_other) noexcept
{
	using std::swap;
	swap(m_handle, t_other.m_handle);
}

template<typename Hash, std::enable_if_t<hashing::traits::is_hash_v<Hash>>*>
void type_id::hash(Hash& t_hash) const noexcept
{
	hashing::process(t_hash, hashing::object, m_handle);
}

constexpr type_id& type_id::operator=(type_id t_other) noexcept
{
	m_handle = t_other.m_handle;
	return *this;
}

constexpr bool type_id::operator==(type_id t_other) const noexcept
{
	return m_handle == t_other.m_handle;
}

constexpr bool type_id::operator!=(type_id t_other) const noexcept
{
	return !operator==(t_other);
}

constexpr bool type_id::operator<(type_id t_other) const noexcept
{
	return m_handle < t_other.m_handle;
}

constexpr bool type_id::operator<=(type_id t_other) const noexcept
{
	return m_handle <= t_other.m_handle;
}

constexpr bool type_id::operator>(type_id t_other) const noexcept
{
	return !operator<=(t_other);
}

constexpr bool type_id::operator>=(type_id t_other) const noexcept
{
	return !operator<(t_other);
}

constexpr cvr_type_id::cvr_type_id() noexcept :
	m_type_id{},
	m_cvr_flags{ cvr_flag::no_flag }
{
}

constexpr cvr_type_id::cvr_type_id(type_id t_type_id, bool t_is_const, bool t_is_volatile, bool t_is_reference, bool t_is_rvalue_reference) noexcept :
	m_type_id{ t_type_id },
	m_cvr_flags{ t_type_id.is_valid() ? ((cvr_flag::const_flag * t_is_const) | (cvr_flag::volatile_flag * t_is_volatile) | (cvr_flag::reference_flag * t_is_reference) | (cvr_flag::rvalue_reference_flag * (t_is_reference && t_is_rvalue_reference))) : cvr_flag::no_flag }
{
}

constexpr cvr_type_id::cvr_type_id(type_id t_type_id, cvr_flags t_cvr_flags) noexcept :
	m_type_id{ t_type_id },
	m_cvr_flags{ t_type_id.is_valid() ? t_cvr_flags : cvr_flag::no_flag }
{
}

constexpr cvr_type_id cvr_type_id::invalid() noexcept
{
	return {};
}

template<typename T>
cvr_type_id cvr_type_id::of() noexcept
{
	using without_reference_t = std::remove_reference_t<T>;
	return { type_id::of<T>(), std::is_const_v<without_reference_t>, std::is_volatile_v<without_reference_t>, std::is_reference_v<T>, std::is_rvalue_reference_v<T> };
}

constexpr bool cvr_type_id::is_valid() const noexcept
{
	return m_type_id.is_valid();
}

template<typename T>
bool cvr_type_id::is() const noexcept
{
	return operator==(of<T>());
}

constexpr type_id cvr_type_id::get_unqualified_type_id() const noexcept
{
	return m_type_id;
}

constexpr bool cvr_type_id::is_pure() const noexcept
{
	// invalid cvr_type_id is not considered pure.
	return m_type_id.is_valid() && (m_cvr_flags == cvr_flag::no_flag);
}

constexpr bool cvr_type_id::is_const() const noexcept
{
	// m_type_id is always valid in this case.
	return m_cvr_flags.has_all(cvr_flag::const_flag);
}

constexpr bool cvr_type_id::is_volatile() const noexcept
{
	// m_type_id is always valid in this case.
	return m_cvr_flags.has_all(cvr_flag::volatile_flag);
}

constexpr bool cvr_type_id::is_reference() const noexcept
{
	// m_type_id is always valid in this case.
	return m_cvr_flags.has_all(cvr_flag::reference_flag);
}

constexpr bool cvr_type_id::is_lvalue_reference() const noexcept
{
	// m_type_id is always valid in this case.
	return (m_cvr_flags & (cvr_flag::reference_flag | cvr_flag::rvalue_reference_flag)) == cvr_flag::reference_flag;
}

constexpr bool cvr_type_id::is_rvalue_reference() const noexcept
{
	// m_type_id is always valid in this case.
	return m_cvr_flags.has_all(cvr_flag::reference_flag | cvr_flag::rvalue_reference_flag);
}

constexpr cvr_type_id cvr_type_id::with_const() const noexcept
{
	return { m_type_id, m_cvr_flags | cvr_flag::const_flag };
}

constexpr cvr_type_id cvr_type_id::without_const() const noexcept
{
	return { m_type_id, m_cvr_flags & ~cvr_flag::const_flag };
}

constexpr cvr_type_id cvr_type_id::with_volatile() const noexcept
{
	return { m_type_id, m_cvr_flags | cvr_flag::volatile_flag };
}

constexpr cvr_type_id cvr_type_id::without_volatile() const noexcept
{
	return { m_type_id, m_cvr_flags & ~cvr_flag::volatile_flag };
}

constexpr cvr_type_id cvr_type_id::with_lvalue_reference() const noexcept
{
	return { m_type_id, (m_cvr_flags | cvr_flag::reference_flag) & ~cvr_flag::rvalue_reference_flag };
}

constexpr cvr_type_id cvr_type_id::with_rvalue_reference() const noexcept
{
	return { m_type_id, m_cvr_flags | (cvr_flag::reference_flag | cvr_flag::rvalue_reference_flag) };
}

constexpr cvr_type_id cvr_type_id::without_reference() const noexcept
{
	return { m_type_id, m_cvr_flags & ~(cvr_flag::reference_flag | cvr_flag::rvalue_reference_flag) };
}

constexpr bool cvr_type_id::is_cv_convertible_to(cvr_type_id t_target_type_id) const noexcept
{
	return
		(m_type_id == t_target_type_id.m_type_id) &&
		(!(m_cvr_flags & cvr_flag::const_flag) || (t_target_type_id.m_cvr_flags & cvr_flag::const_flag)) &&
		(!(m_cvr_flags & cvr_flag::volatile_flag) || (t_target_type_id.m_cvr_flags & cvr_flag::volatile_flag));
}

template<typename T>
constexpr bool cvr_type_id::is_cv_convertible_to() const noexcept
{
	return is_cv_convertible_to(of<T>());
}

inline void cvr_type_id::swap(cvr_type_id& t_other) noexcept
{
	using std::swap;
	swap(m_type_id, t_other.m_type_id);
	swap(m_cvr_flags, t_other.m_cvr_flags);
}

template<typename Hash, std::enable_if_t<hashing::traits::is_hash_v<Hash>>*>
void cvr_type_id::hash(Hash& t_hash) const noexcept
{
	hashing::process(t_hash, hashing::object, m_type_id);
	hashing::process(t_hash, hashing::object, m_cvr_flags);
}

constexpr cvr_type_id& cvr_type_id::operator=(cvr_type_id t_other) noexcept
{
	m_type_id = t_other.m_type_id;
	m_cvr_flags = t_other.m_cvr_flags;
	return *this;
}

constexpr bool cvr_type_id::operator==(cvr_type_id t_other) const noexcept
{
	return (m_type_id == t_other.m_type_id) && (m_cvr_flags == t_other.m_cvr_flags);
}

constexpr bool cvr_type_id::operator!=(cvr_type_id t_other) const noexcept
{
	return !operator==(t_other);
}

constexpr bool cvr_type_id::operator<(cvr_type_id t_other) const noexcept
{
	return (m_type_id < t_other.m_type_id) || ((m_type_id == t_other.m_type_id) && (static_cast<int>(m_cvr_flags) < static_cast<int>(t_other.m_cvr_flags)));
}

constexpr bool cvr_type_id::operator<=(cvr_type_id t_other) const noexcept
{
	return (m_type_id < t_other.m_type_id) || ((m_type_id == t_other.m_type_id) && (static_cast<int>(m_cvr_flags) <= static_cast<int>(t_other.m_cvr_flags)));
}

constexpr bool cvr_type_id::operator>(cvr_type_id t_other) const noexcept
{
	return !operator<=(t_other);
}

constexpr bool cvr_type_id::operator>=(cvr_type_id t_other) const noexcept
{
	return !operator<(t_other);
}

inline void swap(type_id& t_left, type_id& t_right) noexcept
{
	t_left.swap(t_right);
}

inline void swap(cvr_type_id& t_left, cvr_type_id& t_right) noexcept
{
	t_left.swap(t_right);
}

}

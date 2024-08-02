//!
//! \file   km/type_id.h
//! \author KanjiMachine
//! \brief  Type identifier.
//!

#pragma once

// C++
#include <functional>

// km.common
#include <km/bit_mask.h>
#include <km/hashing/fnv1a.h>
#include <km/hashing/functions.h>
#include <km/string_view.h>

namespace km
{
class cvr_type_id;
}

namespace km
{

//! \brief Lightweight and undecorated type identifier.
//! \details A type identifier object can be either invalid (not representing any type) or holding an implementation-defined value that represents a specific C++ type.
//! Type identifiers for different types are guaranteed to be different.
//! A type identifier is guaranteed to be stable only inside the same program execution, so they're not suitable for any kind of serialization;
//! they should be used only as run-time identifiers within the same program instance.
//! \sa cvr_type_id
class type_id
{
	template<typename T>
	class info;

public:
	//! \brief Construct an invalid type identifier.
	constexpr type_id() noexcept;

	constexpr type_id(type_id const&) noexcept = default;
	constexpr type_id(type_id&&) noexcept;

	//! \brief Construct an invalid type identifier.
	//! \return An invalid type identifier.
	static constexpr type_id invalid() noexcept;

	//! \brief Construct a type identifier for the given type.
	//! \tparam T The type whose identifier will be created.
	//! \return A type identifier for T.
	template<typename T>
	static type_id of() noexcept;

	//! \brief Check whether this type identifier is valid or not.
	//! \return true if it's valid; false otherwise.
	constexpr bool is_valid() const noexcept;

	//! \brief Check whether this type identifier represents a specific type.
	//! \tparam T The type to check against this identifier.
	//! \return true if this type identifier represents the type T; false otherwise.
	template<typename T>
	bool is() const noexcept;

	//! \brief Get a string with the name of the type that this identifier represents.
	//! \return A string containing name of the type if valid; an empty string otherwise.
	const_string_view to_string() const noexcept;

	//! \brief swap this type identifier object with another one.
	//! \param t_other The type identifier object to swap with.
	void swap(type_id& t_other) noexcept;

	//! \brief Compute the hash for this type identifier object.
	//! \param t_hash The hash object to use.
	template<typename Hash, std::enable_if_t<hashing::traits::is_hash_v<Hash>>* = nullptr>
	void hash(Hash& t_hash) const noexcept;

	constexpr type_id& operator=(type_id) noexcept;
	constexpr bool operator==(type_id) const noexcept;
	constexpr bool operator!=(type_id) const noexcept;
	constexpr bool operator<(type_id) const noexcept;
	constexpr bool operator<=(type_id) const noexcept;
	constexpr bool operator>(type_id) const noexcept;
	constexpr bool operator>=(type_id) const noexcept;

private:
	//! \brief Construct a type identifier from a handle.
	//! \param t_handle The handle representing the type.
	explicit constexpr type_id(void const* t_handle) noexcept;

	KM_TYPE_ID_API static void const* type_name_to_handle(const_string_view t_type_name);
	KM_TYPE_ID_API static const_string_view handle_to_type_name(void const* t_handle);

private:
	void const* m_handle;
};

//! \brief Lightweight type identifier similar to type_id that holds additional info about cvr-qualifiers.
//! \details The same usage recommendations and restrictions that apply to type_id apply to cvr_type_id as well.
//! \sa type_id
class cvr_type_id
{
	enum class cvr_flag
	{
		no_flag = 0,
		const_flag = bit(0),
		volatile_flag = bit(1),
		reference_flag = bit(2),
		rvalue_reference_flag = bit(3)
	};
	KM_DEFINE_CLASS_BIT_MASK_TYPE(cvr_flags, (cvr_flag))

public:
	//! \brief Construct an invalid type identifier.
	constexpr cvr_type_id() noexcept;

	//! \brief Construct a type identifier.
	//! \param t_type_id The unqualified type identifier.
	//! \param t_is_const If true, then this type identifier will be const qualified.
	//! \param t_is_volatile If true, then this type identifier will be volatile qualified.
	//! \param t_is_reference If true, then this type identifier will be a reference type.
	//! \param t_is_rvalue_reference If true and t_is_reference is also true, then this type identifier will be an rvalue reference type.
	constexpr cvr_type_id(type_id t_type_id, bool t_is_const = false, bool t_is_volatile = false, bool t_is_reference = false, bool t_is_rvalue_reference = false) noexcept;

	constexpr cvr_type_id(cvr_type_id const&) noexcept = default;
	constexpr cvr_type_id(cvr_type_id&&) noexcept = default;

	//! \brief Construct an invalid type identifier.
	//! \return An invalid type identifier.
	static constexpr cvr_type_id invalid() noexcept;

	//! \brief Construct a type identifier for the given type, including its cvr-qualifiers.
	//! \tparam T The type whose identifier will be created.
	//! \return A type identifier for T.
	template<typename T>
	static cvr_type_id of() noexcept;

	//! \brief Check whether this type identifier is valid or not.
	//! \return true if it's valid; false otherwise.
	constexpr bool is_valid() const noexcept;

	//! \brief Check whether this type identifier represents a specific type, including its cvr-qualifiers.
	//! \tparam T The type to check against this identifier.
	//! \return true if this type identifier represents the type T; false otherwise.
	template<typename T>
	bool is() const noexcept;

	//! \brief Get the unqualified type identifier associated to this one.
	//! \return The unqualified type identifier associated to this.
	constexpr type_id get_unqualified_type_id() const noexcept;

	//! \brief Check if this type identifier has no cvr-qualifiers.
	//! \return true if this type identifier is valid and has no cvr-qualifiers; false otherwise.
	constexpr bool is_pure() const noexcept;

	//! \brief Check if this type identifier is const qualified.
	//! \return true if this type identifier is valid and const qualified; false otherwise.
	constexpr bool is_const() const noexcept;

	//! \brief Check if this type identifier is volatile qualified.
	//! \return true if this type identifier is valid and volatile qualified; false otherwise.
	constexpr bool is_volatile() const noexcept;

	//! \brief Check if this type identifier is a reference type.
	//! \return true if this type identifier is a valid reference type; false otherwise.
	constexpr bool is_reference() const noexcept;

	//! \brief Check if this type identifier is a lvalue reference type.
	//! \return true if this type identifier is a valid lvalue reference type; false otherwise.
	constexpr bool is_lvalue_reference() const noexcept;

	//! \brief Check if this type identifier is a rvalue reference type.
	//! \return true if this type identifier is a valid rvalue reference type; false otherwise.
	constexpr bool is_rvalue_reference() const noexcept;

	//! \brief Create a new type identifier that is the const qualified version of this.
	//! \return A const qualified version of this type identifier.
	constexpr cvr_type_id with_const() const noexcept;

	//! \brief Create a new type identifier that is the non-const qualified version of this.
	//! \return A non-const qualified version of this type identifier.
	constexpr cvr_type_id without_const() const noexcept;

	//! \brief Create a new type identifier that is the volatile qualified version of this.
	//! \return A volatile qualified version of this type identifier.
	constexpr cvr_type_id with_volatile() const noexcept;

	//! \brief Create a new type identifier that is the non-volatile qualified version of this.
	//! \return A non-volatile qualified version of this type identifier.
	constexpr cvr_type_id without_volatile() const noexcept;

	//! \brief Create a new type identifier that is the lvalue reference version of this.
	//! \return A lvalue reference version of this type identifier.
	constexpr cvr_type_id with_lvalue_reference() const noexcept;

	//! \brief Create a new type identifier that is the rvalue reference version of this.
	//! \return A rvalue reference version of this type identifier.
	constexpr cvr_type_id with_rvalue_reference() const noexcept;

	//! \brief Create a new type identifier that is the non-reference version of this.
	//! \return A non-reference version of this type identifier.
	constexpr cvr_type_id without_reference() const noexcept;

	//! \brief Check if a type identifier is a potentially more cv-qualified version of this.
	//! \param t_target_type_id The type identifier to check.
	//! \return true if it's the same as this or a more cv-qualified version of this; false otherwise.
	constexpr bool is_cv_convertible_to(cvr_type_id t_target_type_id) const noexcept;

	//! \brief Check if a type is a potentially more cv-qualified version of this.
	//! \tparam T The type to check.
	//! \return true if it's the same as this or a more cv-qualified version of this; false otherwise.
	template<typename T>
	constexpr bool is_cv_convertible_to() const noexcept;

	//! \brief swap this type identifier object with another object.
	//! \param t_other The type identifier object to swap with.
	void swap(cvr_type_id& t_other) noexcept;

	//! \brief Compute the hash for this type identifier object.
	//! \param t_hash The hash object to use.
	template<typename Hash, std::enable_if_t<hashing::traits::is_hash_v<Hash>>* = nullptr>
	void hash(Hash & t_hash) const noexcept;

	constexpr cvr_type_id& operator=(cvr_type_id) noexcept;
	constexpr bool operator==(cvr_type_id) const noexcept;
	constexpr bool operator!=(cvr_type_id) const noexcept;
	constexpr bool operator<(cvr_type_id) const noexcept;
	constexpr bool operator<=(cvr_type_id) const noexcept;
	constexpr bool operator>(cvr_type_id) const noexcept;
	constexpr bool operator>=(cvr_type_id) const noexcept;

private:
	//! \brief Create a type identifier with the given type and cvr-qualifiers.
	//! \param t_type_id The unqualified type identifier.
	//! \param t_cvr_flags The cvr-qualifiers.
	constexpr cvr_type_id(type_id t_type_id, cvr_flags t_cvr_flags) noexcept;

private:
	type_id m_type_id;
	cvr_flags m_cvr_flags;
};

//! \brief swap two type identifiers.
//! \param t_left The first type identifier.
//! \param t_right The second type identifier.
void swap(type_id& t_left, type_id& t_right) noexcept;

//! \brief swap two cvr-qualified type identifiers.
//! \param t_left The first type identifier.
//! \param t_right The second type identifier.
void swap(cvr_type_id& t_left, cvr_type_id& t_right) noexcept;

}

// The specialization of std::hash for km::type_id is based on FNV-1a.
template<>
struct std::hash<km::type_id> : km::hasher<km::type_id, km::hashing::fnv1a<std::size_t>> {};

// The specialization of std::hash for km::cvr_type_id is based on FNV-1a.
template<>
struct std::hash<km::cvr_type_id> : km::hasher<km::cvr_type_id, km::hashing::fnv1a<std::size_t>> {};

#include "type_id.inl"

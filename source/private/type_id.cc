//!
//! @file   type_id.cc
//! @author KanjiMachine
//! @brief  Type identifier.
//!

#include "type_id.h"

// C++
#include <cstring>
#include <memory>
#include <string>
#include <unordered_set>

// km.common
#include <km/hashing/fnv1a.h>
#include <km/hashing/functions.h>
#include <km/string_view_utils.h>

namespace km
{

namespace detail_type_id
{

//! @brief Custom string-like class used to store type names.
//! This class should have a smaller memory footprint than std::string, it provides a stable handle and it should be faster to use in an std::unordered_set because the hash is stored with string.
class type_name
{
public:
	explicit type_name(const_string_view t_name) :
		m_name{},
		m_hash{}
	{
		std::size_t const length = t_name.get_length();
		m_name.reset(new char[length + 1]);
		if (length > 0)
		{
			std::memcpy(m_name.get(), t_name.get_data(), length);
			m_hash = hashing::compute<hashing::fnv1a<std::size_t>>({ reinterpret_cast<std::byte const*>(m_name.get()), length });
		}
		m_name[length] = '\0';
	}

	type_name(type_name const&) = delete;

	type_name(type_name&& t_other) noexcept :
		m_name{ std::move(t_other.m_name) },
		m_hash{ std::exchange(t_other.m_hash, 0) }
	{
	}

	//! @brief Get the name.
	//! @return The name.
	char const* get_name() const noexcept { return m_name.get(); }

	//! @brief Get the name hash.
	//! @return The name hash.
	std::size_t get_hash() const noexcept { return m_hash; }

	type_name& operator=(type_name const&) = delete;

	type_name& operator=(type_name&& t_other) noexcept
	{
		if (this != &t_other)
		{
			m_name = std::move(t_other.m_name);
			m_hash = std::exchange(t_other.m_hash, 0);
		}
		return *this;
	}

	bool operator==(type_name const& t_other) const noexcept
	{
		return (m_hash == t_other.m_hash) && (strcmp(m_name.get(), t_other.m_name.get()) == 0);
	}

private:
	std::unique_ptr<char[]> m_name;
	std::size_t m_hash;
};

//! @brief Custom hasher for type_name that uses the pre-computed hash value stored in the type_name object.
class type_name_hasher
{
public:
	std::size_t operator()(type_name const& t_value) const noexcept { return t_value.get_hash(); }
};

static auto& get_type_names_map()
{
	static std::unordered_set<type_name, type_name_hasher> type_names_map;
	return type_names_map;
}

}

void const* type_id::type_name_to_handle(const_string_view t_type_name)
{
	if (t_type_name.is_empty())
	{
		return nullptr;
	}

	auto [ it, inserted ] = detail_type_id::get_type_names_map().emplace(t_type_name);
	return it->get_name();
}

const_string_view type_id::handle_to_type_name(void const* t_handle)
{
	if (t_handle == nullptr)
	{
		return {};
	}

	// The handle points to the char buffer inside type_name.
	return to_string_view(static_cast<char const*>(t_handle));
}

}

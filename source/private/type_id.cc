//!
//! \file   type_id.cc
//! \author KanjiMachine
//! \brief  Type identifier.
//!

#include "type_id.h"

// C++
#include <memory>
#include <unordered_set>

// km.common
#include <km/hashed_string.h>

namespace km
{

namespace detail_type_id
{

static auto& get_type_names_map()
{
	static std::unordered_set<hashed_string> type_names_map;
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
	// The address of the hashed string is stable, so we can use it as a handle.
	return std::addressof(*it);
}

const_string_view type_id::handle_to_type_name(void const* t_handle)
{
	if (t_handle == nullptr)
	{
		return {};
	}

	// The handle is a pointer to the hashed_string containing the type's name.
	return *static_cast<hashed_string const*>(t_handle);
}

}

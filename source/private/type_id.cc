//!
//! @file   type_id.cc
//! @author KanjiMachine
//! @brief  Type identifier.
//!

#include "type_id.h"

// C++
#include <string>
#include <unordered_set>

// km.common
#include <km/string_view_utils.h>

namespace km
{

namespace detail_type_id
{

static auto& get_type_names_map()
{
	static std::unordered_set<std::string> type_names_map;
	return type_names_map;
}

}

void const* type_id::type_name_to_handle(const_string_view t_type_name)
{
	if (t_type_name.is_empty())
	{
		return nullptr;
	}

	auto [ it, inserted ] = detail_type_id::get_type_names_map().insert(to_std_string(t_type_name));
	return it->data();
}

const_string_view type_id::handle_to_type_name(void const* t_handle)
{
	if (t_handle == nullptr)
	{
		return {};
	}

	return to_string_view(static_cast<char const*>(t_handle));
}

}

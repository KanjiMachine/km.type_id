//!
//! @file   KM/TypeId.cc
//! @author KanjiMachine
//! @brief  Type identifier.
//!

#include "TypeId.h"

// KM.Common
#include <KM/StringViewUtils.h>

// C++
#include <string>
#include <unordered_set>

namespace km
{
namespace detail_TypeId
{
static auto& GetTypeNamesMap()
{
	static std::unordered_set<std::string> s_typeNamesMap;
	return s_typeNamesMap;
}
}

void const* TypeId::TypeNameToHandle(ConstStringView t_typeName)
{
	auto [ it, inserted ] = detail_TypeId::GetTypeNamesMap().insert(toStdString(t_typeName));
	return it->data();
}

ConstStringView TypeId::HandleToTypeName(void const* t_pHandle)
{
	return toStringView(static_cast<char const*>(t_pHandle));
}
}

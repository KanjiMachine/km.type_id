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
static std::unordered_set<std::string> s_typeNames;
}

void const* TypeId::TypeNameToHandle(ConstStringView t_typeName)
{
	auto [ it, inserted ] = detail_TypeId::s_typeNames.insert(toStdString(t_typeName));
	return it->data();
}

ConstStringView TypeId::HandleToTypeName(void const* t_pHandle)
{
	return toStringView(static_cast<char const*>(t_pHandle));
}
}

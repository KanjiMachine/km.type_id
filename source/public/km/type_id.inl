//!
//! @file   km/type_id.inl
//! @author KanjiMachine
//! @brief  Type identifier.
//!

#pragma once

#include "type_id.h"

// KM.Common
#include <KM/ConstexprUtils.h>
#include <KM/Hash/Fnv1a.h>
#include <KM/StringViewUtils.h>

// C++
#include <array>
#include <cstddef>
#include <type_traits>
#include <utility>

namespace km
{
namespace detail_TypeId
{
template<std::size_t ...KIndices>
constexpr auto toCharArray(ConstStringView t_string, std::index_sequence<KIndices...>)
{
  return std::array{ t_string[KIndices]... };
}
}

template<typename T>
struct TypeId::Info
{
private:
  static constexpr auto GetName()
  {
    constexpr std::size_t kNameIndex = 0;
    constexpr std::size_t kPrefixIndex = 1;
    constexpr std::size_t kSuffixIndex = 2;
    constexpr ConstStringView kStrings[3] = {
#if defined _MSC_VER
      toStringView(__FUNCSIG__),
      toStringView("auto __cdecl km::TypeId::Info<"),
      toStringView(">::GetName(void)")
#elif defined __GNUC__
      toStringView(__PRETTY_FUNCTION__),
      toStringView("static constexpr auto km::TypeId::Info<T>::GetName() [with T = "),
      toStringView("]")
#else
#error "Compiler not supported."
#endif
    };
    constexpr std::size_t kNameLength = kStrings[kNameIndex].GetLength();
    constexpr std::size_t kPrefixLength = kStrings[kPrefixIndex].GetLength();
    constexpr std::size_t kLength = kNameLength - kPrefixLength - kStrings[kSuffixIndex].GetLength();
    return detail_TypeId::toCharArray(kStrings[kNameIndex].SubString(kPrefixLength, kLength), std::make_index_sequence<kLength>{});
  }

  static constexpr auto kName = GetName();

public:
  static void const* GetHandle()
  {
    static void const* s_pHandle = TypeId::TypeNameToHandle({ kName.data(), kName.size() });
    return s_pHandle;
  }
};

constexpr TypeId::TypeId() noexcept :
  m_pHandle{ nullptr }
{
}

constexpr TypeId::TypeId(void const* t_pHandle) noexcept :
  m_pHandle{ t_pHandle }
{
}

constexpr TypeId::TypeId(TypeId&& t_other) noexcept :
  m_pHandle{ km::exchange(t_other.m_pHandle, nullptr) }
{
}

constexpr TypeId TypeId::Invalid() noexcept
{
  return {};
}

template<typename T>
TypeId TypeId::Of() noexcept
{
  return TypeId{ Info<std::remove_cv_t<std::remove_reference_t<T>>>::GetHandle() };
}

constexpr bool TypeId::IsValid() const noexcept
{
  return m_pHandle != nullptr;
}

template<typename T>
bool TypeId::Is() const noexcept
{
  return operator==(Of<T>());
}

inline ConstStringView TypeId::ToString() const noexcept
{
  return m_pHandle ? HandleToTypeName(m_pHandle) : ConstStringView{};
}

inline void TypeId::Swap(TypeId& t_other) noexcept
{
  using std::swap;
  swap(m_pHandle, t_other.m_pHandle);
}

inline std::size_t TypeId::GetHash() const noexcept
{
  return hash::fnv1a<std::size_t>(hash::kObject, m_pHandle);
}

constexpr TypeId& TypeId::operator=(TypeId t_other) noexcept
{
  m_pHandle = t_other.m_pHandle;
  return *this;
}

constexpr bool TypeId::operator==(TypeId t_other) const noexcept
{
  return m_pHandle == t_other.m_pHandle;
}

constexpr bool TypeId::operator!=(TypeId t_other) const noexcept
{
  return !operator==(t_other);
}

constexpr bool TypeId::operator<(TypeId t_other) const noexcept
{
  return m_pHandle < t_other.m_pHandle;
}

constexpr bool TypeId::operator<=(TypeId t_other) const noexcept
{
  return m_pHandle <= t_other.m_pHandle;
}

constexpr bool TypeId::operator>(TypeId t_other) const noexcept
{
  return !operator<=(t_other);
}

constexpr bool TypeId::operator>=(TypeId t_other) const noexcept
{
  return !operator<(t_other);
}

constexpr CvrTypeId::CvrTypeId() noexcept :
  m_typeId{},
  m_cvrFlags{ ECvrFlag::None }
{
}

constexpr CvrTypeId::CvrTypeId(TypeId t_typeId, bool t_isConst, bool t_isVolatile, bool t_isReference, bool t_isRValueReference) noexcept :
  m_typeId{ t_typeId },
  m_cvrFlags{ t_typeId.IsValid() ? ((ECvrFlag::Const * t_isConst) | (ECvrFlag::Volatile * t_isVolatile) | (ECvrFlag::Reference * t_isReference) | (ECvrFlag::RValueReference * (t_isReference && t_isRValueReference))) : ECvrFlag::None }
{
}

constexpr CvrTypeId::CvrTypeId(TypeId t_typeId, CvrFlags t_cvrFlags) noexcept :
  m_typeId{ t_typeId },
  m_cvrFlags{ t_typeId.IsValid() ? t_cvrFlags : ECvrFlag::None }
{
}

constexpr CvrTypeId CvrTypeId::Invalid() noexcept
{
  return {};
}

template<typename T>
CvrTypeId CvrTypeId::Of() noexcept
{
  using NoRefT = std::remove_reference_t<T>;
  return { TypeId::Of<T>(), std::is_const_v<NoRefT>, std::is_volatile_v<NoRefT>, std::is_reference_v<T>, std::is_rvalue_reference_v<T> };
}

constexpr bool CvrTypeId::IsValid() const noexcept
{
  return m_typeId.IsValid();
}

template<typename T>
bool CvrTypeId::Is() const noexcept
{
  return operator==(Of<T>());
}

constexpr TypeId CvrTypeId::GetUnqualifiedTypeId() const noexcept
{
  return m_typeId;
}

constexpr bool CvrTypeId::IsPure() const noexcept
{
  // Invalid CvrTypeId is not considered pure.
  return m_typeId.IsValid() && (m_cvrFlags == ECvrFlag::None);
}

constexpr bool CvrTypeId::IsConst() const noexcept
{
  // m_typeId is always valid in this case.
  return m_cvrFlags.HasAll(ECvrFlag::Const);
}

constexpr bool CvrTypeId::IsVolatile() const noexcept
{
  // m_typeId is always valid in this case.
  return m_cvrFlags.HasAll(ECvrFlag::Volatile);
}

constexpr bool CvrTypeId::IsReference() const noexcept
{
  // m_typeId is always valid in this case.
  return m_cvrFlags.HasAll(ECvrFlag::Reference);
}

constexpr bool CvrTypeId::IsLValueReference() const noexcept
{
  // m_typeId is always valid in this case.
  return (m_cvrFlags & (ECvrFlag::Reference | ECvrFlag::RValueReference)) == ECvrFlag::Reference;
}

constexpr bool CvrTypeId::IsRValueReference() const noexcept
{
  // m_typeId is always valid in this case.
  return m_cvrFlags.HasAll(ECvrFlag::Reference | ECvrFlag::RValueReference);
}

constexpr CvrTypeId CvrTypeId::WithConst() const noexcept
{
  return { m_typeId, m_cvrFlags | ECvrFlag::Const };
}

constexpr CvrTypeId CvrTypeId::WithoutConst() const noexcept
{
  return { m_typeId, m_cvrFlags & ~ECvrFlag::Const };
}

constexpr CvrTypeId CvrTypeId::WithVolatile() const noexcept
{
  return { m_typeId, m_cvrFlags | ECvrFlag::Volatile };
}

constexpr CvrTypeId CvrTypeId::WithoutVolatile() const noexcept
{
  return { m_typeId, m_cvrFlags & ~ECvrFlag::Volatile };
}

constexpr CvrTypeId CvrTypeId::WithLValueReference() const noexcept
{
  return { m_typeId, (m_cvrFlags | ECvrFlag::Reference) & ~ECvrFlag::RValueReference };
}

constexpr CvrTypeId CvrTypeId::WithRValueReference() const noexcept
{
  return { m_typeId, m_cvrFlags | (ECvrFlag::Reference | ECvrFlag::RValueReference) };
}

constexpr CvrTypeId CvrTypeId::WithoutReference() const noexcept
{
  return { m_typeId, m_cvrFlags & ~(ECvrFlag::Reference | ECvrFlag::RValueReference) };
}

constexpr bool CvrTypeId::IsCvConvertibleTo(CvrTypeId t_targetTypeId) const noexcept
{
  return
    (m_typeId == t_targetTypeId.m_typeId) &&
    (!(m_cvrFlags & ECvrFlag::Const) || (t_targetTypeId.m_cvrFlags & ECvrFlag::Const)) &&
    (!(m_cvrFlags & ECvrFlag::Volatile) || (t_targetTypeId.m_cvrFlags & ECvrFlag::Volatile));
}

template<typename T>
constexpr bool CvrTypeId::IsCvConvertibleTo() const noexcept
{
  return IsCvConvertibleTo(Of<T>());
}

inline void CvrTypeId::Swap(CvrTypeId& t_other) noexcept
{
  using std::swap;
  swap(m_typeId, t_other.m_typeId);
  swap(m_cvrFlags, t_other.m_cvrFlags);
}

inline std::size_t CvrTypeId::GetHash() const noexcept
{
  return hash::Fnv1a<std::size_t>{}
    .Process(hash::kObject, m_typeId.m_pHandle)
    .Process(hash::kObject, ECvrFlag(m_cvrFlags))
    .Finalize();
}

constexpr CvrTypeId& CvrTypeId::operator=(CvrTypeId t_other) noexcept
{
  m_typeId = t_other.m_typeId;
  m_cvrFlags = t_other.m_cvrFlags;
  return *this;
}

constexpr bool CvrTypeId::operator==(CvrTypeId t_other) const noexcept
{
  return (m_typeId == t_other.m_typeId) && (m_cvrFlags == t_other.m_cvrFlags);
}

constexpr bool CvrTypeId::operator!=(CvrTypeId t_other) const noexcept
{
  return !operator==(t_other);
}

constexpr bool CvrTypeId::operator<(CvrTypeId t_other) const noexcept
{
  return (m_typeId < t_other.m_typeId) || ((m_typeId == t_other.m_typeId) && (static_cast<int>(m_cvrFlags) < static_cast<int>(t_other.m_cvrFlags)));
}

constexpr bool CvrTypeId::operator<=(CvrTypeId t_other) const noexcept
{
  return (m_typeId < t_other.m_typeId) || ((m_typeId == t_other.m_typeId) && (static_cast<int>(m_cvrFlags) <= static_cast<int>(t_other.m_cvrFlags)));
}

constexpr bool CvrTypeId::operator>(CvrTypeId t_other) const noexcept
{
  return !operator<=(t_other);
}

constexpr bool CvrTypeId::operator>=(CvrTypeId t_other) const noexcept
{
  return !operator<(t_other);
}

inline void swap(TypeId& t_left, TypeId& t_right) noexcept
{
	t_left.Swap(t_right);
}

inline void swap(CvrTypeId& t_left, CvrTypeId& t_right) noexcept
{
	t_left.Swap(t_right);
}
}

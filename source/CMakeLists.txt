find_package(KM.Common REQUIRED)

add_library(km_typeid)

km_define_api_macro(km_typeid KM_TYPEID_API)

set_target_properties(
	km_typeid PROPERTIES
	PROJECT_LABEL "TypeId"
	FOLDER "KM"
	OUTPUT_NAME "KM.TypeId"
	EXPORT_NAME "TypeId"
)

set(PUBLIC_PREFIX "public/km")
set(PRIVATE_PREFIX "private")
target_include_directories(
	km_typeid
	INTERFACE
		"$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/public>"
		"$<INSTALL_INTERFACE:public>"
	PRIVATE
		"${PUBLIC_PREFIX}"
		"${PRIVATE_PREFIX}"
)

target_link_libraries(
	km_typeid
	PUBLIC
		KM::Common
)

# Public sources.
set(
	PUBLIC_SOURCES
	"type_id.h"
	"type_id.inl"
)
list(TRANSFORM PUBLIC_SOURCES PREPEND "${PUBLIC_PREFIX}/")

# Private sources.
set(
	PRIVATE_SOURCES
	"type_id.cc"
)
list(TRANSFORM PRIVATE_SOURCES PREPEND "${PRIVATE_PREFIX}/")

# Other sources.
set(
	OTHER_SOURCES
	"km.type_id.natvis"
)

target_sources(
	km_typeid
	PUBLIC FILE_SET HEADERS
		BASE_DIRS "public"
		FILES ${PUBLIC_SOURCES}
	PRIVATE
		${PRIVATE_SOURCES}
		${OTHER_SOURCES}
)

# Create IDE filters for source files, based on their path.
source_group(
	TREE "${CMAKE_CURRENT_SOURCE_DIR}/${PUBLIC_PREFIX}"
	PREFIX "Public sources"
	FILES ${PUBLIC_SOURCES}
)
source_group(
	TREE "${CMAKE_CURRENT_SOURCE_DIR}/${PRIVATE_PREFIX}"
	PREFIX "Private sources"
	FILES ${PRIVATE_SOURCES}
)

km_install_target(km_typeid)

add_dependencies(
	km_typeid
	km_cmake
)

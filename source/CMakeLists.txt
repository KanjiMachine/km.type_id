find_package(km.common REQUIRED)

add_library(km_type_id)

km_define_api_macro(km_type_id KM_TYPE_ID_API)

set_target_properties(
	km_type_id PROPERTIES
	PROJECT_LABEL "type_id"
	FOLDER "km"
	OUTPUT_NAME "km.type_id"
)

set(PUBLIC_PREFIX "public/km")
set(PRIVATE_PREFIX "private")
target_include_directories(
	km_type_id
	INTERFACE
		"$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/public>"
		"$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
	PRIVATE
		"${PUBLIC_PREFIX}"
		"${PRIVATE_PREFIX}"
)

target_link_libraries(
	km_type_id
	PUBLIC
		km::common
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
	km_type_id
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

add_dependencies(
	km_type_id
	km_cmake
)

km_install_target(
	km_type_id
	EXPORT_NAME km::type_id
)

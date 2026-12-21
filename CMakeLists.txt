cmake_minimum_required(VERSION 3.28)
project(Chimera
	VERSION 1.0.0
	LANGUAGES C CXX
)

# Build

add_library(CPP26 INTERFACE)
target_compile_features(CPP26 INTERFACE cxx_std_26)

include(cmake/Dependencies.cmake)

add_executable(Chimera)

file(GLOB CHIMERA_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/**/*.cpp")
target_sources(Chimera PRIVATE ${CHIMERA_SOURCES})
target_link_libraries(Chimera PUBLIC CPP26)

configure_file(
	"${CMAKE_CURRENT_SOURCE_DIR}/include/Core/Chimera.hpp.in"
	"${CMAKE_CURRENT_SOURCE_DIR}/include/Core/Chimera.hpp"
)

target_link_libraries(Chimera
	PRIVATE
		udev++::udev++_static
		libevdevxx::libevdevxx
		dbus-cxx
)

target_include_directories(Chimera PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

# Packaging

install(TARGETS Chimera DESTINATION bin)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include DESTINATION .)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/LICENSE DESTINATION .)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/assets DESTINATION .)

include(InstallRequiredSystemLibraries)
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_RESOURCE_FILE_README "${CMAKE_CURRENT_SOURCE_DIR}/README.md")
set(CPACK_PACKAGE_VERSION_MAJOR "${Chimera_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${Chimera_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${Chimera_VERSION_PATCH}")
set(CPACK_SOURCE_IGNORE_FILES "/.vscode/;/build/;/dist/;${CPACK_SOURCE_IGNORE_FILES}")
set(CPACK_PACKAGE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/dist")
set(CPACK_PACKAGE_CONTACT "https://github.com/Bedrockbreaker")
set(CMAKE_PROJECT_HOMEPAGE_URL "https://github.com/Bedrockbreaker/Chimera")
set(CPACK_PACKAGE_DESCRIPTION "An AHK-inspired input system for building shortcuts, macros, and automations.")

set(CPACK_SOURCE_GENERATOR "TXZ")

set(CPACK_GENERATOR "DEB")
set(CPACK_DEBIAN_FILE_NAME "DEB-DEFAULT")
set(CPACK_DEBIAN_PACKAGE_SECTION "devel")
set(CPACK_DEBIAN_COMPRESSION_TYPE "zstd")

include(CPack)

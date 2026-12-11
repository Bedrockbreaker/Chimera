cmake_minimum_required(VERSION 3.22)
project(Chimera VERSION 0.1.0)

# Build

add_library(CPP26 INTERFACE)
target_compile_features(CPP26 INTERFACE cxx_std_26)

add_executable(Chimera
	"${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Program.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/Config.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/IPC.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/ScriptHandle.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/InputSystem/IO.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/InputSystem/InputProcessor.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/InputSystem/DevicePathMap.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/InputSystem/InputAction.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/InputBindings/InputBindingButton.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/InputBindings/InputBindingAny.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/InputBindings/InputBindingAll.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/InputBindings/InputBindingShortcut.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/InputActions/EmergencyExit.cpp"
	"${CMAKE_CURRENT_SOURCE_DIR}/src/InputActions/Test.cpp"
)
target_include_directories(Chimera PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(Chimera PUBLIC CPP26)

configure_file(
	"${CMAKE_CURRENT_SOURCE_DIR}/include/Chimera.hpp.in"
	"${CMAKE_CURRENT_SOURCE_DIR}/include/Chimera.hpp"
)

install(TARGETS Chimera DESTINATION bin)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include DESTINATION .)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/LICENSE DESTINATION .)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/assets DESTINATION .)

include(FindPkgConfig)

# Link against udev++

find_package(udev++ REQUIRED)

target_link_libraries(Chimera PRIVATE udev++::udev++)

# Link against libevdevxx

pkg_check_modules(libevdevxx REQUIRED IMPORTED_TARGET libevdevxx)

target_link_libraries(Chimera PRIVATE PkgConfig::libevdevxx)

# Link against dbus-cxx

pkg_check_modules(dbus-cxx REQUIRED IMPORTED_TARGET dbus-cxx-2.0)

target_link_libraries(Chimera PRIVATE PkgConfig::dbus-cxx)

# Generate Proxies for KWin DBus Interface

find_program(DBUS_CXX_XML2CPP NAMES dbus-cxx-xml2cpp REQUIRED)

set(DBUS_XML "${CMAKE_CURRENT_SOURCE_DIR}/lib/dbus/kwin-scripting.xml")
set(DBUS_GENERATED_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src/generated/dbus")
file(MAKE_DIRECTORY "${DBUS_GENERATED_DIR}")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${DBUS_XML}")

execute_process(
	COMMAND
		"${DBUS_CXX_XML2CPP}"
		--proxy
		"--xml=${DBUS_XML}"
		--file

	WORKING_DIRECTORY "${DBUS_GENERATED_DIR}"
	
	RESULT_VARIABLE GENERATOR_RESULT
)

if(NOT GENERATOR_RESULT EQUAL 0)
	message(FATAL_ERROR "Failed to generate DBus Proxies")
endif()

file(GLOB DBUS_GENERATED_SOURCES CONFIGURE_DEPENDS "${DBUS_GENERATED_DIR}/*.cpp")

target_sources(Chimera PRIVATE ${DBUS_GENERATED_SOURCES})
target_include_directories(Chimera PRIVATE "${DBUS_GENERATED_DIR}")

# Packaging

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

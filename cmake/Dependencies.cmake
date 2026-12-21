include(FetchContent)
include(ExternalProject)

find_package(PkgConfig REQUIRED)
find_package(Threads REQUIRED)

find_program(
	GIT_EXECUTABLE
	NAMES git
	REQUIRED
)

# System-wide global targets

pkg_check_modules(asio
	REQUIRED
	IMPORTED_TARGET GLOBAL
	asio
)

pkg_check_modules(udev
	REQUIRED
	IMPORTED_TARGET GLOBAL
	libudev
)

pkg_check_modules(sigc
	REQUIRED
	IMPORTED_TARGET
	"sigc++-3.0>=3.0"
)
	
pkg_check_modules(LIBEVDEV
	REQUIRED
	IMPORTED_TARGET
	"libevdev>=1.13"
)

# udev++

FetchContent_Declare(
	udev
	GIT_REPOSITORY https://github.com/dimitry-ishenko-cpp/udev.git
	GIT_TAG        v4.0.1
	GIT_SHALLOW    TRUE
	EXCLUDE_FROM_ALL
)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(udev)

# dbus-cxx

FetchContent_Declare(
	dbus-cxx
	GIT_REPOSITORY https://github.com/dbus-cxx/dbus-cxx.git
	GIT_TAG        2.6.2
	GIT_SHALLOW    TRUE
	EXCLUDE_FROM_ALL
)

block(SCOPE_FOR VARIABLES)
	set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)

	set(ENABLE_EXAMPLES OFF)
	set(ENABLE_TOOLS OFF)
	set(ENABLE_GLIB_SUPPORT OFF)
	set(ENABLE_QT_SUPPORT OFF)
	set(ENABLE_UV_SUPPORT OFF)
	set(BUILD_SITE OFF)
	set(BUILD_TESTING OFF)

	FetchContent_MakeAvailable(dbus-cxx)
endblock()

# libevdevxx depends on autotools and make

find_program(
	AUTORECONF_EXECUTABLE
	NAMES autoreconf
	REQUIRED
)

find_program(
	MAKE_EXECUTABLE
	NAMES gmake make
	REQUIRED
)

# Generate dependency files in build directory

set(_LOCAL_DEPENDENCY_PREFIX
	"${CMAKE_BINARY_DIR}/_deps/local"
)

# Build libevdevxx as a static library

set(_LIBEVDEVXX_LIBRARY
	"${_LOCAL_DEPENDENCY_PREFIX}/lib/${CMAKE_STATIC_LIBRARY_PREFIX}evdevxx${CMAKE_STATIC_LIBRARY_SUFFIX}"
)

ExternalProject_Add(
	libevdevxx_external

	PREFIX
		"${CMAKE_BINARY_DIR}/_deps/libevdevxx"

	GIT_REPOSITORY
		https://github.com/dkosmari/libevdevxx.git

	GIT_TAG
		v0.5.4

	GIT_SHALLOW
		TRUE
	
	UPDATE_DISCONNECTED
		TRUE
	
	PATCH_COMMAND
		"${GIT_EXECUTABLE}" apply
		"${PROJECT_SOURCE_DIR}/cmake/libevdevxx-loglevel.patch"

	INSTALL_DIR
		"${_LOCAL_DEPENDENCY_PREFIX}"

	CONFIGURE_COMMAND
		"${CMAKE_COMMAND}" -E env
		"CC=${CMAKE_C_COMPILER}"
		"CXX=${CMAKE_CXX_COMPILER}"
		<SOURCE_DIR>/configure
		--prefix=<INSTALL_DIR>
		--libdir=<INSTALL_DIR>/lib
		--disable-shared
		--enable-static
		--disable-docs
		--disable-tools
		--disable-examples

	BUILD_COMMAND
		"${MAKE_EXECUTABLE}"
	
	INSTALL_COMMAND
		"${MAKE_EXECUTABLE}" install
	
	INSTALL_BYPRODUCTS
		"${_LIBEVDEVXX_LIBRARY}"
	
	LOG_DOWNLOAD
		ON

	LOG_CONFIGURE
		ON

	LOG_BUILD
		ON

	LOG_INSTALL
		ON
)

ExternalProject_Add_Step(
	libevdevxx_external
	autoreconf

	COMMAND
		"${AUTORECONF_EXECUTABLE}" --install

	WORKING_DIRECTORY
		<SOURCE_DIR>
	
	DEPENDEES
		update
	
	DEPENDERS
		configure

	COMMENT
		"Bootstrapping libevdevxx with autoreconf"
)

add_library(libevdevxx_local INTERFACE)

add_library(
	libevdevxx::libevdevxx
	ALIAS libevdevxx_local
)

target_compile_features(
	libevdevxx_local
	INTERFACE
		cxx_std_20
)

target_include_directories(
	libevdevxx_local
	SYSTEM INTERFACE
		"${_LOCAL_DEPENDENCY_PREFIX}/include"
)

target_link_libraries(
	libevdevxx_local
	INTERFACE
		"${_LIBEVDEVXX_LIBRARY}"
		PkgConfig::LIBEVDEV
)

add_dependencies(
	libevdevxx_local
	libevdevxx_external
)

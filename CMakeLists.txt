cmake_minimum_required(VERSION 3.15)
project(Chimera VERSION 1.0.0)

add_library(CPP23 INTERFACE)
target_compile_features(CPP23 INTERFACE cxx_std_23)

add_executable(Chimera
	"${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp"
)
target_include_directories(Chimera PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(Chimera PUBLIC CPP23)

install(TARGETS Chimera DESTINATION bin)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include DESTINATION .)
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/LICENSE DESTINATION .)

include(InstallRequiredSystemLibraries)
set(CPACK_RESOURCE_FILE_LICENSE "${CMAKE_CURRENT_SOURCE_DIR}/LICENSE")
set(CPACK_PACKAGE_VERSION_MAJOR "${Chimera_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${Chimera_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${Chimera_VERSION_PATCH}")
set(CPACK_SOURCE_IGNORE_FILES "/.vscode/;/build/;/dist/;${CPACK_SOURCE_IGNORE_FILES}")
set(CPACK_PACKAGE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/dist")
set(CPACK_SOURCE_GENERATOR "ZIP")
set(CPACK_GENERATOR "ZIP")

include(CPack)

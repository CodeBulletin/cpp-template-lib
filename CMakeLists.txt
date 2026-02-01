cmake_minimum_required(VERSION 3.21)
project(@NAME@ VERSION 0.1.0 LANGUAGES CXX)
set(PROJECT_AUTHOR @AUTHOR@)

include(GNUInstallDirs)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Install under <prefix>/<project>
set(PROJECT_INSTALL_DIR "${CMAKE_INSTALL_PREFIX}/lib/${PROJECT_NAME}")

option(LIB_HEADER_ONLY "Build as header-only library" OFF)

configure_file(
    version.h.in
    ${CMAKE_BINARY_DIR}/include/${PROJECT_NAME}/version.h
)

# -------------------------
# Library target
# -------------------------
if (LIB_HEADER_ONLY)
    add_library(${PROJECT_NAME} INTERFACE)
else()
    option(BUILD_SHARED_LIBS "Build shared libraries" ON)
    add_library(${PROJECT_NAME} src/@NAME@.cpp)
    target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_20)
endif()

# Canonical alias
add_library(${PROJECT_NAME}::${PROJECT_NAME} ALIAS ${PROJECT_NAME})

if (LIB_HEADER_ONLY)
    target_include_directories(${PROJECT_NAME}
        INTERFACE
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}>/include
            $<INSTALL_INTERFACE:include>
    )
else()
    target_include_directories(${PROJECT_NAME}
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
            $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}>/include
            $<INSTALL_INTERFACE:include>
    )
endif()

# -------------------------
# Examples (work for header-only too)
# -------------------------
file(GLOB EXAMPLES "examples/*.cpp")

foreach(example ${EXAMPLES})
    get_filename_component(name ${example} NAME_WE)
    add_executable(example_${name} ${example})
    target_link_libraries(example_${name} PRIVATE ${PROJECT_NAME}::${PROJECT_NAME})
endforeach()

# -------------------------
# Install
# -------------------------
install(TARGETS ${PROJECT_NAME}
    EXPORT ${PROJECT_NAME}Targets
    ARCHIVE DESTINATION ${PROJECT_INSTALL_DIR}/bin
    LIBRARY DESTINATION ${PROJECT_INSTALL_DIR}/bin
    RUNTIME DESTINATION ${PROJECT_INSTALL_DIR}/bin
)

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src/include/${PROJECT_NAME}
    DESTINATION ${PROJECT_INSTALL_DIR}/include
)

install(
    FILES ${CMAKE_CURRENT_BINARY_DIR}/include/${PROJECT_NAME}/version.h
    DESTINATION ${PROJECT_INSTALL_DIR}/include/${PROJECT_NAME}
)

install(EXPORT ${PROJECT_NAME}Targets
    NAMESPACE ${PROJECT_NAME}::
    DESTINATION ${PROJECT_INSTALL_DIR}/bin/cmake/${PROJECT_NAME}
)

include(CMakePackageConfigHelpers)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/${PROJECT_NAME}Config.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
    INSTALL_DESTINATION ${PROJECT_INSTALL_DIR}/lib/cmake/${PROJECT_NAME}
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
    DESTINATION ${PROJECT_INSTALL_DIR}/lib/cmake/${PROJECT_NAME}
)

# -------------------------
# Uninstall target (CORRECT)
# -------------------------
if (NOT TARGET uninstall)
    configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/cmake/cmake_uninstall.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/cmake_uninstall.cmake"
        IMMEDIATE @ONLY
    )

    add_custom_target(uninstall
        COMMAND ${CMAKE_COMMAND} -P
                ${CMAKE_CURRENT_BINARY_DIR}/cmake_uninstall.cmake
        COMMENT "Uninstalling ${PROJECT_NAME}"
    )
endif()

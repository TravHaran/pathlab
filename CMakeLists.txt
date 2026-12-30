cmake_minimum_required(VERSION 3.16)

project(PathLab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(PATHLAB_ENABLE_WARNINGS "Enable compiler warnings for PATHLAB targets" ON)

if(PATHLAB_ENABLE_WARNINGS)
    if(MSVC)
        add_compile_options(/W4)
    else()
        add_compile_options(
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wshadow
        )
    endif()
endif()

option(PATHLAB_BUILD_GUI "Build the PathLab desktop application" ON)
include(CTest)

if(PATHLAB_BUILD_GUI)
    find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)
endif()

add_subdirectory(src)

if(PATHLAB_BUILD_GUI)
    add_executable(pathlab src/main.cpp)
    target_link_libraries(pathlab PRIVATE pathlab_app)

    # Stage only runtime files. Reconfigure when either file changes.
    foreach(asset IN ITEMS fonts/InterVariable.ttf shaders/gaussian_blur.frag)
        if(CMAKE_CONFIGURATION_TYPES)
            foreach(config IN LISTS CMAKE_CONFIGURATION_TYPES)
                configure_file("assets/${asset}" "${config}/assets/${asset}" COPYONLY)
            endforeach()
        else()
            configure_file("assets/${asset}" "assets/${asset}" COPYONLY)
        endif()
    endforeach()

    add_subdirectory(demos EXCLUDE_FROM_ALL)
endif()

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()

cmake_minimum_required(VERSION 3.16)
project(qformat LANGUAGES C CXX)

include(GNUInstallDirs)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

option(KAFKAX_BUILD_EXAMPLES "Build example subproject" ON)

add_library(qformat STATIC
        src/qformat.cpp
)
target_include_directories(qformat PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

# demos
if(KAFKAX_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

install(DIRECTORY include/ DESTINATION include)

install(TARGETS
        qformat
        EXPORT kafkaxTargets
)
cmake_minimum_required(VERSION 3.16)
project(qformat LANGUAGES C CXX)

include(GNUInstallDirs)

option(QFORMAT_BUILD_EXAMPLES "Build example subproject" ON)

add_library(qformat STATIC
        src/qformat.cpp
)

target_compile_features(qformat PUBLIC cxx_std_20)
set_target_properties(qformat PROPERTIES
        POSITION_INDEPENDENT_CODE ON
)

target_include_directories(qformat PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

# demos
if(QFORMAT_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

install(TARGETS qformat
        EXPORT qformatTargets
        ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
        LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
        INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT qformatTargets
        NAMESPACE qformat::
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/qformat
)

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
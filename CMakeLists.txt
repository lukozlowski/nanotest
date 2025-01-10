cmake_minimum_required( VERSION 3.19 )

project( NanoTest LANGUAGES C CXX )

set( SOURCES
    include/nanotest.h
    include/nanotest.hpp
)

add_library( NanoTest INTERFACE ${SOURCES} )

target_include_directories( NanoTest INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include )

add_subdirectory( examples/cpp )

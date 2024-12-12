cmake_minimum_required( VERSION 3.19 )

project( NanoTest LANGUAGES C CXX )

set( SOURCES
    include/nanotest.h
    include/nanotest.hpp
)

add_library( NanoTest INTERFACE ${SOURCES} )

add_subdirectory( examples/cpp )

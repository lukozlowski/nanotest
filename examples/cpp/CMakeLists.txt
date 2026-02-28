cmake_minimum_required( VERSION 3.19 )

project( NanotestCppExamples )

set( CMAKE_CXX_STANDARD 17 )

add_compile_options( -Wall -Wextra -pedantic -Werror )

if( CMAKE_BUILD_TYPE STREQUAL "Debug" )
    add_compile_options( -O0 -g )
elseif( CMAKE_BUILD_TYPE STREQUAL "Release" )
    add_compile_options( -O2 )
    add_compile_definitions( NDEBUG )
endif()

set( SOURCES
    example.cpp
)

add_executable( example ${SOURCES} )

target_include_directories( example PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../../include )


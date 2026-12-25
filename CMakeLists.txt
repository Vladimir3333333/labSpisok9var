cmake_minimum_required(VERSION 3.30)

# disable googlemock
option(BUILD_GMOCK "Builds the googlemock subproject" OFF)

option(BUILD_SAMPLES "Builds all samples" ON)

set(PROJECT_NAME list)
project(${PROJECT_NAME} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)
enable_testing()  # defines BUILD_TESTING

set(MP2_TESTS   "test_${PROJECT_NAME}")
set(MP2_CUSTOM_PROJECT "${PROJECT_NAME}")
set(MP2_INCLUDES "${PROJECT_SOURCE_DIR}/include")
set(MP2_LIBRARY "")

add_subdirectory(include)

if(BUILD_SAMPLES)
	add_subdirectory(samples)
endif()

if(BUILD_TESTING)
    # add googletest, version 1.18.0 (локальная копия, сеть не нужна)
    add_subdirectory("${PROJECT_SOURCE_DIR}/gtest/googletest-1.18.0")
    set(MP2_GTEST_INCLUDES "${gtest_SOURCE_DIR}/include/gtest")

	add_subdirectory(test)
endif()


# REPORT
message( STATUS "")
message( STATUS "General configuration for ${PROJECT_NAME}")
message( STATUS "======================================")
message( STATUS "")
message( STATUS "   Configuration: ${CMAKE_BUILD_TYPE}")
message( STATUS "")

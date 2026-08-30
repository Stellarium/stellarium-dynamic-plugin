# Copyright (C) 2007 Fabien Chereau
# Copyright (C) 2015 Kirill Snezhko
# Copyright (C) 2018 Alexander Wolf
# Copyright (C) 2026 Stellarium Developers
#
# Based on the HelloStelModule plug-in.

cmake_minimum_required(VERSION 3.21)

if(POLICY CMP0091)
	cmake_policy(SET CMP0091 NEW)
endif()

project(DynamicPluginTemplate VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

if(NOT WIN32 OR NOT MSVC)
	message(FATAL_ERROR
		"This example requires the Stellarium Qt 6/MSVC Windows plug-in SDK.")
endif()

# The SDK is binary-compatible only with the Release configuration and the
# dynamic MSVC runtime used by the matching official Stellarium package.
if(CMAKE_CONFIGURATION_TYPES)
	set(CMAKE_CONFIGURATION_TYPES Release CACHE STRING
		"Supported build configurations" FORCE)
elseif(CMAKE_BUILD_TYPE AND NOT CMAKE_BUILD_TYPE STREQUAL "Release")
	message(FATAL_ERROR
		"This example must be configured in Release mode. Clear the CMake "
		"cache and select the Release build configuration in Qt Creator.")
elseif(NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()
set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreadedDLL)

find_package(Stellarium CONFIG REQUIRED)
find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_subdirectory(src)

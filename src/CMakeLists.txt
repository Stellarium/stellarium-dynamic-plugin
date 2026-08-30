# Copyright (C) 2007 Fabien Chereau
# Copyright (C) 2015 Kirill Snezhko
# Copyright (C) 2018 Alexander Wolf
# Copyright (C) 2026 Stellarium Developers
#
# Based on the HelloStelModule plug-in.

set(DYNAMIC_PLUGIN_TARGET DynamicPluginTemplate-dynamic)

add_library(${DYNAMIC_PLUGIN_TARGET} MODULE
	DynamicPluginTemplate.cpp
	DynamicPluginTemplate.hpp
	gui/DynamicPluginTemplateWindow.cpp
	gui/DynamicPluginTemplateWindow.hpp
	gui/dynamicPluginTemplateWindow.ui)

target_compile_definitions(${DYNAMIC_PLUGIN_TARGET} PRIVATE
	DYNAMICPLUGINTEMPLATE_VERSION="${PROJECT_VERSION}"
	DYNAMICPLUGINTEMPLATE_LICENSE="GPL-2.0-or-later")

target_link_libraries(${DYNAMIC_PLUGIN_TARGET} PRIVATE
	Stellarium::stelMain
	Qt6::Widgets)

set_target_properties(${DYNAMIC_PLUGIN_TARGET} PROPERTIES
	OUTPUT_NAME "${PROJECT_NAME}"
	PREFIX "lib"
	LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
	LIBRARY_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/bin"
	RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
	RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/bin")

install(TARGETS ${DYNAMIC_PLUGIN_TARGET}
	RUNTIME DESTINATION "modules/${PROJECT_NAME}"
	LIBRARY DESTINATION "modules/${PROJECT_NAME}")

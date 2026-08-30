/*
 * Stellarium dynamic plug-in template
 * Copyright (C) 2007 Fabien Chereau
 * Copyright (C) 2015 Kirill Snezhko
 * Copyright (C) 2018 Alexander Wolf
 * Copyright (C) 2026 Stellarium Developers
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 2
 * of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Suite 500, Boston, MA  02110-1335, USA.
 */

#include "DynamicPluginTemplate.hpp"
#include "gui/DynamicPluginTemplateWindow.hpp"

#include <QDebug>
#include <QString>

DynamicPluginTemplate::DynamicPluginTemplate()
{
	setObjectName(QStringLiteral("DynamicPluginTemplate"));
}

DynamicPluginTemplate::~DynamicPluginTemplate() = default;

void DynamicPluginTemplate::init()
{
	qInfo() << "DynamicPluginTemplate initialized with Stellarium"
	        << getModuleVersion();
}

void DynamicPluginTemplate::deinit()
{
	mainWindow.reset();
}

bool DynamicPluginTemplate::configureGui(bool visible)
{
	// Stellarium also calls configureGui(false) as a capability probe.
	if (!visible)
	{
		if (mainWindow)
			mainWindow->hide();
		return true;
	}

	if (!mainWindow)
		mainWindow = std::make_unique<DynamicPluginTemplateWindow>();

	mainWindow->show();
	mainWindow->raise();
	mainWindow->activateWindow();
	return true;
}

StelModule* DynamicPluginTemplatePluginInterface::getStelModule() const
{
	return new DynamicPluginTemplate();
}

StelPluginInfo DynamicPluginTemplatePluginInterface::getPluginInfo() const
{
	StelPluginInfo info;
	info.id = QStringLiteral("DynamicPluginTemplate");
	info.displayedName = QStringLiteral("Dynamic Plugin Template");
	info.authors = QStringLiteral("Kirill Snezhko, Alexander Wolf");
	info.contact = QStringLiteral("https://stellarium.org/");
	info.description = QStringLiteral(
		"Qt 6/MSVC example built with the standalone Stellarium plug-in SDK.");
	info.version = QStringLiteral(DYNAMICPLUGINTEMPLATE_VERSION);
	info.license = QStringLiteral(DYNAMICPLUGINTEMPLATE_LICENSE);
	info.startByDefault = false;
	return info;
}

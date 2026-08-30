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

#ifndef DYNAMICPLUGINTEMPLATE_HPP
#define DYNAMICPLUGINTEMPLATE_HPP

#include "StelModule.hpp"
#include "StelPluginInterface.hpp"

#include <QObject>
#include <memory>

class DynamicPluginTemplateWindow;

//! Minimal module implemented against the standalone Windows plug-in SDK.
class DynamicPluginTemplate final : public StelModule
{
public:
	DynamicPluginTemplate();
	~DynamicPluginTemplate() override;

	void init() override;
	void deinit() override;
	bool configureGui(bool visible = true) override;

private:
	std::unique_ptr<DynamicPluginTemplateWindow> mainWindow;
};

//! Qt entry point used by Stellarium's dynamic plug-in loader.
class DynamicPluginTemplatePluginInterface final
	: public QObject, public StelPluginInterface
{
	Q_OBJECT
	Q_PLUGIN_METADATA(IID StelPluginInterface_iid)
	Q_INTERFACES(StelPluginInterface)

public:
	StelModule* getStelModule() const override;
	StelPluginInfo getPluginInfo() const override;
};

#endif // DYNAMICPLUGINTEMPLATE_HPP

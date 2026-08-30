/*
 * Stellarium dynamic plug-in template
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

#ifndef DYNAMICPLUGINTEMPLATEWINDOW_HPP
#define DYNAMICPLUGINTEMPLATEWINDOW_HPP

#include <QDialog>
#include <memory>

namespace Ui
{
class DynamicPluginTemplateWindow;
}

//! A plain Qt dialog that requires no private Stellarium GUI headers.
class DynamicPluginTemplateWindow final : public QDialog
{
public:
	explicit DynamicPluginTemplateWindow(QWidget* parent = nullptr);
	~DynamicPluginTemplateWindow() override;

private:
	std::unique_ptr<Ui::DynamicPluginTemplateWindow> ui;
};

#endif // DYNAMICPLUGINTEMPLATEWINDOW_HPP

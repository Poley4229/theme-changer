// SPDX-License-Identifier: GPL-3.0-or-later
/*
 * Theme-Changer: Tool for swapping parts of config files
 * Copyright (C) 2026  Poley4229 (GitHub)
 *
 * Contact:
 *	 GitHub: https://github.com/Poley4229/Theme-Changer/issues
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include "config.h"

// If customConfigPath is empty the assume default
bool getConfigPaths(vector<string>* paths, string customConfigPath) {
	string configPath = "~/.config/theme-changer/config";
	if (customConfigPath != "") configPath = customConfigPath;
	configPath = expandUserPath(configPath);

	ifstream stream(configPath);

	if (!stream.is_open()) {
		cout << "Failed to open config file at path: " << configPath << "\nUse --path to set a file to edit or create a file at " << configPath << "\n";
		return false;
	}

	string line;
	while (getline(stream, line)) {
		paths->push_back(line);
	}

	stream.close();
	return true;
}

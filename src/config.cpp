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
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <pwd.h>
#include <stdexcept>

// If customConfigPath is empty the assume default
bool getConfigPaths(vector<string>* paths, string customConfigPath) {
	std::filesystem::path configPath;

	if (!customConfigPath.empty()) {
		configPath = customConfigPath;
	}
	else {
		// Get user runnnig sudo
		const char* sudoUser = std::getenv("SUDO_USER");

		string homeDir;

		if (sudoUser != nullptr) {
			struct passwd* pw = getpwnam(sudoUser);

			if (pw != nullptr) {
				homeDir = pw->pw_dir;
			}
		}

		// Fall back to the current user's home directory
		if (homeDir.empty()) {
			const char* home = std::getenv("HOME");

			if (home != nullptr) {
				homeDir = home;
			}
		}

		if (homeDir.empty()) {
			std::cout << "Failed to get home directory\n";
			return false;
		}

		configPath =
			std::filesystem::path(homeDir) / ".config/theme-changer/config";
	}

	std::ifstream stream(configPath);

	if (!stream.is_open()) {
		std::cout << "Failed to open config file at path: " << configPath
				  << "\nUse --path to set a file to edit or create a file at "
				  << configPath << "\n";
		return false;
	}

	string line;

	while (getline(stream, line)) {
		paths->push_back(line);
	}

	return true;
}

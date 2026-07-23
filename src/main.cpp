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

#include "changeTheme.h"
#include "config.h"
#include "version.h"

// Only use for args that need to be used in main
struct Args {
	// The name of the section to uncomment
	string sectionNameStr;
	// Using a custom path for the file to edit instead of taking from the config file
	bool customPath = false;
	string customPathStr;
	// Custom path to the config file
	bool customConfigPath = false;
	string customConfigPathStr;
};

bool argCompare(string arg, string abbreviatedName, string fullName) {
	if (arg == fullName || arg == abbreviatedName) {
		return true;
	}
	return false;
}

void helpPrompt() {
	// What the program does
	cout << "Comments and uncomments files based on sections specified in file,\n"
		 << "to make it easier to swap parts of config files without having a different version\n"
		 << "per theme that will need to be kept up to date with each other. Also stops you from\n"
		 << "having to swap out each file for every single config file for your theme.\n\n";
	cout << "While the program is made for swapping themes it can be used for any config files\n"
		 << "or really anything that needs to be swapped.\n\n";
	// Flags
	cout << "Flags:\n"
		 << "--name, -n: Select name of section to uncomment (will comment out all other sections in the file)\n"
		 << "--path, -p: Select a path to apply the theme switching to (if unset will default to content of ~/.config/theme-changer/config)(If it is first arg the it will be assumed to be --path)\n"
		 << "--config, -c: Select the path of the config file to be used instead of default (not permanent)\n"
		 << "--debug, -d: Print debug information\n"
		 << "--version, -v: Print version\n"
		 << "--license, -l: Show license information\n"
		 << "--help, -h: Well how else did you bring this up?\n"
		 << "\nIf a string is entered without a preceding flag, it will be assumed to be --name.\n";
}

void licensePrompt() {
	cout <<
		R"(  Theme-Changer
  SPDX-License-Identifier: GPL-3.0-or-later

  Theme-Changer: Tool for swapping parts of config files
  Copyright (C) 2026  Poley4229 (GitHub)
 
  Contact:
 	 GitHub: https://github.com/Poley4229/Theme-Changer/issues
 
  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.
 
  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.
 
  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <https://www.gnu.org/licenses/>.
)";
}

void versionPrompt() {
	cout << "Copyright (C) 2026  Poley4229 (GitHub)\n";
	cout << "Version: " << VERSION_MAJOR << "." << VERSION_MINOR << "." << VERSION_PATCH << "\n";
}

Args parseArgs(int argc, char* argv[]) {
	Args args;
	vector<string> argsStr(argv, argv + argc);

	for (int i = 1; i < argsStr.size(); i++) {
		string arg = argsStr[i];

		if (argCompare(arg, "-n", "--name")) {
			args.sectionNameStr = argsStr[i + 1];
			i++;
			continue;
		}
		else if (argCompare(arg, "-p", "--path")) {
			args.customPath = true;
			args.customPathStr = argsStr[i + 1];
			i++;
			continue;
		}
		else if (argCompare(arg, "-c", "--config")) {
			args.customConfigPath = true;
			args.customConfigPathStr = argsStr[i + 1];
			i++;
			continue;
		}
		else if (argCompare(arg, "-d", "--debug")) {
			debug = true;
			cout << "DEBUG MODE\n";
			continue;
		}
		else if (argCompare(arg, "-h", "--help")) {
			helpPrompt();
			exit(0);
		}
		else if (argCompare(arg, "-l", "--license")) {
			licensePrompt();
			exit(0);
		}
		else if (argCompare(arg, "-v", "--version")) {
			versionPrompt();
			exit(0);
		}
		else {
			if (i == 1) {
				args.sectionNameStr = arg;
			}
		}
	}

	return args;
}

int main(int argc, char* argv[]) {
	Args args = parseArgs(argc, argv);
	if (args.sectionNameStr == "") {
		cout << "No section name specified\n";
		return 1;
	}

	vector<string> paths;
	if (args.customPath) {
		paths.push_back(args.customPathStr);
	}
	else {
		getConfigPaths(&paths, args.customConfigPathStr);
	}

	if (debug) {
		for (int i = 0; i < paths.size(); i++) {
			cout << "Changing theme on file: " << paths[i] << "\n";
		}
	}

	if (!changeThemesOnPaths(paths, args.sectionNameStr)) {
		cout << "Change themes failed\n";
		return 1;
	}

	return 0;
}

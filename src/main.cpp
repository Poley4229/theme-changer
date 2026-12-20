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

#include "args.h"
#include "changeTheme.h"
#include "config.h"
#include <cstdlib>
#include <iostream>

int main(int argc, char* argv[]) {
	Args args;
	if (!parseArgs(argc, argv, args)) {
		std::exit(EXIT_FAILURE);
	}

	if (debug) {
		std::cout << "Args: '" << args.sectionNameStr << "', '"
				  << (args.customPath ? "true" : "false") << "', '"
				  << (args.customConfigPath ? "true" : "false") << "', '"
				  << args.customPathStr << "'\n";
	}

	if (args.sectionNameStr == "") {
		std::cout << "No section name specified\n";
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
			std::cout << "Changing theme on file: " << paths[i] << "\n";
		}
	}

	if (!changeThemesOnPaths(paths, args.sectionNameStr)) {
		std::cout << "Change themes failed\n";
		return 1;
	}

	return 0;
}

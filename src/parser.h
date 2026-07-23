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

#pragma once

#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Section {
	string name;
	int startLine;
	int endLine;
};

struct Collection {
	map<string, string> vars;
	vector<Section> sections;
};

Collection parse(string text);
void parseCleanedLine(string text, string* name, string* value);

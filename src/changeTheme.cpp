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
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

string currentSection(const vector<Section>* sections, int lineNumber) {
	for (const auto& section : *sections) {
		if (lineNumber >= section.startLine && lineNumber <= section.endLine) {
			return section.name;
		}
	}

	return "";
}

void commentLine(string* line, string commentStr) {
	if (line->rfind(commentStr, 0) != 0) {
		*line = commentStr + *line;
	}
}

void uncommentLine(string* line, string commentStr) {
	while (line->rfind(commentStr, 0) == 0) {
		*line = line->substr(commentStr.size());
	}
}

bool changeThemeOnPath(string path, string sectionName) {
	path = std::filesystem::path(path).string();
	string swapFilePath = path + ".swp";
	if (debug) std::cout << "Reading from path: " << path << "\n";
	std::ifstream stream(path);
	if (!stream.is_open()) {
		std::cout << "Failed to open file at: " << path << "\n";
		return false;
	}
	if (debug) std::cout << "Writing to swp file " << swapFilePath << "\n";
	std::ofstream outStream(swapFilePath);
	if (!outStream.is_open()) {
		std::cout << "Failed to open swap file at " << swapFilePath << "\n";
		return false;
	}

	std::ostringstream buffer;
	buffer << stream.rdbuf();
	string text = buffer.str();
	std::stringstream textStream(text);
	stream.close();
	Collection collection = parse(text);
	// Collect vars needed
	string commentStr = "#";
	if (collection.vars.count("commentString") > 0)
		commentStr = collection.vars["commentString"];

	if (debug) {
		for (int i = 0; i < collection.sections.size(); i++) {
			string message = collection.sections[i].name == sectionName
								 ? "Uncommenting lines: "
								 : "Commenting lines: ";
			std::cout << message << collection.sections[i].startLine << " : "
					  << collection.sections[i].endLine << "\n";
		}
	}

	string line;
	// Indexed from 1
	int lineNumber = 0;
	// Apply commenting
	while (getline(textStream, line)) {
		lineNumber++;

		string currentSectionName =
			currentSection(&collection.sections, lineNumber);
		if (currentSectionName == "") {
			outStream << line << "\n";
			continue;
		}

		if (currentSectionName == sectionName) {
			uncommentLine(&line, commentStr);
		}
		else {
			commentLine(&line, commentStr);
		}

		outStream << line << "\n";
	}

	outStream.close();
	if (remove(path.c_str()) != 0) {
		std::cout << "Failed to remove original file\n";
		return false;
	}
	if (rename(swapFilePath.c_str(), path.c_str()) != 0) {
		std::cout << "Failed to rename swp file\n";
		return false;
	}

	return true;
}

bool changeThemesOnPaths(vector<string> paths, string sectionName) {
	bool failed = false;
	for (int i = 0; i < paths.size(); i++) {
		if (!changeThemeOnPath(paths[i], sectionName)) failed = true;
	}

	return !failed;
}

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

#include "parser.h"
#include <fstream>
#include <iostream>
#include <sstream>

// Converts a string from another lang to a parsable version
string extractCommand(string text) {
	int start = -1;
	for (int i = 0; i < text.size(); i++) {
		if (text[i] == '@' && text[i + 1] == '@') {
			start = i + 2;
			break;
		}
	}
	if (start == -1) return "";

	int end = -1;
	for (int i = text.size() - 1; i >= 0; i--) {
		if (text[i] == '@' && text[i - 1] == '@') {
			end = i - 2;
			break;
		}
	}
	if (end == -1) return "";

	return text.substr(start, end - start + 1);
}

string trimWhiteSpace(string str) {
	int i = 0;
	for (; i < str.size(); i++) {
		if (str[i] != ' ' && str[i] != '\n' && str[i] != '\t') {
			break;
		}
	}
	str.erase(0, i);

	i = str.size() - 1;
	for (; i >= 0; i--) {
		if (str[i] != ' ' && str[i] != '\n' && str[i] != '\t') {
			break;
		}
	}

	if (i != str.size() - 1) str.erase(i + 1, str.size() - 1);
	return str;
}

// Pares things that are in this lang e.g. "theme=foo"
// Returns var name if no assignment
void parseCleanedLine(string text, string* name, string* value) {
	text = trimWhiteSpace(text);
	// Middle - 1
	int middle = text.find('=');
	// If it has no assigment set full str a lhs
	if (middle == string::npos) middle = text.size();
	string lhs = text.substr(0, middle);
	lhs = trimWhiteSpace(lhs);
	*name = lhs;
	if (middle == text.size()) return;
	string rhs = text.substr(middle + 1, text.size() - 1);

	*value = rhs;
	return;
}

// Takes a string of an full file including other langs
Collection parse(string text) {
	Collection collection;
	std::istringstream stream(text);

	string line;
	// Indexed from 1
	int lineNumber = 0;
	// If -1 then not inside section
	string sectionName;
	int sectionStart = -1;
	while (getline(stream, line)) {
		lineNumber++;
		string command = extractCommand(line);
		if (command == "") continue;
		string name;
		string value;
		parseCleanedLine(command, &name, &value);
		if (name == "") continue;

		// cout << "name: " << name << "\nvalue: " << value << "\n\n";

		if (name == "section") {
			sectionStart = lineNumber;
			if (value == "") {
				std::cout << "Section on line " << lineNumber
						  << " has no name\n";
				continue;
			}
			sectionName = value;
		}
		else if (name == "end") {
			if (sectionName == "" || sectionStart == -1) continue;
			Section section;
			section.name = sectionName;
			section.startLine = sectionStart + 1;
			section.endLine = lineNumber - 1;
			sectionStart = -1;
			collection.sections.push_back(section);
		}
		else {
			collection.vars[name] = value;
		}
	}

	return collection;
}

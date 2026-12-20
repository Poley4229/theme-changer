#include "args.h"
#include "globals.h"
#include "version.h"

void helpPrompt() {
	// What the program does
	std::cout << "Comments and uncomments files based on sections specified in "
				 "file,\n"
			  << "to make it easier to swap parts of config files without "
				 "having a different version\n"
			  << "per theme that will need to be kept up to date with each "
				 "other. Also stops you from\n"
			  << "having to swap out each file for every single config file "
				 "for your theme.\n\n";
	std::cout << "While the program is made for swapping themes it can be used "
				 "for any config files\n"
			  << "or really anything that needs to be swapped.\n\n";
	// Flags
	std::cout << "Flags:\n"
			  << "--name, -n: Select name of section to uncomment (will "
				 "comment out all other sections in the file)\n"
			  << "--path, -p: Select a path to apply the theme switching to "
				 "(if unset will default to content of "
				 "~/.config/theme-changer/config)(If it is first arg the it "
				 "will be assumed to be --path)\n"
			  << "--config, -c: Select the path of the config file to be used "
				 "instead of default (not permanent)\n"
			  << "--debug, -d: print debug information\n"
			  << "--version, -v: Print version\n"
			  << "--license, -l: Show license information\n"
			  << "--help, -h: Well how else did you bring this up?\n"
			  << "\nIf a string is entered without a preceding flag, it will "
				 "be assumed to be --name.\n";
}

void licensePrompt() {
	std::cout <<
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
	std::cout << "Copyright (C) 2026  Poley4229 (GitHub)\n";
	std::cout << "Version: " << VERSION_MAJOR << "." << VERSION_MINOR << "."
			  << VERSION_PATCH << "\n";
}

bool parseArgs(int argc, char* argv[], Args& config) {
	cxxopts::Options options(
		"theme-changer",
		"Makes changing config files to swap theme (or anything) much easier");

	options.positional_help("SECTION").show_positional_help().add_options()(
		"n,name",
		"Select name of section to uncomment and comment out all other "
		"sections in the file",
		cxxopts::value<std::string>(), "NAME")

		("p,path",
		 "Select a path to apply the theme switching to (if unset will default "
		 "to content of ~/.config/theme-changer/config)",
		 cxxopts::value<std::string>(), "PATH")

			("c,config",
			 "Select the path of the config file to be used instead of default "
			 "(not permanent)",
			 cxxopts::value<std::string>(), "PATH")

				("d,debug", "Print debug information")

					("h,help", "Well how else did you bring this up?")

						("l,license", "Show license information")

							("v,version", "Print version");

	options.parse_positional({"name"});

	try {
		auto result = options.parse(argc, argv);

		if (result.count("help")) {
			std::cout << options.help() << '\n';
			std::exit(EXIT_SUCCESS);
		}

		if (result.count("license")) {
			licensePrompt();
			std::exit(EXIT_SUCCESS);
		}

		if (result.count("version")) {
			versionPrompt();
			std::exit(EXIT_SUCCESS);
		}

		if (result.count("name")) {
			config.sectionNameStr = result["name"].as<std::string>();
		}

		if (result.count("path")) {
			config.customPath = true;
			config.customPathStr = result["path"].as<std::string>();
		}

		if (result.count("config")) {
			config.customConfigPath = true;
			config.customConfigPathStr = result["config"].as<std::string>();
		}

		if (config.customPath && config.customConfigPath) {
			throw std::runtime_error("Cannot have custom path and custom "
									 "config path at the same time");
		}

		debug = result.count("debug") > 0;

		if (debug) {
			std::cout << "DEBUG MODE\n";
		}

		return true;
	} catch (const std::exception& e) {
		std::cout << "Error parsing arguments: " << e.what() << '\n';

		std::cout << '\n' << options.help() << '\n';

		return false;
	}
}

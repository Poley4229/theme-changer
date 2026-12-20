#include <cxxopts.hpp>
#include <iostream>
#include <string>

using std::string;

// Only use for args that need to be used in main
struct Args {
	// The name of the section to uncomment
	string sectionNameStr;
	// Using a custom path for the file to edit instead of taking from the
	// config file
	bool customPath = false;
	string customPathStr;
	// Custom path to the config file
	bool customConfigPath = false;
	string customConfigPathStr;
};

bool parseArgs(int argc, char* argv[], Args& config);

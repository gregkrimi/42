#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

int main(int argc, char **argv)
{
	// The program expects a filename, a string to find, and a replacement string.
	if (argc != 4)
	{
		std::cout << "Error: invalid number of arguments." << std::endl;
		std::cout << "Usage: ./replace <filename> <s1> <s2>" << std::endl;
		return (1);
	}

	// An empty search string would prevent the search position from advancing.
	if (argv[2][0] == '\0')
	{
		std::cout << "Error: the search string cannot be empty." << std::endl;
		return (1);
	}

	std::string s1 = argv[2];
	std::string s2 = argv[3];

	// Open the source file in read mode.
	std::ifstream input(argv[1]);
	if (!input.is_open())
	{
		std::cout << "Error: could not open input file: "
			<< argv[1] << std::endl;
		return (1);
	}

	// Create the destination file using the required ".replace" suffix.
	std::string output_name = std::string(argv[1]) + ".replace";
	std::ofstream output(output_name.c_str());
	if (!output.is_open())
	{
		std::cout << "Error: could not create output file: "
			<< output_name << std::endl;
		return (1);
	}

	// Read the entire source file into a string while preserving all characters.
	std::stringstream buffer;
	buffer << input.rdbuf();

	// bad() detects a serious read failure, such as an I/O device error.
	if (input.bad())
	{
		std::cout << "Error: could not read input file: "
			<< argv[1] << std::endl;
		return (1);
	}
	std::string texte = buffer.str();
	std::string result;
	std::string::size_type position = 0;
	std::string::size_type found;

	// find(s1, position) searches for the first occurrence of s1 starting
	// at position. It returns the occurrence's index, or std::string::npos
	// when no further occurrence exists.
	while ((found = texte.find(s1, position)) != std::string::npos)
	{
		// substr(start, length) copies "length" characters from "start".
		// Here, it copies the unchanged text located before the occurrence.
		result += texte.substr(position, found - position);
		result += s2;

		// Continue searching immediately after the occurrence that was found.
		position = found + s1.length();
	}

	// substr(position) uses no length argument, so it copies every remaining
	// character from position to the end of the string.
	result += texte.substr(position);
	output << result;

	// good() confirms that no error occurred while writing the result.
	if (!output.good())
	{
		std::cout << "Error: could not write output file: "
			<< output_name << std::endl;
		return (1);
	}
	return (0);
}

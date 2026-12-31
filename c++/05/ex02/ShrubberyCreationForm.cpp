#include "ShrubberyCreationForm.hpp"
#include <fstream>
#include <iostream>
#include <stdexcept>

ShrubberyCreationForm::ShrubberyCreationForm() :
	AForm("ShrubberyCreationForm", 145, 137), _target("Target_Default")
{
}

ShrubberyCreationForm::ShrubberyCreationForm(const std::string& target) :
	AForm("ShrubberyCreationForm", 145, 137), _target(target)
{
}

ShrubberyCreationForm::ShrubberyCreationForm(const ShrubberyCreationForm& other) :
	AForm(other), _target(other._target)
{
}

ShrubberyCreationForm& ShrubberyCreationForm::operator=(const ShrubberyCreationForm& other)
{
	if (this != &other)
	{
		AForm::operator=(other);
		_target = other._target;
	}
	return (*this);
}

ShrubberyCreationForm::~ShrubberyCreationForm()
{
}

void ShrubberyCreationForm::ExecuteAction() const
{
	std::string filename = _target + "_shrubbery";
	// c_str() converts a std::string to the character string format
	// expected by some C and C++ functions (const char*).
	std::ofstream file (filename.c_str());

	// There is no point trying to write to a file that could not be opened.
	if (!file)
	{
		// This reports an error that occurred while the program was running.
		// There is no need to create a new class or implement what().
    	throw std::runtime_error("Unable to open file " + filename);
	}

	file << "   /\\\n";
	file << "  /  \\\n";
	file << " /____\\\n";
	file << "   ||\n";

	file.close();
	if (!file)
    	throw std::runtime_error("Unable to write to file " + filename);
}



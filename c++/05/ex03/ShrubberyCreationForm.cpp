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
	//c_str() transforme une std::string en une chaîne de caractères
	// au format attendu par certaines fonctions C et C++ (en const char*).
	std::ofstream file (filename.c_str());

	//inutile d’essayer d’écrire dans un fichier qui n’a pas pu être ouvert.
	if (!file)
	{
		//Elle permet de signaler une erreur qui survient pendant l'exécution du programme.
		//pas besoin de créer une nouvelle classe ni d'implémenter what().
    	throw std::runtime_error("Impossible d'ouvrir le fichier " + filename);
	}

	file << "   /\\\n";
	file << "  /  \\\n";
	file << " /____\\\n";
	file << "   ||\n";

	file.close();
	if (!file)
    	throw std::runtime_error("Impossible d'ecrire dans le fichier " + filename);
}



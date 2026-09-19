#include <fstream>
#include <iostream>
#include <string>

// Remplace les occurrences de s1 par s2 et ecrit le resultat dans <fichier>.replace.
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

	// Lit le fichier caractere par caractere, espaces et retours a la ligne compris.
	// En cas d'erreur de lecture, l'etat du flux input permet de la detecter.
	std::string texte;
	char character;
	while (input.get(character))
		texte += character;

	// Reaching EOF is normal, including for an empty file. Other failures are not.
	if (input.bad() || !input.eof())
	{
		std::cout << "Error: could not read input file: "
			<< argv[1] << std::endl;
		return (1);
	}
	std::string result;
	std::string::size_type position = 0; // Debut de la recherche.
	std::string::size_type found; // Position de l'occurrence trouvee.

	// find(s1, position) cherche s1 a partir de position et renvoie son indice.
	// std::string::npos signifie qu'aucune occurrence n'a ete trouvee.
	while ((found = texte.find(s1, position)) != std::string::npos)
	{
		// si S1 est trouver, copie le texte avant s1, rajouter s2 a la place de s1 et 
		//reprends la recherche apres ou s1 a ete trouver
		// substr(start, length) copies "length" characters from "start".
	
		result += texte.substr(position, found - position);
		result += s2;

		// Continue searching immediately after the occurrence that was found.
		position = found + s1.length();
	}
	// copie le texte restant après le dernier remplacement (si y en a eu un)
	// substr(position) uses no length argument, so it copies every remaining
	// character from position to the end of the string.
	result += texte.substr(position);



	// nom du fichier qu on va creer,  avec le.replace
	std::string output_name = std::string(argv[1]) + ".replace";
	// cree fichier en ecriture avec le nom qu on vient de creer plus haut
	std::ofstream output(output_name.c_str());
	if (!output.is_open())
	{
		std::cout << "Error: could not create output file: "
			<< output_name << std::endl;
		return (1);
	}
	// on met le texte ds le fichier.
	output << result;

	// close() flushes buffered data, so check afterwards for delayed write errors.
	output.close();
	if (!output.good())
	{
		std::cout << "Error: could not write output file: "
			<< output_name << std::endl;
		return (1);
	}
	return (0);
}

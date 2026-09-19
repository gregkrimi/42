#include <iostream>
#include <string>


// Affiche le texte suivi d'un retour a la ligne.
void	ft_print(std::string texte)
{
	std::cout << texte << std::endl;
}
// Affiche l'adresse de la chaine pointee.
void	ft_print_adr(std::string* texte)
{
	std::cout << texte << std::endl;
}

// Affiche les adresses et valeurs d'une chaine via un pointeur et une reference.
int	main(void)
{
	std::string		string = "HI THIS IS BRAIN";
	std::string&	stringREF = string;
	std::string*	stringPTR = &string;

	ft_print_adr(&string);
	ft_print_adr(&stringREF);
	ft_print_adr(stringPTR);

	ft_print(string);
	ft_print(stringREF);
	ft_print(*stringPTR);

	return (0);
}



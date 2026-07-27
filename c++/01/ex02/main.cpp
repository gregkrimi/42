#include <iostream>
#include <string>


void	ft_print(std::string texte)
{
	std::cout << texte << std::endl;
}
void	ft_print_adr(std::string* texte)
{
	std::cout << texte << std::endl;
}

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



#include <iostream>
#include <cstring>
#include <cctype>

// Affiche les arguments en majuscules, ou un message si aucun n'est fourni.
int	main(int argc, char **argv)
{
	int		i;
	int		j;
	size_t	len;

	if (argc == 1)
	{
		std::cout << "* LOUD AND UNBEARABLE FEEDBACK NOISE *" << std::endl;
		return (0);
	}
	for(i = 1; i < argc; i++)
	{
		len = std::strlen(argv[i]); 
		for(j = 0; j < static_cast<int>(len); j++)
		{
			unsigned char caractere = static_cast<unsigned char>(argv[i][j]);
			int majuscule = std::toupper(caractere);
			argv[i][j] = static_cast<char>(majuscule);
		}
		std::cout << argv[i]; 
	}
	std::cout<< std::endl;
	return (0);
}

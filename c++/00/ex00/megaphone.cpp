#include <iostream>
#include <cstring>
#include <cctype>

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
			argv[i][j] = static_cast<char>(std::toupper(static_cast<unsigned char>(argv[i][j])));
		}
		std::cout << argv[i]; 
	}
	std::cout<< std::endl;
	return (0);
}
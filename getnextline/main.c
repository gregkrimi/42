#include "get_next_line.h"

int	main(void)
{
	int fd = open("ecaflip.txt", O_RDONLY);
	char *ligne;
	int count;

	count = 100;
	if (fd == -1)
	{
		printf("Erreur ouverture fichier\n");
		return (1);
	}

	while (count > 0)
	{
		ligne = get_next_line(fd);
		printf("%s", ligne);
		count--;
		free(ligne);
	}

	close(fd);
	return (0);
}
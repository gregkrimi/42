#include "get_next_line.h"

int main(void)
{
    

    int fd = open("ecaflip.txt", O_RDONLY);
    char *ligne;

    if (fd == -1)
    {
        printf("Erreur ouverture fichier\n");
        return (1);
    }

    while ((ligne = get_next_line(fd)) != NULL)
    {
        printf("%s", ligne);
        free(ligne);
    }

    close(fd);
    return (0);
}
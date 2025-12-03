#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

int ft_strlen(const char *str);
void	*ft_memcpy(void *dst, const void *src, size_t n)
{
	size_t			i;
	unsigned char	*d;
	unsigned char	*s;

	if (dst == NULL && src == NULL)
		return (0);
	d = (unsigned char *)dst;
	s = (unsigned char *)src;
	i = 0;
	while (i < n)
	{
		d[i] = s[i];
		i++;
	}
	return (dst);
}

char	*ft_strdup(const char *s1)
{
	size_t	len;
	char	*dup;

    if (!s1)
    {
        return (NULL);
    }
	len = ft_strlen(s1);
	dup = malloc((len + 1) * sizeof(char));
    if (!dup)
		return (NULL);
	
	ft_memcpy(dup, s1, len);
	dup[len] = '\0';
	return (dup);
}

int ft_strlen(const char *str)
{
    int i;

    i = 0;
    if (str == NULL)
        return (0);
    while (str[i] != '\0')
        i++;
    return (i);
}
// Fonction pour coller deux chaînes et libérer la première
char *join_and_free(char *saved, char *buff)
{
    int i;
    int j;
    char *nouveau;

    i = 0;
    j = 0;
    

    if (!saved)
        return (ft_strdup(buff));  // si saved est vide, on copie juste buff
    if (!buff)
        return (saved);

    nouveau = malloc(ft_strlen(saved) + ft_strlen(buff) + 1);
    if (!nouveau)
        return (NULL);

    // copier saved dans nouveau
    while (saved[i])
    {
        nouveau[i] = saved[i];
        i++;
    }
    // coller buff à la suite
    while (buff[j])
    {
        nouveau[i + j] = buff[j];
        j++;
    }
    nouveau[i + j] = '\0';

    free(saved);  // on libère l'ancien saved
    return (nouveau);
}
// Cherche le '\n' dans la chaîne, retourne sa position ou -1
int find_newline(char *str)
{
    int i;

    i = 0;
    if (!str)
        return (-1);
    while (str[i] && str[i] != '\n')
        i++;
    if (str[i] == '\n')
        return (i);
    return (-1);
}
void couper_apres_newline(char **saved)
{
    int pos = find_newline(*saved);
    char *nouveau;
    int i = 0;

    if (pos == -1)
    {
        free(*saved);
        *saved = NULL;
        return;
    }
    pos++; // on saute le '\n'
    nouveau = malloc(ft_strlen(*saved + pos) + 1);
    if (!nouveau)
    {
        free(*saved);
        *saved = NULL;
        return;
    }
    while ((*saved)[pos])
    {
        nouveau[i] = (*saved)[pos];
        i++;
        pos++;
    }
    nouveau[i] = '\0';
    free(*saved);
    *saved = nouveau;
}
char *get_next_line(int fd)
{
    static char *saved = NULL;  // garde ce qui reste entre les appels
    char buff[BUFFER_SIZE + 1];
    int bytes;
    char *line;
    int pos;

    // Erreurs de base
    if (fd < 0 || BUFFER_SIZE <= 0)
        return (NULL);

    // 1. Tant qu'il n'y a PAS de '\n' dans saved → on lit encore
    while (find_newline(saved) == -1)
    {
        bytes = read(fd, buff, BUFFER_SIZE);
        
        if (bytes <= 0)  // plus rien à lire ou erreur
        {
            if (bytes == -1 || !saved || saved[0] == '\0')
            {
                free(saved);
                saved = NULL;
                return (NULL);
            }
            // Il reste du texte sans '\n' → c'est la dernière ligne
            line = ft_strdup(saved);
            free(saved);
            saved = NULL;
            return (line);
        }

        buff[bytes] = '\0';  // on met le \0 à la fin
        saved = join_and_free(saved, buff);  // on ajoute ce qu'on a lu
        if (!saved)
            return (NULL);
    }

    // 2. Ici, il y a un '\n' dans saved → on peut retourner la ligne
    pos = find_newline(saved);  // position du '\n'
    
    line = malloc(pos + 2);  // +1 pour '\n', +1 pour '\0'
    if (!line)
        return (NULL);
    
    // Copier jusqu'au '\n' inclus
    int i = 0;
    while (i <= pos)
    {
        line[i] = saved[i];
        i++;
    }
    line[i] = '\0';

    // On enlève la ligne qu'on vient de lire
    couper_apres_newline(&saved);

    return (line);
}
int main(void)
{
    int fd = open("ecaflip.txt", O_RDONLY);
    char *ligne;

    if (fd == -1)
    {
        printf("Erreur ouverture fichier\n");
        return (1);
    }

    ligne = get_next_line(fd);
    printf("1: %s", ligne);
    free(ligne);

    ligne = get_next_line(fd);
    printf("2: %s", ligne);
    free(ligne);

    ligne = get_next_line(fd);
    printf("3: %s", ligne);
    free(ligne);

    ligne = get_next_line(fd);
    printf("3: %s", ligne);
    free(ligne);

    ligne = get_next_line(fd);
    printf("3: %s", ligne);
    free(ligne);

    ligne = get_next_line(fd);
    printf("3: %s", ligne);
    free(ligne);

    close(fd);
    return (0);
}
#include "get_next_line.h"

char    *free_and_null(char **p)
{
    free(*p);
    *p = NULL;
    return (NULL);
}


char *join_and_free(char *saved, char *buff)
{
    char    *new;
    size_t  len_s;
    size_t  len_b;

    if (!saved)
        return (ft_strdup(buff));
    if (!buff)
        return (saved);
    len_b = ft_strlen(buff);
    len_s = ft_strlen(saved);
    new = malloc(len_b + len_s + 1);
    if (!new)
        return (free_and_null(&saved));
    ft_memcpy(new, saved, len_s);
    ft_memcpy(new + len_s, buff, len_b + 1);
    free (saved);
    return (new);
}
static char *read_and_save(int fd, char *saved)
{
    char    buff[BUFFER_SIZE + 1];
    int     bytes;

    while (find_newline(saved) == -1)
    {
        bytes = read(fd, buff, BUFFER_SIZE);
        if (bytes <= 0)
        {
            if (bytes == -1 || !saved || saved[0] == '\0')
                return (free_and_null(&saved));
            return (saved);
        }
        buff[bytes] = '\0';
        saved = join_and_free(saved, buff);
        if (!saved)
            return (NULL);
    }
    return (saved);
}
static char *extract_line(char **saved)
{
    char    *line;
    int     nl;

    if (!*saved)
        return (NULL);
    nl = find_newline(*saved);
    if (nl == -1)
    {
        line = ft_strdup(*saved);
        free_and_null(saved);
        return (line);
    }
    line = malloc(nl + 2);
    if (!line)
        return (free_and_null(saved));
    ft_memcpy(line, *saved, nl + 1);
    line[nl + 1] = '\0';
    cut_after_newline(saved);
    return (line);
}

char    *get_next_line(int fd)
{
    static char *saved;

    if (fd < 0 || BUFFER_SIZE <= 0)
        return (NULL);
    saved = read_and_save(fd, saved);
    if (!saved)
        return (NULL);
    return (extract_line(&saved));
}
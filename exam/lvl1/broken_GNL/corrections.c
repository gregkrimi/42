// CORRECTIONS - VERSION SIMPLE ET LISIBLE

// ============================================
// CORRECTION 1: ft_strchr()
// ============================================
// CASSÉE:
// char *ft_strchr(char *s, int c)
// {
//   int i = 0;
//   while(s[i] != c)       // ❌ boucle infinie si c n'existe pas
//     i++;
//   if (s[i] == c)
//     return s + i;
//   else
//     return NULL;
// }

// CORRIGÉE:
char *ft_strchr(char *s, int c)
{
	int i = 0;
	while (s[i] != '\0') // ✓ Vérifier aussi le '\0'
	{
		if (s[i] == (char)c)
			return (s + i);
		i++;
	}
	if ((char)c == '\0') // ✓ Gérer le cas où on cherche '\0'
		return (s + i);
	return (NULL);
}

// ============================================
// CORRECTION 2: ft_memcpy()
// ============================================
// CASSÉE:
// void *ft_memcpy(void *dest, const void *src, size_t n)
// {
//   while(--n > 0)                                    // ❌ logique cassée
//     ((char *)dest)[n - 1] = ((char *)src)[n - 1];  // ❌ ignore premier élément
//   return dest;
// }

// CORRIGÉE:
void *ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t i = 0;
	while (i < n)
	{
		((char *)dest)[i] = ((char *)src)[i];
		i++;
	}
	return (dest);
}

// ============================================
// CORRECTION 3: ft_strlen()
// ============================================
// CASSÉE:
// size_t ft_strlen(char *s)
// {
//   size_t res = 0;
//   while (*s)          // ❌ crash si s == NULL
//   {
//     s++;
//     res++;
//   }
//   return res;
// }

// CORRIGÉE:
size_t ft_strlen(char *s)
{
	size_t res = 0;
	if (s == NULL) // ✓ Vérifier NULL
		return (0);
	while (s[res] != '\0')
	{
		res++;
	}
	return (res);
}

// ============================================
// CORRECTION 4: str_append_mem()
// ============================================
// CASSÉE:
// int str_append_mem(char **s1, char *s2, size_t size2)
// {
//   size_t size1 = ft_strlen(*s1);   // ❌ crash si *s1 == NULL
//   char *tmp = malloc(size2 + size1 + 1);
//   if (!tmp)
//     return 0;                       // ❌ fuite mémoire si malloc échoue
//   ft_memcpy(tmp, *s1, size1);
//   ft_memcpy(tmp + size1, s2, size2);
//   tmp[size1 + size2] = '\0';
//   free(*s1);
//   *s1 = tmp;
//   return 1;
// }

// CORRIGÉE:
int str_append_mem(char **s1, char *s2, size_t size2)
{
	size_t size1;
	char *tmp;
	size_t i;

	if (*s1 == NULL) // ✓ Gérer NULL
		size1 = 0;
	else
		size1 = ft_strlen(*s1);

	tmp = malloc(size2 + size1 + 1);
	if (tmp == NULL)
		return (0);

	// Copier s1 dans tmp
	i = 0;
	while (i < size1)
	{
		tmp[i] = (*s1)[i];
		i++;
	}

	// Copier s2 dans tmp
	i = 0;
	while (i < size2)
	{
		tmp[size1 + i] = s2[i];
		i++;
	}

	tmp[size1 + size2] = '\0';
	free(*s1);
	*s1 = tmp;
	return (1);
}

// ============================================
// CORRECTION 5: str_append_str()
// ============================================
// CORRECTE (pas de bug):
// int str_append_str(char **s1, char *s2)
// {
//   return str_append_mem(s1, s2, ft_strlen(s2));
// }

// Mais voici la version simple si vous préférez:
int str_append_str(char **s1, char *s2)
{
	size_t len;

	if (s2 == NULL)
		return (0);

	len = ft_strlen(s2);
	return (str_append_mem(s1, s2, len));
}

// ============================================
// CORRECTION 6: ft_memmove()
// ============================================
// CASSÉE:
// void *ft_memmove(void *dest, const void *src, size_t n)
// {
//   if (dest > src)
//     return ft_memmove(dest, src, n);  // ❌ récursion infinie!
//   else if (dest == src)
//     return dest;
//   size_t i = ft_strlen((char *)src) - 1;  // ❌ logique cassée
//   while (i >= 0)                          // ❌ boucle infinie (unsigned)
//   {
//     ((char *)dest)[i] = ((char *)src)[i];
//     i--;
//   }
//   return dest;
// }

// CORRIGÉE:
void *ft_memmove(void *dest, const void *src, size_t n)
{
	size_t i;

	if (dest == src)
		return (dest);

	// Si dest > src, copier de la fin vers le début (pour éviter la surcharge)
	if (dest > src)
	{
		i = n;
		while (i > 0)
		{
			i--;
			((char *)dest)[i] = ((char *)src)[i];
		}
	}
	else
	{
		// Si dest < src, copier du début vers la fin
		i = 0;
		while (i < n)
		{
			((char *)dest)[i] = ((char *)src)[i];
			i++;
		}
	}
	return (dest);
}

// ============================================
// CORRECTION 7: get_next_line()
// ============================================
// CASSÉE:
// char *get_next_line(int fd)
// {
//   static char b[BUFFER_SIZE + 1] = "";
//   char *ret = NULL;
//   char *tmp = ft_strchr(b, '\n');
//   while(!tmp)
//   {
//     if (!str_append_str(&ret, b))
//       return (NULL);
//     int read_ret = read(fd, b, BUFFER_SIZE);
//     if (read_ret == -1)
//       return (NULL);
//     b[read_ret] = 0;           // ❌ pas de break si EOF (read_ret == 0)
//   }
//   if (!str_append_mem(&ret, b, tmp - b + 1))
//   {
//     free(ret);
//     return NULL;
//   }
//   return ret;                  // ❌ buffer b[] non réinitialisé
// }

// CORRIGÉE:
char *get_next_line(int fd)
{
	static char b[BUFFER_SIZE + 1] = "";
	char *ret;
	char *tmp;
	int read_ret;
	size_t i;

	ret = NULL;
	tmp = ft_strchr(b, '\n');

	while (tmp == NULL)
	{
		// Ajouter ce qu'on a dans b à ret
		if (str_append_str(&ret, b) == 0)
		{
			free(ret);
			return (NULL);
		}

		// Lire de nouvelles données
		read_ret = read(fd, b, BUFFER_SIZE);
		if (read_ret == -1)
		{
			free(ret);
			return (NULL);
		}
		if (read_ret == 0) // ✓ EOF atteint
			break;

		b[read_ret] = '\0';
		tmp = ft_strchr(b, '\n');
	}

	// Ajouter jusqu'au '\n' inclus
	if (tmp != NULL)
	{
		if (str_append_mem(&ret, b, tmp - b + 1) == 0)
		{
			free(ret);
			return (NULL);
		}

		// ✓ Mettre à jour le buffer: déplacer ce qui reste après '\n'
		i = 0;
		while (tmp[i + 1] != '\0')
		{
			b[i] = tmp[i + 1];
			i++;
		}
		b[i] = '\0';
	}
	else
	{
		// Pas de '\n' trouvé et EOF atteint
		if (ret == NULL || ret[0] == '\0')
		{
			free(ret);
			return (NULL);
		}
		b[0] = '\0'; // ✓ Réinitialiser le buffer
	}
	return (ret);
}

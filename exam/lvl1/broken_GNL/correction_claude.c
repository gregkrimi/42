#include "get_next_line.h"

// ============================================================
// BUG 1 — ft_strchr : le while ne vérifie pas '\0'
// ORIGINAL: while(s[i] != c) i++;
//   → si c n'est pas dans la string, on dépasse la fin → UB
// FIX: ajouter s[i] dans la condition pour s'arrêter au '\0'
// ============================================================
char *ft_strchr(char *s, int c)
{
  int i = 0;
  while(s[i] && s[i] != (char)c)  // FIX: s[i] stoppe la boucle au '\0'
    i++;
  if (s[i] == (char)c)
    return s + i;
  else
    return NULL;
}

// ============================================================
// BUG 2 — ft_memcpy : off-by-one, le dernier octet n'est jamais copié
// ORIGINAL: while(--n > 0) dest[n-1] = src[n-1];
//   → pour n=3 : copie [1] et [0], manque [2]
//   → pour n=1 : rien copié du tout
// FIX: utiliser i=0 et compter vers le haut jusqu'à n
// ============================================================
void *ft_memcpy(void *dest, const void *src, size_t n)
{
  size_t i = 0;
  while(i < n)  // FIX: compter de 0 à n-1, tous les octets copiés
  {
    ((char *)dest)[i] = ((char *)src)[i];
    i++;
  }
  return dest;
}

// ============================================================
// BUG 3 — ft_strlen : pas de protection contre NULL
// ORIGINAL: while (*s) { s++; res++; }
//   → crash si s == NULL (appelé avec ret=NULL dans get_next_line)
// FIX: vérifier NULL en entrée
// ============================================================
size_t ft_strlen(char *s)
{
  size_t res = 0;
  if (!s)        // FIX: retourner 0 si s est NULL
    return 0;
  while (*s)
  {
    s++;
    res++;
  }
  return res;
}

// str_append_mem et str_append_str : pas de bug propre,
// mais ft_strlen devait gérer NULL pour que ça marche.
int str_append_mem(char **s1, char *s2, size_t size2)
{
  size_t size1 = ft_strlen(*s1);  // maintenant safe grâce au fix de ft_strlen
  char *tmp = malloc(size2 + size1 + 1);
  if (!tmp)
    return 0;
  ft_memcpy(tmp, *s1, size1);
  ft_memcpy(tmp + size1, s2, size2);
  tmp[size1 + size2] = '\0';
  free(*s1);
  *s1 = tmp;
  return 1;
}

int str_append_str(char **s1, char *s2)
{
  return str_append_mem(s1, s2, ft_strlen(s2));
}

// ============================================================
// BUG 4 — ft_memmove : récursion infinie quand dest > src
// ORIGINAL: if (dest > src) return ft_memmove(dest, src, n);
//   → appelle lui-même avec les MÊMES arguments → stack overflow
// BUG 5 — ft_memmove : size_t i >= 0 toujours vrai (unsigned)
// ORIGINAL: size_t i = ...; while (i >= 0) ...
//   → size_t est unsigned, i >= 0 est toujours true → boucle infinie
// FIX: copier en arrière (i = n puis i--) quand dest > src
//      copier en avant quand dest < src
// ============================================================
void *ft_memmove(void *dest, const void *src, size_t n)
{
  if (dest == src)
    return dest;
  if (dest > src)   // FIX: copier de la fin vers le début (évite l'écrasement)
  {
    size_t i = n;   // FIX: utiliser n comme point de départ, décrémenter avant accès
    while (i > 0)   // FIX: i > 0 au lieu de i >= 0 (safe pour size_t)
    {
      i--;
      ((char *)dest)[i] = ((char *)src)[i];
    }
  }
  else              // dest < src : copier du début vers la fin
  {
    size_t i = 0;
    while (i < n)
    {
      ((char *)dest)[i] = ((char *)src)[i];
      i++;
    }
  }
  return dest;
}

// ============================================================
// get_next_line : 3 bugs
//
// BUG 6 — tmp jamais mis à jour dans le while
// ORIGINAL: while(!tmp) { ...; read(...); b[read_ret] = 0; }
//   → tmp reste NULL même après avoir lu un '\n' → boucle infinie
// FIX: ajouter tmp = ft_strchr(b, '\n'); en fin de boucle
//
// BUG 7 — EOF non géré (read retourne 0)
// ORIGINAL: if (read_ret == -1) return NULL; (rien pour == 0)
//   → si EOF : b vide, tmp toujours NULL → boucle infinie
// FIX: si read_ret == 0, retourner ce qu'on a (ou NULL si vide)
//
// BUG 8 — buffer b jamais décalé après avoir trouvé '\n'
// ORIGINAL: après str_append_mem, on retourne ret mais b garde son contenu
//   → au prochain appel, b contient encore l'ancien '\n' → même ligne renvoyée
// FIX: déplacer ce qui reste après '\n' au début de b
// ============================================================
char *get_next_line(int fd)
{
  static char b[BUFFER_SIZE + 1] = "";
  char *ret = NULL;
  char *tmp = ft_strchr(b, '\n');
  while(!tmp)
  {
    if (!str_append_str(&ret, b))
    {
      free(ret);
      return (NULL);
    }
    int read_ret = read(fd, b, BUFFER_SIZE);
    if (read_ret == -1)
    {
      free(ret);
      return (NULL);
    }
    if (read_ret == 0)             // FIX BUG 7: EOF atteint
    {
      if (ret && *ret)             // s'il reste du contenu (dernière ligne sans '\n')
        return ret;
      free(ret);
      return NULL;
    }
    b[read_ret] = 0;
    tmp = ft_strchr(b, '\n');     // FIX BUG 6: mettre à jour tmp après chaque read
  }
  if (!str_append_mem(&ret, b, tmp - b + 1))
  {
    free(ret);
    return NULL;
  }
  // FIX BUG 8: décaler le reste du buffer (ce qui est après '\n') au début
  ft_memmove(b, tmp + 1, ft_strlen(tmp + 1) + 1);
  return ret;
}

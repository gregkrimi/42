#include "minishell.h"
/*
** print_identifier_error() affiche l'erreur commune a export et unset.
**
** Pourquoi une fonction commune ?
** export et unset utilisent le meme style d'erreur bash quand le nom de
** variable est invalide.
**
** Exemple :
**   export 1ABC affiche "not a valid identifier" sur stderr.
**
** Exemple complet avec l'evolution des variables :
**   cmd = "export"
**   var = "1ABC"
**
**   affiche:
**     minishell: export: `1ABC': not a valid identifier
**
**   return (1)
**     le caller peut mettre shell->exit_code a 1
*/
/*
** LOGIQUE DE LA FONCTION print_identifier_error()
**
** Role: afficher l erreur de nom invalide pour export/unset.
** Pourquoi: les deux builtins partagent le meme format bash.
** La fonction retourne 1 pour aider le caller a mettre $? a 1.
** Exemple: export 1ABC affiche not a valid identifier.
*/
int	print_identifier_error(char *cmd, char *var)
{
	ft_putstr_fd("minishell: ", 2);
	ft_putstr_fd(cmd, 2);
	ft_putstr_fd(": `", 2);
	ft_putstr_fd(var, 2);
	ft_putstr_fd("': not a valid identifier\n", 2);
	return (1);
}

/*
** is_valid_export_name() verifie que le nom donne a export est valide.
**
** Pour export, la partie avant '=' doit etre un nom de variable valide.
** La valeur apres '=' peut contenir presque n'importe quoi, donc on s'arrete
** au premier '='.
**
** Exemple :
**   "A=1" est valide.
**   "1A=1" est invalide.
**
** Exemple complet avec l'evolution des variables :
**   var = "USER=krimi"
**
**   var[0] = 'U':
**     premiere lettre valide
**
**   i = 1:
**     avance sur S, E, R
**
**   var[i] vaut '=':
**     la boucle s'arrete, la valeur n'est pas verifiee
**
**   return (1)
**
**   avec var = "1USER=krimi":
**     var[0] n'est ni lettre ni '_', retourne 0
*/
/*
** LOGIQUE DE LA FONCTION is_valid_export_name()
**
** Role: verifier le nom donne a export.
** Pourquoi: seule la partie avant = doit respecter les regles de nom de
** variable.
** La valeur apres = peut contenir des caracteres libres.
** Exemple: A=1 est valide, 1A=1 est invalide.
*/
int	is_valid_export_name(char *var)
{
	int	i;

	if (!var || (!ft_isalpha(var[0]) && var[0] != '_'))
		return (0);
	i = 1;
	while (var[i] && var[i] != '=')
	{
		if (!ft_isalnum(var[i]) && var[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

/*
** is_valid_unset_name() verifie le nom donne a unset.
**
** Pour unset, il n'y a pas de valeur. Toute la string doit donc etre un nom
** de variable valide.
**
** Exemple :
**   "HOME" est valide.
**   "HOME=/tmp" est invalide pour unset.
**
** Exemple complet avec l'evolution des variables :
**   var = "HOME"
**   i = 1
**
**   H est valide comme premier caractere
**   i avance sur O, M, E
**   fin de string, retourne 1
**
**   avec var = "HOME=/tmp":
**     i avance sur H, O, M, E
**     tombe sur '='
**     '=' n'est pas autorise pour unset, retourne 0
*/
/*
** LOGIQUE DE LA FONCTION is_valid_unset_name()
**
** Role: verifier le nom donne a unset.
** Pourquoi: unset ne prend pas de valeur, donc toute la string doit etre un
** nom valide.
** Exemple: HOME est valide, HOME=/tmp est invalide.
*/
int	is_valid_unset_name(char *var)
{
	int	i;

	if (!var || (!ft_isalpha(var[0]) && var[0] != '_'))
		return (0);
	i = 1;
	while (var[i])
	{
		if (!ft_isalnum(var[i]) && var[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

/*
** env_name_match() compare un nom de variable avec une entree de l'env.
**
** On accepte deux formes stockees dans shell->env :
**   - NAME=value
**   - NAME
**
** On refuse NAME2 quand on cherche NAME, d'ou le test sur env[len].
**
** Exemple :
**   env="PATH=/bin", name="PATH", len=4 retourne 1.
**   env="PATH2=/bin", name="PATH", len=4 retourne 0.
**
** Exemple complet avec l'evolution des variables :
**   env = "PATH=/bin"
**   name = "PATH"
**   len = 4
**
**   ft_strncmp(env, name, len) retourne 0
**   env[len] vaut '='
**     retourne 1
**
**   avec env = "PATH2=/bin":
**     les 4 premiers caracteres correspondent
**     mais env[len] vaut '2'
**     retourne 0
*/
/*
** LOGIQUE DE LA FONCTION env_name_match()
**
** Role: comparer une entree env avec un nom recherche.
** Pourquoi: il faut accepter PATH=... ou PATH, mais refuser PATH2 quand on
** cherche PATH.
** Le test sur env[len] evite les faux positifs.
** Exemple: env="PATH=/bin", name="PATH" retourne 1.
*/
int	env_name_match(char *env, char *name, unsigned int len)
{
	if (ft_strncmp(env, name, len) == 0 && (env[len] == '='
			|| env[len] == '\0'))
		return (1);
	return (0);
}

/*
** get_export_key_len() recupere la longueur du nom avant '='.
**
** Cette longueur sert a savoir quelle variable remplacer dans shell->env.
** export A=1 doit remplacer A, mais pas AB.
**
** Exemple :
**   "USER=krimi" retourne 4.
**   "EMPTY" retourne 5.
**
** Exemple complet avec l'evolution des variables :
**   var = "USER=krimi"
**
**   equal = ft_strchr(var, '=')
**     equal pointe sur le '='
**
**   return (equal - var)
**     retourne 4
**
**   avec var = "EMPTY":
**     equal vaut NULL
**     retourne ft_strlen(var), donc 5
*/
/*
** LOGIQUE DE LA FONCTION get_export_key_len()
**
** Role: calculer la longueur du nom avant =.
** Pourquoi: export A=1 doit remplacer A, pas AB.
** Si aucun = n existe, toute la string est le nom.
** Exemple: USER=krimi retourne 4, EMPTY retourne 5.
*/
unsigned int	get_export_key_len(char *var)
{
	char	*equal;

	equal = ft_strchr(var, '=');
	if (equal)
		return (equal - var);
	return (ft_strlen(var));
}

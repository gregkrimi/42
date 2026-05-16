#include "minishell.h"
/*
** update_quote() met a jour l'etat de quote pendant l'expansion.
**
** Exemple complet avec l'evolution des variables :
**   c = '"'
**   *quote = Q_NONE
**   *copy = 1
**
**   *copy = 0
**     par defaut, une quote syntaxique ne sera pas copiee
**
**   c == '"' && *quote == Q_NONE:
**     *quote devient Q_DOUBLE
**
**   resultat:
**     *quote = Q_DOUBLE
**     *copy = 0
**
**   avec c = 'a':
**     aucune regle de quote ne correspond, donc *copy devient 1.
*/
/*
** LOGIQUE DE LA FONCTION update_quote()
**
** Role: maintenir l etat de quote pendant le parcours d une string.
** Pourquoi: quote simple bloque l expansion, quote double la laisse active
** pour $.
** copy indique si la quote elle-meme doit etre copiee ou retiree.
** Exemple: les quotes autour de "hello" ne finissent pas dans argv.
*/
void	update_quote(char c, t_quote *quote, int *copy)
{
	*copy = 0;
	if (c == '\'' && *quote == Q_NONE)
		*quote = Q_SINGLE;
	else if (c == '\'' && *quote == Q_SINGLE)
		*quote = Q_NONE;
	else if (c == '"' && *quote == Q_NONE)
		*quote = Q_DOUBLE;
	else if (c == '"' && *quote == Q_DOUBLE)
		*quote = Q_NONE;
	else
		*copy = 1;
}

/*
** has_unclosed_quotes() verifie si la ligne contient une quote non fermee.
**
** Exemple complet avec l'evolution des variables :
**   line = "echo \"hello"
**   i = 0, quote = Q_NONE
**
**   i avance sur e, c, h, o et espace:
**     quote reste Q_NONE
**
**   line[i] vaut '"':
**     quote devient Q_DOUBLE
**
**   fin de string:
**     quote vaut encore Q_DOUBLE
**     la fonction retourne 1
**
**   avec line = "echo \"hello\"":
**     la deuxieme '"' remet quote a Q_NONE
**     la fonction retourne 0.
*/
/*
** LOGIQUE DE LA FONCTION has_unclosed_quotes()
**
** Role: verifier si la ligne contient une quote non fermee.
** Pourquoi: le sujet ne demande pas de prompt secondaire pour continuer une
** quote ouverte.
** Le shell refuse donc la ligne avec une erreur de syntaxe.
** Exemple: echo "hello retourne une erreur.
*/
int	has_unclosed_quotes(char *line)
{
	int		i;
	t_quote	quote;

	i = 0;
	quote = Q_NONE;
	while (line && line[i])
	{
		if (line[i] == '\'' && quote == Q_NONE)
			quote = Q_SINGLE;
		else if (line[i] == '\'' && quote == Q_SINGLE)
			quote = Q_NONE;
		else if (line[i] == '"' && quote == Q_NONE)
			quote = Q_DOUBLE;
		else if (line[i] == '"' && quote == Q_DOUBLE)
			quote = Q_NONE;
		i++;
	}
	return (quote != Q_NONE);
}

/*
** arg_has_quotes() dit si l'argument brut contenait des quotes.
**
** Exemple complet avec l'evolution des variables :
**   arg = "\"$EMPTY\""
**   i = 0
**
**   arg[i] vaut '"':
**     la fonction retourne 1 directement
**
**   avec arg = "$EMPTY":
**     i avance sur $, E, M, P, T, Y
**     aucune quote n'est trouvee
**     la fonction retourne 0.
*/
/*
** LOGIQUE DE LA FONCTION arg_has_quotes()
**
** Role: savoir si un argument brut contenait des quotes.
** Pourquoi: un resultat vide quote doit rester, un resultat vide non quote
** disparait.
** Exemple: echo "" passe un argument vide, echo $EMPTY ne passe rien.
*/
int	arg_has_quotes(char *arg)
{
	int	i;

	i = 0;
	while (arg && arg[i])
	{
		if (arg[i] == '\'' || arg[i] == '"')
			return (1);
		i++;
	}
	return (0);
}

/*
** remove_quotes_arg() retire seulement les quotes syntaxiques.
**
** Exemple complet avec l'evolution des variables :
**   arg = "'EOF'"
**   i = 0, quote = Q_NONE, result = ""
**
**   premier '\'':
**     update_quote met quote = Q_SINGLE et copy = 0
**     la quote n'est pas ajoutee a result
**
**   E, O, F:
**     copy vaut 1, chaque caractere est ajoute
**     result devient "EOF"
**
**   dernier '\'':
**     update_quote remet quote = Q_NONE et copy = 0
**     la quote n'est pas ajoutee
**
**   return (result)
**     retourne "EOF"
*/
char	*remove_quotes_arg(char *arg)
{
	int		i;
	int		copy;
	char	*result;
	t_quote	quote;

	i = 0;
	quote = Q_NONE;
	result = ft_strdup("");
	if (!result)
		return (NULL);
	while (arg && arg[i])
	{
		copy = 1;
		if (arg[i] == '\'' || arg[i] == '"')
			update_quote(arg[i], &quote, &copy);
		if (copy)
		{
			result = append_char(result, arg[i]);
			if (!result)
				return (NULL);
		}
		i++;
	}
	return (result);
}

#include "minishell.h"

/*
** is_var_start() dit si un caractere peut commencer un nom de variable.
**
** Apres un '$', on ne veut pas tout considerer comme une variable.
**
** Exemples :
**   $HOME  -> H est valide
**   $_TMP  -> _ est valide
**   $-     -> - n'est pas valide, donc on garde "$" litteral
**
** Regle simplifiee :
**   une variable commence par une lettre ou '_'.
*/
int	is_var_start(char c)
{
	return (ft_isalpha(c) || c == '_');
}

/*
** is_var_char() dit si un caractere peut faire partie d'un nom de variable.
**
** Une fois le premier caractere valide trouve, on lit la variable tant que
** les caracteres sont :
**   - lettres
**   - chiffres
**   - underscore
**
** Exemple :
**   $USER42_HOME
**
** La fonction permet de lire tout "USER42_HOME".
*/
int	is_var_char(char c)
{
	return (ft_isalnum(c) || c == '_');
}

/*
** append_char() ajoute un seul caractere a la string result.
**
** L'expander construit le resultat caractere par caractere.
** Comme ft_strjoin travaille avec des strings, on transforme le char en
** petite string temporaire de taille 2 :
**   tmp[0] = c
**   tmp[1] = '\0'
**
** Exemple :
**   result = "hel"
**   c      = 'l'
**
** Apres append_char :
**   result = "hell"
**
** safe_strjoin libere l'ancien result pour eviter une fuite.
*/
char	*append_char(char *result, char c)
{
	char	tmp[2];

	tmp[0] = c;
	tmp[1] = '\0';
	return (safe_strjoin(result, tmp));
}

/*
** get_env_value() cherche la valeur d'une variable dans shell->env.
**
** name est seulement la cle, sans '$' et sans '='.
**
** Exemple :
**   name = "HOME"
**   shell->env contient "HOME=/home/krimi"
**
** La fonction retourne un pointeur vers :
**   "/home/krimi"
**
** Pourquoi shell->env[i][len] == '=' ?
** Pour eviter de confondre HOME avec HOME2.
**
** Important :
**   La valeur retournee pointe dans shell->env.
**   Il ne faut pas la free.
*/
char	*get_env_value(char *name, t_shell *shell)
{
	unsigned int	i;
	unsigned int	len;

	i = 0;
	len = ft_strlen(name);
	while (shell->env && shell->env[i])
	{
		if (ft_strncmp(name, shell->env[i], len) == 0
			&& shell->env[i][len] == '=')
			return (shell->env[i] + len + 1);
		i++;
	}
	return (NULL);
}

/*
** append_exit_code() ajoute shell->exit_code a result.
**
** Cette fonction est appelee quand l'expander rencontre "$?".
**
** Exemple :
**   shell->exit_code = 127
**   result = "status="
**
** Apres append_exit_code :
**   result = "status=127"
**
** ft_itoa malloc une string temporaire, donc on la free apres safe_strjoin.
*/
char	*append_exit_code(char *result, t_shell *shell)
{
	char	*code;

	code = ft_itoa(shell->exit_code);
	if (!code)
	{
		free(result);
		return (NULL);
	}
	// Si ft_itoa echoue, on ne peut pas construire "$?".
	// On libere result et on retourne NULL pour stopper l'expansion.
	result = safe_strjoin(result, code);
	free(code);
	return (result);
}

/*
** append_env_var() lit un nom de variable depuis arg et ajoute sa valeur.
**
** Cette fonction commence juste apres le '$'.
**
** Exemple :
**   arg    = "hello_$USER!"
**   result = "hello_"
**   *i     = index du 'U'
**
** Etapes :
**   1. sauvegarder start = *i
**   2. avancer i tant que les caracteres font partie du nom
**   3. extraire name avec ft_substr
**   4. chercher value dans shell->env
**   5. ajouter value a result si elle existe
**
** Apres :
**   result = "hello_krimi"
**   *i pointe sur '!'
*/
char	*append_env_var(char *result, char *arg, int *i, t_shell *shell)
{
	int		start;
	char	*name;
	char	*value;

	start = *i; // On sauvegarde l'endroit ou commence le nom de variable.
	while (is_var_char(arg[*i]))
		(*i)++;
	// On avance tant que le caractere fait partie du nom de variable.
	name = ft_substr(arg, start, *i - start);
	// On extrait le nom de variable, sans le '$'.
	if (!name)
	{
		free(result);
		return (NULL);
	}
	// Si ft_substr echoue, on libere le resultat en construction.
	value = get_env_value(name, shell);
	// On cherche la valeur de "USER" dans shell->env.
	if (value)
		result = safe_strjoin(result, value);
	// Si la variable existe, on ajoute sa valeur a result.
	// Si elle n'existe pas, on n'ajoute rien : $UNKNOWN devient vide.
	free(name);
	return (result);
}

/*
** update_quote() met a jour l'etat de quote pendant expand_arg().
**
** quote dit dans quelle zone on se trouve actuellement :
**   - Q_NONE   : aucune quote ouverte
**   - Q_SINGLE : entre single quotes
**   - Q_DOUBLE : entre double quotes
**
** copy dit si le caractere courant doit etre garde dans le resultat.
**
** Exemple :
**   echo "$HOME"
**
** Les deux " servent seulement a dire "zone double quote".
** Elles ne doivent pas apparaitre dans l'argument final, donc copy = 0.
**
** Exemple :
**   echo "'$HOME'"
**
** Ici les ' sont dans une zone Q_DOUBLE.
** Elles ne ferment rien, donc elles sont des caracteres normaux : copy = 1.
*/
void	update_quote(char c, t_quote *quote, int *copy)
{
	*copy = 0;
	// Par defaut, une quote syntaxique ne doit pas etre copiee.
	if (c == '\'' && *quote == Q_NONE)
		*quote = Q_SINGLE;
	// Une ' hors quotes ouvre une zone single quote.
	else if (c == '\'' && *quote == Q_SINGLE)
		*quote = Q_NONE;
	// Une ' dans Q_SINGLE ferme la zone single quote.
	else if (c == '"' && *quote == Q_NONE)
		*quote = Q_DOUBLE;
	// Une " hors quotes ouvre une zone double quote.
	else if (c == '"' && *quote == Q_DOUBLE)
		*quote = Q_NONE;
	// Une " dans Q_DOUBLE ferme la zone double quote.
	else
		*copy = 1;
	// Ici, la quote n'a pas de role special dans le contexte actuel.
	// Exemple : dans echo "'$HOME'", le ' est dans Q_DOUBLE,
	// donc il doit etre copie comme un caractere normal.
}

/*
** has_unclosed_quotes() verifie si la ligne contient une quote non fermee.
**
** Le sujet dit qu'on ne doit pas interpreter les quotes non fermees.
** Donc avant de lancer lexer(), parser() ou execute(), on scanne la ligne.
**
** L'idee :
**   - quote = Q_NONE   : on n'est dans aucune quote
**   - quote = Q_SINGLE : on est dans des single quotes
**   - quote = Q_DOUBLE : on est dans des double quotes
**
** Quand on voit une quote ouvrante, on change d'etat.
** Quand on voit la quote fermante correspondante, on revient a Q_NONE.
**
** Exemple valide :
**   echo "hello"
**
** Deroule :
**   "  -> quote passe de Q_NONE a Q_DOUBLE
**   "  -> quote repasse de Q_DOUBLE a Q_NONE
**   fin de ligne -> quote == Q_NONE, donc tout est ferme
**
** Exemple invalide :
**   echo "hello
**
** Deroule :
**   "  -> quote passe de Q_NONE a Q_DOUBLE
**   fin de ligne -> quote == Q_DOUBLE, donc quote non fermee
**
** Important :
**   Une single quote dans des double quotes n'ouvre rien.
**   Une double quote dans des single quotes n'ouvre rien.
**
** Exemple :
**   echo "'$HOME'"
**
** Deroule :
**   "  -> Q_DOUBLE
**   '  -> caractere normal, car on est deja dans Q_DOUBLE
**   "  -> Q_NONE
**
** Retour :
**   1 si une quote est non fermee
**   0 si toutes les quotes sont fermees
*/
int	has_unclosed_quotes(char *line)
{
	int		i;
	t_quote	quote;

	i = 0; // On commence au debut de la ligne.
	quote = Q_NONE; // Au depart, on n'est dans aucune quote.
	while (line && line[i]) // On parcourt chaque caractere de la ligne.
	{
		if (line[i] == '\'' && quote == Q_NONE)
			quote = Q_SINGLE; // Une ' hors quotes ouvre une zone single quote.
		else if (line[i] == '\'' && quote == Q_SINGLE)
			quote = Q_NONE; // Une ' dans Q_SINGLE ferme la zone single quote.
		else if (line[i] == '"' && quote == Q_NONE)
			quote = Q_DOUBLE; // Une " hors quotes ouvre une zone double quote.
		else if (line[i] == '"' && quote == Q_DOUBLE)
			quote = Q_NONE; // Une " dans Q_DOUBLE ferme la zone double quote.
		i++; // On passe au caractere suivant.
	}
	return (quote != Q_NONE); // Si on n'est pas revenu a Q_NONE, une quote manque.
}

/*
** handle_dollar() gere le cas ou expand_arg rencontre un '$'.
**
** Au moment d'entrer dans cette fonction, arg[*i] pointe sur le '$'.
** La fonction avance i pour regarder le caractere juste apres.
**
** Cas possibles :
**   - $?       : on ajoute shell->exit_code
**   - $HOME    : on cherche HOME dans shell->env puis on ajoute sa valeur
**   - $- ou $  : ce n'est pas une variable valide, on garde le '$'
**
** Exemple :
**   arg    = "$USER"
**   result = ""
**
** handle_dollar saute '$', lit USER, ajoute la valeur, puis laisse i juste
** apres le nom de variable.
*/
char	*handle_dollar(char *result, char *arg, int *i, t_shell *shell)
{
	(*i)++;
	// On saute le '$' pour regarder le caractere juste apres.
	if (arg[*i] == '?')
	{
		(*i)++;
		// "$?" consomme deux caracteres : '$' puis '?'.
		return (append_exit_code(result, shell));
		// On ajoute shell->exit_code dans result.
	}
	if (is_var_start(arg[*i]))
		return (append_env_var(result, arg, i, shell));
	// Exemple : echo $HOME
	// Apres avoir saute '$', i pointe sur H.
	// append_env_var lit "HOME", cherche sa valeur, puis l'ajoute.
	return (append_char(result, '$'));
	// Si apres '$' il n'y a pas une variable valide, on garde le '$'.
}
/*
** expand_heredoc_line() expand une ligne de heredoc.
**
** Difference avec expand_arg() :
**   - expand_arg() retire les quotes syntaxiques
**   - ici, les quotes font partie du texte du heredoc
**
** Exemple :
**   line = "\"$HOME\""
**
** Si HOME=/home/krimi :
**   resultat = "\"/home/krimi\""
**
** Donc on expand $VAR et $?,
** mais on garde tous les autres caracteres tels quels.
*/
char	*expand_heredoc_line(char *line, t_shell *shell)
{
	int		i;
	char	*result;

	i = 0;
	result = ft_strdup("");
	if (!result)
		return (NULL);
	while (line && line[i])
	{
		if (line[i] == '$')
		{
			result = handle_dollar(result, line, &i, shell);
			if (!result)
				return (NULL);
		}
		else
		{
			result = append_char(result, line[i]);
			if (!result)
				return (NULL);
			i++;
		}
	}
	return (result);
}


/*
** expand_arg() transforme un argument brut en argument pret a executer.
**
** Elle gere deux choses en meme temps :
**   1. retirer les quotes syntaxiques
**   2. remplacer les variables d'environnement
**
** Regles importantes :
**   - entre single quotes : pas d'expansion de $VAR
**   - entre double quotes : expansion autorisee
**   - les quotes qui ouvrent/ferment une zone ne sont pas copiees
**
** Exemple :
**   arg = "\"hello $USER\""
**
** Etapes :
**   - " ouvre Q_DOUBLE, mais n'est pas copie
**   - hello est copie normalement
**   - $USER est remplace par la valeur de USER
**   - " ferme Q_DOUBLE, mais n'est pas copie
**
** Resultat :
**   hello krimi
*/
char	*expand_arg(char *arg, t_shell *shell)
{
	int		i;
	int		copy;
	char	*result;
	t_quote	quote;

	i = 0; // On commence au debut de l'argument.
	quote = Q_NONE; // Au debut, on n'est ni dans des single quotes ni dans des double quotes.
	result = ft_strdup(""); // Resultat final qu'on construit petit a petit.
	if (!result)
		return (NULL); // Si malloc echoue, on ne peut pas continuer.

	while (arg && arg[i]) // Tant qu'il reste des caracteres dans l'argument.
	{
		copy = 1; // Par defaut, on copie le caractere courant dans result.

		if (arg[i] == '\'' || arg[i] == '"')
			update_quote(arg[i], &quote, &copy);
		// Si le caractere est une quote, update_quote decide :
		// - si elle ouvre ou ferme une zone de quote : copy devient 0.
		// - si elle est juste un caractere normal : copy reste/devient 1.
		// Exemple : dans "'$HOME'", le ' est normal car on est dans Q_DOUBLE.

		if (copy && arg[i] == '$' && quote != Q_SINGLE)
		{
			result = handle_dollar(result, arg, &i, shell);
			if (!result)
				return (NULL);
		}
		// Si on doit copier le caractere, que c'est un '$',
		// et qu'on n'est pas dans des single quotes,
		// alors on fait une expansion.
		// Exemple :
		// echo "$HOME"  -> expansion autorisee car Q_DOUBLE.
		// echo '$HOME'  -> expansion interdite car Q_SINGLE.
		// handle_dollar avance i lui-meme.

		else
		{
			if (copy)
			{
				result = append_char(result, arg[i]);
				if (!result)
					return (NULL);
			}
			// Si copy vaut 1, on ajoute le caractere courant au resultat.
			// Exemple : h, e, l, l, o sont copies normalement.
			// Si copy vaut 0, c'est une quote syntaxique, donc on ne l'ajoute pas.

			i++;
			// On avance au caractere suivant.
			// Important : ici on avance pour les caracteres normaux et les quotes.
			// Pour le cas '$', c'est handle_dollar qui avance i.
		}
	}
	return (result); // On retourne l'argument final, sans quotes syntaxiques et avec expansions.
}

/*
** arg_has_quotes() dit si l'argument brut contenait des quotes.
**
** Pourquoi c'est utile ?
**
** Bash ne traite pas pareil :
**   $EMPTY    -> le mot disparait si EMPTY n'existe pas
**   "$EMPTY"  -> le mot reste, mais devient une string vide
**   ""        -> le mot reste aussi comme string vide
**
** Donc si l'expansion donne "", on doit savoir si le mot etait quote.
*/
int	arg_has_quotes(char *arg)
{
	int	i;

	i = 0;
	// On part du debut de l'argument brut.
	while (arg && arg[i])
	{
		if (arg[i] == '\'' || arg[i] == '"')
			return (1);
		// Si on voit une quote, le mot doit survivre meme s'il devient vide.
		i++;
		// On avance au caractere suivant.
	}
	return (0);
	// Aucune quote trouvee : un resultat vide pourra etre supprime.
}

/*
** remove_arg_at() supprime cmd->args[index] du tableau d'arguments.
**
** Pourquoi ?
**
** Apres expansion, un mot non quote peut devenir vide :
**   $EMPTY
**
** Dans bash, ce mot disparait completement.
** On libere donc la string vide puis on decale les arguments suivants.
*/
void	remove_arg_at(t_cmd *cmd, unsigned int index)
{
	free(cmd->args[index]);
	// L'argument a supprimer ne doit plus rester en memoire.
	while (cmd->args[index + 1])
	{
		cmd->args[index] = cmd->args[index + 1];
		// On deplace l'argument suivant une case vers la gauche.
		index++;
		// On avance pour continuer le decalage.
	}
	cmd->args[index] = NULL;
	// On replace le NULL final au bon endroit.
}

/*
** expand() applique l'expansion sur tous les arguments d'une commande.
**
** Le parser stocke les arguments sous forme brute, par exemple :
**   cmd->args = ["echo", "\"hello $USER\"", "'$HOME'", NULL]
**
** Mais avant d'executer la commande, il faut transformer ces arguments :
**   - enlever les quotes syntaxiques
**   - remplacer $VAR par sa valeur
**   - remplacer $? par shell->exit_code
**   - ne pas expand les variables entre single quotes
**
** Donc expand() parcourt cmd->args un par un et appelle expand_arg()
** sur chaque argument.
**
** Exemple :
**   Avant :
**     ["echo", "\"hello $USER\"", "'$HOME'", NULL]
**
**   Apres, si USER=krimi :
**     ["echo", "hello krimi", "$HOME", NULL]
**
** Important :
**   expand_arg() retourne une nouvelle string malloc.
**   Donc expand() doit free l'ancienne string pour eviter une fuite memoire.
*/
char	**expand(t_cmd *cmd, t_shell *shell)
{
	unsigned int	i;
	char			*old;
	char			*new;
	int				quoted;

	i = 0; // On commence au premier argument de la commande.
	while (cmd->args && cmd->args[i]) // On parcourt tous les arguments jusqu'au NULL final.
	{
		old = cmd->args[i]; // On garde l'adresse de l'ancien argument avant de le remplacer.
		// Exemple :
		// cmd->args[i] = "\"hello $USER\""
		// old pointe maintenant vers cette ancienne string.

		quoted = arg_has_quotes(old);
		// On memorise si le mot brut contenait des quotes AVANT de les retirer.
		new = expand_arg(old, shell); // On cree une nouvelle version de l'argument.
		if (!new)
			return (cmd->args);
		// Si malloc echoue pendant l'expansion, on garde l'ancien argument.
		// Ce n'est pas parfait, mais ca evite de mettre NULL dans args.
		cmd->args[i] = new;
		// Exemple :
		// old = "\"hello $USER\""
		// expand_arg(old, shell) retourne "hello krimi"
		// cmd->args[i] pointe maintenant vers "hello krimi".

		free(old); // On libere l'ancienne string pour eviter une fuite memoire.
		// Pourquoi ?
		// Avant, cmd->args[i] pointait vers old.
		// Maintenant, cmd->args[i] pointe vers la nouvelle string.
		// Si on ne free pas old, on perd son adresse et il reste en memoire.

		if (new[0] == '\0' && !quoted)
			remove_arg_at(cmd, i);
		// Si un mot non quote devient vide, bash le supprime.
		// Exemple : $EMPTY disparait.
		else
			i++;
		// Si le mot etait quote, on garde l'argument vide et on avance.
		// Exemple : "$EMPTY" reste un argument "".
	}
	return (cmd->args); // On retourne le tableau d'arguments modifie.
}
/*
** remove_quotes_arg() retire seulement les quotes syntaxiques.
**
** Difference avec expand_arg() :
**   expand_arg() retire les quotes ET remplace $VAR.
**   remove_quotes_arg() retire les quotes MAIS garde $VAR brut.
**
** Pourquoi ?
** Pour les delimiters de heredoc.
**
** Exemple :
**   cat << "EOF"
**
** Le parser stocke :
**   redir->file = "\"EOF\""
**
** Mais le vrai delimiter doit etre :
**   EOF
**
** Exemple important :
**   cat << "$DELIM"
**
** Ici, "$DELIM" ne doit pas devenir la valeur de DELIM.
** On retire seulement les quotes, donc le delimiter devient :
**   $DELIM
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
/*
** expand_cmds() applique l'expansion sur toutes les commandes d'un pipeline.
**
** Pour une commande simple, execute() appelle deja :
**   - expand(cmd, shell)
**   - expand_redirs(cmd, shell)
**
** Mais pour une ligne avec pipes, main() appelle execute_pipes(),
** donc execute() n'est jamais appelee.
**
** Sans cette fonction :
**   echo "$HOME" > $FILE | wc -c
** garderait "$HOME" et "$FILE" bruts dans le premier enfant.
**
** Avec cette fonction :
**   args   ["echo", "\"$HOME\"", NULL]
**   redirs [R_OUT, "$FILE"]
**
** devient :
**   args   ["echo", "/home/krimi", NULL]
**   redirs [R_OUT, "out"] si FILE=out
**
** On fait l'expansion avant les fork(), comme ca chaque enfant herite
** directement des arguments et redirections deja prepares.
*/
void	expand_cmds(t_cmd *cmds, t_shell *shell)
{
	t_cmd	*current;

	current = cmds; // On commence au debut de la liste de commandes.
	while (current) // Tant qu'il reste une commande dans le pipeline.
	{
		if (current->args) // Si la commande a des arguments, on peut les expand.
			expand(current, shell); // Enleve quotes, remplace $VAR et $?.
		// Les redirections ont aussi besoin d'expansion.
		// Exemple : echo hi > $FILE doit ouvrir la valeur de FILE.
		expand_redirs(current, shell);
		current = current->next; // Passe a la commande apres le pipe.
	}
}
/*
** expand_redirs() applique l'expansion sur les fichiers de redirection.
**
** Pourquoi ?
** Le parser stocke les redirections sous forme brute.
**
** Exemple :
**   echo hi > $FILE
**
** Le parser stocke :
**   redir->file = "$FILE"
**
** Mais avant open(), il faut transformer "$FILE" en sa valeur.
** Si FILE=out, on veut :
**   redir->file = "out"
**
** Sinon le shell creerait un fichier qui s'appelle litteralement "$FILE".
**
** Cas special heredoc :
** Le delimiter de heredoc ne doit pas etre traite exactement comme
** un fichier normal.
**
** Exemple bash :
**   cat << "$EOF"
**
** Ici "$EOF" ne devient pas la valeur de la variable EOF.
** Bash retire seulement les quotes du delimiter.
** On separe donc la logique :
**   - fichiers de redirection : expand_arg()
**   - delimiters heredoc      : quote removal seulement
**
** Important :
**   On ne touche pas au type de redirection.
**   R_OUT reste R_OUT, R_IN reste R_IN, etc.
**   On transforme seulement le nom stocke dans redir->file.
*/
void	expand_redirs(t_cmd *cmd, t_shell *shell)
{
	t_redir	*redir;
	char	*old;
	char	*new;

	redir = cmd->redirs;
	// On commence a la premiere redirection de cette commande.
	while (redir)
	{
		old = redir->file;
		// On garde l'ancienne string pour pouvoir la free apres.
		if (redir->type == R_HEREDOC)
			new = remove_quotes_arg(old);
		else
			new = expand_arg(old, shell);
		if (!new)
			return ;
		// Si malloc echoue, on garde l'ancien redir->file et on arrete.
		if (redir->type != R_HEREDOC && new[0] == '\0'
			&& !arg_has_quotes(old))
			redir->ambiguous = 1;
		// Une redirection vers une variable vide non quotee est ambigue.
		// Exemple : echo hi > $EMPTY
		// Bash ne cree pas un fichier vide : il affiche "ambiguous redirect".
		redir->file = new;
		// Pour heredoc, on retire seulement les quotes du delimiter.
		// Pour les fichiers normaux, expand_arg enleve les quotes et remplace $VAR / $?.
		free(old);
		// old ne sert plus, redir->file pointe vers la nouvelle string.
		redir = redir->next;
		// On passe a la redirection suivante.
	}
}

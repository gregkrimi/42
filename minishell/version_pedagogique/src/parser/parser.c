#include "minishell.h"

/*
** new_cmd() cree une commande vide.
**
** Le parser construit une liste chainee de t_cmd.
** Chaque t_cmd represente une commande entre deux pipes.
**
** Exemple :
**   echo hello | wc -c
**
** Donne :
**   cmd1 args=["echo", "hello", NULL]
**   cmd2 args=["wc", "-c", NULL]
**
** Au moment de creer une commande, on met tout a NULL/0 :
**   - args    : pas encore d'arguments
**   - redirs  : pas encore de redirections
**   - next    : pas encore de commande apres un pipe
*/
t_cmd	*new_cmd(void)
{
	t_cmd	*cmd;

	cmd = malloc(sizeof(t_cmd));
	// On alloue une structure t_cmd complete.
	if (!cmd)
		return (NULL);
	cmd->args = NULL;
	// args sera rempli petit a petit par add_arg().
	cmd->redirs = NULL;
	// Au debut, la commande n'a aucune redirection.
	// Le parser ajoutera les redirections une par une avec add_redir().
	cmd->next = NULL;
	// La commande est seule pour l'instant.
	return (cmd);
}

/*
** add_arg() ajoute une string a la fin de cmd->args.
**
** cmd->args est un tableau termine par NULL, comme argv pour execve().
**
** Exemple :
**   au debut :
**     cmd->args = ["echo", NULL]
**
**   add_arg(cmd, "hello")
**
**   apres :
**     cmd->args = ["echo", "hello", NULL]
**
** Pourquoi on realloc pas directement ?
** Ici on fait une version manuelle :
**   1. compter les anciens args
**   2. malloc un tableau plus grand
**   3. copier les anciens pointeurs
**   4. ajouter le nouveau
**   5. free l'ancien tableau
**
** Important :
**   On copie les pointeurs des anciennes strings, pas les strings elles-memes.
*/
void	add_arg(t_cmd *cmd, char *value)
{
	char **new_list_args;
	int	i;

	i = 0;
	while (cmd->args && cmd->args[i])
		i++;
	// i devient le nombre d'arguments deja presents.
	new_list_args = malloc(sizeof(char *) * (i + 2));
	// +1 pour le nouvel argument, +1 pour le NULL final.
	if (!new_list_args)
		return;
	i = 0;
	while (cmd->args && cmd->args[i])
	{
		new_list_args[i] = cmd->args[i];
		// On garde les anciennes strings en deplacant seulement leurs pointeurs.
		i++;
	}
	new_list_args[i] = value;
	// On ajoute le nouvel argument a la premiere case libre.
	i++;
	new_list_args[i] = NULL;
	// Comme argv, le tableau doit finir par NULL.
	free (cmd->args);
	// On libere l'ancien tableau de pointeurs.
	// On ne libere pas les strings, car elles sont maintenant dans new_list_args.
	cmd->args = new_list_args;
}

/*
** check_redir_target() verifie qu'une redirection est suivie d'un mot.
**
** Un token de redirection ne peut pas etre seul.
** Il doit toujours avoir une cible juste apres.
**
** Exemples invalides :
**   echo >
**   echo <
**   echo > > file
**   cat << | wc
**
** Pourquoi ?
** Parce que apres <, >, >> ou <<, le shell attend toujours :
**   - un nom de fichier
**   - ou un delimiter pour heredoc
**
** Donc le token suivant doit etre TK_WORD.
*/
int	check_redir_target(t_token *tok)
{
	if (!tok->next || tok->next->type != TK_WORD)
	{
		ft_putstr_fd("minishell: syntax error\n", 2);
		return (1);
	}
	return (0);
}
/*
** is_redir_token() dit si un token est une redirection.
**
** On l'utilise dans check_pipe_syntax().
**
** Pourquoi ?
** Apres un pipe, une commande peut commencer par une redirection.
**
** Exemple valide :
**   echo hi | > out cat
**
** Apres le pipe, on voit :
**   > out cat
**
** ">" est une redirection.
** "out" est le fichier de redirection.
** "cat" est la vraie commande.
**
** Donc check_pipe_syntax() doit pouvoir reconnaitre les redirections.
** Apres les avoir sautees, il peut trouver :
**   - un WORD : il y a une vraie commande
**   - la fin ou un pipe : il y a une commande vide avec redirections
*/
int	is_redir_token(t_token *tok)
{
	if (!tok)
		return (0);
	// Si tok vaut NULL, il n'y a pas de token.
	// Donc ce n'est pas une redirection.
	return (tok->type == TK_REDIR_IN || tok->type == TK_REDIR_OUT
		|| tok->type == TK_APPEND || tok->type == TK_HEREDOC);
	// On retourne 1 si le type correspond a une des 4 redirections :
	// <, >, >> ou <<.
	// Sinon, l'expression vaut 0.
}

/*
** check_pipe_syntax() verifie qu'un pipe a quelque chose de valide
** a gauche et a droite.
**
** Un pipe sert a connecter deux commandes :
**   cmd1 | cmd2
**
** En shell, une "commande" peut etre seulement une redirection.
**
** Exemples valides :
**   echo hi | cat
**   echo hi | > out
**   > out | cat
**
** Pourquoi echo hi | > out est valide ?
** La partie droite du pipe n'a pas de programme a lancer,
** mais elle a une redirection complete : > out.
** Bash cree/tronque out, puis cette commande vide termine avec 0.
**
** Logique :
**   1. La gauche doit avoir des arguments OU des redirections.
**   2. Apres le pipe, il faut un WORD ou au moins une redirection complete.
**   3. Chaque redirection doit avoir une cible WORD juste apres.
**
** Exemples invalides :
**   |
**   echo |
**   echo | |
**   echo | > | cat
*/
int	check_pipe_syntax(t_cmd *current, t_token *tok)
{
	t_token	*next;
	int		redir_seen;

	// next servira a regarder ce qu'il y a apres le pipe.
	if (!current->args && !current->redirs)
	{
		ft_putstr_fd("minishell: syntax error\n", 2);
		return (1);
	}
	// Si la gauche n'a ni arguments ni redirections, elle est vide.
	// Exemple invalide : | echo
	// Exemple valide : > out | cat, car la gauche a une redirection.
	next = tok->next;
	// tok est le token pipe "|".
	// next pointe maintenant sur le premier token apres le pipe.
	if (!next)
	{
		ft_putstr_fd("minishell: syntax error\n", 2);
		return (1);
	}
	// Si next est NULL, la ligne finit juste apres le pipe.
	// Exemple : echo hi |
	redir_seen = 0;
	// redir_seen permettra de savoir si la droite du pipe contient
	// au moins une redirection complete.
	while (next && is_redir_token(next))
	{
		// Tant que ce qu'on voit apres le pipe est une redirection,
		// on doit verifier que cette redirection a bien une cible.
		if (!next->next || next->next->type != TK_WORD)
		{
			ft_putstr_fd("minishell: syntax error\n", 2);
			return (1);
		}
		// Exemple invalide : echo hi | > | cat
		// Ici, apres ">", on trouve "|" au lieu d'un WORD fichier.
		redir_seen = 1;
		// On a trouve au moins une redirection valide avec sa cible.
		next = next->next->next;
		// On saute la redirection ET sa cible.
		// Exemple : > out cat
		// next etait sur ">", next->next sur "out",
		// apres cette ligne next pointe sur "cat".
	}
	if (!next && redir_seen)
		return (0);
	// Exemple valide : echo hi | > out
	// Apres avoir saute "> out", next vaut NULL.
	// Comme redir_seen vaut 1, la droite est une commande vide valide.
	if (next && next->type == TK_PIPE && redir_seen)
		return (0);
	// Exemple valide : echo hi | > out | cat
	// La partie entre les deux pipes contient seulement "> out".
	// Le pipe suivant sera verifie dans un autre passage de parser().
	if (!next || next->type != TK_WORD)
	{
		ft_putstr_fd("minishell: syntax error\n", 2);
		return (1);
	}
	// Si on arrive ici, next est un WORD.
	// Exemple valide : echo hi | > out cat
	// Apres avoir saute "> out", next pointe sur "cat".
	return (0);
	// 0 veut dire : syntaxe du pipe valide.
}

/*
** Lit la liste de tokens et construit une liste chainée de t_cmd.
** Un pipe '|' crée une nouvelle commande dans la liste.
**
** Pour chaque token :
**   TK_WORD     → ajouté dans args de la commande courante
**   TK_REDIR_IN → le token SUIVANT est le nom du fichier source (<)
**   TK_REDIR_OUT→ le token SUIVANT est le nom du fichier destination (>)
**   TK_APPEND   → comme REDIR_OUT mais append=1 (>>)
**   TK_HEREDOC  → le token SUIVANT est le délimiteur (<<)
**   TK_PIPE     → on crée une nouvelle commande et current avance dessus
**
** Exemple : "ls -la > fichier.txt | grep src"
**   cmd1 : args=["ls","-la"], redirs=[R_OUT, "fichier.txt"]
**   cmd2 : args=["grep","src"]
*/
t_cmd	*parser(t_token *tokens)
{
	t_cmd	*head;    /* garde le début de la liste — sera retourné à la fin */
	t_cmd	*current; /* pointe sur la commande en cours de construction */
	t_token	*tok;     /* avance dans la liste de tokens */

	head = new_cmd();  /* crée la première commande vide */
	// head garde l'adresse du debut pour pouvoir retourner toute la liste.
	current = head;
	// current est la commande qu'on est en train de remplir.
	tok = tokens;
	// tok avance token par token dans la liste produite par lexer().
	while (tok)
	{
		if (tok->type == TK_WORD)
		{
			/* La commande garde sa copie pour eviter un double free avec tokens. */
			add_arg(current, ft_strdup(tok->value)); /* mot normal → argument de la commande */
			// Un WORD normal devient un argument.
			// Exemple : echo hello -> "echo" puis "hello" dans current->args.
		}
		else if (tok->type == TK_HEREDOC)
		{
			/* Une redirection doit etre suivie d'un mot valide. */
			if (check_redir_target(tok))
			{
				free_cmds(&head);
				return (NULL);
			}
			add_redir(current, R_HEREDOC, tok->next->value);
			// Exemple : cat << EOF
			// redirs = [R_HEREDOC, "EOF"]
			tok = tok->next; /* saute le token du délimiteur */
		}
		else if (tok->type == TK_REDIR_OUT)
		{
			/* Sans mot apres '>', tok->next serait NULL ou invalide. */
			if (check_redir_target(tok))
			{
				free_cmds(&head);
				return (NULL);
			}
			add_redir(current, R_OUT, tok->next->value);
			// Exemple : echo hi > out
			// redirs = [R_OUT, "out"]
			tok = tok->next;
		}
		else if (tok->type == TK_APPEND)
		{
			/* Sans mot apres '>>', la syntaxe est incomplete. */
			if (check_redir_target(tok))
			{
				free_cmds(&head);
				return (NULL);
			}
			add_redir(current, R_APPEND, tok->next->value);
			// Exemple : echo hi >> out
			// redirs = [R_APPEND, "out"]
			tok = tok->next;
		}
		else if (tok->type == TK_REDIR_IN)
		{
			/* Sans mot apres '<', il n'y a pas de fichier d'entree. */
			if (check_redir_target(tok))
			{
				free_cmds(&head);
				return (NULL);
			}
			add_redir(current, R_IN, tok->next->value);
			// Exemple : cat < input
			// redirs = [R_IN, "input"]
			tok = tok->next;
		}
		else if (tok->type == TK_PIPE)
		{
			/* Un pipe doit avoir une commande a gauche et a droite. */
			if (check_pipe_syntax(current, tok))
			{
				free_cmds(&head);
				return (NULL);
			}
			current->next = new_cmd(); /* crée la commande suivante */
			// Le pipe coupe la commande actuelle et ouvre une nouvelle t_cmd.
			current = current->next;   /* current avance sur la nouvelle commande */
		}
		tok = tok->next; /* passe au token suivant */
	}
	return (head); /* retourne le début de la liste */
}
/*
** has_quote_char() regarde si une string contient ' ou ".
**
** On l'utilise pour le delimiter de heredoc.
**
** Exemple :
**   EOF      -> pas de quote -> heredoc_expand = 1
**   'EOF'    -> quote        -> heredoc_expand = 0
**   "EOF"    -> quote        -> heredoc_expand = 0
**
** Pourquoi on le fait dans le parser ?
** Parce qu'ici le delimiter est encore brut.
** Plus tard, l'expander va retirer les quotes.
** Donc si on attend trop, on ne saura plus si le delimiter etait quote.
*/
int	has_quote_char(char *str)
{
	int	i;

	i = 0;
	while (str && str[i])
	{
		if (str[i] == '\'' || str[i] == '"')
			return (1);
		i++;
	}
	return (0);
}

/*
** new_redir() cree un maillon de redirection.
**
** Une redirection contient :
**   - son type : <, >, >> ou <<
**   - son fichier, ou son delimiter pour heredoc
**   - un pointeur vers la redirection suivante
**
** Exemple :
**   pour "> out"
**
** On veut creer :
**   type = R_OUT
**   file = "out"
**   next = NULL
*/
t_redir	*new_redir(t_redir_type type, char *file)
{
	t_redir	*redir;

	redir = malloc(sizeof(t_redir));
	// On alloue un maillon de liste pour une seule redirection.
	if (!redir)
		return (NULL);
	redir->ambiguous = 0;
	// Par defaut, la redirection n'est pas ambigue.
	// L'expander mettra 1 si un cas comme > $EMPTY devient vide.
	redir->heredoc_fd = -1;
	// Par defaut, aucune redirection n'a encore de fd heredoc prepare.
	// Seules les redirections R_HEREDOC recevront un vrai fd plus tard.
	// Exemple :
	//   > out      -> heredoc_fd reste -1 pour toujours.
	//   << EOF     -> prepare_heredocs() remplacera -1 par un vrai fd.
	// Pour la correction heredoc :
	// bash expand le contenu de << EOF, mais pas de << 'EOF'.
	// Pour gerer ca proprement, on memorise ici si le delimiter
	// etait quote ou pas AVANT que l'expander retire les quotes.
	redir->heredoc_expand = 1;
	// Par defaut, heredoc non quote : on expand le contenu.
	if (type == R_HEREDOC && has_quote_char(file))
		redir->heredoc_expand = 0;
	// Si le delimiter contient une quote, bash n'expand pas le contenu.
	redir->type = type;
	// On garde le type pour savoir plus tard comment ouvrir le fichier.
	redir->file = ft_strdup(file);
	// On copie le nom du fichier/delimiter, car le token sera libere plus tard.
	if (!redir->file)
	{
		free(redir);
		return (NULL);
	}
	redir->next = NULL;
	// Au debut, cette redirection est seule dans la liste.
	return (redir);
}

/*
** add_redir() ajoute une redirection a la fin de cmd->redirs.
**
** Pourquoi a la fin ?
** Parce que l'ordre des redirections compte.
**
** Exemple :
**   echo hi > a > b
**
** Liste voulue :
**   [R_OUT, "a"] -> [R_OUT, "b"] -> NULL
**
** Pendant l'execution :
**   - on ouvre a
**   - puis on ouvre b
**   - donc stdout finit sur b
*/
void	add_redir(t_cmd *cmd, t_redir_type type, char *file)
{
	t_redir	*new;
	t_redir	*current;

	new = new_redir(type, file);
	// On cree le nouveau maillon.
	if (!new)
		return ;
	if (!cmd->redirs)
	{
		cmd->redirs = new;
		// Si la liste est vide, cette redirection devient la premiere.
		return ;
	}
	current = cmd->redirs;
	// current sert a parcourir la liste sans perdre le debut.
	while (current->next)
		current = current->next;
	// On va jusqu'a la derniere redirection.
	current->next = new;
	// On accroche la nouvelle redirection a la fin.
}

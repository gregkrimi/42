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
**
** Exemple complet avec l'evolution des variables :
**   cmd = malloc(sizeof(t_cmd))
**     cmd pointe sur une nouvelle commande
**
**   cmd->args = NULL
**     aucun argument n'a encore ete ajoute
**
**   cmd->redirs = NULL
**     aucune redirection n'a encore ete ajoutee
**
**   cmd->next = NULL
**     aucune commande suivante n'existe encore
*/
t_cmd	*new_cmd(void)
{
	t_cmd	*cmd;

	cmd = malloc(sizeof(t_cmd));
	if (!cmd)
		return (NULL);
	cmd->args = NULL;
	cmd->redirs = NULL;
	cmd->next = NULL;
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
**
** Exemple complet avec l'evolution des variables :
**   cmd->args = ["echo", NULL]
**   value = "hello"
**
**   premiere boucle:
**     i passe de 0 a 1, car il y a deja un argument
**
**   new_list_args = malloc(sizeof(char *) * (i + 2))
**     taille pour "echo", "hello" et NULL
**
**   deuxieme boucle:
**     new_list_args[0] = cmd->args[0], donc "echo"
**
**   new_list_args[i] = value
**     new_list_args[1] = "hello"
**
**   new_list_args[2] = NULL
**   free(cmd->args)
**   cmd->args = new_list_args
**     cmd->args vaut ["echo", "hello", NULL]
*/
/*
** LOGIQUE DE LA FONCTION add_arg()
**
** Role: ajouter un argument dans cmd->args.
** Pourquoi: cmd->args doit ressembler a argv pour execve: args[0], args[1],
** ..., NULL.
** La fonction cree un nouveau tableau plus grand, copie les anciens
** pointeurs, ajoute la nouvelle string.
** Exemple: args ["echo", NULL] devient ["echo", "hi", NULL].
*/
void	add_arg(t_cmd *cmd, char *value)
{
	char	**new_list_args;
	int		i;

	i = 0;
	while (cmd->args && cmd->args[i])
		i++;
	new_list_args = malloc(sizeof(char *) * (i + 2));
	if (!new_list_args)
		return ;
	i = 0;
	while (cmd->args && cmd->args[i])
	{
		new_list_args[i] = cmd->args[i];
		i++;
	}
	new_list_args[i] = value;
	i++;
	new_list_args[i] = NULL;
	free(cmd->args);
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
**
** Exemple complet avec l'evolution des variables :
**   tok = TK_REDIR_OUT(">") -> TK_WORD("out")
**
**   tok->next existe et tok->next->type vaut TK_WORD
**     la fonction retourne 0
**
**   tok = TK_REDIR_OUT(">") -> TK_PIPE("|")
**
**   tok->next existe, mais son type n'est pas TK_WORD
**     affiche "minishell: syntax error"
**     retourne 1
*/
/*
** LOGIQUE DE LA FONCTION check_redir_target()
**
** Role: verifier qu une redirection est suivie par une cible.
** Pourquoi: <, >, >> et << ont toujours besoin d un mot apres eux.
** Sans cette verification, le parser pourrait lire un NULL ou construire une
** commande invalide.
** Exemple invalide: echo > ou cat << | wc.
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

#include "minishell.h"

/* Variable globale : stocke le numero du signal recu (ctrl-C etc.) */
int g_signal = 0;

/* Point d'entree : initialise le shell et lance la boucle principale */
int main(int argc, char **argv, char **envp)
{
	t_shell	shell;
	char	*line;
	t_token	*tokens;
	t_token	*tmp;

	(void)argc;
	(void)argv;
	shell.env = envp;
	shell.exit_code = 0;
	while (1)
	{
		/* Affiche le prompt et attend une saisie. Retourne NULL si ctrl-D */
		line = readline("minishell$ ");
		if (!line)
			break ;
		/* Si la ligne n'est pas vide, l'ajouter a l'historique (fleche haut/bas) */
		if (*line)
		{
			add_history(line);
			tokens = lexer(line);
			tmp = tokens;
			while(tmp)
			{
				printf("type: %d | value: %s\n", tmp->type, tmp->value);
				tmp = tmp->next;
			}
			while (tokens)
			{
    			tmp = tokens->next;
				if (tokens->type == TK_WORD)
    				free(tokens->value);
    			free(tokens);
    			tokens = tmp;
			}
		}
		free(line);
	}
	return (0);
}

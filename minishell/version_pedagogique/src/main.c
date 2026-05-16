#include "minishell.h"

/*
** Variable globale — autorisée par le sujet (une seule).
** Stocke le numéro du signal reçu (ex: SIGINT=2 quand ctrl-C).
** Accessible depuis handle_sigint() sans passer par les structs du shell.
*/
int g_signal = 0;

/*
** Point d'entrée du shell.
**
** Initialisation :
**   - ft_copy_env : copie l'environnement du processus parent dans shell.env
**     (on ne modifie pas l'envp original — export/unset travaillent sur notre copie)
**   - shell.exit_code = 0 : code de retour de la dernière commande
**   - setup_signals() : installe les handlers ctrl-C et ctrl-\
**
** Boucle principale — à chaque itération :
**   1. readline affiche "minishell$ " et attend une saisie
**      → retourne NULL si ctrl-D (EOF) → on quitte
**   2. Si la ligne est vide (juste entrée) → on ignore
**   3. add_history : ajoute la ligne à l'historique (flèches haut/bas)
**   4. lexer  : découpe la ligne en tokens (t_token)
**              ex: "ls -la | grep src" → [WORD:"ls"][WORD:"-la"][PIPE][WORD:"grep"][WORD:"src"]
**   5. parser : transforme les tokens en commandes (t_cmd)
**              ex: cmd1{args=["ls","-la"]} → cmd2{args=["grep","src"]}
**   6. Si plusieurs commandes (cmd->next) → execute_pipes
**      Sinon → execute (commande simple)
**   7. free_tokens + free_cmds : libère la mémoire allouée par lexer/parser
**   8. free(line) : libère la string malloc'd par readline
*/
int main(int argc, char **argv, char **envp)
{
	t_shell	shell;
	char	*line;
	t_token	*tokens;
	t_cmd	*cmds;

	(void)argc; /* argc et argv non utilisés — on les ignore proprement */
	(void)argv;
	shell.env = ft_copy_env(envp);  /* copie l'environnement pour pouvoir le modifier */
	// shell.env devient la copie de travail de l'environnement.
	// export/unset modifieront cette copie, pas envp directement.
	shell.exit_code = 0;            /* initialise le code de retour à 0 (succès) */
	// $? vaut 0 au lancement tant qu'aucune commande n'a echoue.
	setup_signals();                /* installe ctrl-C → nouveau prompt, ctrl-\ → ignoré */
	// Les handlers sont installes une seule fois avant la boucle interactive.
	while (1)
	{
		line = readline("minishell$ "); /* affiche le prompt et attend une saisie */
		// readline malloc une nouvelle string.
		// Cette string doit etre free a la fin de l'iteration.
		if (g_signal == SIGINT)
		{
			shell.exit_code = 130;
			// Ctrl-C au prompt doit mettre $? a 130 comme bash.
			g_signal = 0;
			// On remet la globale a 0 pour ne pas reutiliser un vieux signal.
		}
		if (!line)                      /* ctrl-D → readline retourne NULL → on quitte */
			break ;
		// Ctrl-D signifie EOF : on sort de la boucle et on libere shell.env.
		if (*line) /* *line == '\0' si ligne vide — on ignore pour ne pas crasher */
		{
			if (has_unclosed_quotes(line))
			{
				ft_putstr_fd("minishell: syntax error: unclosed quote\n", 2);
				// Le sujet dit de ne pas interpreter les quotes non fermees.
				shell.exit_code = 2;
				// Bash utilise 2 pour une erreur de syntaxe.
				free(line);
				// Comme on continue, il faut liberer la ligne maintenant.
				continue ;
			}
			add_history(line);           /* ajoute à l'historique (flèches haut/bas) */
			tokens = lexer(line);        /* étape 1 : tokenise la ligne */
			// tokens est une liste de morceaux bruts : WORD, PIPE, REDIR...
			cmds = parser(tokens);       /* étape 2 : construit les commandes */
			// cmds est une liste de t_cmd prete a etre executee.
			/* parser retourne NULL si la ligne contient une erreur de syntaxe. */
			if (!cmds)
			{
				free_tokens(&tokens);
				shell.exit_code = 2;
				// Le parser a echoue, mais les tokens existent encore.
				free(line);
				continue ;
			}
			if (cmds->next)              /* plusieurs commandes → pipe */
				execute_pipes(cmds, &shell);
			// Si la liste a plusieurs t_cmd, elles etaient separees par |.
			else
				execute(cmds, &shell);   /* commande simple */
			// Sinon, une seule commande suffit.
			free_tokens(&tokens);        /* libère la liste de tokens */
			free_cmds(&cmds);            /* libère la liste de commandes */
			// Les structures parser/lexer ne servent plus apres execution.
		}
		free(line); /* libère la ligne malloc'd par readline */
	}
	/* libère l'environnement copié au démarrage par ft_copy_env */
	/* ft_free_tab libère chaque string (ex: "HOME=/home/krimi") ET le tableau */
	/* simple free(shell.env) ne libèrerait que le tableau, pas les strings → fuite */
	ft_free_tab(shell.env);
	// On libere l'environnement avant de quitter le programme.
	return (shell.exit_code);
	// Si readline retourne NULL apres "false", le shell doit sortir avec 1.
	// Avant, return (0) effacait le vrai dernier code de retour.
}

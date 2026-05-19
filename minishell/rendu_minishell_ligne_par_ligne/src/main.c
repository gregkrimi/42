#include "minishell.h"

int	g_signal = 0;

/*
** init_shell() initialise l'environnement, le code retour et les signaux.
**
** Exemple complet avec l'evolution des variables :
**   envp = ["PATH=/bin", NULL]
**   shell n'est pas encore initialise
**
**   shell->env = ft_copy_env(envp)
**     shell->env devient une copie modifiable de envp
**
**   shell->exit_code = 0
**     $? vaut 0 au lancement
**
**   setup_signals()
**     installe les handlers du prompt interactif
*/
/*
** LOGIQUE DE LA FONCTION init_shell()
**
** Role: prepare le minishell avant le premier prompt.
** Pourquoi: envp appartient au lancement du programme; on en fait une copie
** modifiable pour export/unset.
** Elle met aussi $? a 0 et installe les signaux du mode interactif.
** Exemple: apres init_shell, export TEST=ok modifiera shell.env, pas envp
** directement.
*/
static void	init_shell(t_shell *shell, char **envp)
{
	shell->env = ft_copy_env(envp);
	shell->exit_code = 0;
	setup_signals();
}

/*
** update_prompt_signal() applique le code retour de Ctrl-C au prompt.
**
** Quand l'utilisateur fait Ctrl-C pendant readline, le handler de signal
** ne modifie pas directement shell->exit_code. Il met seulement g_signal
** a SIGINT, car un handler doit rester tres simple.
**
** Ici, on est revenu dans le flux normal du programme, donc on peut mettre
** a jour le vrai code retour du minishell.
**
** Pourquoi 130 ?
** Les shells utilisent la convention :
**   code retour = 128 + numero_du_signal
**
** SIGINT vaut 2, donc Ctrl-C donne :
**   128 + 2 = 130
**
** Exemple :
**   si Ctrl-C arrive pendant readline, $? doit devenir 130.
**
** Exemple complet avec l'evolution des variables :
**   avant:
**     g_signal = SIGINT
**     shell->exit_code = 0
**
**   if (g_signal == SIGINT):
**     shell->exit_code devient 130
**     g_signal redevient 0
**
**   apres:
**     echo $? affichera 130
*/
/*
** LOGIQUE DE LA FONCTION update_prompt_signal()
**
** Role: convertir un Ctrl-C recu pendant readline en code retour shell.
** Pourquoi: le handler de signal ne touche pas a t_shell; il met seulement
** g_signal a SIGINT.
** Ici on est revenu dans le code normal, donc on peut modifier
** shell->exit_code.
** Exemple: Ctrl-C au prompt, puis echo $? doit afficher 130, car 128 +
** SIGINT(2) = 130.
*/
static void	update_prompt_signal(t_shell *shell)
{
	if (g_signal == SIGINT)
	{
		shell->exit_code = 130;
		g_signal = 0;
	}
}

/*
** run_line() parse puis execute une ligne non vide.
**
** Exemple complet avec l'evolution des variables :
**   line = "echo hi | wc -c"
**
**   has_unclosed_quotes(line)
**     retourne 0, donc on continue
**
**   tokens = lexer(line)
**     tokens = WORD echo -> WORD hi -> PIPE -> WORD wc -> WORD -c
**
**   cmds = parser(tokens)
**     cmds = cmd1 ["echo", "hi"] -> cmd2 ["wc", "-c"]
**
**   cmds->next existe:
**     execute_pipes(cmds, shell) est appelee
**
**   free_tokens et free_cmds liberent les structures de la ligne
*/
/*
** LOGIQUE DE LA FONCTION run_line()
**
** Role: faire suivre une ligne utilisateur par tout le pipeline minishell.
** Ordre logique: verifier les quotes, ajouter a l historique, lexer, parser,
** executer, liberer.
** Pourquoi: main reste simple et cette fonction regroupe le traitement d une
** commande non vide.
** Exemple: echo hi | wc -c devient tokens, puis deux t_cmd, puis
** execute_pipes().
*/
static void	run_line(char *line, t_shell *shell)
{
	t_token	*tokens;
	t_cmd	*cmds;

	if (has_unclosed_quotes(line))
	{
		ft_putstr_fd("minishell: syntax error: unclosed quote\n", 2);
		shell->exit_code = 2;
		return ;
	}
	add_history(line);
	tokens = lexer(line);
	cmds = parser(tokens);
	if (!cmds)
	{
		free_tokens(&tokens);
		shell->exit_code = 2;
		return ;
	}
	if (cmds->next)
		execute_pipes(cmds, shell);
	else
		execute(cmds, shell);
	free_tokens(&tokens);
	free_cmds(&cmds);
}

/*
** main() lance la boucle interactive du minishell.
**
** Exemple :
**   affiche "minishell$ ", lit une ligne, l'execute, puis recommence.
*/
/*
** LOGIQUE DE LA FONCTION main()
**
** Role: boucle interactive du shell.
** Elle initialise shell, affiche le prompt avec readline, execute les lignes
** non vides, puis recommence.
** Ctrl-D fait retourner NULL a readline, donc on sort de la boucle.
** A la fin, minishell retourne au systeme le dernier shell.exit_code.
**
** Exemple complet avec l'evolution des variables :
**   init_shell remplit shell.env et met shell.exit_code a 0
**
**   readline retourne "echo hi":
**     line pointe sur une string malloc
**     run_line(line, &shell) execute la commande
**     free(line) libere la ligne
**
**   readline retourne NULL apres Ctrl-D:
**     break sort de la boucle
**
**   ft_free_tab(shell.env)
**     libere la copie de l'environnement
**
**   return (shell.exit_code)
**     renvoie le dernier code retour du minishell
*/
int	main(int argc, char **argv, char **envp)
{
	t_shell	shell;
	char	*line;

	(void)argc;
	(void)argv;
	init_shell(&shell, envp);
	while (1)
	{
		line = readline("minishell$ ");
		update_prompt_signal(&shell);
		if (!line)
			break ;
		if (*line)
			run_line(line, &shell);
		free(line);
	}
	ft_free_tab(shell.env);
	return (shell.exit_code);
}

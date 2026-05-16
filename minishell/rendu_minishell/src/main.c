#include "minishell.h"
int g_signal = 0;
/*
** init_shell() initialise l'environnement, le code retour et les signaux.
**
** Exemple :
**   au lancement, shell.env recoit une copie de envp et exit_code vaut 0.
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
** Exemple :
**   "echo hi | wc -c" est lexee, parsee, puis executee en pipeline.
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

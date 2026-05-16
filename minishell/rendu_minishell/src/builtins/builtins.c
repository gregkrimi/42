#include "minishell.h"
/*
** ft_pwd() affiche le repertoire courant du processus minishell.
**
** Builtin correspondant :
**   pwd
**
** Pourquoi c'est un builtin ?
** Le sujet demande pwd sans options.
** Ici on peut utiliser getcwd() pour demander au systeme le dossier courant.
**
** Exemple :
**   si le shell est dans /home/krimi/Documents/minishell
**   pwd affiche :
**     /home/krimi/Documents/minishell
**
** getcwd(NULL, 0) :
**   demande a getcwd d'allouer automatiquement une string assez grande.
**   Donc il faut free(cwd) apres l'affichage.
*/
void	ft_pwd(void)
{
	char	*cwd;
	cwd = getcwd(NULL, 0);
	ft_putstr_fd(cwd, 1);
	ft_putstr_fd("\n", 1);
	free(cwd);
}
/*
** ft_env() affiche les variables d'environnement visibles par env.
**
** Builtin correspondant :
**   env
**
** shell->env est un tableau de strings termine par NULL.
**
** Il peut contenir deux formes :
**   - "KEY=value" : variable avec valeur
**   - "KEY"       : variable exportee sans valeur avec export KEY
**
** env affiche seulement les entrees qui contiennent '='.
** Donc "export ONLYNAME" apparait dans export, mais pas dans env.
**
** Exemple :
**   PATH=/bin est affiche.
**   ONLYNAME n'est pas affiche.
*/
void	ft_env(t_shell *shell)
{
	unsigned int	i;
	i = 0;
	while (shell->env && (shell->env)[i])
	{
		if (ft_strchr(shell->env[i], '='))
		{
			ft_putstr_fd((shell->env)[i], 1);
			ft_putstr_fd("\n", 1);
		}
		i++;
	}
}
/*
** ft_exit() quitte le shell.
**
** Cas geres :
**   exit
**     -> quitte avec shell->exit_code
**
**   exit 42
**     -> quitte avec 42
**
**   exit abc
**     -> affiche une erreur et quitte avec 2
**
**   exit 9223372036854775808
**     -> trop grand pour un long, donc erreur numerique et exit 2
**
**   exit 1 2
**     -> affiche une erreur, ne quitte pas, met $? a 2
**
** Pourquoi exit 1 2 ne quitte pas ?
** Bash considere que le premier argument est numerique,
** mais qu'il y a trop d'arguments.
**
** Exemple :
**   exit 42 termine le minishell avec le code 42.
*/
void	ft_exit(t_cmd *cmd, t_shell *shell)
{
	long	code;
	ft_putstr_fd("exit\n", 2);
	if (!cmd->args[1])
		exit(shell->exit_code);
	if (!ft_is_valid_long(cmd->args[1]))
	{
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(cmd->args[1], 2);
		ft_putstr_fd(": numeric argument required\n", 2);
		exit(2);
	}
	if (cmd->args[2])
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", 2);
		shell->exit_code = 2;
		return ;
	}
	code = ft_l_atoi(cmd->args[1]);
	exit((unsigned char)code);
}

#include "minishell.h"
/*
** is_echo_n_option() verifie si un argument est une option -n valide.
**
** Exemple :
**   "-n" et "-nnn" retournent 1.
**   "-na" retourne 0.
*/
int	is_echo_n_option(char *arg)
{
	int	i;

	if (!arg || arg[0] != '-' || arg[1] != 'n')
		return (0);
	i = 2;
	while (arg[i] == 'n')
		i++;
	return (arg[i] == '\0');
}

/*
** ft_echo() affiche les arguments separes par des espaces.
**
** Exemple :
**   echo hello world affiche "hello world" avec un retour ligne.
**   echo -n hello affiche "hello" sans retour ligne final.
*/
void	ft_echo(t_cmd *cmd)
{
	unsigned int	i;
	int				newline;

	i = 1;
	newline = 1;
	while (cmd->args[i] && is_echo_n_option(cmd->args[i]))
	{
		newline = 0;
		i++;
	}
	while (cmd->args[i])
	{
		ft_putstr_fd(cmd->args[i], 1);
		if (cmd->args[i + 1])
			ft_putstr_fd(" ", 1);
		i++;
	}
	if (newline)
		ft_putstr_fd("\n", 1);
}

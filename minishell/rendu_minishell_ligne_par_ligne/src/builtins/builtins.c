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
**
** Exemple complet avec l'evolution des variables :
**   cwd = getcwd(NULL, 0)
**     cwd peut devenir "/home/krimi/Documents/minishell"
**
**   ft_putstr_fd(cwd, 1)
**     affiche le chemin
**
**   ft_putstr_fd("\n", 1)
**     ajoute le retour ligne
**
**   free(cwd)
**     libere la string allouee par getcwd
*/
/*
** LOGIQUE DE LA FONCTION ft_pwd()
**
** Role: afficher le repertoire courant.
** Pourquoi: pwd est un builtin obligatoire du sujet.
** getcwd(NULL, 0) alloue une string assez grande, donc on la free apres.
** Exemple: pwd affiche /home/krimi/Documents/minishell.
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
**
** Exemple complet avec l'evolution des variables :
**   shell->env = ["A=1", "ONLYNAME", "B=2", NULL]
**   i = 0
**
**   i = 0:
**     "A=1" contient '=', donc la ligne est affichee
**
**   i = 1:
**     "ONLYNAME" ne contient pas '=', donc rien n'est affiche
**
**   i = 2:
**     "B=2" contient '=', donc la ligne est affichee
**
**   i = 3:
**     shell->env[i] vaut NULL, la boucle s'arrete
*/
/*
** LOGIQUE DE LA FONCTION ft_env()
**
** Role: afficher l environnement visible par env.
** Pourquoi: env n affiche que les variables avec =, pas les noms exportes
** sans valeur.
** La fonction parcourt shell->env jusqu au NULL final.
** Exemple: A=1 est affiche, A sans = ne l est pas.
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
**
** Exemple complet avec l'evolution des variables :
**   cmd->args = ["exit", "42", NULL]
**
**   affiche "exit" sur stderr
**
**   ft_is_valid_long("42")
**     retourne 1
**
**   cmd->args[2] n'existe pas:
**     pas d'erreur "too many arguments"
**
**   code = ft_l_atoi("42")
**     code = 42
**
**   exit((unsigned char)code)
**     quitte avec 42
**
**   avec cmd->args = ["exit", "1", "2", NULL]:
**     shell->exit_code devient 2 et la fonction ne quitte pas.
*/
/*
** LOGIQUE DE LA FONCTION ft_exit()
**
** Role: gerer le builtin exit.
** Cas importants: exit seul, exit nombre, argument non numerique, trop d
** arguments.
** Pourquoi: bash quitte avec 2 sur argument non numerique, mais ne quitte
** pas sur trop d arguments apres un nombre valide.
** Exemple: exit 42 termine avec code 42; exit abc termine avec 2.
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

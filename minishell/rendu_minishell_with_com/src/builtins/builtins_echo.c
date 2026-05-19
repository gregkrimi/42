#include "minishell.h"
/*
** is_echo_n_option() verifie si un argument est une option -n valide.
**
** Exemple complet avec l'evolution des variables :
**   arg = "-nnn"
**
**   arg[0] vaut '-' et arg[1] vaut 'n':
**     on continue
**
**   i = 2
**   while (arg[i] == 'n')
**     i avance sur les deux autres n
**
**   arg[i] vaut '\0':
**     retourne 1
**
**   avec arg = "-na":
**     i s'arrete sur 'a'
**     arg[i] != '\0', donc retourne 0
*/
/*
** LOGIQUE DE LA FONCTION is_echo_n_option()
**
** Role: regrouper une petite etape de la logique du projet.
** Pourquoi: garder les fonctions courtes et lisibles aide a respecter la
** Norme et a suivre le flux.
** Lis ensuite le code de haut en bas: les variables sont preparees, puis l
** action principale est faite, puis la fonction retourne.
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
** Exemple complet avec l'evolution des variables :
**   cmd->args = ["echo", "-n", "hello", "world", NULL]
**   i = 1
**   newline = 1
**
**   is_echo_n_option("-n") retourne 1:
**     newline devient 0
**     i devient 2
**
**   boucle d'affichage:
**     affiche "hello"
**     comme il y a un arg suivant, affiche un espace
**     affiche "world"
**
**   newline vaut 0:
**     pas de retour ligne final
*/
/*
** LOGIQUE DE LA FONCTION ft_echo()
**
** Role: afficher les arguments de echo.
** Pourquoi: echo est un builtin obligatoire avec option -n.
** La fonction accepte -n, -nn, -nnn comme bash simple.
** Exemple: echo -n hi affiche hi sans retour ligne final.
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

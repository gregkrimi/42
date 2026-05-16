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
	// cwd contient une string malloc avec le chemin absolu courant.
	ft_putstr_fd(cwd, 1);
	// On ecrit le chemin sur stdout.
	ft_putstr_fd("\n", 1);
	// pwd finit toujours par un retour a la ligne.
	free(cwd); /* getcwd alloue avec malloc → on doit libérer */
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
*/
void	ft_env(t_shell *shell)
{
	unsigned int	i;

	i = 0;
	// i parcourt le tableau shell->env.
	while (shell->env && (shell->env)[i])
	{
		if (ft_strchr(shell->env[i], '='))
		{
			ft_putstr_fd((shell->env)[i], 1);
			// Affiche "KEY=value".
			ft_putstr_fd("\n", 1);
			// Une variable par ligne.
		}
		// env affiche seulement les variables avec une valeur.
		// Exemple :
		//   "HOME=/home/krimi" -> affiche
		//   "ONLYNAME"         -> n'affiche pas
		i++;
	}
}
/*
** is_echo_n_option() verifie si un argument est une option -n valide.
**
** Valide :
**   -n
**   -nn
**   -nnnn
**
** Pas valide :
**   -
**   -na
**   n
**
** Pourquoi ?
** Bash accepte plusieurs formes de -n pour echo.
*/
int	is_echo_n_option(char *arg)
{
	int	i;

	if (!arg || arg[0] != '-' || arg[1] != 'n')
		return (0);
	// Si arg est NULL, ce n'est pas une option.
	// Si ca ne commence pas par "-n", ce n'est pas une option -n valide.
	// Exemples refuses ici :
	//   echo -
	//   echo hello
	i = 2;
	// On a deja verifie arg[0] == '-' et arg[1] == 'n'.
	// Donc on commence a regarder a partir du caractere apres "-n".
	while (arg[i] == 'n')
		i++;
	// Bash accepte -nnnn comme -n.
	// On avance tant qu'il y a encore des 'n'.
	return (arg[i] == '\0');
	// Si on arrive exactement a la fin de la string, l'option est valide.
	// Exemple : "-nnn" -> valide.
	// Exemple : "-nabc" -> arg[i] vaut 'a', donc invalide.
}


/*
** Affiche les arguments separes par des espaces.
** Si un ou plusieurs arguments au debut sont des options -n valides,
** echo n'ajoute pas de retour a la ligne a la fin.
**
** Exemples :
**   echo hello world  → "hello world\n"
**   echo -n hello        -> "hello"  (pas de \n)
**   echo -n -nn hello    -> "hello"  (pas de \n)
**   echo                 -> "\n"     (ligne vide)
*/
void	ft_echo(t_cmd *cmd)
{
	unsigned int	i;
	int				newline;

	i = 1;
	newline = 1;
	// Par defaut, echo affiche un retour a la ligne.

	while (cmd->args[i] && is_echo_n_option(cmd->args[i]))
	{
		newline = 0;
		i++;
	}
	// On saute tous les arguments -n valides.
	// Exemple : echo -n -nn hello -> i finit sur "hello".

	while (cmd->args[i])
	{
		ft_putstr_fd(cmd->args[i], 1);
		// On affiche l'argument courant sur stdout.
		// Exemple : echo hello world -> affiche "hello".
		if (cmd->args[i + 1])
			ft_putstr_fd(" ", 1);
		// On met un espace seulement s'il reste un argument apres.
		// Comme ca, pas d'espace en trop a la fin.
		i++;
		// On passe a l'argument suivant.
	}
	if (newline)
		ft_putstr_fd("\n", 1);
	// Si aucune option -n valide n'a ete vue, echo termine par '\n'.
}

/*
** set_env_value() construit une string "NAME=value" puis appelle ft_export().
**
** Pourquoi ?
** cd doit modifier PWD et OLDPWD dans shell->env.
** ft_export() sait deja ajouter ou remplacer une variable.
** Donc au lieu de refaire toute la logique de remplacement ici,
** on fabrique simplement :
**   "PWD=/tmp"
**   "OLDPWD=/home/krimi"
**
** Puis on donne cette string a ft_export().
*/
int	set_env_value(t_shell *shell, char *name, char *value)
{
	char	*prefix;
	char	*entry;
	int		ret;

	prefix = ft_strjoin(name, "=");
	// Exemple : name = "PWD" -> prefix = "PWD=".
	if (!prefix)
		return (1);
	// Si malloc echoue, on retourne 1 pour signaler une erreur.
	entry = ft_strjoin(prefix, value);
	// Exemple : prefix = "PWD=", value = "/tmp" -> entry = "PWD=/tmp".
	free(prefix);
	// prefix ne sert plus apres avoir construit entry.
	if (!entry)
		return (1);
	// Si le deuxieme malloc echoue, impossible d'update l'environnement.
	ret = ft_export(shell, entry);
	// ft_export duplique entry dans shell->env ou remplace l'ancienne valeur.
	free(entry);
	// entry etait seulement une string temporaire.
	return (ret);
	// 0 si export a reussi, 1 si erreur.
}

/*
** Change le repertoire courant du shell.
** Utilise chdir() qui modifie le repertoire du processus actuel.
**
** Pourquoi pas de fork pour cd ?
** Si on forkait, le fils changerait de dossier mais le shell parent
** resterait au meme endroit : le changement serait perdu.
**
** Pourquoi ft_cd recoit shell ?
** Parce que cd doit aussi mettre a jour shell->env :
**   - OLDPWD = ancien dossier
**   - PWD    = nouveau dossier
**
** Exemples :
**   cd /home/krimi  -> chemin absolu
**   cd ..           -> chemin relatif
**   cd              -> erreur, argument obligatoire dans cette version
*/
int	ft_cd(t_cmd *cmds, t_shell *shell)
{
	char	*old_pwd;
	char	*new_pwd;
	char	*env_pwd;
	int		ret;

	/* ft_cd retourne le code qui sera stocke dans shell->exit_code. */
	if (!cmds->args[1]) /* pas d'argument → erreur */
	{
		ft_putstr_fd("minishell: cd: expected argument\n", 2);
		// Version actuelle : cd sans argument est traite comme une erreur.
		// Plus tard, tu pourras imiter bash avec HOME si tu veux.
		return (1);
	}
	if (cmds->args[2])
	{
		ft_putstr_fd("minishell: cd: too many arguments\n", 2);
		// cd accepte un seul chemin.
		// Exemple : cd /tmp est valide.
		// Exemple : cd /tmp / est invalide.
		return (2);
	}
	old_pwd = getcwd(NULL, 0);
	// On sauvegarde le dossier actuel AVANT chdir.
	// Exemple : si on est dans /home/krimi, old_pwd = "/home/krimi".
	if (!old_pwd)
	{
		env_pwd = get_env_value("PWD", shell);
		// Si getcwd echoue, on essaye de recuperer l'ancien PWD depuis env.
		if (env_pwd)
			old_pwd = ft_strdup(env_pwd);
		// old_pwd est malloc, comme ca on pourra toujours free(old_pwd).
	}
	if (chdir((cmds->args)[1]) == -1) /* chdir retourne -1 si le chemin est invalide */
	{
		perror("minishell: cd"); /* affiche l'erreur système automatiquement */
		// Exemple : cd dossier_inexistant -> "No such file or directory".
		free(old_pwd);
		// Si chdir echoue, on n'a pas change de dossier.
		// Donc on ne modifie ni PWD ni OLDPWD.
		return (1);
	}
	new_pwd = getcwd(NULL, 0);
	// Maintenant que chdir a reussi, on recupere le nouveau dossier.
	// Exemple : apres cd /tmp, new_pwd = "/tmp".
	if (!new_pwd)
	{
		perror("minishell: cd");
		free(old_pwd);
		return (1);
	}
	ret = 0;
	// ret restera 0 si les updates d'environnement reussissent.
	if (old_pwd && set_env_value(shell, "OLDPWD", old_pwd))
		ret = 1;
	// OLDPWD doit contenir le dossier d'avant le cd.
	if (set_env_value(shell, "PWD", new_pwd))
		ret = 1;
	// PWD doit contenir le nouveau dossier courant.
	free(old_pwd);
	free(new_pwd);
	// getcwd et ft_strdup allouent, donc on libere les strings temporaires.
	return (ret);
	// 0 signifie succes complet, 1 signifie erreur malloc/export.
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
*/
void	ft_exit(t_cmd *cmd, t_shell *shell)
{
	long	code;

	ft_putstr_fd("exit\n", 2);
	// Bash affiche "exit" quand on quitte un shell interactif.
	// Ici on l'ecrit sur stderr pour ne pas le melanger avec stdout redirige.
	if (!cmd->args[1])
		exit(shell->exit_code);
	// exit sans argument quitte avec le dernier code de retour.
	// Exemple :
	//   false
	//   exit
	// quitte avec 1.
	if (!ft_is_valid_long(cmd->args[1]))
	{
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(cmd->args[1], 2);
		ft_putstr_fd(": numeric argument required\n", 2);
		exit(2);
	}
	// Si le premier argument n'est pas un long valide, bash quitte avec 2.
	// Exemples : exit abc, exit 9223372036854775808.
	if (cmd->args[2])
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", 2);
		shell->exit_code = 2;
		return ;
	}
	// Si le premier argument est numerique mais qu'il y a trop d'arguments,
	// bash ne quitte pas. Il met simplement $? a 2.
	// Exemple : exit 1 2
	code = ft_l_atoi(cmd->args[1]);
	// On convertit la string numerique en long.
	exit((unsigned char)code); // Pourquoi (unsigned char)code ? Les exit codes sont gardés sur 8 bits.
}
/*
** is_valid_export_name() verifie que le nom donne a export est valide.
**
** var est l'argument complet donne a export :
**   "USER=krimi"
**   "ONLYNAME"
**   "ABC+=bad"
**   "1ABC=bad"
**
** Regle :
**   - le premier caractere doit etre une lettre ou '_'
**   - les suivants, jusqu'au '=' ou jusqu'a la fin, doivent etre
**     lettre/chiffre/'_'
**
** Exemple :
**   "USER=krimi" -> valide
**   "ONLYNAME"   -> valide
**   "1USER=bad"  -> invalide
**   "ABC+=bad"   -> invalide car '+' est avant '='
*/
int	is_valid_export_name(char *var)
{
	int	i;

	if (!var || (!ft_isalpha(var[0]) && var[0] != '_'))
		return (0);
	// Si var est NULL, ou si le premier caractere est invalide, on refuse.
	// Exemple : "1ABC=bad" ou "=bad".

	i = 1;
	while (var[i] && var[i] != '=')
	{
		if (!ft_isalnum(var[i]) && var[i] != '_')
			return (0);
		// Tant qu'on n'a pas atteint '=', chaque caractere doit etre valide.
		// Exemple : dans "ABC+=bad", '+' est invalide.
		i++;
		// On avance dans le nom de variable.
		// On s'arrete avant '=' parce que la valeur apres '=' peut contenir
		// n'importe quel caractere.
	}
	return (1);
	// Si on arrive ici, tous les caracteres du nom sont valides.
}

/*
** export_strcmp() compare deux strings comme strcmp().
**
** Pourquoi ne pas utiliser ft_strncmp() ici ?
** Pour trier export, on veut comparer jusqu'a la premiere difference,
** exactement comme strcmp.
**
** Exemple :
**   "A=1" doit venir avant "Z=1".
*/
int	export_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	// On commence au premier caractere des deux strings.
	while (s1[i] && s2[i] && s1[i] == s2[i])
		i++;
	// On avance tant que les caracteres sont identiques.
	return ((unsigned char)s1[i] - (unsigned char)s2[i]);
	// La difference dit laquelle doit venir avant l'autre.
}

/*
** copy_env_ptrs() copie seulement les pointeurs de shell->env.
**
** Pourquoi seulement les pointeurs ?
** export sans argument doit afficher les variables triees,
** mais ne doit pas changer l'ordre reel de shell->env.
**
** Donc on cree un tableau temporaire :
**   sorted[i] = shell->env[i]
**
** On ne fait pas ft_strdup(), car on ne modifie pas les strings.
*/
char	**copy_env_ptrs(char **env)
{
	unsigned int	i;
	char			**copy;

	i = 0;
	while (env && env[i])
		i++;
	// i contient le nombre d'entrees dans env.
	copy = malloc(sizeof(char *) * (i + 1));
	// +1 pour le NULL final.
	if (!copy)
		return (NULL);
	// Si malloc echoue, export sans argument ne peut pas afficher trie.
	i = 0;
	while (env && env[i])
	{
		copy[i] = env[i];
		// On copie l'adresse de la string, pas la string elle-meme.
		i++;
	}
	copy[i] = NULL;
	// Le tableau temporaire doit aussi finir par NULL.
	return (copy);
}

/*
** sort_env_ptrs() trie le tableau temporaire utilise par export.
**
** On swap seulement les pointeurs :
**   tab[i] <-> tab[j]
**
** Les strings dans shell->env ne bougent pas en memoire.
*/
void	sort_env_ptrs(char **tab)
{
	unsigned int	i;
	unsigned int	j;
	char			*tmp;

	i = 0;
	while (tab && tab[i])
	{
		j = i + 1;
		// j cherche une string plus petite que tab[i].
		while (tab[j])
		{
			if (export_strcmp(tab[i], tab[j]) > 0)
			{
				tmp = tab[i];
				// On sauvegarde le pointeur courant.
				tab[i] = tab[j];
				// La plus petite string remonte a gauche.
				tab[j] = tmp;
				// L'ancien pointeur part a droite.
			}
			j++;
		}
		i++;
	}
}

/*
** print_export_entry() affiche une seule entree au format bash.
**
** Entrees possibles :
**   HOME=/home/krimi -> declare -x HOME="/home/krimi"
**   ONLYNAME         -> declare -x ONLYNAME
*/
void	print_export_entry(char *entry)
{
	unsigned int	j;

	j = 0;
	ft_putstr_fd("declare -x ", 1);
	// Format attendu par export sans argument.
	while (entry[j] && entry[j] != '=')
	{
		ft_putchar_fd(entry[j], 1);
		j++;
	}
	// On affiche le nom avant le '='.
	if (entry[j] == '=')
	{
		ft_putstr_fd("=\"", 1);
		// On ouvre la valeur entre guillemets.
		j++;
		// On saute le '='.
		while (entry[j])
		{
			if (entry[j] == '"' || entry[j] == '\\')
				ft_putchar_fd('\\', 1);
			// Dans declare -x, " et \ doivent etre echappes dans la valeur.
			ft_putchar_fd(entry[j], 1);
			// On affiche le caractere de la valeur.
			j++;
		}
		ft_putstr_fd("\"", 1);
		// On ferme les guillemets.
	}
	ft_putstr_fd("\n", 1);
	// Une variable exportee par ligne.
}
/*
** ft_export_print() affiche les variables exportees quand export est appele
** sans argument.
**
** Exemple :
**   export
**
** Bash affiche les variables sous forme :
**   declare -x HOME="/home/krimi"
**   declare -x ONLYNAME
**
** shell->env peut stocker :
**   HOME=/home/krimi
**   ONLYNAME
**
** Donc on parcourt chaque string et on affiche :
**   - avant le '=' : le nom
**   - apres le '=' : la valeur entre guillemets
**   - s'il n'y a pas de '=' : seulement le nom
*/
void	ft_export_print(t_shell *shell)
{
	unsigned int	i;
	char			**sorted;

	i = 0;
	// i parcourt le tableau trie temporaire.
	sorted = copy_env_ptrs(shell->env);
	// On copie les pointeurs pour pouvoir trier sans toucher a shell->env.
	if (!sorted)
		return ;
	// Si malloc echoue, on ne peut pas afficher proprement.
	sort_env_ptrs(sorted);
	// export sans argument doit afficher dans l'ordre alphabetique.
	while (sorted[i])
	{
		print_export_entry(sorted[i]);
		// On affiche chaque entree deja triee.
		i++;
		// On passe a la variable suivante.
	}
	free(sorted);
	// Attention : on free seulement le tableau temporaire.
	// Les strings appartiennent encore a shell->env.
}

/*
** is_valid_unset_name() verifie le nom donne a unset.
**
** Difference avec export :
**   export accepte "NAME=value", donc il s'arrete avant '='.
**   unset recoit seulement un nom, donc '=' est interdit.
**
** Exemples valides :
**   unset HOME
**   unset _TMP
**   unset A1
**
** Exemples invalides :
**   unset 1HOME
**   unset A=B
**   unset A+B
**   unset ""
*/
int	is_valid_unset_name(char *var)
{
	int	i;

	if (!var || (!ft_isalpha(var[0]) && var[0] != '_'))
		return (0);
	// Le premier caractere doit etre une lettre ou '_'.
	i = 1;
	while (var[i])
	{
		if (!ft_isalnum(var[i]) && var[i] != '_')
			return (0);
		// Contrairement a export, ici '=' est invalide.
		i++;
	}
	return (1);
}

/*
** env_name_match() compare un nom de variable avec une entree de shell->env.
**
** Pourquoi ne pas faire seulement ft_strncmp(env, name, len) ?
** Parce que "TEST" ne doit pas matcher "TEST2=hello".
**
** On accepte deux formes exactes :
**   - env = "TEST=hello" -> env[len] == '='
**   - env = "TEST"       -> env[len] == '\0'
**
** Exemple :
**   name="TEST", len=4
**   "TEST=one" -> match
**   "TEST"     -> match
**   "TEST2=x"  -> pas match
*/
int	env_name_match(char *env, char *name, unsigned int len)
{
	if (ft_strncmp(env, name, len) == 0 && (env[len] == '='
			|| env[len] == '\0'))
		return (1);
	return (0);
}


/*
** Ajoute ou modifie une entree exportee dans shell->env.
**
** var peut etre :
**   - "CLE=valeur" : variable avec valeur
**   - "CLE"        : variable exportee sans valeur
**
** Cas 1 : "CLE=valeur" et CLE existe deja
**   -> on remplace l'entree par la nouvelle valeur
**
** Cas 2 : "CLE" et CLE existe deja
**   -> on ne change rien, car export KEY ne supprime pas l'ancienne valeur
**
** Cas 3 : CLE n'existe pas
**   -> on agrandit le tableau et on ajoute var a la fin
**
** Pourquoi key_len ?
** key_len est la longueur du nom avant '=' ou avant la fin.
** Ensuite env_name_match() evite de confondre TEST avec TEST2.
*/
int	ft_export(t_shell *shell, char *var)
{
	unsigned int	i;
	char			*equal;
	unsigned int	key_len;
	char			*new_var;
	char			**new_tab;

	if (!is_valid_export_name(var))
	{
		ft_putstr_fd("minishell: export: `", 2);
		ft_putstr_fd(var, 2);
		ft_putstr_fd("': not a valid identifier\n", 2);
		return (1);
	}
	// Avant de toucher a shell->env, on verifie le nom.
	// Si le nom est invalide, on affiche une erreur et on retourne 1.
	i = 0;
	equal = ft_strchr(var, '=');     /* trouve le '=' dans "TEST=hello" */
	if (equal)
		key_len = equal - var;           /* longueur de la clé : "TEST" = 4 */
	else
		key_len = ft_strlen(var);
	// Si pas de '=', key_len est simplement la longueur de tout le nom.
	// Exemple : "ONLYNAME" -> key_len = 8.
	while (shell->env && (shell->env)[i])
	{
		/* compare le nom exact pour trouver si la variable existe deja */
		if (env_name_match(shell->env[i], var, key_len))
		{
			if (!equal)
				return (0);
			// export KEY sans '=' ne remplace pas une valeur deja existante.
			// Exemple : export TEST=one puis export TEST -> TEST reste "one".
			new_var = ft_strdup(var);    /* copie la nouvelle valeur */
			if (!new_var)
				return (1);
			// Si ft_strdup echoue, on signale une erreur.
			free((shell->env)[i]);       /* libère l'ancienne entrée */
			// On remplace l'ancienne string "KEY=old" par "KEY=new".
			shell->env[i] = new_var;     /* remplace par la nouvelle */
			return (0);
			// La variable existait deja avec '=', donc on remplace sa valeur.
		}
		i++;
		// On continue a chercher si une variable avec la meme cle existe.
	}
	/* la variable n'existe pas → on crée un tableau plus grand */
	new_tab = malloc(sizeof(char *) * (i + 2)); /* +1 pour la nouvelle, +1 pour NULL */
	if (!new_tab)
		return (1);
	// i vaut ici le nombre de variables deja presentes.
	// On alloue donc i anciennes cases + 1 nouvelle + 1 NULL final.
	i = 0;
	while (shell->env && (shell->env)[i])
	{
		new_tab[i] = shell->env[i]; /* copie les pointeurs (pas les chaînes) */
		// On garde les anciennes strings telles quelles.
		i++;
	}
	new_tab[i] = ft_strdup(var);     /* ajoute "KEY=value" ou "KEY" a la fin */
	if (!new_tab[i])
	{
		free(new_tab);
		// Les anciennes strings sont toujours dans shell->env.
		// On libere seulement le nouveau tableau de pointeurs.
		return (1);
	}
	// Si strdup reussit, la nouvelle entree est prete a etre ajoutee.
	new_tab[i + 1] = NULL;           /* termine le tableau par NULL */
	free(shell->env);                /* libère l'ancien tableau (pas les chaînes) */
	// On libere seulement le tableau ancien, pas ses strings :
	// elles sont maintenant pointees par new_tab.
	shell->env = new_tab;            /* pointe sur le nouveau tableau */
	return (0);
}

/*
** Supprime une variable d'environnement du tableau shell->env.
** var = nom de la variable sans '=' ex: "TEST"
**
** Logique :
**   1. Cherche la variable dans shell->env
**   2. Quand trouvée → libère l'entrée
**   3. Décale tous les éléments suivants d'une case vers la gauche
**   4. Met NULL à la fin
**
** Pourquoi utiliser env_name_match() ?
** Pour supprimer les deux formes possibles :
**   - "TEST=hello"
**   - "TEST"
**
** Mais sans confondre "TEST" avec "TEST2=hello".
*/
int	ft_unset(t_shell *shell, char *var)
{
	unsigned int	key_len;
	unsigned int	i;

	if (!is_valid_unset_name(var))
	{
		ft_putstr_fd("minishell: unset: `", 2);
		ft_putstr_fd(var, 2);
		ft_putstr_fd("': not a valid identifier\n", 2);
		return (1);
	}
	// Avant de modifier shell->env, on verifie que le nom est valide.
	// Si le nom est invalide, unset doit mettre $? a 1.
	i = 0;
	key_len = ft_strlen(var); /* longueur de la clé ex: "TEST" = 4 */
	// var est seulement le nom a supprimer, sans '='.
	// Exemple : unset HOME -> var = "HOME".
	while (shell->env && (shell->env)[i])
	{
		/* verifie que la cle correspond exactement */
		if (env_name_match(shell->env[i], var, key_len))
		{
			free((shell->env)[i]); /* libere "TEST=hello" ou "TEST" */
			/* décale tous les éléments suivants d'une case vers la gauche */
			while ((shell->env)[i + 1])
			{
				(shell->env)[i] = (shell->env)[i + 1];
				// On decale le pointeur suivant vers la case actuelle.
				i++;
			}
			(shell->env)[i] = NULL; /* termine le tableau par NULL */
			// La derniere case devient NULL pour garder un tableau valide.
			return (0);
		}
		i++;
		// Si cette entree ne correspond pas, on regarde la suivante.
	}
	// Si on arrive ici, la variable n'existait pas.
	// unset d'une variable absente n'est pas une erreur.
	return (0);
}

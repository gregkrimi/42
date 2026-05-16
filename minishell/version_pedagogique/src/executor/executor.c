#include "minishell.h"

/*
** Cherche le chemin complet d'une commande dans les dossiers du PATH.
** Ex: "ls" → "/usr/bin/ls"
**
** Etapes :
**   1. Récupère la variable PATH depuis l'environnement ("usr/bin:/bin:...")
**   2. Découpe le PATH avec ':' pour avoir un tableau de dossiers
**   3. Pour chaque dossier, colle dossier + "/" + cmd et teste avec access()
**   4. Retourne le chemin si exécutable trouvé, NULL sinon
*/
char	*find_path(char *cmd, t_shell *shell)
{
	char			*path;
	char			**dirs;
	char			*tmp;
	char			*full_path;
	char			*permission_path;
	unsigned int	i;

	if (!cmd || cmd[0] == '\0')
		return (NULL);
	// Une commande vide ne doit jamais chercher dans PATH.
	// Sinon on fabriquerait "/usr/bin/" et execve tomberait sur un dossier.
	/* Si cmd contient '/', c'est deja un chemin relatif ou absolu. */
	if (ft_strchr(cmd, '/'))
	{
		if (access(cmd, F_OK) == 0)
			return (ft_strdup(cmd));
	// F_OK verifie seulement si le fichier existe.
	//
	// Pourquoi pas X_OK ici ?
	// Parce que si le fichier existe mais n'est pas executable,
	// on veut quand meme retourner son chemin.
	// Ensuite execve() echouera avec "Permission denied",
	// et le child sortira avec 126.
	//
	// Exemple :
	//   /tmp/ms_noexec existe mais pas executable
	//   -> find_path retourne "/tmp/ms_noexec"
	//   -> execve echoue
	//   -> perror + exit(126)

		return (NULL);
	// Si le chemin n'existe pas du tout :
	//   /does/not/exist
	// alors print_command_not_found() affichera "No such file or directory".
	}

	/* On lit shell->env pour respecter export/unset faits dans minishell. */
	path = get_env_value("PATH", shell);    /* récupère la valeur de la variable PATH */
	if (!path)
		return (NULL);
	// Si PATH n'existe plus, par exemple apres :
	//   unset PATH
	// alors on ne peut pas chercher "ls" dans /bin, /usr/bin, etc.
	// find_path retourne NULL et execute() affichera command not found.
	i = 0;
	permission_path = NULL;
	// Si on trouve un fichier qui existe mais n'est pas executable,
	// on garde son chemin ici.
	// On continue quand meme a chercher, au cas ou un executable existe
	// plus loin dans PATH.
	dirs = ft_split(path, ':'); /* découpe "/usr/bin:/bin" en ["/usr/bin", "/bin", NULL] */
	// dirs est un tableau de dossiers termines par NULL.
	// Exemple :
	//   PATH=/usr/bin:/bin
	//   dirs[0] = "/usr/bin"
	//   dirs[1] = "/bin"
	//   dirs[2] = NULL
	if (!dirs)
		return (NULL);
	// Si ft_split echoue, on ne peut pas chercher dans PATH.
	while (dirs[i])
	{
		tmp = ft_strjoin(dirs[i], "/");      /* "/usr/bin" + "/" = "/usr/bin/" */
		if (!tmp)
			return (ft_free_tab(dirs), free(permission_path), NULL);
		// Si malloc echoue, on libere ce qui a deja ete garde.
		full_path = ft_strjoin(tmp, cmd);    /* "/usr/bin/" + "ls" = "/usr/bin/ls" */
		free(tmp);
		// tmp servait seulement d'intermediaire pour ajouter le slash.
		// Une fois full_path cree, tmp n'est plus utile.
		if (!full_path)
			return (ft_free_tab(dirs), free(permission_path), NULL);
		// Meme idee : si malloc echoue, on arrete proprement.
		if (access(full_path, X_OK) == 0)
		{
			free(permission_path);
			// Si on avait garde un ancien fichier non executable,
			// il ne sert plus car on a trouve une vraie commande executable.
			ft_free_tab(dirs);
			/* le fichier existe et est exécutable ? */
			return (full_path);              /* oui → on retourne ce chemin */
		}
		if (!permission_path && access(full_path, F_OK) == 0)
			permission_path = full_path;
		// Le fichier existe, mais X_OK a echoue : pas executable.
		// Exemple : /tmp/ms_noexec existe mais chmod 644.
		// On garde le chemin pour que execve() affiche Permission denied
		// et que le shell retourne 126 si on ne trouve rien de mieux apres.
		else
			free(full_path);                 /* non → on libère et on essaie le suivant */
		i++;
	}
	ft_free_tab(dirs);
	if (permission_path)
		return (permission_path);
	// Si aucun executable n'a ete trouve, mais qu'un fichier existait,
	// on retourne ce fichier. execve() echouera ensuite avec 126.
	return (NULL); /* commande introuvable dans tous les dossiers du PATH */
}

/*
** print_command_not_found() affiche la bonne erreur quand find_path()
** ne trouve pas de chemin executable.
**
** Deux cas :
**   nosuchcommand    -> command not found
**   ./doesnotexist   -> No such file or directory
**
** Pourquoi faire la difference ?
** Bash ne donne pas le meme message quand l'utilisateur donne un chemin
** explicite avec '/'.
*/
void	print_command_not_found(char *cmd)
{
	if (ft_strchr(cmd, '/'))
	// Si la commande contient '/', l'utilisateur a donne un chemin.
	// Exemple : ./doesnotexist ou /tmp/nope.
	{
		ft_putstr_fd("minishell: ", 2);
		// On commence le message d'erreur avec le nom du shell.
		ft_putstr_fd(cmd, 2);
		// On affiche le chemin que l'utilisateur a tape.
		ft_putstr_fd(": No such file or directory\n", 2);
		// Le chemin n'existe pas, donc ce n'est pas "command not found".
		return ;
		// On a affiche le message specialise, donc on sort de la fonction.
	}
	ft_putstr_fd("minishell: ", 2);
	// Message standard du shell.
	if (cmd)
		ft_putstr_fd(cmd, 2);
	// On affiche le nom cherche.
	// Si cmd vaut "", ca donnera "minishell: : command not found".
	ft_putstr_fd(": command not found\n", 2);
	// Si pas de '/', on cherchait dans PATH et rien n'a ete trouve.
}

/*
** prepare_heredocs() prepare tous les heredocs de toute la ligne AVANT
** de lancer les commandes.
**
** Pourquoi avant fork() et avant dup2() des pipes ?
**
** Un heredoc doit lire depuis le terminal, comme bash :
**   cat << EOF
**   hello
**   EOF
**
** Mais dans un pipeline, un child peut deja avoir son stdin/stdout remplace
** par un pipe avec dup2().
**
** Exemple qui cassait avant :
**   echo pipe | cat << EOF
**   manual
**   EOF
**
** Ancienne logique :
**   1. child de cat branche stdin sur le pipe de echo
**   2. apply_redirections_child() appelle handle_heredoc()
**   3. handle_heredoc() lit depuis stdin
**   4. donc il lit "pipe" au lieu de lire "manual"
**
** Nouvelle logique :
**   1. Le parent lit tous les heredocs avant les fork.
**   2. handle_heredoc() retourne un fd de lecture contenant le texte.
**   3. On stocke ce fd dans redir->heredoc_fd.
**   4. Plus tard, le child fera seulement dup2(heredoc_fd, 0).
**
** Exemple avec deux heredocs :
**   cat << A << B
**   from_a
**   A
**   from_b
**   B
**
** On prepare A puis B.
** Pendant l'application des redirections, stdin finit sur B,
** parce que B est la derniere redirection d'entree.
*/
int	prepare_heredocs(t_cmd *cmds, t_shell *shell)
{
	t_cmd		*current;
	t_redir		*redir;
	int			fd;

	current = cmds;
	// current parcourt toutes les commandes de la ligne.
	// Exemple : echo hi | cat << EOF | wc
	// current passera sur echo, puis cat, puis wc.
	while (current)
	{
		redir = current->redirs;
		// redir parcourt toutes les redirections de la commande actuelle.
		while (redir)
		{
			if (redir->type == R_HEREDOC)
			{
				fd = handle_heredoc(redir->file, shell,
						redir->heredoc_expand);
				// redir->file contient ici le delimiter, ex: "EOF".
				// handle_heredoc lit les lignes et retourne le cote lecture.
				// redir->heredoc_expand dit si le contenu doit expand $VAR.
				if (fd == -1)
					return (1);
				// Si pipe/readline echoue, on arrete tout : pas de commande.
				redir->heredoc_fd = fd;
				// On garde le fd dans la redirection.
				// Plus tard, apply_one_input_redir() fera dup2(fd, 0).
			}
			redir = redir->next;
			// On passe a la prochaine redirection de la meme commande.
		}
		current = current->next;
		// On passe a la prochaine commande du pipeline.
	}
	return (0);
}

/*
** write_heredoc_lines() lit le contenu du heredoc dans le child.
**
** Pourquoi dans un child ?
** Si l'utilisateur fait Ctrl-C pendant le heredoc, on veut interrompre
** seulement la lecture du heredoc, pas tuer le minishell parent.
*/
void	write_heredoc_lines(int write_fd, char *delimiter,
		t_shell *shell, int expand)
{
	char	*line;
	char	*expanded;
	FILE	*old_out;

	while (1)
	{
		old_out = rl_outstream;
		// On sauvegarde la sortie actuelle de readline.
		rl_outstream = stderr;
		// Pendant le heredoc, readline affiche son prompt sur stderr.
		// Comme ca, le prompt ne part jamais dans un pipe stdout.
		line = readline("> ");
		// readline retourne une ligne malloc'd, sans le '\n' final.
		rl_outstream = old_out;
		// On remet readline comme avant pour ne pas casser le prompt normal.
		if (!line)
		{
			ft_putstr_fd("minishell: warning: here-document delimited by EOF\n", 2);
			// Si l'utilisateur fait Ctrl-D avant le delimiter, bash affiche un warning.
			break ;
		}
		if (ft_strncmp(line, delimiter, ft_strlen(delimiter) + 1) == 0)
		{
			free(line);
			// Le delimiter ne fait pas partie du contenu du heredoc.
			break ;
		}
		if (expand)
		{
			expanded = expand_heredoc_line(line, shell);
			// Delimiter non quote : bash expand $VAR et $? dans le contenu.
			if (!expanded)
			{
				free(line);
				close(write_fd);
				exit(1);
				// Si l'expansion echoue, le child sort en erreur.
			}
			write(write_fd, expanded, ft_strlen(expanded));
			free(expanded);
		}
		else
			write(write_fd, line, ft_strlen(line));
		// Delimiter quote : on garde la ligne brute, sans expansion.
		write(write_fd, "\n", 1);
		// readline enleve le '\n', donc on le remet dans le pipe.
		free(line);
	}
	close(write_fd);
	// Le child ferme le cote ecriture quand il a fini.
	exit(0);
	// Le contenu du heredoc est pret, le child peut quitter.
}

/*
** Gère le heredoc (<<) : lit des lignes jusqu'au délimiteur,
** les écrit dans un pipe, et retourne le bout lecture.
**
** Le parent garde fd[0] pour la future commande.
** Un child temporaire remplit fd[1].
**
** Avantage :
**   Ctrl-C pendant le heredoc tue seulement ce child.
**   Le parent detecte SIGINT avec waitpid() et revient au prompt.
*/
int	handle_heredoc(char *delimiter, t_shell *shell, int expand)
{
	int		fd[2];
	int		status;
	pid_t	pid;

	if (pipe(fd) == -1)
	{
		perror("minishell: pipe");
		return (-1);
	}
	// On cree un pipe en memoire pour stocker le contenu du heredoc.
	pid = fork();
	// On cree un child uniquement pour lire le heredoc.
	if (pid == -1)
	{
		perror("minishell: fork");
		close(fd[0]);
		close(fd[1]);
		return (-1);
	}
	if (pid == 0)
	{
		setup_child_signals();
		// Ctrl-C doit interrompre le child heredoc normalement.
		close(fd[0]);
		// Le child ecrit seulement, il n'a pas besoin du cote lecture.
		write_heredoc_lines(fd[1], delimiter, shell, expand);
	}
	close(fd[1]);
	// Le parent lit seulement, il ferme donc le cote ecriture.
	setup_parent_wait_signals();
	// Pendant l'attente, le parent ne doit pas executer le handler readline.
	waitpid(pid, &status, 0);
	// Le parent attend que le child ait fini de remplir le pipe.
	setup_signals();
	// Apres le heredoc, le parent redevient interactif.
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		ft_putstr_fd("\n", 1);
		// Comme bash, Ctrl-C pendant heredoc revient sur une nouvelle ligne.
		g_signal = SIGINT;
		// On memorise SIGINT pour que execute() mette $? a 130.
		close(fd[0]);
		// Le heredoc est annule, donc le fd de lecture ne sert plus.
		return (-1);
	}
	if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
	{
		close(fd[0]);
		// Le child a signale une erreur, donc on ne garde pas le pipe.
		return (-1);
	}

	return (fd[0]);
	// On retourne le cote lecture du pipe.
}


/*
** execute_empty_command() gere le cas d'une commande sans args[0],
** mais avec des redirections.
**
** Exemple :
**   > out
**
** Il n'y a aucun programme a lancer, mais le shell doit quand meme :
**   - ouvrir/tronquer out
**   - appliquer les redirections dans l'ordre
**   - restaurer stdin/stdout du shell apres
**
** Pourquoi sauvegarder/restaurer ?
** Parce qu'ici on travaille dans le parent.
** Si on fait dup2() sur stdout sans restaurer, le prompt suivant peut partir
** dans le fichier redirige.
*/
int	execute_empty_command(t_cmd *cmd, t_shell *shell)
{
	int	saved_stdout;
	int	saved_stdin;

	if (save_std_fds(&saved_stdin, &saved_stdout))
	{
		shell->exit_code = 1;
		return (1);
	}
	// On sauvegarde stdin/stdout avant d'appliquer les redirections.
	// Exemple : > out va remplacer stdout temporairement.
	if (apply_redirections_builtin(cmd))
	{
		restore_std_fds(saved_stdin, saved_stdout);
		shell->exit_code = 1;
		return (1);
	}
	// Si une redirection echoue, on restaure les fd du shell tout de suite.
	// Exemple : > /dossier/interdit/out doit echouer sans casser le prompt.
	restore_std_fds(saved_stdin, saved_stdout);
	// La redirection a fait son travail, maintenant le shell reprend le terminal.
	shell->exit_code = 0;
	// Une commande vide avec redirection reussie retourne 0, comme bash.
	return (0);
}

/*
** execute() lance une commande simple, c'est-a-dire sans pipe.
**
** Etapes :
**   1. expand les arguments et les redirections
**   2. prepare les heredocs si la commande contient <<
**   3. si args[0] est vide, applique seulement les redirections
**   4. si c'est un builtin, l'execute dans le parent avec fd sauvegardes
**   5. sinon, cherche le path, fork, execve dans le fils, waitpid dans le parent
**
** Pourquoi fork avant execve ?
** execve remplace le processus courant — sans fork, le shell disparaîtrait !
**
** Pourquoi pas de fork pour un builtin simple ?
** cd/export/unset/exit doivent modifier le shell parent lui-meme.
*/
void	execute(t_cmd *cmd, t_shell *shell)
{
	char	*path;
	pid_t	pid;
	int		saved_stdout;
	int		saved_stdin;
	int		status;

	/* Securite: si cmd n'existe pas, il n'y a rien a executer. */
	if (!cmd)
		return ;
	// Avant, on retournait aussi si args[0] etait vide.
	// Probleme : > out a args vide mais doit quand meme creer/tronquer out.
	expand(cmd, shell); /* remplace $VAR par leur valeur dans tous les arguments */
	expand_redirs(cmd, shell);
	// Les arguments sont expands, et maintenant les fichiers de redirection aussi.
	// Exemple : echo hi > $FILE devient echo hi > out si FILE=out.
	if (prepare_heredocs(cmd, shell))
	{
		if (g_signal == SIGINT)
			shell->exit_code = 130;
		// Ctrl-C pendant heredoc doit donner $? = 130.
		else
			shell->exit_code = 1;
		// Autre erreur de heredoc : on garde un code general 1.
		return ;
	}
	// Si la commande contient <<, on lit le heredoc maintenant.
	// Important : on le fait avant fork/exec et avant les redirections finales.
	// Comme ca, apply_redirections_child() n'aura plus qu'a brancher le fd.
	if (!cmd->args || !cmd->args[0])
	{
		if (cmd->redirs)
			execute_empty_command(cmd, shell);
		return ;
	}
	// Si args[0] est absent, il n'y a pas de programme a lancer.
	// Mais s'il y a des redirections, elles ont quand meme un effet.
	// Exemple : > out cree/tronque out puis revient au prompt.
	/*
	** Les builtins simples s'executent dans le processus du shell.
	** C'est obligatoire pour cd/export/unset/exit, car ils modifient l'etat
	** du shell lui-meme. Donc si un builtin a une redirection de sortie,
	** on doit rediriger temporairement stdout ici, avant de l'appeler.
	**
	** Exemple: echo hi > file
	**   1. sauvegarde stdout
	**   2. stdout pointe vers "file"
	**   3. echo ecrit dans le fichier
	**   4. stdout est restaure pour afficher le prochain prompt normalement
	*/
	if (is_builtin(cmd->args[0]))
	{
		if (save_std_fds(&saved_stdin, &saved_stdout))
		{
			shell->exit_code = 1;
			return ;
		}
		// On sauvegarde stdin/stdout du shell avant de toucher aux redirections.
		// Si dup echoue, on ne lance pas le builtin.
		if (apply_redirections_builtin(cmd))
		{
			restore_std_fds(saved_stdin, saved_stdout);
			shell->exit_code = 1;
			return ;
		}
		// Si une redirection echoue, on restaure tout de suite les fd du shell.
		// Exemple : echo hi > /dossier/interdit/out
		if (ft_strncmp(cmd->args[0], "exit", 5) == 0)
		// On traite exit a part, car ft_exit() peut appeler exit()
		// et donc arreter le programme avant la restauration normale plus bas.
		{
			restore_std_fds(saved_stdin, saved_stdout);
			// On remet stdin/stdout comme avant les redirections.
			// Cette fonction ferme aussi saved_stdin et saved_stdout.
			ft_exit(cmd, shell);
			// ft_exit() quitte vraiment le shell dans presque tous les cas.
			// Exemple : exit, exit 42, exit abc.
			return ;
			// Cas special : "exit 1 2" ne quitte pas.
			// Dans ce cas ft_exit() revient ici, donc on sort juste de execute().
		}
		execute_builtin(cmd, shell);
		// Le builtin ecrit maintenant au bon endroit :
		// - terminal normalement
		// - fichier si > ou >>
		// - stdin modifie si < ou heredoc.
		restore_std_fds(saved_stdin, saved_stdout);
		// Tres important : apres le builtin, le shell doit retrouver son terminal.
		return ;
	}
	path = find_path(cmd->args[0], shell); /* cherche où est la commande sur le disque */
	if (!path)
	{
		print_command_not_found(cmd->args[0]);
		// Affiche "command not found" ou "No such file or directory".
		shell->exit_code = 127;
		// 127 est le code standard quand la commande/le chemin est introuvable.
		return ;
		// Pas de path, donc pas de fork ni execve possible.
	}
	setup_parent_wait_signals();
	// Le parent ignore Ctrl-C/Ctrl-\ pendant qu'il attend le child.
	pid = fork(); /* crée un processus fils — retourne 0 dans le fils, PID dans le père */
	if (pid == -1)
	{
		perror("minishell: fork");
		setup_signals();
		free(path);
		shell->exit_code = 1;
		return ;
	}
	if (pid == 0)
	{
		/* ON EST DANS LE FILS */
		setup_child_signals();
		// Le child doit reagir normalement aux signaux.
		if (apply_redirections_child(cmd))
			exit (1);
		/* Lance la commande — remplace le fils par le programme */
		/* path = chemin complet ("/usr/bin/ls"), args = arguments, env = variables d'env */
		execve(path, cmd->args, shell->env);
		perror("minishell");
		free(path);
		exit (126);
	}
	else
	{
		/* ON EST DANS LE PÈRE — attend que la commande se termine */
		waitpid(pid, &status, 0);
		// Le parent bloque ici jusqu'a ce que le child finisse.
		// status contient ensuite le resultat brut du child.
		setup_signals();
		// La commande est terminee : le parent redevient un shell interactif.
		// Donc Ctrl-C doit de nouveau agir sur readline.
		if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
			ft_putstr_fd("\n", 1);
		// Si le child a ete coupe par Ctrl-C, bash affiche juste une ligne vide.
		else if (WIFSIGNALED(status) && WTERMSIG(status) == SIGQUIT)
			ft_putstr_fd("Quit (core dumped)\n", 2);
		// Si le child a ete coupe par Ctrl-\ / SIGQUIT, bash affiche ce message.
		set_exit_from_status(shell, status);
		// Convertit le status waitpid en $? lisible : 0, 1, 126, 127, 130...
		free(path); /* path malloc'd par find_path — le père libère après waitpid */
		/* Pourquoi pas dans le fils ? execve remplace le fils → les lignes après execve */
		/* ne s'exécutent jamais. C'est le père qui doit free path. */
	}
}

/*
** set_exit_from_status() transforme le status brut de waitpid()
** en vrai exit code utilisable dans shell->exit_code.
**
** waitpid() ne donne pas directement 0, 1, 127, etc.
** Il donne un entier encode qui contient plusieurs informations :
**   - est-ce que le process a fini avec exit() ?
**   - est-ce qu'il a ete tue par un signal ?
**   - quel est le vrai code de sortie ?
**
** Exemple :
**   si un child fait exit(1)
**   waitpid() remplit status avec une valeur encodee
**   WEXITSTATUS(status) permet de recuperer 1
**
** Exemple avec signal :
**   si un child est interrompu par Ctrl-C
**   le signal est SIGINT, donc 2
**   bash met $? a 128 + 2 = 130
**
** Cette fonction sert donc a mettre shell->exit_code au bon format.
*/
void	set_exit_from_status(t_shell *shell, int status)
{
	if (WIFEXITED(status))
		shell->exit_code = WEXITSTATUS(status);
	// WIFEXITED(status) veut dire :
	// "le processus s'est termine normalement avec exit() ou return".
	//
	// Exemple :
	//   false -> exit(1)
	//   true  -> exit(0)
	//
	// WEXITSTATUS(status) extrait le vrai code :
	//   0, 1, 2, 127, etc.

	else if (WIFSIGNALED(status))
		shell->exit_code = 128 + WTERMSIG(status);
	// WIFSIGNALED(status) veut dire :
	// "le processus a ete termine par un signal".
	//
	// Exemple :
	//   Ctrl-C envoie SIGINT = 2
	//   bash met $? = 128 + 2 = 130
	//
	// WTERMSIG(status) donne le numero du signal.
}
/*
** close_parent_pipe_fds() ferme les file descriptors inutiles dans le parent
** apres avoir fork une commande du pipeline.
**
** Dans un pipeline, le parent ne doit pas garder les extremites de pipe
** dont il n'a plus besoin.
**
** Pourquoi ?
** Si le parent garde un fd d'ecriture ouvert, la commande suivante peut rester
** bloquee en attendant EOF, parce qu'un ecrivain existe encore.
**
** prev_fd :
**   C'est le cote lecture du pipe precedent.
**   Il servait a brancher stdin de la commande actuelle.
**   Apres le fork de cette commande, le parent n'en a plus besoin.
**
** fd[1] :
**   C'est le cote ecriture du nouveau pipe.
**   Seul le child actuel doit ecrire dedans.
**   Le parent doit donc le fermer.
**
** fd[0] :
**   C'est le cote lecture du nouveau pipe.
**   Le parent le garde dans prev_fd pour la commande suivante.
**
** Exemple :
**   echo hello | grep h | wc -c
**
** Apres avoir fork echo :
**   le parent ferme pipe1[1]
**   le parent garde pipe1[0] comme prev_fd pour grep
*/
void	close_parent_pipe_fds(int *prev_fd, int fd[2], t_cmd *cmd)
{
	if (*prev_fd != -1)
		close(*prev_fd);
	// Si prev_fd existe, c'est l'ancien pipe de lecture.
	// La commande actuelle vient d'etre fork.
	// Le parent n'a donc plus besoin de garder ce fd ouvert.

	if (cmd->next)
	{
		close(fd[1]);
		// Le parent ne doit pas ecrire dans le pipe actuel.
		// Seul le child actuel ecrit dans fd[1].
		// On ferme fd[1] pour eviter de garder un ecrivain ouvert.

		*prev_fd = fd[0];
		// On garde le cote lecture du pipe actuel.
		// Il deviendra l'entree standard de la prochaine commande.
		//
		// Exemple :
		//   echo hello | grep h
		// pipe actuel = entre echo et grep
		// fd[0] sera utilise comme stdin de grep.
	}
}

/*
** execute_pipe_child() prepare et execute une commande dans un enfant
** appartenant a un pipeline.
**
** Cette fonction est appelee uniquement apres fork(), donc elle travaille
** dans le child.
**
** Elle fait trois grands travaux :
**   1. brancher stdin sur le pipe precedent si prev_fd existe
**   2. brancher stdout sur le pipe suivant si cmd->next existe
**   3. lancer la commande, soit builtin, soit execve()
**
** Exemple :
**   echo hello | grep h | wc -c
**
** Pour grep :
**   - prev_fd existe, donc stdin vient de echo
**   - cmd->next existe, donc stdout part vers wc
**
** Pourquoi les redirections arrivent apres les pipes ?
** Parce qu'une redirection explicite doit avoir le dernier mot.
**
** Exemple :
**   echo hi > out | cat
**
** Au debut, le pipe veut envoyer stdout vers cat.
** Puis > out remplace stdout par le fichier out.
*/
void	execute_pipe_child(t_cmd *cmd, t_shell *shell, int prev_fd, int fd[2])
{
	char	*path;

	setup_child_signals();
	// Chaque enfant du pipeline doit avoir les signaux normaux.
	if (prev_fd != -1)
	{
		dup2(prev_fd, 0); // stdin vient du pipe precedent.
		close(prev_fd); // prev_fd n'est plus utile apres dup2.
	}
	if (cmd->next)
	{
		close(fd[0]); // Le child n'a pas besoin du cote lecture du pipe actuel.
		dup2(fd[1], 1); // stdout va dans le pipe actuel.
		close(fd[1]); // fd[1] n'est plus utile apres dup2.
	}
	if (apply_redirections_child(cmd))
		exit(1);
	if (!cmd->args || !cmd->args[0])
		exit(0);
	// Si la commande n'a pas d'arguments, il n'y a rien a executer.
	// Exemple possible avec une structure vide creee par erreur :
	//   cmd->args == NULL
	// ou :
	//   cmd->args[0] == NULL
	// Dans ce cas, le child quitte proprement avec 0.
	// Pourquoi exit(0) ?
	// Parce qu'on est dans le processus enfant du pipeline.
	// Il ne faut surtout pas "return" vers le code du shell parent.

	if (is_builtin(cmd->args[0]))
	{
		execute_builtin(cmd, shell);
		exit(shell->exit_code);
	}
	// Si la commande est un builtin, on l'execute directement dans le child.
	// Exemple :
	//   echo hello | cat
	// Ici echo est un builtin, mais comme il est dans un pipe,
	// il doit ecrire dans le stdout du child, donc dans le pipe.
	//
	// Pourquoi exit(shell->exit_code) apres execute_builtin ?
	// Parce que le builtin est fini.
	// Le child doit quitter avec le code de retour du builtin.
	//
	// Important :
	// Dans un pipe, cd/export/unset n'affectent pas le shell parent.
	// C'est normal : ils tournent dans un enfant.

	path = find_path(cmd->args[0], shell);
	// Si ce n'est pas un builtin, on cherche l'executable.
	// Exemple :
	//   ls    -> /usr/bin/ls
	//   grep  -> /usr/bin/grep
	//   ./a.out -> ./a.out si executable

	if (!path)
	{
		print_command_not_found(cmd->args[0]);
		// Meme logique que execute(), mais ici on est deja dans le child.
		exit(127);
		// Le child quitte avec 127 pour signaler la commande introuvable.
	}
	// Si find_path retourne NULL, la commande n'existe pas ou n'est pas executable.
	// Exemple :
	//   blabla
	// Bash retourne 127 pour "command not found".
	// Donc le child affiche l'erreur sur stderr puis quitte avec 127.

	execve(path, cmd->args, shell->env);
	// execve remplace le processus enfant par le programme trouve.
	// Exemple :
	//   execve("/usr/bin/ls", ["ls", "-l", NULL], env)
	//
	// Si execve reussit, le code apres cette ligne n'est jamais execute.
	// Le child devient vraiment le programme lance.

	perror("minishell");
	free(path);
	exit(126);
	// Si on arrive ici, c'est que execve a echoue.
	// Exemple :
	//   fichier trouve mais pas executable
	//   mauvais format d'executable
	//   permission denied
	//
	// perror affiche l'erreur systeme precise.
	// On free path car execve a echoue, donc on est encore dans notre process.
	// Bash utilise souvent 126 pour "trouve mais impossible a executer".
}

/*
** execute_pipes() execute une liste de commandes reliees par des pipes.
**
** La fonction parcourt toute la liste t_cmd.
** Pour chaque commande :
**   - elle cree un pipe si une commande suivante existe
**   - elle fork un child
**   - le child branche stdin/stdout avec dup2
**   - le parent ferme les fd inutiles
**
** Exemple :
**   echo hello | grep h | wc -c
**
** Boucle :
**   current = echo
**     cree pipe1, echo ecrit dans pipe1
**
**   current = grep
**     lit depuis pipe1, cree pipe2, grep ecrit dans pipe2
**
**   current = wc
**     lit depuis pipe2, pas de nouveau pipe car c'est la derniere commande
**
** A la fin, le parent attend tous les enfants.
** Le $? final doit etre le status de la derniere commande du pipeline.
*/
void	execute_pipes(t_cmd *cmds, t_shell *shell)
{
	t_cmd	*current;
	int		fd[2];
	int		prev_fd;
	pid_t	pid;
	pid_t	last_pid;
	pid_t	waited;
	int		status;
	int		started;

	expand_cmds(cmds, shell);
	// On expand toutes les commandes avant fork.
	// Comme ca chaque child recoit des args deja propres.

	current = cmds;
	// current pointe sur la commande qu'on est en train de traiter.

	prev_fd = -1;
	// Au debut, il n'y a pas de pipe precedent.
	// Donc la premiere commande lit depuis le stdin normal.

	last_pid = -1;
	// On stockera ici le pid de la derniere commande du pipeline.
	// Son status deviendra le $? final.

	started = 0;
	// Nombre d'enfants crees.
	// On l'utilise ensuite pour savoir combien de waitpid faire.
	if (prepare_heredocs(cmds, shell))
	{
		if (g_signal == SIGINT)
			shell->exit_code = 130;
		// Ctrl-C pendant un heredoc de pipeline annule tout le pipeline.
		else
			shell->exit_code = 1;
		// Autre erreur de heredoc : code 1.
		return ;
	}
	// On prepare tous les heredocs du pipeline AVANT de creer les enfants.
	// Exemple : echo pipe | cat << EOF
	// Le heredoc de cat doit lire depuis le terminal maintenant,
	// pas depuis le pipe de echo plus tard.
	setup_parent_wait_signals();
	// Pendant le pipeline, le parent attend les enfants.
	// Il ne doit donc pas executer le handler readline de Ctrl-C.
	// Ctrl-C doit surtout interrompre les commandes du pipeline.
	while (current)
	{
		if (current->next && pipe(fd) == -1)
		{
			perror("minishell: pipe");
			shell->exit_code = 1;
			break ;
		}
		// Si current->next existe, il faut connecter current a la commande suivante.
		// Donc on cree un pipe.
		//
		// Si current est la derniere commande, pas besoin de pipe :
		// elle ecrit directement dans le terminal.

		pid = fork();
		// On cree un child pour executer la commande current.
		// Chaque commande d'un pipeline a son propre processus.

		if (pid == -1)
		{
			perror("minishell: fork");
			shell->exit_code = 1;
			break ;
		}
		// Si fork echoue, impossible de lancer la commande.
		// On met $? a 1 et on sort de la boucle.

		if (pid == 0)
			execute_pipe_child(current, shell, prev_fd, fd);
		// pid == 0 veut dire : on est dans le child.
		// Le child prepare ses pipes puis lance la commande.
		// Cette fonction finit par exit() ou execve().
		// Donc le child ne revient pas ici.

		started++;
		// Le parent note qu'un child a bien ete cree.

		last_pid = pid;
		// Comme on parcourt de gauche a droite,
		// le dernier pid affecte sera celui de la derniere commande.

		close_parent_pipe_fds(&prev_fd, fd, current);
		// Le parent ferme les fd inutiles.
		// Et garde fd[0] comme prev_fd pour la prochaine commande si besoin.

		current = current->next;
		// On passe a la commande suivante du pipeline.
	}

	while (started > 0)
	{
		waited = waitpid(-1, &status, 0);
		// waitpid(-1) attend n'importe quel enfant.
		// On ne controle pas forcement l'ordre dans lequel les enfants finissent.

		if (waited == last_pid)
		{
			if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
				ft_putstr_fd("\n", 1);
			// Si la derniere commande est tuee par Ctrl-C, on reproduit l'affichage bash.
			else if (WIFSIGNALED(status) && WTERMSIG(status) == SIGQUIT)
				ft_putstr_fd("Quit (core dumped)\n", 2);
			// Si elle est tuee par Ctrl-\, bash affiche ce message.
			set_exit_from_status(shell, status);
			// Le $? final du pipeline vient de la derniere commande.
		}
		// Le $? d'un pipeline doit etre le status de la derniere commande.
		// Donc on met shell->exit_code seulement quand le pid attendu
		// correspond au dernier process du pipeline.

		started--;
		// Un enfant de moins a attendre.
	}
	setup_signals();
	// Le shell redevient interactif apres le pipeline.
}

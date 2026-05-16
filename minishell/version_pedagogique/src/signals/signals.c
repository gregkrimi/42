#include "minishell.h"

/*
** Handler appelé automatiquement par le noyau quand ctrl-C est pressé.
**
** Quand ctrl-C arrive :
**   1. Le terminal envoie SIGINT au processus (./minishell)
**   2. Le noyau interrompt readline et appelle cette fonction
**   3. On réaffiche un nouveau prompt vide
**
** Pourquoi write et pas printf ?
** Les fonctions comme printf ne sont pas "async-signal-safe" — elles peuvent
** crasher si elles sont interrompues par un signal au mauvais moment.
** write() est async-signal-safe, on peut l'appeler dans un handler.
**
** Pourquoi rl_on_new_line() avant rl_redisplay() ?
** write("\n") déplace le curseur sur une nouvelle ligne dans le terminal,
** mais readline ne le sait pas. rl_on_new_line() synchronise l'état interne
** de readline — sans ça, rl_redisplay() afficherait le prompt au mauvais endroit.
**
** Pourquoi g_signal = sigint ?
** Le handler est limité (pas de malloc, pas d'accès aux structs du shell).
** On stocke juste le numéro du signal dans la variable globale pour que
** le reste du programme sache quel signal a été reçu.
*/
void	handle_sigint(int sigint)
{
	write(STDOUT_FILENO, "\n", 1); /* saute une ligne dans le terminal */
	// Ctrl-C doit afficher un nouveau prompt sur une nouvelle ligne.
	rl_on_new_line();              /* dit à readline qu'on est sur une nouvelle ligne */
	// On synchronise readline avec la nouvelle position du curseur.
	rl_replace_line("", 0);        /* efface ce que l'utilisateur avait tapé */
	// Si l'utilisateur avait tape "ec", la ligne courante devient vide.
	rl_redisplay();                /* réaffiche le prompt vide */
	// readline redessine "minishell$ " proprement.
	g_signal = sigint;             /* stocke SIGINT (=2) dans la variable globale */
	// Le handler ne touche pas a shell, il stocke seulement le numero du signal.
}

/*
** Installe les handlers de signaux au démarrage du shell.
** Appelée une seule fois dans main() avant la boucle readline.
**
** struct sigaction sa — la config du handler :
**   sa.sa_handler : la fonction à appeler quand le signal arrive
**   sa.sa_mask    : signaux bloqués pendant l'exécution du handler (vide ici)
**   sa.sa_flags   : options (0 = aucune)
**
** sigaction(signal, &nouvelle_config, &ancienne_config)
**   - remplace le handler par défaut par notre config
**   - NULL en 3ème arg : on ne veut pas récupérer l'ancien handler
**
** Comportement installé :
**   ctrl-C (SIGINT)  → handle_sigint() : nouveau prompt
**   ctrl-\ (SIGQUIT) → SIG_IGN         : ignoré (rien ne se passe)
**   ctrl-D           → déjà géré par readline qui retourne NULL
*/
void	setup_signals(void)
{
	struct sigaction sa;

	sa.sa_handler = handle_sigint; /* ctrl-C → notre handler */
	// SIGINT correspond a Ctrl-C.
	sigemptyset(&sa.sa_mask);      /* aucun signal bloqué pendant le handler */
	// Pendant handle_sigint, on ne bloque pas d'autres signaux volontairement.
	sa.sa_flags = 0;               /* pas d'options spéciales */
	// Version simple : pas de SA_RESTART pour l'instant.
	sigaction(SIGINT, &sa, NULL);  /* installe pour SIGINT */
	sa.sa_handler = SIG_IGN;       /* SIG_IGN = handler spécial "ignore ce signal" */
	// On reutilise la meme struct, mais on change le handler.
	sigaction(SIGQUIT, &sa, NULL); /* ctrl-\ → ignoré */
}
/*
** setup_parent_wait_signals() est utilise quand le shell attend un child.
**
** Pendant une commande comme :
**   sleep 10
**
** Si l'utilisateur fait Ctrl-C :
**   - le child doit recevoir SIGINT et mourir
**   - le parent minishell ne doit pas afficher un prompt readline au milieu
**
** Donc le parent ignore SIGINT/SIGQUIT pendant waitpid().
** Apres waitpid(), on rappellera setup_signals() pour revenir au mode interactif.
*/
void	setup_parent_wait_signals(void)
{
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
}

/*
** setup_child_signals() remet les signaux par defaut dans le child.
**
** Pourquoi ?
** Le shell parent ignore Ctrl-\ en mode interactif.
** Mais une commande lancee doit se comporter comme dans bash.
**
** Exemple :
**   sleep 10
**   Ctrl-C -> le sleep doit mourir
**
** Donc dans le child :
**   SIGINT  -> comportement normal
**   SIGQUIT -> comportement normal
*/
void	setup_child_signals(void)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
}

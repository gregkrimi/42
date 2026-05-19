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
** de readline. Sans ca, rl_redisplay() afficherait le prompt au mauvais
** endroit.
**
** Pourquoi g_signal = sigint ?
** Le handler est limité (pas de malloc, pas d'accès aux structs du shell).
** On stocke juste le numéro du signal dans la variable globale pour que
** le reste du programme sache quel signal a été reçu.
**
** Le code retour 130 n'est pas mis ici directement.
** Il sera applique plus tard dans main avec :
**   128 + SIGINT = 128 + 2 = 130
**
** Exemple :
**   Ctrl-C pendant le prompt efface la ligne et affiche un nouveau prompt.
**
** Exemple complet avec l'evolution des variables :
**   sigint = SIGINT
**
**   write(STDOUT_FILENO, "\n", 1)
**     affiche une nouvelle ligne
**
**   rl_replace_line("", 0)
**     vide la ligne en cours dans readline
**
**   rl_redisplay()
**     reaffiche le prompt proprement
**
**   g_signal = sigint
**     le reste du programme saura que Ctrl-C a ete recu
*/
/*
** LOGIQUE DE LA FONCTION handle_sigint()
**
** Role: gerer Ctrl-C pendant le prompt readline.
** Pourquoi: le handler doit rester simple; il nettoie readline et stocke le
** signal dans g_signal.
** Il utilise write plutot que printf car write est async-signal-safe.
** Exemple: Ctrl-C efface la ligne en cours et reaffiche un prompt vide.
*/
void	handle_sigint(int sigint)
{
	write(STDOUT_FILENO, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
	g_signal = sigint;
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
**
** Exemple :
**   appelee au lancement et apres waitpid() pour revenir au mode prompt.
**
** Exemple complet avec l'evolution des variables :
**   sa.sa_handler = handle_sigint
**     SIGINT appellera handle_sigint
**
**   sigemptyset(&sa.sa_mask)
**     aucun signal supplementaire n'est bloque dans le handler
**
**   sigaction(SIGINT, &sa, NULL)
**     installe le comportement de Ctrl-C au prompt
**
**   sa.sa_handler = SIG_IGN
**   sigaction(SIGQUIT, &sa, NULL)
**     Ctrl-\ est ignore au prompt
*/
/*
** LOGIQUE DE LA FONCTION setup_signals()
**
** Role: installer les signaux du mode interactif.
** Ctrl-C appelle handle_sigint, Ctrl-\ est ignore.
** Pourquoi: le minishell ne doit pas mourir quand l utilisateur fait Ctrl-C
** au prompt.
** Exemple: prompt + Ctrl-C donne une nouvelle ligne et $? vaudra 130.
*/
void	setup_signals(void)
{
	struct sigaction	sa;

	sa.sa_handler = handle_sigint;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
	sa.sa_handler = SIG_IGN;
	sigaction(SIGQUIT, &sa, NULL);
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
** Apres waitpid(), on rappellera setup_signals() pour revenir au mode
** interactif.
**
** Exemple :
**   pendant sleep 10, Ctrl-C tue sleep mais pas le minishell parent.
**
** Exemple complet avec l'evolution des variables :
**   avant waitpid d'une commande externe:
**
**   signal(SIGINT, SIG_IGN)
**     le parent ignore Ctrl-C
**
**   signal(SIGQUIT, SIG_IGN)
**     le parent ignore Ctrl-\
**
**   apres waitpid:
**     setup_signals remettra le mode prompt normal
*/
/*
** LOGIQUE DE LA FONCTION setup_parent_wait_signals()
**
** Role: regler les signaux du parent pendant waitpid.
** Pourquoi: pendant sleep 10, Ctrl-C doit tuer sleep, pas declencher un
** prompt readline dans le parent.
** Le parent ignore donc SIGINT/SIGQUIT temporairement.
** Exemple: Ctrl-C pendant une commande externe revient proprement au prompt
** apres wait.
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
** Exemple complet avec l'evolution des variables :
**   dans le child apres fork:
**
**   signal(SIGINT, SIG_DFL)
**     Ctrl-C retrouve le comportement par defaut
**
**   signal(SIGQUIT, SIG_DFL)
**     Ctrl-\ retrouve le comportement par defaut
**
**   ensuite execve lance le programme avec ces signaux
**
** Donc dans le child :
**   SIGINT  -> comportement normal
**   SIGQUIT -> comportement normal
*/
/*
** LOGIQUE DE LA FONCTION setup_child_signals()
**
** Role: remettre les signaux par defaut dans le child.
** Pourquoi: les programmes lances doivent reagir comme dans bash.
** SIGINT et SIGQUIT retrouvent donc leur comportement normal.
** Exemple: sleep 10 meurt sur Ctrl-C.
*/
void	setup_child_signals(void)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
}

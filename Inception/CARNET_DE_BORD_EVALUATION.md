# Carnet de bord de l’évaluation Inception

**gpelmard42** · Parcours de la soutenance et suivi de la répétition

**Où j’en suis.** La persistance après redémarrage de la VM est validée. Pour la modification en direct, j’ai reconstruit MariaDB et `SELECT @@port;` affiche `3307`. Les trois services ont démarré. **Je dois vérifier que WordPress utilise `mariadb:3307` et que la page publique répond toujours.** [Modification en direct dans la grille](evaluation/IMG_0637.jpg)

[Checklist de la soutenance](#checklist-de-la-soutenance) · [Quatre premières réponses à apprendre](#4-activity-overview)

## Checklist de la soutenance

Je suis les lignes dans l’ordre. Chaque étape renvoie à la commande et, quand la grille demande une explication, à la réponse que je peux donner à l’oral.

| Étape de la fiche | Ce que je montre | Ce que je sais expliquer |
|---|---|---|
| [1. Préliminaires](#1-cloner-le-dépôt-et-montrer-le-commit) | Je clone le dépôt 42, puis j’affiche son origine, le commit et les fichiers à la racine. Je montre les noms des réglages dans `.env` et les chemins des secrets dans Compose. | Le clone contient le code rendu. `.env` règle le projet. Les secrets et la clé TLS sont des fichiers préparés dans la VM. |
| [2. Consignes générales](#2-vérifier-la-configuration-et-vider-docker) | Je vide Docker dans la VM utilisée pour la démo. Je montre `srcs/docker-compose.yml`, le réseau déclaré, les scripts de démarrage et le `Makefile` à la racine. | Le nettoyage permet de tester une installation avec des volumes neufs. Les scripts terminent par le lancement du service au premier plan. La grille interdit le réseau hôte, les `links` et les boucles infinies de maintien en vie. |
| [3. Makefile](#3-lancer-le-makefile) | Je tape `make` depuis le clone, puis `make ps`. | `make` appelle `docker compose up -d --build` depuis `srcs`. Compose construit les images et démarre les services. |
| [4. Activity overview](#4-activity-overview) | Je réponds aux quatre questions à l’oral. | Docker et Compose, la même image avec ou sans Compose, l’intérêt des conteneurs par rapport aux VM et l’organisation du dépôt. |
| [5. README check](#5-readme-check) | Je montre le README en anglais, la première ligne en italique, les sections `Description`, `Instructions`, `Resources` et `Use of AI`. Je peux ouvrir `USER_DOC.md` et `DEV_DOC.md`. | Je résume mes choix d’architecture, comment j’ai utilisé l’IA et à qui s’adresse chaque document. |
| [6. Simple setup](#6-simple-setup) | Je montre le port `443` dans `make ps`, le certificat et le site installé dans le navigateur. Je tente l’accès par `http://`. | Le domaine local pointe vers ma VM. Le navigateur arrive sur NGINX en HTTPS. |
| [7. Docker Basics et Docker Network](#7-docker-basics-et-docker-network) | Je montre les trois Dockerfiles, leurs instructions `FROM`, les images construites et les conteneurs démarrés. Je liste les réseaux Docker et je montre `srcs_inception`. | Pourquoi j’utilise Debian 12 comme base, comment le réseau `bridge` relie les services et à quoi servent les contrôles de santé et la politique de redémarrage. |
| [8. NGINX avec TLS](#8-nginx-avec-tls) | Je montre le Dockerfile NGINX, son conteneur avec `docker compose ps`, le site en HTTPS, le port 80 inaccessible et la version TLS négociée. | NGINX termine TLS et transmet les requêtes PHP à PHP-FPM. Le certificat autosigné est celui de ma VM de démo. |
| [9. WordPress et son volume](#9-commenter-et-modifier-une-page-dans-wordpress) | Je montre le Dockerfile WordPress, son conteneur et le chemin du volume. Je commente avec `lecteur42`, puis je modifie une page avec `gpelmard42` et j’affiche le résultat. | PHP-FPM exécute WordPress. L’abonné commente et l’administrateur modifie les pages. Le volume WordPress garde les fichiers et les médias. |
| [10. MariaDB et son volume](#10-montrer-le-volume-et-la-base-mariadb) | Je montre son Dockerfile, son conteneur, le chemin du volume et les tables de la base `wordpress`. | Je sais ouvrir une session locale dans MariaDB, expliquer la connexion de WordPress par le réseau et dire comment le démarrage initialise la base. |
| [11. Persistance](#11-redémarrer-la-vm-et-prouver-la-persistance) | Je redémarre la VM, je relance Compose et j’affiche la page modifiée. | La page est en base. Les données restent sur les volumes nommés stockés sous `/home/gpelmard42/data/`. |
| [12. Modification en direct](#12-faire-la-modification-demandée-en-direct) | Je modifie la configuration choisie par le correcteur, je montre `git diff`, je reconstruis et je vérifie le nouveau réglage. | Je nomme les fichiers concernés, j’explique pourquoi ils doivent être cohérents et je montre que le site reste fonctionnel. |

La répétition couvre les trois services obligatoires. La fiche place les bonus après la validation de la partie obligatoire. [Début de la grille](evaluation/IMG_0632.jpg) · [Modification et bonus](evaluation/IMG_0637.jpg)

## Avant le jour J

| Ce que j’ai | Ce que j’en fais |
|---|---|
| `Inception-sources` sur mon disque portable | Je pousse son contenu dans le dépôt Git 42. `Makefile`, `srcs/`, `README.md`, `USER_DOC.md` et `DEV_DOC.md` doivent se trouver à la racine du dépôt. |
| `Inception-VM/inception_local.ova` sur mon disque portable | J’importe la VM Debian dans VirtualBox. Le disque contient l’export du 7 décembre de `inception_local 1`, la VM utilisée avec le bureau Debian. |
| URL Git du projet dans l’Intra 42 | Je l’utilise pour cloner le dépôt rendu sur le poste de l’évaluation. Dans ce parcours, je travaille depuis le clone dans Debian. |

Sur la VM importée, je vérifie que Docker Compose et `make` sont disponibles. Si je prépare une autre VM, je suis le guide développeur pour Docker, le stockage, `/etc/hosts`, les secrets et le certificat. Les mots de passe et la clé TLS restent dans le dossier personnel de la VM. [Sujet Inception](en.subject.pdf) · [Guide développeur](Inception/Inception-sources/DEV_DOC.md)

## 1. Cloner le dépôt et montrer le commit

Dans la VM, je remplace `ADRESSE_GIT_42` par l’URL copiée sur l’Intra.

```bash
git clone 'ADRESSE_GIT_42' ~/evaluation
cd ~/evaluation
git remote -v
git log -1 --oneline
git status --short
ls
git ls-files Makefile README.md USER_DOC.md DEV_DOC.md srcs/.env srcs/docker-compose.yml
sed -nE 's/^([A-Za-z_][A-Za-z_0-9]*)=.*/\1/p' srcs/.env
```

**À montrer.** `origin` indique le dépôt de rendu. `git log` affiche le commit lancé. `git status --short` reste silencieux si le clone est propre. `ls` affiche `Makefile` et `srcs` à la racine.

Pour la répétition, j’ai utilisé `git clone --branch main ~/inception-repetition.bundle ~/evaluation`. Le commit obtenu est `6aaecad`. [Préliminaires de la grille](evaluation/IMG_0632.jpg)

**Pourquoi as-tu un fichier `.env` et des secrets ?**

> Mon `.env` donne à Compose des réglages comme `DB_HOST`, le nom de la base et l’adresse du site. Les mots de passe et la clé TLS sont dans des fichiers sur la VM, hors du dépôt. Compose monte les secrets sous `/run/secrets` dans les conteneurs qui en ont besoin.

## 2. Vérifier la configuration et vider Docker

Je reste dans la VM dédiée à l’évaluation. Le bloc de nettoyage arrête les conteneurs et supprime aussi les volumes, donc les données qu’ils contiennent. Pour refaire l’exercice à la maison, je peux restaurer l’instantané `avant nettoyage docker` de `inception_local 1`.

Depuis `~/evaluation`, je vérifie Compose et le répertoire de stockage. La première commande reste silencieuse si Compose valide la configuration. La deuxième doit afficher `/home/gpelmard42/data/docker` sur ma VM.

```bash
(cd srcs && sudo docker compose config -q)
sudo docker info --format '{{.DockerRootDir}}'
```

Sur ma VM, le compte `gpelmard42` utilise `sudo` pour accéder au socket Docker. Il en faut des deux côtés des commandes de nettoyage, pour lister les ressources puis pour les arrêter ou les supprimer. Sinon, la liste échoue avec `permission denied` et la commande suivante reçoit une liste vide. Le filtre `type=custom` sélectionne les réseaux créés pour les projets. [Nettoyage dans la grille](evaluation/IMG_0632.jpg) · [Filtre réseau Docker](https://docs.docker.com/reference/cli/docker/network/ls/#type)

```bash
(
  set -e
  set -o pipefail
  sudo -v
  sudo docker ps -q | xargs -r sudo docker stop
  sudo docker ps -aq | xargs -r sudo docker rm
  sudo docker image ls -aq | sort -u | xargs -r sudo docker image rm -f
  sudo docker volume ls -q | xargs -r sudo docker volume rm
  sudo docker network ls -q --filter type=custom | xargs -r sudo docker network rm
)
```

Je vérifie le résultat avant `make`.

```bash
sudo docker ps -a
sudo docker image ls
sudo docker volume ls
sudo docker network ls --filter type=custom
```

**À montrer.** Les quatre listes affichent seulement leurs en-têtes. `bridge`, `host` et `none` sont les réseaux Docker par défaut visibles dans la liste complète.

**Pourquoi nettoyer Docker avant `make` ?**

> Je veux montrer que mon dépôt suffit pour reconstruire le site. Avec des volumes neufs, WordPress doit créer son site et ses comptes, et MariaDB doit préparer la base. Je peux ainsi vérifier toute l’installation depuis le clone.

### Si le correcteur demande de recopier la commande de la fiche

Dans la VM de démonstration, je tape `sudo -i` et je vérifie que l’invite devient `root@Inception:~#`. Les commandes de la grille ont alors accès à Docker, y compris les commandes de liste à l’intérieur de `$(...)`. Je peux les recopier telles quelles, mises ici sur cinq lignes.

```bash
docker stop $(docker ps -qa)
docker rm $(docker ps -qa)
docker rmi -f $(docker images -qa)
docker volume rm $(docker volume ls -q)
docker network rm $(docker network ls -q) 2>/dev/null
```

Je tape ensuite `exit` pour revenir à `gpelmard42`, puis `cd ~/evaluation` pour lancer `make` depuis le clone. [Commande de la fiche](evaluation/IMG_0632.jpg)

Lors des vérifications générales, je montre `srcs/docker-compose.yml` et les scripts de démarrage. La grille interdit le réseau hôte, les `links`, les boucles infinies et le lancement de programmes en arrière-plan dans les scripts. MariaDB démarre avec `exec mariadbd ... --init-file=...`. PHP-FPM et NGINX tournent aussi au premier plan. [Consignes de la grille](evaluation/IMG_0632.jpg) · [Scripts de démarrage](evaluation/IMG_0633.jpg)

## 3. Lancer le Makefile

```bash
cd ~/evaluation
make
make ps
```

**À montrer.** Le `Makefile` lance `docker compose up -d --build` depuis `srcs`. Compose crée le réseau et les volumes, puis les trois services démarrent. [Lancement dans la grille](evaluation/IMG_0633.jpg)

## 4. Activity overview

Les quatre questions de la fiche et les réponses que je peux donner à l’oral. [Activity overview dans la grille](evaluation/IMG_0633.jpg)

### Comment Docker et Docker Compose fonctionnent dans mon projet ?

> Docker lit mon Dockerfile pour construire une image. Quand je démarre cette image, j’obtiens un conteneur. Dans mon projet, j’ai trois conteneurs pour NGINX, WordPress avec PHP-FPM, et MariaDB. Docker Compose lit mon `docker-compose.yml` pour construire et démarrer les trois services ensemble, avec leurs volumes et leur réseau.

### Quelle différence entre une image utilisée avec et sans Compose ?

> C’est la même image dans les deux cas. Avec `docker run`, je lance un conteneur et je lui donne ses réglages dans la commande. Avec Compose, les réglages des trois services sont déjà écrits dans le fichier YAML. Je peux donc relancer tout le projet de la même façon avec `make`.

### Quel est l’avantage des conteneurs par rapport aux VM ?

> Une machine virtuelle démarre son propre système avec son propre noyau. Dans mon projet, les trois conteneurs partagent le noyau de la même VM Debian. Chaque service reste isolé, et je n’ai besoin que d’une seule VM pour les trois.

### Pourquoi avoir organisé le dépôt comme ça ?

> Mon `Makefile` est à la racine pour que je puisse lancer le projet avec `make` juste après le clone. Dans `srcs`, j’ai la configuration Compose. Dans `srcs/requirements`, chaque service a son dossier avec son Dockerfile, sa configuration et ses scripts. Je sais donc où aller quand je dois modifier un service.

## 5. README check

Depuis `~/evaluation`, j’affiche le `README.md` à la racine et je montre sa première ligne en italique, les sections `Description`, `Instructions`, `Resources` et le passage `Use of AI`. [README check dans la grille](evaluation/IMG_0633.jpg)

```bash
head -n 1 README.md
grep -nE '^## (Description|Instructions|Resources)$|^### Use of AI$' README.md
```

**Comment as-tu utilisé l’IA ?**

> Je l’ai utilisée pour comprendre Docker, obtenir des propositions de scripts et de configuration, et savoir comment vérifier le projet. J’ai appliqué les modifications dans ma VM et j’ai lancé les vérifications. Le README indique où l’IA m’a aidé.

**À quoi servent tes deux autres documents et que compares-tu dans le README ?**

> `USER_DOC.md` explique comment démarrer, accéder au site et vérifier qu’il fonctionne. `DEV_DOC.md` explique comment préparer la VM, les secrets et le stockage. Dans le README, je compare une VM et un conteneur, les secrets et les variables d’environnement, un réseau Docker et le réseau de l’hôte, et les volumes nommés et les bind mounts. [Exigences de documentation dans le sujet](en.subject.pdf)

## 6. Simple setup

Avec `make ps`, je montre que NGINX publie uniquement le port `443`. Dans le navigateur, j’ouvre `https://gpelmard42.42.fr/` et je montre le certificat et la page WordPress déjà installée. J’essaie aussi `http://gpelmard42.42.fr/`, qui doit échouer à se connecter. [Simple setup dans la grille](evaluation/IMG_0634.jpg)

Si Firefox remplace automatiquement `http://` par `https://`, je teste le port 80 directement dans Debian avec `curl -sSI --max-time 5 http://gpelmard42.42.fr/`. Le résultat attendu est `Failed to connect ... port 80`. [Mise à niveau HTTPS dans Firefox](https://support.mozilla.org/en-US/kb/https-only-prefs)

Si ma VM ouvre seulement un terminal et que la redirection SSH sur le port `2222` est active, je peux utiliser Firefox sur le poste hôte. Depuis ce poste, j’ouvre le tunnel suivant dans un onglet à part.

```bash
ssh -N -D 127.0.0.1:1080 -o ExitOnForwardFailure=yes -p 2222 gpelmard42@127.0.0.1
```

Après la saisie du mot de passe, le terminal reste ouvert pendant le tunnel. Dans les paramètres de proxy Firefox, je choisis la configuration manuelle, SOCKS v5 sur `127.0.0.1` port `1080` et la résolution DNS via le proxy SOCKS. Firefox utilisera alors la résolution de noms de Debian. Je garde le tunnel ouvert pendant la démo, puis je remets les réglages de proxy initiaux. [Tunnel SSH](https://man.openbsd.org/ssh#D) · [Paramètres de connexion Firefox](https://support.mozilla.org/en-US/kb/connection-settings-firefox)

Si Firefox affiche `The proxy server is refusing connections` sur Google ou sur un autre site, je vérifie le proxy manuel `127.0.0.1:1080`. Pour reprendre ma navigation habituelle, je retourne dans les paramètres de proxy et je remets le réglage précédent. Sur Fedora sans autre proxy, je peux sélectionner **No proxy**, valider et recharger l’onglet. Pour reprendre la démo WordPress, je relance le tunnel et je réactive le proxy SOCKS v5. [Paramètres de connexion Firefox](https://support.mozilla.org/en-US/kb/connection-settings-firefox)

## 7. Docker Basics et Docker Network

Je montre les trois Dockerfiles construits à partir de `debian:12`, le `Makefile` qui construit les images avec Compose, puis les trois images nommées `nginx:inception`, `wordpress:inception` et `mariadb:inception`. Les trois services doivent tourner. [Docker Basics dans la grille](evaluation/IMG_0634.jpg)

```bash
ls -l srcs/requirements/{nginx,wordpress,mariadb}/Dockerfile
grep -Hn -m 1 '^FROM ' srcs/requirements/{nginx,wordpress,mariadb}/Dockerfile
sudo docker image ls
make ps
sudo docker network ls
```

J’ouvre `srcs/docker-compose.yml` à la déclaration du réseau. Compose crée `srcs_inception` avec le pilote `bridge`. NGINX peut joindre PHP-FPM au nom `wordpress`, et WordPress peut joindre sa base au nom `mariadb`. [Docker Network dans la grille](evaluation/IMG_0634.jpg)

**Pourquoi Debian 12 et qu’as-tu construit toi-même ?**

> La version stable de Debian est la 13 et mes images partent de Debian 12, la version stable précédente. Debian fournit la base. J’ai un Dockerfile par service qui installe ce dont le service a besoin et copie sa configuration. Compose construit ensuite `nginx:inception`, `wordpress:inception` et `mariadb:inception`. [Versions Debian](https://www.debian.org/releases/) · [Docker Basics dans la grille](evaluation/IMG_0634.jpg)

**À quoi sert ton réseau Docker ?**

> Mon réseau `inception` permet aux conteneurs de se parler par leur nom. NGINX envoie les requêtes PHP à `wordpress:9000`. WordPress contacte la base au nom `mariadb`. Le navigateur arrive sur NGINX par le port 443, et les communications avec PHP-FPM et MariaDB restent sur le réseau Docker.

**Comment gères-tu l’ordre de démarrage et le redémarrage après un arrêt inattendu ?**

> Compose attend que MariaDB réponde avant de démarrer WordPress. Il attend ensuite que PHP-FPM accepte les connexions sur le port 9000 avant de démarrer NGINX. J’ai configuré `restart: unless-stopped` pour que Docker relance les services quand leur processus s’arrête de façon inattendue.

**Quel est le processus principal de chaque conteneur ?**

> C’est le processus qui a le PID 1 dans le conteneur. Chez moi, c’est `nginx`, PHP-FPM ou `mariadbd`, selon le service. NGINX est lancé au premier plan. Les scripts WordPress et MariaDB finissent par `exec`, qui les remplace par le processus du service. [Exigences sur le démarrage et les redémarrages](en.subject.pdf)

Pour montrer le PID 1 et la politique de redémarrage, je lance ce bloc depuis `~/evaluation`.

```bash
(
  cd srcs || exit
  for service in nginx wordpress mariadb; do
    container_id=$(sudo docker compose ps -q "$service")
    sudo docker inspect --format '{{.Name}} {{.HostConfig.RestartPolicy.Name}}' "$container_id"
    sudo docker compose exec -T "$service" cat /proc/1/comm
  done
)
```

## 8. NGINX avec TLS

Après avoir montré le site dans le navigateur, je démontre la version TLS négociée et je peux répéter les tests des ports depuis la VM. [NGINX et TLS dans la grille](evaluation/IMG_0635.jpg)

Dans Firefox, j’ouvre le panneau **Réseau** avec **Ctrl+Maj+E**, je recharge la page HTTPS, puis je clique sur la requête principale de `gpelmard42.42.fr`. Dans l’onglet **Sécurité**, je montre le champ **Version du protocole**, qui indique la version TLS utilisée par Firefox. [Détails d’une requête réseau dans Firefox](https://firefox-source-docs.mozilla.org/devtools-user/network_monitor/request_details/#security-tab)

```bash
getent hosts gpelmard42.42.fr
curl -fsSI --cacert "$HOME/.inception-tls/site.crt" https://gpelmard42.42.fr/
curl -sSI --max-time 5 http://gpelmard42.42.fr/
openssl s_client -connect gpelmard42.42.fr:443 \
  -servername gpelmard42.42.fr -verify_hostname gpelmard42.42.fr \
  -CAfile "$HOME/.inception-tls/site.crt" -verify_return_error \
  -tls1_3 -brief </dev/null
```

**À montrer.** Dans la VM, le nom résout vers `127.0.0.1`. HTTPS répond `200 OK`, HTTP échoue à se connecter et OpenSSL affiche `TLSv1.3` avec une vérification réussie. La grille accepte TLS 1.2 ou 1.3. Le certificat autosigné peut déclencher une alerte dans le navigateur.

**Qui gère HTTPS et comment prouves-tu la version de TLS ?**

> NGINX écoute sur le port 443 et utilise mon certificat autosigné pour établir la connexion HTTPS. Il accepte TLS 1.2 et 1.3. Je lance `openssl s_client` et je montre la version réellement utilisée par la connexion.

**Vérification NGINX demandée par la fiche.** Je montre `srcs/requirements/nginx/Dockerfile` et la ligne NGINX de `sudo docker compose ps` lancé depuis `srcs`. Je peux expliquer que le port `443` de la VM est publié vers le port `443` de NGINX. Depuis la VM, l’entrée dans `/etc/hosts` permet d’utiliser `gpelmard42.42.fr` pour joindre ce port. [NGINX et TLS dans la grille](evaluation/IMG_0635.jpg)

## 9. Commenter et modifier une page dans WordPress

Je montre `requirements/wordpress/Dockerfile` depuis `~/evaluation/srcs`. La fiche demande ensuite `docker compose ps` pour le conteneur, puis `docker volume ls` et `docker volume inspect <volume name>`. J’ajoute `sudo` pour accéder à Docker dans ma VM. Dans le résultat de `inspect`, je montre la valeur `Mountpoint` sous `/home/gpelmard42/data/`. [WordPress et son volume dans la grille](evaluation/IMG_0635.jpg)

```bash
sudo docker compose ps
sudo docker volume ls
sudo docker volume inspect srcs_wordpress_data
```

1. Je me connecte avec `lecteur42` sur `https://gpelmard42.42.fr/wp-login.php` et je poste un commentaire sur un article dont les commentaires sont ouverts.
2. Je me déconnecte, puis j’ouvre `https://gpelmard42.42.fr/wp-admin/` avec `gpelmard42`. Si le commentaire est en attente, je peux l’approuver dans **Commentaires**.
3. Dans **Pages**, je modifie une page existante et j’enregistre. Je peux ajouter une phrase facile à retrouver, par exemple « Page modifiée pendant la soutenance ».
4. J’ouvre la page côté public et je montre cette phrase. Je retiens le nom ou l’adresse de la page pour le test après redémarrage.

Les identifiants sont `lecteur42` pour l’abonné et `gpelmard42` pour l’administrateur. Leurs mots de passe proviennent des fichiers `wp_member_password` et `wp_owner_password` sous `~/.inception-secrets/`. [WordPress dans la grille](evaluation/IMG_0635.jpg)

**À quoi servent les deux comptes et le volume WordPress ?**

> `lecteur42` est l’abonné avec lequel je peux poster un commentaire. `gpelmard42` est l’administrateur, avec lequel je peux modifier les pages. Le volume `srcs_wordpress_data` conserve les fichiers du site et les médias. La base MariaDB stocke le contenu des pages et les comptes.

**Pourquoi PHP-FPM et où se trouve NGINX ?**

> PHP-FPM exécute le code PHP de WordPress. NGINX est dans son propre conteneur. Il reçoit les requêtes HTTPS, sert les fichiers statiques et passe les requêtes PHP à PHP-FPM par le réseau Docker.

## 10. Montrer le volume et la base MariaDB

Je montre le Dockerfile MariaDB et son conteneur avec `docker compose ps` depuis `srcs`. Dans le résultat de `inspect`, le `Mountpoint` du volume MariaDB doit être sous `/home/gpelmard42/data/`.

```bash
sudo docker compose ps
sudo docker volume ls
sudo docker volume inspect srcs_mariadb_data
```

Pour entrer dans MariaDB, je passe par le socket local du conteneur. J’ouvre la base `wordpress` et j’affiche ses tables.

```bash
cd ~/evaluation/srcs
sudo docker compose exec mariadb mariadb --protocol=socket wordpress
```

```sql
SHOW TABLES;
SELECT COUNT(*) AS posts FROM wp_posts;
EXIT;
```

**Comment te connectes-tu à MariaDB ?**

> Pour la démo, j’ouvre le client `mariadb` dans le conteneur et je me connecte par le socket local à la base `wordpress`. Avec `SHOW TABLES`, je montre que WordPress a créé ses tables. L’application se connecte par le réseau Docker avec le compte SQL `wordpress` et son mot de passe lu depuis un secret. [Volumes et MariaDB dans la grille](evaluation/IMG_0636.jpg)

**Comment MariaDB s’initialise au démarrage ?**

> Mon script prépare les requêtes qui créent la base et le compte SQL. Le serveur lit ces requêtes avec `--init-file` au démarrage. La commande `exec mariadbd` remplace le script par MariaDB, qui devient le processus principal du conteneur.

## 11. Redémarrer la VM et prouver la persistance

Dans la VM de répétition, j’affiche l’heure de démarrage avec `uptime -s`, puis je lance `sudo reboot`. La session SSH se coupe. Après le démarrage, je me reconnecte. Si j’utilise la redirection SSH de mon OVA, je relance `ssh -p 2222 gpelmard42@127.0.0.1` depuis le poste hôte et je rétablis le tunnel Firefox s’il s’est coupé.

```bash
cd ~/evaluation/srcs
uptime -s
sudo docker compose up -d
sudo docker compose ps
curl -fsSI --cacert "$HOME/.inception-tls/site.crt" https://gpelmard42.42.fr/
```

**À montrer.** `uptime -s` indique un nouveau démarrage. Sur `https://gpelmard42.42.fr/?page_id=2`, je recharge `Sample Page` et je montre que la phrase ajoutée est toujours visible. Les volumes ont conservé les données pendant le redémarrage de la VM. [Persistance dans la grille](evaluation/IMG_0636.jpg)

**Pourquoi ma modification est-elle encore là après le redémarrage ?**

> La modification de la page est enregistrée dans la base MariaDB, qui est stockée sur un volume Docker nommé. Les fichiers du site et les médias ont leur propre volume. Docker conserve ces volumes sur le disque de la VM, sous `/home/gpelmard42/data/`, puis les rattache aux conteneurs au démarrage.

**Quelle différence entre un volume nommé et un bind mount ?**

> Un volume nommé est géré par Docker et je le désigne dans Compose par son nom. Un bind mount expose un chemin précis de la machine hôte. Dans mon projet, les deux données persistantes utilisent des volumes nommés. Le répertoire de stockage de Docker se trouve sous `/home/gpelmard42/data/docker` dans la VM. Je peux montrer le chemin réel avec `docker volume inspect`.

## 12. Faire la modification demandée en direct

L’évaluateur choisit le service et la modification. Je repère les fichiers touchés, j’effectue la modification, je reconstruis le projet et je vérifie le nouveau comportement. [Modification en direct dans la grille](evaluation/IMG_0637.jpg)

### Changer le port interne de NGINX de 443 à 8080

Dans `srcs/requirements/nginx/conf/site.conf`, je règle `listen 8080 ssl;`. Dans `srcs/docker-compose.yml`, sous `nginx`, je règle la publication du port ainsi.

```yaml
ports:
  - "443:8080"
```

Dans cette ligne, `443` est le port de la VM utilisé par le navigateur et `8080` est le port d’écoute dans le conteneur. Le Dockerfile copie `site.conf` dans l’image lors de la construction. Depuis le clone, je relance `make` et je vérifie la publication, la configuration et le site.

```bash
cd ~/evaluation
git diff
make && make ps
(cd srcs && sudo docker compose exec -T nginx nginx -T 2>&1 | grep -F 'listen 8080 ssl;')
curl -fsSI --cacert "$HOME/.inception-tls/site.crt" https://gpelmard42.42.fr/
```

**À montrer.** `make ps` affiche `443->8080/tcp`, NGINX applique `listen 8080 ssl;` et le site répond `200 OK` à la même adresse HTTPS.

### Tester l’accès au site sur le port 8080 de la VM

Dans le clone de répétition, je garde `listen 8080 ssl;` et je remplace la publication dans le service NGINX par `"8080:8080"`. Je règle `WP_URL=https://gpelmard42.42.fr:8080` dans `srcs/.env` pour une installation avec des volumes neufs. Après `make`, je mets à jour `home` et `siteurl` dans la base WordPress existante pour que ses liens et sa connexion utilisent le nouveau port. [Adresses enregistrées par WordPress](https://developer.wordpress.org/advanced-administration/upgrade/migrating/)

```bash
cd ~/evaluation
make && make ps
cd srcs
site_url='https://gpelmard42.42.fr:8080'
sudo docker compose exec -T --user www-data wordpress \
  wp --path=/var/www/wordpress option update home "$site_url" &&
sudo docker compose exec -T --user www-data wordpress \
  wp --path=/var/www/wordpress option update siteurl "$site_url"
```

**À montrer.** `make ps` affiche `8080->8080/tcp` et le navigateur ouvre `https://gpelmard42.42.fr:8080/`. Le rendu utilise le port public `443` demandé par le sujet.

### Changer le port PHP-FPM de 9000 à 9001

Je modifie les trois endroits suivants dans le clone.

| Fichier | Réglage |
|---|---|
| `srcs/requirements/wordpress/conf/zz-inception.conf` | `listen` de PHP-FPM |
| `srcs/docker-compose.yml` | Le port testé par le contrôle de santé de WordPress |
| `srcs/requirements/nginx/conf/site.conf` | Le port dans `fastcgi_pass wordpress:9000` |

```bash
cd ~/evaluation
git diff
make
make ps
(cd srcs && sudo docker compose exec -T wordpress bash -c ': < /dev/tcp/127.0.0.1/9001')
curl -fsSI --cacert "$HOME/.inception-tls/site.crt" https://gpelmard42.42.fr/
```

**À montrer.** PHP-FPM accepte la connexion interne sur `9001` et le site répond toujours en HTTPS sur `443`. La tâche du jour J peut porter sur un autre service.

**Si on me demande de changer le port PHP-FPM, quels réglages dois-je modifier ?**

> Je change le port d’écoute de PHP-FPM, la cible `fastcgi_pass` dans NGINX et le port du contrôle de santé WordPress. Les trois doivent utiliser le même numéro. Je relance `make`, je vérifie le nouveau port dans le conteneur et je montre que le site fonctionne toujours en HTTPS.

### Changer le port interne de MariaDB de 3306 à 3307

Je change le réglage du serveur et les deux connexions qui en dépendent. L’adresse publique de WordPress est celle utilisée avant cet exercice. [Port MariaDB](https://mariadb.com/docs/server/server-management/variables-and-modes/server-system-variables#port) · [Port dans `DB_HOST`](https://developer.wordpress.org/reference/classes/wpdb/parse_db_host/)

| Fichier | Modification |
|---|---|
| `srcs/requirements/mariadb/conf/99-inception.cnf` | Ajouter `port = 3307` sous `[mariadbd]`. |
| `srcs/.env` | Mettre `DB_HOST=mariadb:3307` pour la connexion WordPress. |
| `srcs/docker-compose.yml` | Dans le `healthcheck` de MariaDB, ajouter `"--port=3307"` à la commande `mariadb-admin`. |

```bash
cd ~/evaluation
make && make ps
cd srcs
sudo docker compose exec -T mariadb mariadb --protocol=socket -e 'SELECT @@port;'
```

**À montrer.** MariaDB affiche `3307` et reste `healthy`. Je recharge une page WordPress dans le navigateur, par exemple `Sample Page`, pour prouver que WordPress peut encore utiliser sa base.

**Réponse à l’oral.**

> J’ai changé le port d’écoute de MariaDB, le port utilisé par son contrôle de santé et l’adresse que WordPress utilise pour joindre la base. Je montre le nouveau port avec `SELECT @@port`, puis j’ouvre le site pour vérifier que WordPress est toujours connecté à MariaDB.

## Journal de répétition

| Date | Étape | Résultat observé |
|---|---|---|
| 27 novembre 2026 | Valider le correctif MariaDB | MariaDB et WordPress ont démarré sur des volumes neufs. Les deux comptes WordPress ont été créés automatiquement. Le site principal a aussi répondu `200 OK` avec la correction. |
| 27 novembre 2026 | Mettre à jour le disque portable | Les scripts corrigés ont été copiés dans `Inception-sources`. L’OVA corrigé est présent dans `Inception-VM`. |
| 4 décembre 2026 | Importer et cloner | `inception_local 1` a démarré. Le clone `~/evaluation` contient le commit de répétition `6aaecad`. Compose valide la configuration. |
| 4 décembre 2026 | Préparer le démarrage à blanc | Docker contient encore les ressources héritées de l’OVA. L’instantané `avant nettoyage docker` est créé. |
| 4 décembre 2026 | Nettoyer Docker | La première tentative sans `sudo` a échoué avec `permission denied`. Dans le terminal `root`, la commande de la grille a ensuite affiché la suppression des images, dont `debian:12`, des volumes et des réseaux. |
| 4 décembre 2026 | Lancer `make` depuis `~/evaluation` | Compose a recréé les images en réutilisant des étapes du cache de construction, créé `srcs_inception` et les deux volumes `srcs_mariadb_data` et `srcs_wordpress_data`, puis démarré les trois services. MariaDB et WordPress étaient `Healthy` et NGINX `Started`. |
| 4 décembre 2026 | Essayer le site dans Firefox sur Fedora | HTTP et HTTPS affichent `Server Not Found`. L’entrée locale pour `gpelmard42.42.fr` est configurée dans Debian et elle est absente du `/etc/hosts` de Fedora. L’accès via le tunnel SSH de l’étape 6 reste à vérifier. |
| 4 décembre 2026 | Ouvrir WordPress dans Firefox | L’accueil `Inception 42` affiche l’article `Hello world!` et le lien `Sample Page`. La capture confirme que WordPress est installé et accessible dans le navigateur. Le protocole est masqué dans la barre d’adresse. |
| 4 décembre 2026 | Afficher les services et le réseau | Les trois conteneurs sont `Up` et NGINX publie `443->443/tcp` en IPv4 et en IPv6. Depuis `~/evaluation/srcs`, `sudo docker network ls` affiche `srcs_inception`, pilote `bridge`, portée `local`. |
| 4 décembre 2026 | Vérifier NGINX, HTTP et TLS | `docker compose ps nginx` affiche `443->443/tcp`. `curl` ne peut pas se connecter au port 80. OpenSSL négocie `TLSv1.3` et affiche `Verification: OK` pour `gpelmard42.42.fr` avec le certificat local. |
| 4 décembre 2026 | Vérifier WordPress et son volume | `docker compose ps` affiche `srcs-wordpress-1` en `healthy`. `docker volume ls` liste les deux volumes. `docker volume inspect srcs_wordpress_data` affiche le `Mountpoint` `/home/gpelmard42/data/docker/volumes/srcs_wordpress_data/_data`. |
| 6 décembre 2026 | Reprendre la répétition après une coupure SSH | La session s’est arrêtée avec `Connection reset by peer` après la vérification du volume. La reconnexion SSH a réussi. Depuis `~/evaluation`, `make ps` affiche MariaDB et WordPress `healthy` et NGINX actif sur le port 443. La prochaine étape est le commentaire WordPress avec `lecteur42`. |
| 6 décembre 2026 | Repérer les interfaces réseau de la VM | `ip -br addr` affiche `lo` à `127.0.0.1`, l’interface VirtualBox `enp0s3` à `10.0.2.15` et le pont `br-5c6f6f0644f3` à `172.18.0.1`. L’identifiant `5c6f6f0644f3` correspond à `srcs_inception` dans `docker network ls`. |
| 6 décembre 2026 | Se connecter avec le compte abonné et commenter | Le tableau de bord WordPress affiche `Howdy, lecteur42`. Sur l’article `Hello world!`, WordPress affiche ensuite le commentaire de `lecteur42` avec le message `Your comment is awaiting moderation`. |
| 6 décembre 2026 | Modifier une page avec le compte administrateur | Firefox affiche `Howdy, gpelmard42`. Après enregistrement, la phrase ajoutée à `Sample Page` est visible sur la page publique `https://gpelmard42.42.fr/?page_id=2`. Cette page servira au test de persistance. |
| 6 décembre 2026 | Vérifier MariaDB et son volume | Le `Mountpoint` est `/home/gpelmard42/data/docker/volumes/srcs_mariadb_data/_data`. La connexion locale à la base `wordpress` a réussi. `SHOW TABLES` affiche 12 tables et `SELECT COUNT(*) AS posts FROM wp_posts` renvoie 8 lignes dans `wp_posts`. |
| 6 décembre 2026 | Tester la persistance après redémarrage | Le journal VirtualBox confirme que `inception_local 1` a redémarré. Après le redémarrage, la phrase ajoutée à `Sample Page` est toujours visible à l’adresse publique. |
| 6 décembre 2026 | Essayer le bureau Debian dans la VM de répétition | L’écran de connexion graphique de Debian 13 apparaît dans la fenêtre VirtualBox de `inception_local 1`. Il reste à ouvrir Firefox ESR dans le bureau et à vérifier l’accès direct à WordPress. |
| 6 décembre 2026 | Essayer de changer le port interne de NGINX | La configuration affichée contient `listen 8080 ssl;`. Après relance, `make ps` affiche encore `443->443/tcp`. Il reste à publier `443:8080` dans Compose puis à vérifier le nouveau port et le site. |
| 7 décembre 2026 | Changer le port interne de MariaDB | Après reconstruction, MariaDB et WordPress sont `Healthy` et NGINX est `Started`. Depuis `~/evaluation/srcs`, `SELECT @@port;` renvoie `3307`. L’accès à une page WordPress reste à vérifier avec le nouveau port de la base. |

### Résultats à noter pendant la suite

- [x] Ressources Docker nettoyées dans la VM importée et `make` lancé depuis `~/evaluation`.
- [ ] Présentation orale « Activity overview » et vérification du README.
- [x] Site WordPress configuré affiché dans le navigateur.
- [x] Port 443 publié par NGINX et réseau `srcs_inception` présent.
- [x] Certificat local vérifié et port 80 inaccessible démontré.
- [ ] Trois Dockerfiles parcourus avec le correcteur.
- [x] TLS 1.3 démontré.
- [x] Conteneur et volume WordPress vérifiés.
- [x] Commentaire posté avec `lecteur42`.
- [x] Page modifiée avec `gpelmard42` et texte visible sur le site.
- [x] Volume MariaDB et contenu de la base vérifiés.
- [x] Page modifiée retrouvée après redémarrage de la VM.
- [ ] Modification en direct effectuée, reconstruite et vérifiée.

# Inception — mon carnet de projet

**Point de reprise.** Les sources et l’export de la VM sont sauvegardés. Les photos de la grille demandent un clone du dépôt de rendu, un démarrage Docker sur une instance vide, un test dans le navigateur, un redémarrage de la VM et une modification de configuration en direct. La copie actuelle lance un serveur MariaDB temporaire en arrière-plan. C’est le premier point à corriger pour respecter la consigne de la grille sur les scripts de démarrage.

Le carnet suit l’ordre dans lequel tu as travaillé, de la préparation de Fedora et de la VM aux tests du site et à la rédaction de la documentation. Il reprend les fichiers que tu as écrits, les commandes que tu as utilisées et les résultats qui t’ont permis de vérifier chaque étape. Le [sujet Inception version 5.3](en.subject.pdf) sert de référence pour les contraintes de la soutenance.

## 1. Préparer Fedora et Debian

Sur ton PC Fedora, tu as installé VirtualBox pour faire tourner Debian dans une **machine virtuelle**. VirtualBox avait besoin d’un module qui corresponde au noyau Fedora démarré. Tu as complété les paquets du nouveau noyau, redémarré dessus et vérifié que VirtualBox fonctionnait.

**Exemple de vérification sur Fedora.** `uname -r` affiche la version du noyau en cours d’utilisation. `VBoxManage --version` a renvoyé `7.2.22_RPMFUSIONr175245` une fois le problème résolu.

Dans VirtualBox, tu as installé **Debian 13** dans la VM `inception_local`. La fenêtre noire affiche le terminal de Debian. Tu as activé le dépôt `trixie-security`, puis appliqué les mises à jour et installé Docker et Compose depuis les paquets Debian.

| Commande dans Debian | À quoi elle sert |
|---|---|
| `cat /etc/os-release` | Affiche le nom et la version de la distribution. Dans la VM, tu as vu Debian 13, alias Trixie. |
| `sudo apt update` | Actualise la liste des paquets disponibles. Une ligne `trixie-security` dans la sortie montre qu’APT consulte aussi le dépôt de sécurité. |
| `sudo apt upgrade` | Applique les mises à jour disponibles aux paquets installés. |
| `sudo apt install docker.io docker-compose` | Installe les paquets qui fournissent Docker et Compose. `sudo` donne à la commande les droits d’administration. |
| `sudo docker version` | Affiche la version du client et celle du serveur. Dans ton test, les deux rubriques sont apparues, ce qui montrait que le client pouvait joindre le serveur Docker. |
| `docker compose version` | Affiche la version de Compose. |

**Repère pour la suite.** Fedora est le système du PC. Debian est le système de la VM. Docker tourne dans Debian et y lance les conteneurs.

## 2. Faire les premiers essais Docker

Avant de toucher au projet, tu as comparé la VM Debian 13 à un conteneur créé depuis l’image `debian:12`. Une **image** est un modèle contenant des fichiers et des réglages. Un **conteneur** est une instance lancée à partir de ce modèle.

```bash
sudo docker run --rm debian:12 cat /etc/os-release
uname -r
sudo docker run --rm debian:12 uname -r
```

`docker run` crée et lance un conteneur. Après le nom de l’image, `cat /etc/os-release` ou `uname -r` désigne la commande à exécuter dedans. `--rm` supprime le conteneur à la fin et l’image reste disponible. `uname -r` affiche le noyau actif.

**Résultat observé.** Le conteneur indiquait Debian 12 et la VM Debian 13. Les deux commandes `uname -r` affichaient `6.12.118+deb13-amd64`. Le conteneur utilise les fichiers Debian 12 de son image et partage le noyau Linux de la VM. `sudo docker image ls` listait encore l’image, tandis que `sudo docker ps -a` ne listait plus le conteneur temporaire. Ici, `-a` inclut aussi les conteneurs arrêtés.

Dans `~/atelier-docker`, tu as ensuite écrit un `Dockerfile`. `FROM debian:12` fixe la base. `RUN echo "Bonjour Inception" > /message.txt` écrit le fichier **pendant la construction** et `CMD` choisit la commande par défaut **au démarrage**.

```bash
cd ~/atelier-docker
sudo docker build -t atelier-debian:2 .
sudo docker run --rm atelier-debian:2 cat /message.txt
```

`-t` donne le nom et le tag de l’image. Le **`.`** indique que le dossier courant fournit les fichiers à Docker. En lisant `/message.txt` dans un nouveau conteneur, tu as vérifié que le fichier créé par `RUN` faisait déjà partie de l’image.

## 3. Construire le premier service du projet, NGINX

Tu as créé `~/Inception/srcs/requirements/nginx/Dockerfile` dans la VM. NGINX est le **serveur web** qui recevra les demandes et renverra les réponses. Ta première image installait le paquet NGINX sur Debian 12.

```dockerfile
FROM debian:12
RUN apt-get update && apt-get install -y nginx
CMD ["nginx", "-g", "daemon off;"]
```

`RUN` exécute la commande pendant le *build*. `apt-get update` récupère la liste des paquets. `&&` lance l’installation seulement après la réussite de la mise à jour. `-y` répond oui à la confirmation. Dans le `CMD`, `-g 'daemon off;'` garde le processus principal NGINX au premier plan dans le conteneur.

Dans `srcs/docker-compose.yml`, tu as déclaré le service `nginx`. `build: ./requirements/nginx` indique où trouver sa recette et `image: nginx:inception` donne le nom et le tag de l’image construite.

```bash
cd ~/Inception/srcs
sudo docker compose build nginx
sudo docker compose up -d nginx
sudo docker compose ps -a
sudo docker compose exec nginx nginx -t
```

- `build nginx` fabrique l’image. `up -d nginx` lance le conteneur du service et te rend la main. Dans ton essai sans `-d`, Compose restait attaché au terminal. **Ctrl+C** a demandé l’arrêt des conteneurs de ce lancement.
- `ps -a` affiche l’état des conteneurs du projet et leurs ports publiés.
- `exec nginx nginx -t` exécute une commande dans un conteneur déjà démarré. Le premier `nginx` désigne le service. Le second désigne le programme. `-t` lui demande de vérifier la configuration. Ton test a affiché `test is successful`.

## 4. Faire répondre NGINX en HTTP

NGINX attendait des connexions sur le port **80 du conteneur**. Tu as utilisé deux commandes pour comprendre la différence entre **écouter** dans le conteneur et **publier** un port sur la VM.

```bash
sudo docker compose exec nginx ss -ltn
sudo docker compose port nginx 80
```

`ss -ltn` affiche les ports TCP en écoute. `-l` sélectionne l’écoute, `-t` sélectionne TCP et `-n` affiche les adresses et les ports sous forme numérique. `docker compose port` affiche le port publié sur la VM pour un port donné du conteneur. Tu voyais le port 80 avec `ss` avant d’avoir une redirection avec Compose.

Tu as ajouté `"127.0.0.1:8080:80"` sous `ports:` et relancé le service. Le premier nombre de port est celui de la VM. Le dernier est celui du conteneur. `127.0.0.1` désigne la machine sur laquelle s’exécute `curl`, donc **Debian** pour ce test.

```bash
curl -I http://127.0.0.1:8080/
curl -I https://127.0.0.1:8080/
```

**Résultat observé à cette étape.** La première commande a reçu `200 OK`. `-I` demande les en-têtes de la réponse, dont cette ligne. La seconde a affiché `wrong version number`, parce que `https://` demande d’établir une connexion TLS, alors que le NGINX de cet essai attendait du HTTP sur le port 80. Tu as ensuite remplacé cette redirection temporaire par `"443:443"`.

## 5. Passer de HTTP à HTTPS

### Créer le certificat et la clé dans Debian

Tu as installé `curl` dans la VM avec APT et utilisé OpenSSL pour fabriquer un **certificat autosigné**. Il porte le nom `gpelmard42.42.fr` et sera présenté par NGINX pendant la connexion TLS. La clé privée correspondante sert au serveur à prouver qu’il possède la clé liée à ce certificat.

```bash
mkdir -p -m 700 ~/.inception-tls
cd ~/.inception-tls
openssl req -x509 -newkey rsa:2048 -noenc -days 365 \
  -keyout site.key -out site.crt \
  -subj "/CN=gpelmard42.42.fr" \
  -addext "subjectAltName=DNS:gpelmard42.42.fr"
ls -l site.crt site.key
```

- `mkdir -p` crée aussi les dossiers parents manquants. `-m 700` réserve l’accès à ce nouveau dossier à son propriétaire. Le point initial rend `.inception-tls` caché dans la liste par défaut.
- `req -x509` produit le certificat autosigné. `-newkey rsa:2048` crée la clé RSA. `-noenc` l’enregistre sans phrase de passe pour que NGINX puisse la lire au démarrage. `-days 365` fixe la durée de validité.
- `-keyout` nomme le fichier de la clé et `-out` celui du certificat. `-subj` renseigne son sujet et `-addext` ajoute le nom DNS utilisé pour vérifier l’identité du site.
- Les `\` permettent d’écrire la commande sur plusieurs lignes. `ls -l` t’a permis de voir les deux fichiers et les permissions de la clé privée. Relancer OpenSSL ici avec les mêmes noms remplacerait les fichiers.

### Donner accès aux fichiers et configurer NGINX

Dans `docker-compose.yml`, le bloc `secrets:` tout à gauche déclare le fichier de chaque secret. Sous `nginx`, le deuxième bloc `secrets:` choisit lesquels monter dans ce conteneur. Par exemple, `nginx_cert` pointe vers `../../.inception-tls/site.crt` depuis `srcs`. Les deux `..` remontent vers `Inception`, puis `~`. Dans le conteneur, NGINX lit `/run/secrets/nginx_cert`. La clé suit le même principe avec `nginx_key`.

Pour examiner l’indentation, tu as utilisé `cat -n -A docker-compose.yml`. `-n` numérote les lignes et `-A` montre notamment les tabulations et les fins de ligne. `sudo docker compose config -q` valide le YAML. `-q` garde la sortie silencieuse en cas de succès. Une fois le conteneur relancé, `sudo docker compose exec nginx ls /run/secrets` t’a montré les deux fichiers montés.

Tu as écrit ce serveur de test dans `srcs/requirements/nginx/conf/site.conf`.

```nginx
server {
    listen 443 ssl;
    server_name gpelmard42.42.fr;
    ssl_certificate /run/secrets/nginx_cert;
    ssl_certificate_key /run/secrets/nginx_key;
    ssl_protocols TLSv1.2 TLSv1.3;
    return 200 "NGINX HTTPS OK";
}
```

`listen 443 ssl` active HTTPS sur le port 443 du conteneur. `server_name` donne le nom associé à cette configuration. Les deux lignes `ssl_certificate` et `ssl_certificate_key` pointent vers les fichiers montés. `ssl_protocols` indique les versions TLS autorisées. `return 200` renvoie un code de réussite et ton message de test.

Tu as ajouté `COPY conf/site.conf /etc/nginx/sites-available/default` dans le `Dockerfile`, avant `CMD`. `COPY` place le fichier dans l’image à l’endroit où NGINX le charge. Tu as reconstruit l’image, mis `"443:443"` dans Compose et relancé le service. `sudo docker compose port nginx 443` permet de relire le branchement publié.

### Prouver que HTTPS fonctionne dans la VM

```bash
curl -I --cacert ~/.inception-tls/site.crt \
  --resolve gpelmard42.42.fr:443:127.0.0.1 \
  https://gpelmard42.42.fr/
```

- `--resolve nom:port:IP` donne l’adresse à joindre à `curl` pour cette commande. Ici, le nom du site sur le port 443 mène à `127.0.0.1`, l’adresse locale de la VM.
- `--cacert` donne le certificat local que `curl` utilise comme référence de confiance. L’URL fournit le nom que `curl` doit retrouver sur le certificat présenté par NGINX.
- `-I` affiche les en-têtes. Sans ce drapeau, tu as vu le message `NGINX HTTPS OK`. Avec `-v`, la ligne `SSL connection using` a montré TLS 1.3. En ajoutant `--tls-max 1.2`, tu as obtenu une réponse en TLS 1.2.

**Exemples de diagnostic tirés de tes essais.**

| Message | Où chercher |
|---|---|
| `Could not resolve host` | Debian n’a pas trouvé l’adresse du nom demandé. `--resolve` t’a permis de fournir celle de la VM pour le test. |
| `Could not connect to server` sur `8080` | La connexion bloque au port. Tu avais déjà déplacé la publication sur `443`. |
| `self-signed certificate` | NGINX a présenté son certificat. `curl` a besoin d’une référence de confiance pour ce certificat autosigné. |
| `no alternative certificate subject name matches` | Tu avais écrit `127.0.0.1` dans l’URL. Le certificat portait `gpelmard42.42.fr`. |
| `no protocols available` | En limitant le client à TLS 1.1, ton `curl` a échoué côté client avant la requête HTTP. Les deux connexions réussies démontrent l’usage de TLS 1.2 et TLS 1.3. |

## 6. Créer le réseau Docker du projet

Tu as déclaré `inception` sous `networks:` à la racine de Compose avec `driver: bridge`. Ce type de réseau permet à plusieurs conteneurs présents dans la VM de se joindre. Sous `nginx`, tu as aussi ajouté `networks:` avec `- inception` pour y connecter le service.

```bash
sudo docker compose config -q
sudo docker compose up -d nginx
sudo docker network inspect srcs_inception
```

**Résultat observé.** Compose a créé `srcs_inception`. `srcs` est le nom de projet dérivé du dossier qui contient ton fichier Compose. La rubrique `Containers` de `network inspect` montrait `srcs-nginx-1` avec l’adresse `172.19.0.2`. Tu as relancé la commande `curl` précédente et retrouvé `200 OK` après le changement de réseau.

## 7. Construire l’image MariaDB et vérifier son contenu

MariaDB stockera les données de WordPress, par exemple ses articles et ses commentaires. Tu as créé le dossier du nouveau service et repris le principe du Dockerfile de NGINX.

```bash
cd ~/Inception/srcs
mkdir -p requirements/mariadb
nano requirements/mariadb/Dockerfile
```

Dans Nano, **Ctrl+O**, puis **Entrée**, sauvegarde. **Ctrl+X** quitte. Au départ, ton Dockerfile contenait `FROM debian:12` puis `RUN apt-get update && apt-get install -y mariadb-server`. Le script d’installation du paquet crée le compte système Linux `mysql` s’il manque.

Sous `services:` dans `docker-compose.yml`, tu as ajouté `mariadb`, avec `build: ./requirements/mariadb`, `image: mariadb:inception` et le réseau `inception`. Comme pour NGINX, `build` indique où trouver le Dockerfile, `image` nomme le résultat et `networks` connecte le futur conteneur au réseau choisi.

```bash
sudo docker compose build mariadb
sudo docker run --rm mariadb:inception mariadbd --version
```

**Résultat observé.** La construction a terminé et `mariadbd --version` a affiché `10.11.19-MariaDB-0+deb12u1`. Tu as ainsi vérifié que le programme du serveur est présent dans l’image.

## 8. Passer par SSH pour travailler depuis Fedora

Pour pouvoir coller les commandes dans ton terminal Fedora, tu as installé un serveur SSH **dans Debian**. `systemctl is-active ssh` a affiché `inactive` au premier essai, puis `active` après l’installation.

```bash
sudo apt install openssh-server
systemctl is-active ssh
```

Dans les réglages **Réseau → Adaptateur 1 → Redirection de ports** de VirtualBox, tu as ajouté la règle `ssh-debian` en TCP. Elle relie `127.0.0.1:2222` sur Fedora au port `22` de Debian. Dans cette règle, **hôte** désigne Fedora et **invité** désigne Debian.

```bash
ssh -p 2222 gpelmard42@127.0.0.1
```

Cette commande part de **Fedora**. `-p 2222` sélectionne le port local que VirtualBox redirige. `gpelmard42` est ton compte dans Debian. Quand tu vois `gpelmard42@Inception`, les commandes partent dans la VM et tu peux les coller avec **Ctrl+Maj+V** depuis le terminal Fedora. SSH sert ici à administrer la VM pendant le développement.

## 9. Démarrer MariaDB et envoyer la première requête SQL

Dans le Dockerfile de MariaDB, tu as ajouté deux instructions après l’installation.

```dockerfile
RUN install -d -o mysql -g mysql /run/mysqld
CMD ["mariadbd", "--user=mysql"]
```

`install -d` crée le dossier pour les connexions locales. `-o mysql` fixe son propriétaire et `-g mysql` fixe son groupe. Au démarrage, le `CMD` lance le serveur `mariadbd` avec le compte Linux `mysql`. Le futur compte SQL de WordPress aura ses propres droits dans la base.

```bash
cd ~/Inception/srcs
sudo docker compose up -d --build mariadb
sudo docker compose exec mariadb mariadb -e "SELECT VERSION();"
```

Dans la première commande, `--build` reconstruit l’image et le `mariadb` final cible ce service. `up -d` démarre son conteneur et te rend la main. Dans la seconde, le premier `mariadb` désigne le service et le second lance le **client** MariaDB. `-e` lui fait envoyer la requête SQL entre guillemets.

**Résultat observé.** `srcs-mariadb-1 Started` a confirmé le lancement du conteneur. Puis le tableau de réponse à `SELECT VERSION();` a affiché `10.11.19-MariaDB-0+deb12u1`, ce qui confirme que le **serveur répond dans son conteneur**. Si le démarrage échoue, `sudo docker compose logs mariadb` affiche les messages du serveur.

## 10. Repérer le dossier de données de MariaDB

Avant d’ajouter un volume, tu as demandé à MariaDB où il stocke ses fichiers. `@@datadir` est un réglage du serveur et `SELECT` en lit la valeur.

```bash
sudo docker compose exec mariadb mariadb -e "SELECT @@datadir;"
```

**Résultat observé.** MariaDB a répondu `/var/lib/mysql/`. Ce chemin désigne le dossier **dans le conteneur**. C’est à cet emplacement que MariaDB devra retrouver ses données après la recréation du conteneur.

Tu as ensuite vérifié si Docker avait déjà rattaché un stockage à ce conteneur.

```bash
sudo docker inspect --format '{{json .Mounts}}' srcs-mariadb-1
```

`docker inspect` affiche les détails d’un objet Docker, ici le conteneur `srcs-mariadb-1`. `--format` limite la sortie aux montages et `json` présente le résultat sous forme de liste.

**Résultat observé.** `[]` est une liste vide. Les données écrites par MariaDB sont actuellement dans les fichiers propres à ce conteneur. Si tu supprimes le conteneur, Docker supprime aussi ces fichiers. Un volume nommé donnera aux données un emplacement qui pourra être réutilisé par un nouveau conteneur.

## 11. Repérer le dossier de stockage de Docker dans Debian

Tu as demandé à Docker où il range les données qu’il gère dans la VM.

```bash
sudo docker info --format '{{.DockerRootDir}}'
```

`docker info` interroge le serveur Docker. `--format` limite la sortie au champ `DockerRootDir`, le chemin du dossier de stockage de Docker dans Debian.

**Résultat observé.** Docker a répondu `/var/lib/docker`. Ce chemin est côté Debian. `/var/lib/mysql/`, obtenu avec la requête SQL, est le chemin que MariaDB voit dans son conteneur. Pour respecter l’emplacement prévu par le sujet, on prépare un nouveau dossier de stockage Docker sous `/home/gpelmard42/data` dans cette VM.

Tu as créé le dossier de destination dans Debian avec cette commande.

```bash
sudo mkdir -p -m 700 /home/gpelmard42/data/docker
```

`-p` crée le dossier parent `data` s’il manque. `-m 700` limite l’accès au nouveau dossier `docker` à son propriétaire, ici `root` parce que la commande est lancée avec `sudo`. Tu as retrouvé la main sans erreur. Ce dossier servira de destination lorsque le stockage de Docker aura été migré.

Avant d’ajouter le réglage `data-root`, tu as vérifié si Docker avait déjà un fichier de configuration dans Debian.

```bash
sudo ls -l /etc/docker/daemon.json
```

**Résultat observé.** `No such file or directory` signifie que le fichier est absent. Il faudra le créer pour indiquer le chemin choisi. Pour préparer la copie, on commence par arrêter proprement les services qui écrivent dans le stockage actuel.

Depuis `~/Inception/srcs`, tu as arrêté les services de ton projet.

```bash
sudo docker compose stop
```

`stop` arrête les programmes des conteneurs et conserve les conteneurs avec leurs fichiers. La sortie a affiché `Stopped` pour `srcs-mariadb-1` et `srcs-nginx-1`.

Tu as ensuite arrêté le moteur Docker et le point de connexion local qui peut le relancer à la demande.

```bash
sudo systemctl stop docker.socket docker.service
systemctl is-active docker.socket docker.service
```

`systemctl stop` demande à Debian d’arrêter les deux unités. `is-active` vérifie leur état. Tu as obtenu deux lignes `inactive`, une pour `docker.socket` et une pour `docker.service`.

Tu as copié le stockage de Docker vers le dossier créé dans ton dossier `data`.

```bash
sudo cp -a /var/lib/docker/. /home/gpelmard42/data/docker/
```

`cp -a` copie aussi les sous-dossiers et préserve notamment les permissions et les propriétaires. Le `/.` désigne le contenu de `/var/lib/docker`, y compris les éléments cachés. Ta commande a rendu la main sans erreur. Tu disposes de deux exemplaires du stockage pour la migration.

Tu as préparé le dossier de configuration et ouvert le fichier avec les droits d’administration.

```bash
sudo mkdir -p /etc/docker
sudo nano /etc/docker/daemon.json
```

Tu as utilisé `sudo cat /etc/docker/daemon.json` pour relire le fichier enregistré. Il affichait `"data-root": "/home/gpelmard42/data/docker"`, entre accolades. `data-root` indique quel dossier le moteur Docker utilisera pour les données qu’il gère, dont les volumes.

La commande de validation à utiliser est la suivante.

```bash
sudo dockerd --validate --config-file=/etc/docker/daemon.json
```

`dockerd` est le programme du moteur Docker. `--validate` lui demande de vérifier le fichier et `--config-file` précise le chemin. **Résultat observé.** Docker a affiché `configuration OK`.

Tu as redémarré le moteur Docker et vérifié le dossier qu’il utilisait effectivement.

```bash
sudo systemctl start docker.socket docker.service
sudo docker info --format '{{.DockerRootDir}}'
```

`systemctl start` démarre le point de connexion local et le moteur. **Résultat observé.** `docker info` a affiché `/home/gpelmard42/data/docker`. Cela confirme que le réglage `data-root` est appliqué dans la VM.

Depuis `~/Inception/srcs`, tu as redémarré les conteneurs déjà présents dans le stockage copié.

```bash
sudo docker compose start
```

`start` démarre les conteneurs existants du projet. Compose a affiché `Started` pour `srcs-nginx-1` et `srcs-mariadb-1`.

**Résultats observés après la migration.** Le test `curl` de l’étape 5 a reçu `HTTP/1.1 200 OK` et `SELECT VERSION();` a renvoyé `10.11.19-MariaDB-0+deb12u1`.

## 12. Déclarer le premier volume nommé pour MariaDB

Tu as ajouté une déclaration globale dans `docker-compose.yml`, au même niveau que `networks:`.

```yaml
volumes:
  mariadb_data: {}
```

`mariadb_data` est le nom choisi pour le volume. Les accolades vides demandent les réglages par défaut de Docker. Sous le service `mariadb`, tu as ajouté son point de montage.

```yaml
    volumes:
      - mariadb_data:/var/lib/mysql
```

Avant les deux-points se trouve le **nom du volume**. Après se trouve le **chemin dans le conteneur** que tu as identifié avec `SELECT @@datadir;`. Docker gérera les fichiers du volume dans son dossier de stockage situé sous `/home/gpelmard42/data` dans la VM.

**Résultat observé.** `sudo docker compose config -q` a rendu la main sans erreur. Tu as ensuite appliqué le montage avec cette commande.

```bash
sudo docker compose up -d mariadb
```

`up -d mariadb` applique le réglage au seul service MariaDB en utilisant l’image déjà construite. Docker a affiché `Volume "srcs_mariadb_data" Created`, puis `srcs-mariadb-1 Started`. `srcs_` est le préfixe du projet.

Tu as ensuite demandé à Docker de montrer les détails du volume.

```bash
sudo docker volume inspect srcs_mariadb_data
```

**Résultat observé.** `Driver` vaut `local` et `Mountpoint` vaut `/home/gpelmard42/data/docker/volumes/srcs_mariadb_data/_data`. C’est le chemin **dans Debian**. Le montage déclaré dans Compose donne à MariaDB accès aux mêmes fichiers via `/var/lib/mysql` **dans le conteneur**.

### Préparer le test de persistance

Tu as créé une base de test pour avoir une donnée à retrouver après la recréation du conteneur.

```bash
sudo docker compose exec mariadb mariadb -e \
  "CREATE DATABASE IF NOT EXISTS inception_persistance; SHOW DATABASES;"
```

`CREATE DATABASE` crée une base de données. `IF NOT EXISTS` permet de relancer la commande si la base existe déjà. `SHOW DATABASES` affiche la liste des bases. **Résultat observé.** `inception_persistance` apparaît dans la liste avant la recréation du conteneur.

Tu as ensuite recréé le conteneur et relu la liste des bases.

```bash
sudo docker compose up -d --force-recreate mariadb
sudo docker compose exec mariadb mariadb -e "SHOW DATABASES;"
```

`--force-recreate` remplace le conteneur même si sa configuration est identique. Compose rattache le même volume nommé au nouveau conteneur. **Résultat observé.** Après `Started`, `inception_persistance` apparaissait toujours dans la liste. Cela valide la persistance des données de MariaDB lors d’une recréation du conteneur.

## 13. Vérifier l’écoute et l’accès réseau de MariaDB

Les requêtes précédentes ont été exécutées depuis le conteneur MariaDB. WordPress tournera dans un autre conteneur et enverra ses requêtes sur le réseau Docker. Tu as vérifié l’adresse et le port configurés sur le serveur.

```bash
sudo docker compose exec mariadb mariadb -e "SELECT @@bind_address, @@port;"
```

`SELECT` lit deux réglages. `@@bind_address` indique l’adresse d’écoute et `@@port` le port TCP. **Résultat observé.** MariaDB a répondu `127.0.0.1` et `3306`. Ici, `127.0.0.1` désigne le conteneur MariaDB lui-même. Pour que la connexion puisse arriver depuis un autre conteneur, le serveur devra aussi écouter sur son interface du réseau Docker.

Pour préparer le réglage, tu as créé un fichier de configuration propre au projet depuis `~/Inception/srcs`.

```bash
mkdir -p requirements/mariadb/conf
nano requirements/mariadb/conf/99-inception.cnf
```

```ini
[mariadbd]
bind-address = 0.0.0.0
```

`[mariadbd]` adresse le réglage au serveur. `0.0.0.0` indique qu’il doit écouter sur toutes les interfaces IPv4 du conteneur. Le réseau Docker permet aux services de se joindre. La publication d’un port sur Debian se configure dans Compose.

Tu as ajouté cette instruction dans `requirements/mariadb/Dockerfile`, avant `CMD`.

```dockerfile
COPY conf/99-inception.cnf /etc/mysql/mariadb.conf.d/99-inception.cnf
```

Le premier chemin est relatif au dossier de construction `requirements/mariadb`. Le second place le fichier dans le dossier de configuration lu par MariaDB dans l’image. Le préfixe `99-` place ce fichier après les réglages fournis par Debian.

Tu as relancé `sudo docker compose up -d --build mariadb`. La construction a affiché la ligne `COPY` et le conteneur a affiché `Started`.

**Résultat observé après le redémarrage.** En rejouant `SELECT @@bind_address, @@port;`, tu as obtenu `0.0.0.0` et `3306`. MariaDB a chargé son nouveau réglage d’écoute IPv4 dans le conteneur. Le port reste `3306`.

Tu as ensuite lancé un client MariaDB dans un autre conteneur, comme le fera le futur service WordPress.

```bash
sudo docker run --rm --network srcs_inception mariadb:inception \
  mariadb --host=mariadb --port=3306 --user=wordpress -e "SELECT 1;"
```

`--network` connecte le conteneur de test au réseau du projet. `--rm` le supprime à la fin. Après le nom de l’image, `mariadb` lance le client. `--host=mariadb` vise le service par son nom sur le réseau Docker, `--port=3306` donne le port TCP et `--user=wordpress` sélectionne le futur compte SQL.

**Résultat observé.** Le client a reçu un paquet d’erreur avant la fin de l’établissement de TLS. Le code `1130` et le message `Host … is not allowed to connect to this MariaDB server` montrent que le serveur répond sur le réseau et refuse cet hôte. La requête `SELECT 1;` reste à tester avec le compte SQL de WordPress une fois qu’il aura été créé.

## 14. Préparer les paramètres de WordPress dans `.env`

Depuis ta session SSH, tu es revenu dans le dossier qui contient `docker-compose.yml` et tu as ouvert `.env`.

```bash
cd ~/Inception/srcs
nano .env
```

Ces trois paramètres décrivent la future connexion de WordPress à MariaDB.

```dotenv
DB_NAME=wordpress
DB_USER=wordpress
DB_HOST=mariadb
```

`DB_NAME` désigne la base à créer et `DB_USER` le compte SQL qui l’utilisera. `DB_HOST` donne le nom du service sur le réseau Docker, comme `--host=mariadb` dans ton test. On utilisera ces paramètres dans Compose. Le mot de passe sera fourni dans un fichier secret en dehors du dépôt.

### Générer le mot de passe du compte SQL

Dans ta session SSH, tu as créé un dossier dédié dans ton dossier personnel Debian et généré le mot de passe.

```bash
mkdir -p -m 700 ~/.inception-secrets
(umask 077; set -C; openssl rand -hex 24 > ~/.inception-secrets/db_password)
```

`openssl rand -hex 24` transforme 24 octets aléatoires en 48 caractères hexadécimaux et `>` les écrit dans le fichier. `umask 077` réserve l’accès au nouveau fichier à son propriétaire. `set -C` protège un fichier déjà présent contre l’écrasement par `>`. Les parenthèses limitent ces réglages à la commande de génération.

Tu as vérifié les permissions du fichier sans afficher sa valeur.

```bash
ls -l ~/.inception-secrets/db_password
```

**Résultat observé.** La ligne commence par `-rw-------`. Le propriétaire `gpelmard42` peut lire et modifier le fichier. Le groupe et les autres utilisateurs n’y ont aucun droit.

### Déclarer le fichier secret dans Compose

Sous le service `mariadb`, tu as indiqué qu’il doit recevoir le secret `db_password`.

```yaml
    secrets:
      - db_password
```

Dans le bloc global `secrets:`, tu as ajouté cette entrée au même niveau que `nginx_cert` et `nginx_key`.

```yaml
  db_password:
    file: ../../.inception-secrets/db_password
```

Le chemin `file` part du dossier `srcs`. Les deux `..` remontent à ton dossier personnel Debian. Quand Compose appliquera cette configuration, le fichier sera accessible à MariaDB sous `/run/secrets/db_password`.

**Résultat observé.** Après avoir sauvegardé le fichier, `sudo docker compose config -q` a rendu la main sans erreur. Tu as appliqué le montage au conteneur MariaDB et vérifié le fichier.

```bash
sudo docker compose up -d mariadb
sudo docker compose exec mariadb ls -l /run/secrets/db_password
```

`up -d mariadb` applique le montage et démarre le service. `ls -l` a affiché `/run/secrets/db_password` avec les permissions `-rw-------`. Le fichier est visible dans le conteneur et la commande a affiché uniquement ses informations, dont le chemin et les droits.

### Transmettre les variables de `.env` à MariaDB

Sous `mariadb` dans `docker-compose.yml`, tu as ajouté ce bloc.

```yaml
    environment:
      DB_NAME: "${DB_NAME:?DB_NAME manquant}"
      DB_USER: "${DB_USER:?DB_USER manquant}"
```

`environment` donne les noms des variables que le conteneur recevra. Les expressions `${...}` permettent à Compose de récupérer leurs valeurs, ici depuis `.env`. `:?` signale une erreur si la valeur attendue manque ou est vide. Le mot de passe reste fourni par le fichier monté dans `/run/secrets`.

`sudo docker compose config -q` a validé la configuration. Tu as appliqué la modification et vérifié les valeurs reçues.

```bash
sudo docker compose up -d mariadb
sudo docker compose exec mariadb printenv DB_NAME DB_USER
```

`printenv` affiche les valeurs demandées dans l’ordre. **Résultat observé.** Le conteneur a affiché `wordpress` deux fois. La première valeur est le nom de la base, la seconde celui du compte SQL que le script d’initialisation créera.

## 15. Préparer le script d’initialisation de MariaDB

Depuis `~/Inception/srcs`, tu as créé un dossier `tools` pour le script qui préparera la base et le compte SQL.

```bash
mkdir -p requirements/mariadb/tools
nano requirements/mariadb/tools/init.sh
```

Le premier bloc vérifie les paramètres et lit le secret dans le conteneur.

```sh
#!/bin/sh
set -eu

: "${DB_NAME:?DB_NAME manquant}"
: "${DB_USER:?DB_USER manquant}"

db_password=$(cat /run/secrets/db_password)
: "${db_password:?Fichier db_password vide}"
```

- `#!/bin/sh` choisit l’interpréteur du script. `set -eu` demande au shell de s’arrêter en cas d’échec d’une de ces commandes ou d’utilisation d’une variable non définie.
- `:` est une commande sans effet par elle-même. `${VAR:?message}` vérifie que la variable existe et contient une valeur.
- `$(cat /run/secrets/db_password)` lit le fichier secret dans une variable. La dernière ligne vérifie que le contenu lu est présent.

```bash
sh -n requirements/mariadb/tools/init.sh
```

`sh -n` vérifie la syntaxe du script sans l’exécuter. **Résultat observé.** La commande a rendu la main sans message. Tu as ensuite testé la lecture effective du fichier et des variables dans le conteneur.

```bash
sudo docker compose exec -T mariadb sh -s < requirements/mariadb/tools/init.sh && echo "Paramètres lus"
```

`<` transmet le contenu du fichier à la commande. `sh -s` exécute ce contenu dans le conteneur, où se trouvent les variables et le secret monté. `-T` désactive le pseudo-terminal pour cette lecture et `&&` affiche le message uniquement en cas de succès. **Résultat observé.** Le terminal a affiché `Paramètres lus`.

### Vérifier le format des paramètres avant SQL

Tu as ajouté ce bloc à `requirements/mariadb/tools/init.sh` après la lecture des paramètres.

```sh
export LC_ALL=C

case "$DB_NAME$DB_USER" in
    *[!a-zA-Z0-9_]*)
        echo "DB_NAME et DB_USER doivent contenir uniquement des lettres, des chiffres ou _." >&2
        exit 1
        ;;
esac

case "$db_password" in
    *[!0-9a-f]*)
        echo "Le mot de passe doit être au format hexadécimal." >&2
        exit 1
        ;;
esac
```

`LC_ALL=C` fixe les règles de comparaison pour les plages de caractères. `case` cherche un motif. Avec `*[!…]*`, le motif correspond dès qu’un caractère sort de la liste autorisée. Les noms acceptent les lettres ASCII, les chiffres et `_`. Le secret est vérifié selon le format produit par `openssl rand -hex`. `>&2` envoie le message sur la sortie d’erreur et `exit 1` signale l’échec. `;;` termine le cas et `esac` ferme le bloc.

**Résultat observé.** Après avoir rejoué le test `docker compose exec -T mariadb sh -s`, tu as obtenu à nouveau `Paramètres lus`. Les valeurs actuelles passent les vérifications.

### Créer la base WordPress

Tu as ajouté ce bloc après les vérifications de format dans `requirements/mariadb/tools/init.sh`.

```sh
mariadb --protocol=socket <<SQL
CREATE DATABASE IF NOT EXISTS \`${DB_NAME}\` CHARACTER SET utf8mb4;
SQL
```

`--protocol=socket` utilise la connexion locale au serveur depuis son conteneur. `<<SQL` transmet les instructions au client jusqu’à la ligne `SQL`. Le shell remplace `${DB_NAME}` par `wordpress` et transmet les accents graves échappés à MariaDB. `IF NOT EXISTS` permet de rejouer le script avec une base déjà présente. `utf8mb4` permet de stocker du texte Unicode.

```bash
sudo docker compose exec -T mariadb sh -s < requirements/mariadb/tools/init.sh
sudo docker compose exec mariadb mariadb -e "SHOW DATABASES;"
```

**Résultat observé.** `wordpress` apparaît dans la liste des bases après l’exécution du script sur le serveur en cours de fonctionnement.

### Créer le compte SQL de WordPress

Tu as ajouté ces instructions dans le même bloc `<<SQL`, après `CREATE DATABASE`.

```sql
CREATE USER IF NOT EXISTS '${DB_USER}'@'%' IDENTIFIED BY '${db_password}';
ALTER USER '${DB_USER}'@'%' IDENTIFIED BY '${db_password}';
```

`CREATE USER` crée le compte s’il manque. La partie après `@` décrit l’hôte d’où vient la connexion. `%` accepte plusieurs origines, ce qui permet au futur conteneur WordPress d’utiliser le compte sur le réseau Docker. `ALTER USER` applique le mot de passe lu dans le fichier secret si le compte existait déjà. Le shell transmet ces instructions au client MariaDB via le bloc `<<SQL`.

Tu as rejoué le script, puis demandé à MariaDB les colonnes `User` et `Host` pour ce compte.

```bash
sudo docker compose exec -T mariadb sh -s < requirements/mariadb/tools/init.sh
sudo docker compose exec mariadb mariadb -e "SELECT User, Host FROM mysql.user WHERE User = 'wordpress';"
```

**Résultat observé.** La liste des comptes contient `wordpress` avec `%` dans la colonne `Host`.

### Donner au compte des droits sur la base WordPress

Juste avant `mariadb --protocol=socket <<SQL`, tu as ajouté la ligne suivante.

```sh
db_grant_name=$(printf '%s\n' "$DB_NAME" | sed 's/_/\\_/g')
```

Dans un `GRANT`, `_` peut correspondre à un caractère quelconque. `sed` ajoute un antislash à chaque `_` pour que le droit vise exactement le nom configuré. Avec `DB_NAME=wordpress`, la valeur reste `wordpress`.

Dans le bloc SQL, après `ALTER USER`, tu as ajouté le droit suivant.

```sql
GRANT ALL PRIVILEGES ON \`${db_grant_name}\`.* TO '${DB_USER}'@'%';
```

`.*` désigne toutes les tables de cette base. Le compte peut donc gérer les tables de WordPress et la portée du droit est limitée à la base nommée. Tu as rejoué le script et vérifié l’association entre le compte et la base.

```bash
sudo docker compose exec -T mariadb sh -s < requirements/mariadb/tools/init.sh
sudo docker compose exec mariadb mariadb -e \
  "SELECT DISTINCT GRANTEE, TABLE_SCHEMA FROM information_schema.SCHEMA_PRIVILEGES WHERE TABLE_SCHEMA = 'wordpress';"
```

**Résultat observé.** `GRANTEE` affiche `'wordpress'@'%'` et `TABLE_SCHEMA` affiche `wordpress`.

### Tester la connexion avec le compte WordPress

Depuis `~/Inception/srcs`, tu as lancé un conteneur temporaire qui utilise le réseau, les variables et le secret du service MariaDB. La commande `sh -ec` exécute le bloc de commandes dans ce nouveau conteneur.

```bash
sudo docker compose run --rm mariadb sh -ec '
  client_config=$(mktemp)
  password=$(cat /run/secrets/db_password)
  printf "[client]\npassword=%s\n" "$password" > "$client_config"
  mariadb --defaults-extra-file="$client_config" \
    --host=mariadb --user="$DB_USER" --database="$DB_NAME" \
    -e "SELECT DATABASE(), CURRENT_USER();"
'
```

`mktemp` crée un fichier privé dans le conteneur de test. Le client y lit le mot de passe grâce à `--defaults-extra-file`. `--host=mariadb` vise le service sur le réseau Docker et `--database` sélectionne la base. `--rm` supprime le conteneur temporaire quand la commande se termine.

**Résultat observé.** `DATABASE()` affiche `wordpress` et `CURRENT_USER()` affiche `wordpress@%`. La commande a donc atteint MariaDB, authentifié le compte et ouvert la base voulue depuis un autre conteneur.

## 16. Automatiser l’initialisation au démarrage de MariaDB

`init.sh` contient les commandes qui créent la base, le compte et ses droits. Tu as créé `start.sh` pour préparer MariaDB et lancer cette initialisation au démarrage du conteneur.

```bash
nano requirements/mariadb/tools/start.sh
```

Le premier bloc peut préparer les tables système sur un volume neuf.

```sh
#!/bin/sh
set -eu

data_dir=/var/lib/mysql

if [ ! -d "$data_dir/mysql" ]; then
    mariadb-install-db --user=mysql --datadir="$data_dir" --skip-test-db
fi
```

`[ ! -d … ]` vérifie si le dossier des tables système manque. Dans ce cas, `mariadb-install-db` crée ces tables dans `--datadir`. `--user=mysql` désigne le compte Linux du serveur. `--skip-test-db` laisse de côté la base d’exemple. La condition permet de réutiliser un volume déjà initialisé.

```bash
sh -n requirements/mariadb/tools/start.sh
```

**Résultat observé.** La vérification de syntaxe a rendu la main sans message. Le script sera testé dans un conteneur une fois le démarrage et l’initialisation raccordés.

### Lancer un serveur temporaire

Après la vérification des tables système, tu as ajouté le démarrage du serveur temporaire et la fonction qui l’arrête à la sortie du script.

```sh
mariadbd --user=mysql --skip-networking &
temporary_pid=$!

stop_temporary_server() {
    kill "$temporary_pid" 2>/dev/null || :
    wait "$temporary_pid" 2>/dev/null || :
}

trap stop_temporary_server EXIT
trap 'exit 1' INT TERM
```

`--skip-networking` garde la connexion locale via le socket Unix. `&` lance le serveur en arrière-plan et `$!` fournit le numéro du processus lancé. `kill` demande à ce processus de s’arrêter et `wait` attend sa fin. `2>/dev/null` écarte les messages d’erreur et `|| :` permet de terminer la fonction même si le serveur s’est déjà arrêté. `trap ... EXIT` appelle la fonction à la sortie, y compris si `INT` ou `TERM` ont déclenché `exit 1`.

**Résultat observé.** `sh -n requirements/mariadb/tools/start.sh` a validé la syntaxe de ce nouveau bloc.

### Attendre une réponse SQL

Tu as ajouté cette boucle à la fin de `start.sh`.

```sh
attempts=0
until timeout 2s mariadb --protocol=socket -e "SELECT 1;" >/dev/null 2>&1; do
    attempts=$((attempts + 1))
    if [ "$attempts" -ge 30 ] || ! kill -0 "$temporary_pid" 2>/dev/null; then
        echo "Le serveur MariaDB temporaire ne répond pas." >&2
        exit 1
    fi
    sleep 1
done
```

`until` répète tant que la requête locale échoue. `timeout 2s` limite chaque essai et `sleep 1` laisse une seconde entre deux essais. `>/dev/null 2>&1` masque la sortie du test. Après 30 échecs ou si `kill -0` indique que le processus a disparu, `exit 1` termine le script et déclenche le nettoyage. `kill -0` vérifie l’existence du processus sans le terminer.

**Résultat observé.** `sh -n requirements/mariadb/tools/start.sh` a validé la syntaxe du bloc d’attente.

### Exécuter l’initialisation et lancer le serveur principal

Après `done`, tu as terminé `start.sh` avec ces commandes.

```sh
sh /usr/local/bin/init-mariadb

mariadb-admin --protocol=socket shutdown
wait "$temporary_pid"
trap - EXIT INT TERM

exec mariadbd --user=mysql
```

`sh` exécute le script qui prépare la base et le compte. `/usr/local/bin/init-mariadb` est le chemin prévu dans l’image. `mariadb-admin ... shutdown` arrête proprement le serveur temporaire et `wait` confirme la fin de son processus. `trap -` retire alors les actions de nettoyage liées à ce processus. `exec` remplace le script par `mariadbd`, qui devient le processus principal du conteneur et reçoit directement les signaux envoyés par Docker.

**Résultat observé.** `sh -n requirements/mariadb/tools/start.sh` a validé la syntaxe du script complet.

### Raccorder les scripts au Dockerfile

Dans `requirements/mariadb/Dockerfile`, tu as remplacé l’ancienne ligne `CMD` par ce bloc.

```dockerfile
COPY tools/init.sh /usr/local/bin/init-mariadb
COPY tools/start.sh /usr/local/bin/start-mariadb
CMD ["sh", "/usr/local/bin/start-mariadb"]
```

Les deux `COPY` placent les scripts dans l’image. `CMD` lance `start.sh` au démarrage du conteneur. Depuis `~/Inception/srcs`, tu as reconstruit l’image et consulté les journaux du service.

```bash
sudo docker compose up -d --build mariadb
sudo docker compose logs --tail=30 mariadb
```

`--tail=30` affiche les 30 dernières lignes. **Résultats observés.** Les journaux indiquent `Shutdown complete` pour le serveur temporaire, puis `Starting MariaDB … as process 1` et `ready for connections` sur le port `3306`. Le serveur principal est donc prêt et son PID vaut `1` dans le conteneur. Ce test a été effectué avec le volume du projet, qui contenait déjà la base. L’initialisation sur un volume neuf reste à vérifier.

### Démarrer une instance sur un volume neuf

Depuis `~/Inception/srcs`, tu as lancé MariaDB dans un projet de test distinct.

```bash
sudo docker compose -p inception-test up -d --no-build mariadb
```

`-p inception-test` sélectionne un autre nom de projet pour que Compose crée des ressources dédiées. `--no-build` utilise l’image que tu as construite. **Résultats observés.** Compose a créé le réseau `inception-test_inception` et le volume `inception-test_mariadb_data`, puis démarré `inception-test-mariadb-1`. Tu peux maintenant interroger cette instance pour vérifier l’initialisation du volume neuf.

Tu as interrogé cette instance avec les mêmes requêtes que lors des essais manuels.

```bash
sudo docker compose -p inception-test exec mariadb mariadb -e \
  "SHOW DATABASES; SELECT User, Host FROM mysql.user WHERE User = 'wordpress';"
```

**Résultat observé.** La base `wordpress` et le compte `'wordpress'@'%'` sont présents sur le nouveau volume. Le lancement du conteneur a donc préparé automatiquement les deux, sans exécution manuelle de `init.sh` pendant ce test.

Tu as ensuite arrêté l’instance de test avec `sudo docker compose -p inception-test stop mariadb`. `-p` sélectionne le projet de test et `stop` conserve le volume. Compose a affiché `inception-test-mariadb-1 Stopped`.

## 17. Préparer l’image WordPress avec PHP-FPM

WordPress est écrit en PHP. PHP-FPM exécutera ce code quand NGINX lui transmettra une requête. Depuis ta session SSH, tu as créé le dossier du service et ouvert son Dockerfile.

```bash
cd ~/Inception/srcs
mkdir -p requirements/wordpress
nano requirements/wordpress/Dockerfile
```

```dockerfile
FROM debian:12
RUN apt-get update && apt-get install -y php8.2-fpm php8.2-mysql
```

`FROM debian:12` choisit la même base que pour NGINX et MariaDB. Pendant la construction, `apt-get update` actualise la liste des paquets et `&&` déclenche l’installation si la mise à jour réussit. `-y` répond oui à la confirmation. `php8.2-fpm` fournit le programme qui exécutera PHP et `php8.2-mysql` le module qui permet à PHP de se connecter à MariaDB.

Sous `services:` dans `docker-compose.yml`, tu as déclaré WordPress au même niveau que NGINX et MariaDB.

```yaml
  wordpress:
    build: ./requirements/wordpress
    image: wordpress:inception
    networks:
      - inception
```

`build` indique le dossier du Dockerfile, `image` donne le nom et le tag du résultat, et `networks` rattache le futur conteneur au réseau des autres services. **Résultat observé.** `sudo docker compose config -q` a rendu la main sans erreur. Tu as ensuite construit l’image depuis `~/Inception/srcs`.

```bash
sudo docker compose build wordpress
```

`build wordpress` cible l’image déclarée pour ce service. La sortie a affiché `FINISHED` et le nom `wordpress:inception`. Tu as ensuite vérifié la version de PHP-FPM dans un conteneur temporaire.

```bash
sudo docker run --rm wordpress:inception php-fpm8.2 -v
```

`php-fpm8.2 -v` affiche la version du programme et quitte. `--rm` supprime le conteneur temporaire après le test. **Résultat observé.** La sortie indique `PHP 8.2.36 (fpm-fcgi)`.

### Repérer le réglage d’écoute de PHP-FPM

Tu as utilisé un conteneur temporaire pour lire la ligne `listen` du fichier Debian.

```bash
sudo docker run --rm wordpress:inception \
  grep '^listen =' /etc/php/8.2/fpm/pool.d/www.conf
```

`grep` affiche les lignes qui correspondent au motif. `^` indique le début de ligne. **Résultat observé.** La commande a affiché `listen = /run/php/php8.2-fpm.sock`. Le réglage par défaut désigne donc un socket Unix, un point de connexion local représenté par ce chemin. NGINX et PHP-FPM étant dans des conteneurs distincts, on choisit de les relier par TCP sur le réseau Docker.

### Préparer l’écoute TCP de PHP-FPM

Depuis `~/Inception/srcs`, tu as créé le dossier `conf` du service WordPress et ouvert le fichier de réglage.

```bash
mkdir -p requirements/wordpress/conf
nano requirements/wordpress/conf/zz-inception.conf
```

```ini
[www]
listen = 0.0.0.0:9000
```

`[www]` désigne le groupe de processus PHP-FPM qui traite les requêtes. `0.0.0.0:9000` demande une écoute TCP sur le port `9000` des interfaces IPv4 du conteneur, dont celle qui le relie au réseau Docker.

### Démarrer PHP-FPM dans le conteneur WordPress

Après l’installation des paquets, tu as ajouté ces instructions au Dockerfile de WordPress.

```dockerfile
RUN mkdir -p /run/php
COPY conf/zz-inception.conf /etc/php/8.2/fpm/pool.d/zz-inception.conf
CMD ["php-fpm8.2", "-F", "-O"]
```

`mkdir -p /run/php` prépare le dossier du fichier qui contient le PID de PHP-FPM. `COPY` ajoute le réglage TCP à la configuration de l’image. `CMD` lance le programme. `-F` le garde au premier plan et `-O` envoie les messages de PHP-FPM vers la sortie d’erreur pour que Docker les affiche dans les journaux.

```bash
sudo docker compose up -d --build wordpress
```

**Résultat observé.** La construction s’est terminée et Compose a affiché `srcs-wordpress-1 Started`.

### Vérifier la connexion de NGINX à PHP-FPM

Tu as ouvert une connexion TCP depuis le conteneur NGINX vers le service `wordpress` sur le port `9000`.

```bash
sudo docker compose exec nginx \
  timeout 3s bash -c ': < /dev/tcp/wordpress/9000' \
  && echo "Connexion TCP réussie"
```

`exec nginx` lance le test dans le conteneur NGINX. Bash reconnaît `/dev/tcp/wordpress/9000` et ouvre la connexion quand il traite la redirection `<`. `:` permet de tester l’ouverture. `timeout 3s` limite l’attente et `&&` affiche le message uniquement si la connexion réussit.

**Résultat observé.** `Connexion TCP réussie` confirme que le port de PHP-FPM est joignable. Le test suivant utilisera une page PHP pour vérifier que NGINX sait transmettre une requête à PHP-FPM et renvoyer le résultat.

## 18. Partager les fichiers WordPress avec NGINX

Tu as ajouté le second volume nommé dans le bloc global `volumes:` de `docker-compose.yml`.

```yaml
volumes:
  mariadb_data: {}
  wordpress_data: {}
```

Sous `wordpress`, tu as monté le volume dans le dossier qui contiendra les fichiers du site.

```yaml
    volumes:
      - wordpress_data:/var/www/wordpress
```

Sous `nginx`, tu as monté le même volume au même chemin en lecture seule.

```yaml
    volumes:
      - wordpress_data:/var/www/wordpress:ro
```

WordPress peut écrire ses fichiers dans ce dossier. NGINX peut y lire les fichiers qu’il doit servir, par exemple les images. `:ro` signifie *read-only*, en lecture seule. `sudo docker compose config -q` a rendu la main sans message. Tu as ensuite appliqué le montage aux deux services.

```bash
sudo docker compose up -d wordpress nginx
```

**Résultat observé.** Compose a affiché `Volume "srcs_wordpress_data" Created`, puis `Started` pour `srcs-wordpress-1` et `srcs-nginx-1`.

### Vérifier le partage avec une page PHP de test

Tu as écrit un petit fichier dans le volume depuis le conteneur WordPress.

```bash
sudo docker compose exec -T wordpress \
  sh -c 'cat > /var/www/wordpress/inception-test.php' <<'PHP'
<?php
echo "PHP-FPM OK\n";
PHP
```

`<<'PHP'` transmet le contenu littéral jusqu’au marqueur `PHP`. `cat > …` l’écrit dans le fichier du conteneur. Quand PHP-FPM exécutera cette page, elle produira le texte `PHP-FPM OK` suivi d’un saut de ligne.

```bash
sudo docker compose exec nginx ls -l /var/www/wordpress/inception-test.php
```

**Résultat observé.** NGINX affiche le fichier de 27 octets au même chemin. Le fichier créé dans le conteneur WordPress est visible depuis NGINX grâce au volume partagé.

### Exécuter la page PHP en passant par NGINX

Dans le bloc `server` de `requirements/nginx/conf/site.conf`, tu as ajouté une route pour la page PHP et déplacé la réponse de test NGINX dans `location /`.

```nginx
location = /inception-test.php {
    include fastcgi_params;
    fastcgi_param SCRIPT_FILENAME /var/www/wordpress/inception-test.php;
    fastcgi_pass wordpress:9000;
}

location / {
    return 200 "NGINX HTTPS OK";
}
```

`location =` sélectionne ce chemin précis. `include fastcgi_params` charge les paramètres FastCGI habituels, comme la méthode de la requête. `SCRIPT_FILENAME` indique à PHP-FPM le fichier à exécuter. `fastcgi_pass wordpress:9000` transmet la requête au service `wordpress` sur le réseau Docker.

```bash
sudo docker compose up -d --build nginx
curl --cacert ~/.inception-tls/site.crt \
  --resolve gpelmard42.42.fr:443:127.0.0.1 \
  https://gpelmard42.42.fr/inception-test.php
```

**Résultat observé.** Compose a reconstruit l’image avec `site.conf` et démarré `srcs-nginx-1`. `curl` a affiché `PHP-FPM OK`. NGINX a reçu la requête HTTPS, PHP-FPM a exécuté le fichier du volume partagé, puis NGINX a renvoyé le résultat à `curl`.

## 19. Préparer l’installation de WordPress

### Ajouter WP-CLI à l’image

Dans `requirements/wordpress/Dockerfile`, tu as ajouté `curl` et `ca-certificates` aux paquets installés, puis téléchargé et rendu exécutable [l’archive officielle WP-CLI 2.12.0](https://github.com/wp-cli/wp-cli/releases/tag/v2.12.0).

```dockerfile
RUN apt-get update \
    && apt-get install -y ca-certificates curl php8.2-fpm php8.2-mysql

RUN curl -fsSL https://github.com/wp-cli/wp-cli/releases/download/v2.12.0/wp-cli-2.12.0.phar \
      -o /usr/local/bin/wp \
    && chmod +x /usr/local/bin/wp
```

La version inscrite dans l’URL désigne le même fichier à chaque reconstruction. `ca-certificates` permet à `curl` de vérifier le certificat HTTPS. `-f` fait échouer le téléchargement en cas d’erreur HTTP, `-sS` masque la progression et garde les messages d’erreur, et `-L` suit les redirections. `-o` choisit le nom du fichier de destination. `chmod +x` le rend exécutable sous le nom `wp`.

```bash
sudo docker compose build wordpress &&
  sudo docker run --rm --user www-data wordpress:inception wp --version
```

`build` construit l’image. `docker run` lance le test dans un conteneur temporaire en tant que `www-data`. `--rm` retire ce conteneur après la commande. **Résultat observé.** La construction a réussi et la dernière ligne affiche `WP-CLI 2.12.0`.

### Intégrer les fichiers WordPress à l’image

Dans `requirements/wordpress/Dockerfile`, tu as ajouté ces lignes après l’installation de WP-CLI.

```dockerfile
RUN mkdir -p /usr/src/wordpress \
    && wp core download --allow-root --version=7.1.5 --path=/usr/src/wordpress
```

`wp core download` télécharge et extrait les fichiers de la version choisie. `--allow-root` autorise cette commande pendant la construction de l’image. Le dossier `/usr/src/wordpress` contient les fichiers d’origine. Le futur script de démarrage les copiera dans `/var/www/wordpress`, où Compose monte le volume partagé.

```bash
sudo docker compose build wordpress &&
  sudo docker run --rm --user www-data wordpress:inception \
    wp core version --path=/usr/src/wordpress
```

**Résultat observé.** La construction a réussi et `wp core version` a affiché `7.1.5`, la version des fichiers WordPress intégrés à l’image.

### Préparer le script qui remplit le volume au démarrage

Depuis `~/Inception/srcs`, tu as créé `requirements/wordpress/tools/start.sh`.

```sh
#!/bin/sh
set -eu

site_dir=/var/www/wordpress
mkdir -p "$site_dir"

if [ ! -f "$site_dir/.inception-core-ready" ] && [ ! -f "$site_dir/wp-config.php" ]; then
    cp -a /usr/src/wordpress/. "$site_dir/"
    touch "$site_dir/.inception-core-ready"
fi

exec php-fpm8.2 -F -O
```

`set -e` arrête le script si la copie échoue. `set -u` signale l’utilisation d’une variable absente. Le `/.` de la source indique de copier le contenu du dossier dans le volume. Le marqueur `.inception-core-ready` est créé après une copie réussie. Si une installation a déjà son `wp-config.php`, le script conserve ses fichiers. `exec` laisse PHP-FPM comme processus principal du conteneur.

```bash
sh -n requirements/wordpress/tools/start.sh && echo "Syntaxe OK"
```

**Résultat observé.** La commande a affiché `Syntaxe OK`. `sh -n` lit la syntaxe du script sans l’exécuter.

### Vérifier la copie dans le volume partagé

Dans le Dockerfile WordPress, tu as ajouté `COPY` et remplacé l’ancien `CMD` par l’appel du script.

```dockerfile
COPY tools/start.sh /usr/local/bin/start-wordpress
CMD ["sh", "/usr/local/bin/start-wordpress"]
```

Le conteneur exécute le script au démarrage. Le script remplit le volume, puis lance PHP-FPM. Après avoir recréé le conteneur WordPress, tu as redémarré NGINX pour qu’il résolve à nouveau le nom `wordpress`.

```bash
sudo docker compose up -d --build wordpress &&
  sudo docker compose restart nginx

sudo docker compose exec nginx ls -l \
  /var/www/wordpress/wp-load.php \
  /var/www/wordpress/.inception-core-ready
```

**Résultat observé.** Compose a démarré WordPress et redémarré NGINX. Depuis NGINX, `ls -l` a affiché `wp-load.php` (3 937 octets) et le marqueur `.inception-core-ready` (0 octet). Le script a terminé la copie et NGINX voit les fichiers à travers le volume partagé.

### Tester la connexion de PHP à MariaDB

Dans `docker-compose.yml`, tu as ajouté au service `wordpress` les paramètres venant de `.env` et l’accès au secret déjà déclaré.

```yaml
    environment:
      DB_HOST: "${DB_HOST:?DB_HOST manquant}"
      DB_NAME: "${DB_NAME:?DB_NAME manquant}"
      DB_USER: "${DB_USER:?DB_USER manquant}"
    secrets:
      - db_password
```

`DB_HOST=mariadb` permet de joindre le service sur le réseau Docker. La syntaxe `${VARIABLE:?message}` fait échouer la validation si la valeur est absente ou vide. Compose monte `db_password` dans `/run/secrets/db_password`.

```bash
sudo docker compose config -q &&
  sudo docker compose up -d mariadb wordpress &&
  sudo docker compose restart nginx

sudo docker compose exec --user root wordpress php -r '
mysqli_report(MYSQLI_REPORT_ERROR | MYSQLI_REPORT_STRICT);
$password = trim(file_get_contents("/run/secrets/db_password"));
$db = new mysqli(getenv("DB_HOST"), getenv("DB_USER"), $password, getenv("DB_NAME"));
echo "Base active = ", $db->query("SELECT DATABASE()")->fetch_row()[0], PHP_EOL;
'
```

`php -r` exécute le code sur la ligne de commande. `getenv()` récupère les paramètres Compose et `trim()` retire le saut de ligne du fichier secret. `mysqli` se connecte à MariaDB et `SELECT DATABASE()` renvoie la base active. **Résultat observé.** Le test a affiché `Base active = wordpress`. Le processus PHP du test tournait en `root` dans le conteneur. Il s’est authentifié auprès de MariaDB avec le compte SQL `wordpress`.

### Donner à PHP-FPM un accès au secret SQL

Dans `requirements/wordpress/tools/start.sh`, tu as ajouté ces commandes juste avant `exec php-fpm8.2 -F -O`.

```sh
install -d -m 0750 -o root -g www-data /run/wordpress
install -m 0400 -o www-data -g www-data \
    /run/secrets/db_password /run/wordpress/db_password
```

`install -d` crée le dossier. `-o` et `-g` définissent son propriétaire et son groupe. Le mode `0750` permet à `root` de gérer le dossier et à son groupe `www-data` d’y accéder. La seconde commande copie le secret dans le conteneur WordPress, hors du volume partagé. Avec `0400`, la seule permission définie sur le fichier est la lecture par son propriétaire `www-data`.

```bash
sudo docker compose up -d --build wordpress &&
  sudo docker compose restart nginx

sudo docker compose exec --user www-data wordpress \
  test -r /run/wordpress/db_password &&
  echo "Secret lisible par www-data"
```

**Résultat observé.** Les deux conteneurs ont démarré et le test a affiché `Secret lisible par www-data`. `test -r` vérifie le droit de lecture sans afficher le contenu.

### Interroger MariaDB depuis la page de test HTTPS

Dans le bloc `[www]` de `requirements/wordpress/conf/zz-inception.conf`, tu as réglé l’environnement des processus PHP-FPM.

```ini
clear_env = yes
env[DB_HOST] = $DB_HOST
env[DB_NAME] = $DB_NAME
env[DB_USER] = $DB_USER
```

`clear_env = yes` nettoie l’environnement des processus PHP-FPM. Chaque directive `env[...]` leur transmet une variable précise du conteneur. Le mot de passe reste dans `/run/wordpress/db_password`. [Configuration PHP-FPM](https://www.php.net/manual/fr/install.fpm.configuration.php)

```bash
sudo docker compose up -d --build wordpress &&
  sudo docker compose restart nginx

sudo docker compose exec -T wordpress \
  sh -c 'cat > /var/www/wordpress/inception-test.php' <<'PHP'
<?php
mysqli_report(MYSQLI_REPORT_ERROR | MYSQLI_REPORT_STRICT);
$password = trim(file_get_contents('/run/wordpress/db_password'));
$db = new mysqli(getenv('DB_HOST'), getenv('DB_USER'), $password, getenv('DB_NAME'));
echo 'Base active = ', $db->query('SELECT DATABASE()')->fetch_row()[0], PHP_EOL;
PHP

curl -fsS --cacert ~/.inception-tls/site.crt \
  --resolve gpelmard42.42.fr:443:127.0.0.1 \
  https://gpelmard42.42.fr/inception-test.php
```

`curl -fsS` reste silencieux sauf en cas d’erreur et échoue si le serveur renvoie un statut HTTP d’erreur. **Résultat observé.** La réponse HTTPS a affiché `Base active = wordpress`. Cette fois, la connexion MariaDB a été ouverte par PHP-FPM sous `www-data` en réponse à une requête transmise par NGINX.

### Préparer la configuration de WordPress

Tu as créé `requirements/wordpress/conf/wp-config.php` pour configurer la connexion SQL de WordPress avec les mêmes paramètres que la page de test.

```php
<?php

$password = file_get_contents('/run/wordpress/db_password');
if ($password === false || trim($password) === '') {
    throw new RuntimeException('Le secret SQL est indisponible.');
}

define('DB_HOST', getenv('DB_HOST'));
define('DB_NAME', getenv('DB_NAME'));
define('DB_USER', getenv('DB_USER'));
define('DB_PASSWORD', trim($password));
define('DB_CHARSET', 'utf8mb4');
define('DB_COLLATE', '');

$table_prefix = 'wp_';

if (!defined('ABSPATH')) {
    define('ABSPATH', __DIR__ . '/');
}

require_once ABSPATH . 'wp-settings.php';
```

`getenv()` récupère les paramètres transmis par Compose. Le mot de passe est lu depuis le secret au chargement du fichier. `DB_CHARSET` définit le jeu de caractères et `$table_prefix` donne des noms comme `wp_posts` aux tables. `ABSPATH` désigne le dossier WordPress, à partir duquel `wp-settings.php` est chargé. [Configuration WordPress](https://developer.wordpress.org/advanced-administration/wordpress/wp-config/)

```bash
sudo docker compose exec -T wordpress php -l \
  < requirements/wordpress/conf/wp-config.php
```

**Résultat observé.** PHP a affiché `No syntax errors detected in Standard input code`. Le shell transmet le fichier à `php -l` dans le conteneur. Cette commande vérifie uniquement la syntaxe.

### Installer `wp-config.php` au démarrage

Le Dockerfile copie le modèle dans l’image avant `CMD`.

```dockerfile
COPY conf/wp-config.php /usr/local/share/wordpress/wp-config.php
```

Dans `requirements/wordpress/tools/start.sh`, tu as ajouté ce bloc avant le lancement de PHP-FPM.

```sh
if [ ! -f "$site_dir/wp-config.php" ]; then
    install -m 0640 -o root -g www-data \
        /usr/local/share/wordpress/wp-config.php "$site_dir/.wp-config.php.tmp"
    mv "$site_dir/.wp-config.php.tmp" "$site_dir/wp-config.php"
fi
```

Le script crée `wp-config.php` si le fichier manque. Il copie d’abord le modèle sous un nom temporaire, puis le renomme dans le même dossier. Avec `0640`, `root` peut écrire dans le fichier et le groupe `www-data` peut le lire.

```bash
sudo docker compose up -d --build wordpress &&
  sudo docker compose restart nginx

sudo docker compose exec --user www-data wordpress \
  php -l /var/www/wordpress/wp-config.php
```

**Résultat observé.** WordPress et NGINX ont démarré. PHP a affiché `No syntax errors detected in /var/www/wordpress/wp-config.php`. Le fichier est présent dans le volume et lisible par `www-data`.

## 20. Servir WordPress avec NGINX

Dans `requirements/nginx/conf/site.conf`, tu as gardé le bloc `server` et ses réglages TLS. À l’intérieur, tu as remplacé les routes de test par les directives du site.

```nginx
root /var/www/wordpress;
index index.php;

location / {
    try_files $uri $uri/ /index.php?$args;
}

location = /wp-config.php {
    return 404;
}

location ~ /\. {
    return 404;
}

location ~ \.php$ {
    try_files $uri =404;
    include fastcgi_params;
    fastcgi_param SCRIPT_FILENAME $document_root$fastcgi_script_name;
    fastcgi_pass wordpress:9000;
}
```

`root` désigne le volume partagé et `index index.php` sélectionne la page PHP d’un dossier. Le premier `try_files` cherche un fichier ou un dossier, puis passe la requête à `index.php` avec les paramètres de l’URL. Dans le bloc PHP, `try_files $uri =404` vérifie que le script existe avant de l’envoyer à PHP-FPM. `SCRIPT_FILENAME` combine la racine et le chemin du script. Les requêtes directes pour `wp-config.php` et les fichiers cachés reçoivent `404`. [Documentation NGINX sur `try_files`](https://nginx.org/en/docs/http/ngx_http_core_module.html#try_files)

```bash
sudo docker compose exec wordpress rm -f /var/www/wordpress/inception-test.php
sudo docker compose up -d --build nginx &&
  curl -sSI --cacert ~/.inception-tls/site.crt \
    --resolve gpelmard42.42.fr:443:127.0.0.1 \
    https://gpelmard42.42.fr/
```

Tu as retiré la page PHP de test et reconstruit NGINX avec la configuration du site. `curl -I` affiche les en-têtes de la réponse. **Résultat observé.** La réponse a affiché `HTTP/1.1 302 Found`, `X-Redirect-By: WordPress` et `Location: https://gpelmard42.42.fr/wp-admin/install.php`. WordPress a chargé sa configuration et redirige vers son installateur tant que le site reste à initialiser.

## 21. Préparer les deux comptes WordPress

Le [sujet Inception](en.subject.pdf) demande deux comptes WordPress, dont un administrateur. Le nom de cet administrateur doit respecter la règle du sujet. Les valeurs proposées pour compléter `srcs/.env` sont les suivantes.

```dotenv
WP_URL=https://gpelmard42.42.fr
WP_TITLE="Inception 42"
WP_OWNER_USER=gpelmard42
WP_OWNER_EMAIL=gpelmard42@example.test
WP_MEMBER_USER=lecteur42
WP_MEMBER_EMAIL=lecteur42@example.test
```

Dans la session SSH de la VM, tu as généré deux mots de passe aléatoires dans le dossier privé déjà utilisé pour MariaDB.

```bash
(
  umask 077
  set -C
  openssl rand -hex 24 > ~/.inception-secrets/wp_owner_password
  openssl rand -hex 24 > ~/.inception-secrets/wp_member_password
)

ls -l ~/.inception-secrets/wp_owner_password \
      ~/.inception-secrets/wp_member_password
```

`umask 077` retire les droits du groupe et des autres utilisateurs pour les nouveaux fichiers. `set -C` protège les fichiers existants contre l’écrasement. **Résultat observé.** `ls -l` a affiché deux fichiers de 49 octets avec `-rw-------` (48 caractères hexadécimaux et un saut de ligne). La commande affiche les métadonnées des fichiers, sans afficher les mots de passe.

### Monter les secrets des deux comptes

Dans `docker-compose.yml`, tu as ajouté les six paramètres `WP_URL`, `WP_TITLE`, `WP_OWNER_USER`, `WP_OWNER_EMAIL`, `WP_MEMBER_USER` et `WP_MEMBER_EMAIL` au bloc `environment` du service `wordpress`. Son bloc `secrets` référence maintenant `db_password`, `wp_owner_password` et `wp_member_password`. Dans le bloc global `secrets`, les deux nouvelles entrées indiquent les chemins des fichiers sur la VM.

```yaml
  wp_owner_password:
    file: ../../.inception-secrets/wp_owner_password
  wp_member_password:
    file: ../../.inception-secrets/wp_member_password
```

```bash
sudo docker compose config -q &&
  sudo docker compose up -d wordpress &&
  sudo docker compose restart nginx

sudo docker compose exec --user root wordpress sh -ec '
  test -s /run/secrets/wp_owner_password
  test -s /run/secrets/wp_member_password
  echo "Secrets WordPress montés"
  printenv WP_URL WP_OWNER_USER WP_MEMBER_USER
'
```

`test -s` vérifie que chaque fichier existe et contient des données. **Résultat observé.** Le test a affiché `Secrets WordPress montés`, puis `https://gpelmard42.42.fr`, `gpelmard42` et `lecteur42`. Les mots de passe restent dans les fichiers montés.

### Vérifier la création du site et des comptes

Le script `requirements/wordpress/tools/setup.sh` a été exécuté une première fois dans le conteneur WordPress. WP-CLI a confirmé l’installation du site, puis la liste des utilisateurs a affiché les deux rôles attendus.

```bash
sudo docker compose exec --user www-data wordpress \
  wp --path=/var/www/wordpress user list --fields=user_login,roles
```

| Identifiant | Rôle WordPress |
|---|---|
| `gpelmard42` | `administrator` |
| `lecteur42` | `subscriber` |

### Renouveler les mots de passe des deux comptes

Après le premier test, tu as généré un nouveau mot de passe pour chaque compte dans un fichier temporaire privé. Le secret est passé sur l’entrée standard de `wp eval` via `docker compose exec -T`. Le code PHP a appliqué `wp_set_password()` puis vérifié le mot de passe contre le nouveau hachage avec `wp_check_password()`. Chaque fichier a remplacé l’ancien secret sur la VM après vérification. [Fonction WordPress `wp_set_password()`](https://developer.wordpress.org/reference/functions/wp_set_password/)

```bash
sudo docker compose up -d --force-recreate wordpress
sudo docker compose restart nginx
```

**Résultat observé.** WordPress a confirmé le renouvellement de `gpelmard42` et de `lecteur42`. Le conteneur WordPress a été recréé pour monter les nouveaux fichiers et NGINX a redémarré pour résoudre à nouveau le service WordPress.

### Préparer les médias et vérifier la relance du script

Tu as modifié `requirements/wordpress/tools/setup.sh` pour préparer le dossier des médias et lancer WP-CLI avec l’URL du site. Le script vérifie si WordPress et l’abonné existent avant de les créer.

```sh
#!/bin/sh
set -eu

site_dir=/var/www/wordpress
install -d -m 0755 -o www-data -g www-data "$site_dir/wp-content/uploads"

wp_cli() {
    runuser -u www-data -- wp --path="$site_dir" --url="$WP_URL" "$@"
}

if ! wp_cli core is-installed; then
    wp_cli --quiet core install \
        --title="$WP_TITLE" \
        --admin_user="$WP_OWNER_USER" --admin_email="$WP_OWNER_EMAIL" \
        --skip-email --prompt=admin_password \
        < /run/secrets/wp_owner_password > /dev/null
fi

if ! wp_cli user get "$WP_MEMBER_USER" --field=ID >/dev/null 2>&1; then
    wp_cli --quiet user create "$WP_MEMBER_USER" "$WP_MEMBER_EMAIL" \
        --role=subscriber --porcelain --prompt=user_pass \
        < /run/secrets/wp_member_password > /dev/null
fi
```

`install -d` attribue le dossier `uploads` à `www-data`. `runuser` exécute WP-CLI sous ce même utilisateur. Les mots de passe arrivent par l’entrée standard. `--quiet` coupe le journal de la commande après `--prompt` et `> /dev/null` écarte sa sortie standard. [Code source de WP-CLI 2.12.0](https://github.com/wp-cli/wp-cli/blob/v2.12.0/php/WP_CLI/Dispatcher/Subcommand.php#L443-L468)

```bash
sh -n requirements/wordpress/tools/setup.sh &&
  sudo docker compose exec -T --user root wordpress sh -s \
    < requirements/wordpress/tools/setup.sh &&
  sudo docker compose exec --user www-data wordpress \
    test -w /var/www/wordpress/wp-content/uploads &&
  echo "Dossier uploads accessible en écriture"
```

**Résultat observé.** Le script s’est terminé et `test -w` a confirmé les droits d’écriture de `www-data`. La base contenait déjà le site et l’abonné. Les branches de création seront testées sur des volumes neufs.

### Attendre MariaDB au démarrage de WordPress

Dans `docker-compose.yml`, tu as ajouté le contrôle suivant au service `mariadb`.

```yaml
    healthcheck:
      test: ["CMD", "mariadb-admin", "--protocol=tcp", "--host=127.0.0.1", "--silent", "ping"]
      interval: 2s
      timeout: 3s
      retries: 20
      start_period: 10s
```

Le contrôle utilise le port TCP local du conteneur. Le serveur temporaire lancé avec `--skip-networking` pour préparer la base écoute sur son socket Unix. La réponse TCP arrive après le lancement du serveur définitif.

Sous le service `wordpress`, tu as lié le démarrage à ce contrôle.

```yaml
    depends_on:
      mariadb:
        condition: service_healthy
```

Compose attend le statut `healthy` de MariaDB avant de démarrer le conteneur WordPress. [Ordre de démarrage dans Docker Compose](https://docs.docker.com/compose/how-tos/startup-order/)

```bash
sudo docker compose config -q &&
  sudo docker compose up -d mariadb wordpress &&
  sudo docker compose restart nginx &&
  sudo docker compose ps mariadb wordpress
```

**Résultat observé.** Compose a affiché `Healthy` pour `srcs-mariadb-1` et `Started` pour `srcs-wordpress-1`, puis NGINX a redémarré. Le tableau final affiche MariaDB `Up (healthy)` et WordPress `Up`.

### Lancer `setup.sh` avant PHP-FPM

Dans le Dockerfile WordPress, tu as ajouté cette instruction avant `CMD`.

```dockerfile
COPY tools/setup.sh /usr/local/bin/setup-wordpress
```

Dans `requirements/wordpress/tools/start.sh`, tu as appelé le script après la préparation des fichiers, du secret SQL et de `wp-config.php`.

```sh
sh /usr/local/bin/setup-wordpress
exec php-fpm8.2 -F -O
```

`sh` exécute le script d’installation et attend sa fin. Avec `set -e`, le script de démarrage s’arrête si cette étape échoue. Une fois l’installation vérifiée, `exec` démarre PHP-FPM en tant que processus principal.

```bash
sh -n requirements/wordpress/tools/start.sh &&
  sudo docker compose up -d --build wordpress &&
  sudo docker compose restart nginx

curl -sSI --cacert ~/.inception-tls/site.crt \
  --resolve gpelmard42.42.fr:443:127.0.0.1 \
  https://gpelmard42.42.fr/
```

**Résultat observé.** La construction a copié `setup.sh` dans l’image, MariaDB était `Healthy` et WordPress a démarré. Après le redémarrage de NGINX, `curl` a affiché `HTTP/1.1 200 OK`. Le site existant répond avec le nouveau script de démarrage.

### Vérifier l’installation automatique sur deux volumes neufs

Tu as démarré WordPress sous le nom de projet `inception-wp-test`. Compose a lancé sa dépendance MariaDB et attendu qu’elle devienne `Healthy`.

```bash
sudo docker compose -p inception-wp-test up -d --no-build wordpress
```

`-p` donne au test son propre réseau et ses propres volumes. `--no-build` réutilise les images déjà construites. **Résultat observé.** Compose a créé `inception-wp-test_inception`, `inception-wp-test_mariadb_data` et `inception-wp-test_wordpress_data`, puis démarré les deux conteneurs de test.

```bash
sudo docker compose -p inception-wp-test exec -T wordpress \
  timeout 45s bash -c 'until (: < /dev/tcp/127.0.0.1/9000) 2>/dev/null; do sleep 1; done' &&
  sudo docker compose -p inception-wp-test exec -T --user www-data wordpress \
    wp --path=/var/www/wordpress --url=https://gpelmard42.42.fr \
    user list --fields=user_login,roles
```

La première commande attend l’ouverture du port de PHP-FPM, avec une limite de 45 secondes. Dans `start.sh`, PHP-FPM se lance après l’exécution de `setup.sh`. **Résultat observé.** WP-CLI a affiché `gpelmard42` avec le rôle `administrator` et `lecteur42` avec le rôle `subscriber`. Sur ces deux volumes nouvellement créés, le simple démarrage a installé le site et ses comptes.

### Contrôler les journaux et arrêter le projet de test

Tu as comparé les journaux de WordPress aux deux mots de passe actuels. `awk` lit les valeurs depuis les fichiers secrets, les compare aux lignes reçues sur son entrée standard et renvoie un statut sans afficher les valeurs. `pipefail` propage aussi une erreur de lecture des journaux.

```bash
(
  set -o pipefail
  sudo docker compose -p inception-wp-test logs --no-color wordpress |
    awk '
      FILENAME != "-" {
        if (length($0)) password[++count] = $0
        next
      }
      {
        for (i = 1; i <= count; i++)
          if (index($0, password[i])) found = 1
      }
      END { exit (count != 2 || found) }
    ' ~/.inception-secrets/wp_owner_password \
      ~/.inception-secrets/wp_member_password -
) && echo "Aucun des deux mots de passe trouvé dans les journaux" &&
  sudo docker compose -p inception-wp-test stop wordpress mariadb
```

**Résultat observé.** Le message de réussite confirme qu’aucun des deux mots de passe n’a été trouvé dans les journaux WordPress de cette installation. Compose a affiché `Stopped` pour les deux conteneurs du projet `inception-wp-test`. Les volumes de test sont conservés.

### Démarrer NGINX quand PHP-FPM est prêt

Dans `docker-compose.yml`, tu as ajouté un contrôle de santé sous le service `wordpress`.

```yaml
    healthcheck:
      test: ["CMD", "bash", "-c", ": < /dev/tcp/127.0.0.1/9000"]
      interval: 2s
      timeout: 3s
      retries: 20
      start_period: 10s
```

Bash tente d’ouvrir le port `9000` depuis le conteneur WordPress. PHP-FPM commence à écouter après l’exécution de `setup.sh`.

Sous `nginx`, tu as ajouté la dépendance envers WordPress.

```yaml
    depends_on:
      wordpress:
        condition: service_healthy
        restart: true
```

`service_healthy` fait attendre NGINX jusqu’à ce que le contrôle réussisse. Dans ce bloc `depends_on`, `restart: true` demande à Compose de redémarrer NGINX à la suite d’une mise à jour ou d’un redémarrage de WordPress initié par Compose. [Ordre de démarrage dans Docker Compose](https://docs.docker.com/compose/how-tos/startup-order/)

```bash
sudo docker compose config -q &&
  sudo docker compose up -d &&
  sudo docker compose ps
```

**Résultat observé.** MariaDB et WordPress étaient `Up (healthy)` et NGINX était `Up`. Seul NGINX affichait un port publié, `443/tcp`, en IPv4 et IPv6.

### Accéder au site par son nom dans Debian

Dans la session SSH de la VM, tu as ouvert `/etc/hosts` avec `sudo nano /etc/hosts` et ajouté cette entrée.

```text
127.0.0.1 gpelmard42.42.fr
```

Cette entrée associe le nom du site à l’adresse locale de la VM. Debian peut maintenant résoudre le nom pour les commandes et applications lancées dans la VM.

```bash
getent hosts gpelmard42.42.fr
curl -sSI --cacert ~/.inception-tls/site.crt https://gpelmard42.42.fr/
```

**Résultat observé.** `getent` a affiché `127.0.0.1 gpelmard42.42.fr`. `curl` a obtenu `HTTP/1.1 200 OK` sans option `--resolve`. `--cacert` sert toujours à faire confiance au certificat de test.

### Activer le redémarrage automatique des conteneurs

Dans `docker-compose.yml`, tu as ajouté `restart: unless-stopped` à chacun des services `nginx`, `wordpress` et `mariadb`, au même niveau que `image` et `build`.

```yaml
    restart: unless-stopped
```

Docker relance un conteneur si son processus principal s’arrête. Un arrêt volontaire du conteneur avec `docker compose stop` est respecté. Le `restart: true` sous `depends_on` sert, lui, quand Compose redémarre ou met à jour la dépendance. [Politiques de redémarrage Docker](https://docs.docker.com/engine/containers/start-containers-automatically/)

```bash
sudo docker compose config -q &&
  sudo docker compose up -d &&
  sudo docker inspect \
    --format '{{.Name}} {{.HostConfig.RestartPolicy.Name}}' \
    srcs-nginx-1 srcs-wordpress-1 srcs-mariadb-1
```

**Résultat observé.** MariaDB et WordPress sont redevenus `Healthy`, puis NGINX a démarré. `docker inspect` a affiché `unless-stopped` pour les trois conteneurs.

### Vérifier la relance automatique de NGINX

Tu as consulté le compteur de Docker, puis demandé à NGINX d’arrêter son processus principal depuis l’intérieur du conteneur. [Commandes de contrôle NGINX](https://nginx.org/en/docs/beginners_guide.html)

```bash
sudo docker inspect --format 'état={{.State.Status}} redémarrages={{.RestartCount}}' srcs-nginx-1
sudo docker compose exec -T nginx nginx -s stop
```

Quelques secondes après, tu as vérifié l’état du même conteneur et l’accès au site.

```bash
sudo docker inspect --format 'état={{.State.Status}} redémarrages={{.RestartCount}}' srcs-nginx-1
curl -sSI --cacert ~/.inception-tls/site.crt https://gpelmard42.42.fr/
```

**Résultat observé.** Le compteur est passé de `0` à `1`, l’état est revenu à `running` et l’accueil a répondu `HTTP/1.1 200 OK` en HTTPS. Docker a relancé le conteneur NGINX selon sa politique de redémarrage.

### Créer un article pour le test de persistance

Depuis `~/Inception/srcs`, tu as créé un article publié dans le site principal et gardé son identifiant dans la variable `article_id`.

```bash
article_id=$(sudo docker compose exec -T --user www-data wordpress \
  wp --path=/var/www/wordpress --url=https://gpelmard42.42.fr \
  post create --post_title="Test de persistance" \
    --post_content="Cet article doit rester après la recréation des conteneurs." \
    --post_status=publish --porcelain) &&
  printf 'Article créé, ID %s\n' "$article_id"
```

`--porcelain` renvoie uniquement l’identifiant. **Résultat observé.** L’article `Test de persistance` a reçu l’ID `4`. Pour le test du volume de fichiers, l’import d’une image nécessite d’abord une extension PHP de traitement d’images, comme GD.

### Activer GD et importer un PNG de test

Tu as ajouté `php8.2-gd` aux paquets de `requirements/wordpress/Dockerfile`. GD permet à PHP de traiter les images, notamment lors de l’import dans la médiathèque. [Paquet GD pour Debian 12](https://packages.debian.org/bookworm/php8.2-gd)

```bash
sudo docker compose up -d --build &&
  sudo docker compose exec -T wordpress php -m | grep -x gd
```

**Résultat observé.** WordPress et MariaDB étaient `Healthy`, NGINX a démarré et `php -m` a listé `gd`. Tu as écrit le PNG de test dans le dossier temporaire du conteneur avant de l’importer.

```bash
sudo docker compose exec -T --user www-data wordpress \
  sh -c 'base64 -d > /tmp/inception-persistance.png' <<'PNG'
iVBORw0KGgoAAAANSUhEUgAAABAAAAAQCAIAAACQkWg2AAAAFklEQVR4nGOQSVlAEmIY1TCqYfhqAACY2CAQbkhWjwAAAABJRU5ErkJggg==
PNG

sudo docker compose exec -T --user www-data wordpress \
  wp --path=/var/www/wordpress --url=https://gpelmard42.42.fr \
  media import /tmp/inception-persistance.png \
    --post_id=4 --title="Image de persistance" --porcelain
```

`base64 -d` reconstitue le fichier PNG à partir du texte. `wp media import` copie l’image dans le dossier des médias et `--post_id=4` la rattache à l’article. **Résultat observé.** WP-CLI a affiché `5`, l’identifiant du média.

### Relever l’état avant la recréation des conteneurs

Tu as demandé l’article `4` en HTTPS et recherché sa phrase de test dans le HTML. Tu as ensuite obtenu l’adresse du média `5` auprès de WordPress pour télécharger le PNG.

```bash
curl -fsSL --cacert ~/.inception-tls/site.crt \
  'https://gpelmard42.42.fr/?p=4' |
  grep -F 'Cet article doit rester après la recréation des conteneurs.'

media_url=$(sudo docker compose exec -T --user www-data wordpress \
  wp --path=/var/www/wordpress --url=https://gpelmard42.42.fr \
  eval 'echo wp_get_attachment_url(5);') &&
  curl -fsS --cacert ~/.inception-tls/site.crt \
    -o /dev/null -w '%{http_code} %{content_type} %{size_download} octets\n' \
    "$media_url"
```

**Résultat observé.** L’article contient la phrase attendue. Le téléchargement a affiché `200 image/png 79 octets`. Ces deux résultats forment le point de comparaison pour le contrôle après recréation.

### Vérifier la persistance après recréation des conteneurs

Tu as recréé les trois conteneurs du projet principal. Compose a conservé les volumes nommés montés dans MariaDB et WordPress.

```bash
sudo docker compose up -d --build --force-recreate &&
  sudo docker compose ps
```

La colonne `CREATED` a confirmé que les trois conteneurs venaient d’être recréés. MariaDB et WordPress étaient `healthy`, puis NGINX servait de nouveau le site.

```bash
curl -fsSL --cacert ~/.inception-tls/site.crt \
  'https://gpelmard42.42.fr/?p=4' |
  grep -Fo 'Cet article doit rester après la recréation des conteneurs.'

curl -fsS --cacert ~/.inception-tls/site.crt \
  -o /dev/null -w '%{http_code} %{content_type} %{size_download} octets\n' \
  "$media_url"
```

**Résultat observé.** Le texte de l’article est toujours présent et la même URL télécharge le PNG avec `200 image/png 79 octets`. L’article montre que les données MariaDB ont persisté. Le téléchargement montre que le fichier a persisté dans le volume WordPress partagé avec NGINX.

### Regrouper l’installation des paquets dans le Dockerfile WordPress

Le Dockerfile WordPress utilise une seule instruction pour actualiser l’index APT et installer les paquets nécessaires, y compris GD.

```dockerfile
RUN apt-get update \
    && apt-get install -y ca-certificates curl php8.2-fpm php8.2-mysql php8.2-gd
```

```bash
sudo docker compose up -d --build
```

**Résultat observé.** Le journal de construction affiche une seule étape `apt-get` pour l’image WordPress. Les deux services MariaDB et WordPress sont `Healthy`, puis NGINX a démarré.

### Préparer le lancement depuis la racine du projet

Tu as créé `Makefile` à la racine de `~/Inception`, au même niveau que `srcs`. `ls` a affiché `Makefile` et `srcs`. Le test a identifié un prérequis manquant dans la VM Debian. La commande `make` est fournie par le paquet `make`, à installer dans la VM pour valider les cibles du fichier.

```makefile
COMPOSE := cd srcs && sudo docker compose

.PHONY: all up stop down ps

all: up

up:
	$(COMPOSE) up -d --build

stop:
	$(COMPOSE) stop

down:
	$(COMPOSE) down

ps:
	$(COMPOSE) ps
```

`all` est la cible par défaut et déclenche `up`. Compose est exécuté dans `srcs` afin d’utiliser le même projet et le même fichier `.env` que lors des tests précédents. Les recettes commencent par une tabulation. `stop` arrête les conteneurs. `down` retire les conteneurs et le réseau. Les deux commandes conservent les volumes nommés.

```bash
cd ~/Inception
make -n && make && make ps
```

`make -n` affiche la commande prévue. **Résultat observé.** `make` a construit les images et lancé la pile. `make ps` a affiché MariaDB et WordPress `healthy`, ainsi que NGINX `Up` avec le port `443` publié.

### Confirmer le chemin des données sur la VM

```bash
sudo docker volume inspect \
  --format '{{.Name}} -> {{.Mountpoint}}' \
  srcs_mariadb_data srcs_wordpress_data
```

**Résultat observé.** Les deux volumes nommés sont stockés sous `/home/gpelmard42/data/`.

| Volume | Répertoire des données dans la VM |
|---|---|
| `srcs_mariadb_data` | `/home/gpelmard42/data/docker/volumes/srcs_mariadb_data/_data` |
| `srcs_wordpress_data` | `/home/gpelmard42/data/docker/volumes/srcs_wordpress_data/_data` |

### Tester la connexion à l’administration en HTTPS

Dans Debian, tu as chargé `wp-login.php` avec `curl`, qui a enregistré le cookie de test dans un fichier temporaire privé. Tu as soumis le formulaire avec `gpelmard42` et transmis le mot de passe directement depuis son fichier via l’entrée standard de `curl`. La dernière requête a utilisé le cookie de session pour ouvrir `/wp-admin/`.

```bash
(
  set -euo pipefail
  umask 077
  site=https://gpelmard42.42.fr
  cert="$HOME/.inception-tls/site.crt"
  cookies=$(mktemp)
  trap 'rm -f -- "$cookies"' EXIT

  curl -fsS --cacert "$cert" -c "$cookies" \
    -o /dev/null "$site/wp-login.php"

  tr -d '\r\n' < "$HOME/.inception-secrets/wp_owner_password" |
    curl -fsS --cacert "$cert" -b "$cookies" -c "$cookies" \
      --data-urlencode 'log=gpelmard42' \
      --data-urlencode 'pwd@-' \
      --data-urlencode "redirect_to=$site/wp-admin/" \
      --data 'testcookie=1' \
      -o /dev/null "$site/wp-login.php"

  curl -fsS --cacert "$cert" -b "$cookies" \
    -o /dev/null -w 'Administration WordPress, HTTP %{http_code}\n' \
    "$site/wp-admin/"
)
```

`-c` écrit les cookies et `-b` les réutilise. `pwd@-` lit le mot de passe sur l’entrée standard. `trap` efface le fichier de cookies lorsque le bloc se termine. **Résultat observé.** La dernière ligne affiche `Administration WordPress, HTTP 200`. Le compte administrateur a ouvert le tableau de bord via NGINX en HTTPS.

### Écrire la documentation utilisateur

Tu as créé `USER_DOC.md` à la racine de `~/Inception`. Le document décrit les services, le lancement et l’arrêt, l’accès HTTPS, la gestion des identifiants et les contrôles de fonctionnement.

```bash
cd ~/Inception
wc -l USER_DOC.md
grep -n '^## ' USER_DOC.md
```

**Résultat observé.** Le fichier contient 35 lignes et les cinq sections attendues sont présentes.

### Écrire la documentation développeur

Tu as créé `DEV_DOC.md` à la racine de `~/Inception`. Il décrit les prérequis d’une VM neuve, le réglage `data-root`, la préparation de `.env`, des secrets et du certificat TLS, les commandes de lancement et la persistance des volumes.

```bash
wc -l DEV_DOC.md
grep -n '^## ' DEV_DOC.md
```

**Résultat observé.** Le fichier contient 110 lignes et les cinq sections attendues sont présentes.

### Vérifier le README en anglais

Tu as créé le `README.md` final dans `~/Inception` dans la VM. Il présente l’architecture, le lancement et les sources. Le tableau compare les machines virtuelles et les conteneurs, les secrets et les variables d’environnement, le réseau Docker et le réseau hôte, ainsi que les volumes nommés et les bind mounts. La section `Use of AI` décrit l’accompagnement et les vérifications faites dans la VM.

```bash
head -n 1 README.md
grep -n '^## ' README.md
ls -l Makefile README.md USER_DOC.md DEV_DOC.md
```

**Résultat observé.** Le README commence par `*This project has been created as part of the 42 curriculum by gpelmard42.*`. `grep` a confirmé `Description`, `Instructions` et `Resources`. Les trois documents et le `Makefile` sont présents à la racine du projet dans la VM.

### Identifier le dossier de travail avant le rendu Git

Dans la VM, tu as vérifié avec `git rev-parse --show-toplevel` si `~/Inception` se trouvait dans un dépôt. **Résultat observé.** Git a indiqué qu’aucun dépôt ne contient ce dossier. Les fichiers du projet sont bien présents localement dans la VM. Il reste à préparer le dépôt et à le rattacher au dépôt de rendu 42.

### Sauvegarder les sources sur le disque portable

Depuis Fedora, tu as créé `~/Inception-sources.tar.gz` à partir des sources de la VM, puis placé les fichiers extraits dans `Disque Dur Montage/Inception/Inception-sources`.

**Résultat observé.** Les 17 fichiers attendus sont présents sur le disque, dont `Makefile`, les trois documents, `srcs/docker-compose.yml`, `srcs/.env` et la configuration des trois services. Leur contenu correspond octet pour octet à l’archive Fedora. Les valeurs de `.env` correspondent aux paramètres non confidentiels documentés. Les mots de passe, la clé TLS et les données Docker sont gérés dans la VM.

### Exporter la VM pour la déplacer

Tu as arrêté `inception_local`, puis utilisé **File → Export Appliance** dans VirtualBox. Tu as choisi **Open Virtualization Format 1.0** avec un manifeste. Le fichier se trouve dans `Disque Dur Montage/Inception/Inception-VM/inception_local.ova`. Le `.ova` contient la VM et ses données locales. Le dossier `Inception-sources` contient les fichiers à remettre dans le dépôt 42.

**Résultat observé.** L’export de 2 224 026 624 octets contient le descripteur `.ovf`, le disque `.vmdk` et le manifeste `.mf`. Les sommes de contrôle du descripteur et du disque correspondent au manifeste. Le démarrage après import reste à tester sur l’autre poste.

### Comparer le projet avec la grille d’évaluation

Les [photos de la grille](evaluation/) précisent ce qui sera démontré. Les captures de fin répètent la section des bonus et la conclusion. Voici les vérifications de la partie obligatoire.

| Vérification | Ce que tu dois montrer |
|---|---|
| Préliminaires | Cloner le dépôt de rendu sur le poste utilisé. Préparer les secrets localement. Avant `make`, la grille demande de repartir avec une instance Docker vide. Cette purge doit viser la VM de test dédiée. |
| Lecture du projet | Montrer le `Makefile`, `srcs/`, les trois Dockerfiles, le README et le réseau `bridge`. Expliquer image, conteneur, VM et le rôle de Compose. |
| NGINX et TLS | Ouvrir le site WordPress configuré dans le navigateur sur `https://gpelmard42.42.fr/`. Vérifier que le port HTTP 80 est fermé et montrer TLS 1.2 ou TLS 1.3. |
| WordPress | Ajouter un commentaire avec `lecteur42`, puis se connecter avec `gpelmard42`, modifier une page depuis le tableau de bord et voir la modification sur le site. |
| MariaDB et volumes | Depuis `srcs`, `sudo docker compose exec mariadb mariadb wordpress -e 'SHOW TABLES;'` vérifie que la base est remplie. `docker volume inspect` montre que les deux volumes sont sous `/home/gpelmard42/data/`. |
| Persistance | Redémarrer la VM entière, relancer le projet et retrouver la modification faite sur le site. Le test précédent recréait les conteneurs. |
| Modification en direct | Le correcteur choisit une modification de configuration. Après l’édition, `make` reconstruit et relance le projet. Vérifier le fonctionnement avec la nouvelle configuration. |

La [consigne sur les scripts de démarrage](evaluation/IMG_0633.jpg) demande qu’ils démarrent les services au premier plan. Le script MariaDB initial lançait un serveur temporaire avec `mariadbd --skip-networking &`, puis le remplaçait par le serveur définitif.

Pour t’entraîner à la modification en direct, repère les trois usages du port PHP-FPM `9000`. Il figure dans `requirements/wordpress/conf/zz-inception.conf`, dans le contrôle de santé WordPress de `docker-compose.yml` et dans `fastcgi_pass` de `requirements/nginx/conf/site.conf`. Si ce port change, les trois réglages doivent correspondre.

### Valider le démarrage MariaDB au premier plan sur des volumes neufs

Dans la VM, `requirements/mariadb/tools/init.sh` produit le SQL d’initialisation avec `cat <<SQL`. `start.sh` prépare les tables système au besoin, écrit ce SQL dans `/run/inception-mariadb/init.sql` avec les permissions `0640`, puis lance `mariadbd` avec `exec` et `--init-file`.

Depuis `~/Inception/srcs`, on a vérifié la syntaxe des deux scripts avec `sh -n`, puis lancé le test suivant.

```bash
sudo docker compose -p inception-mariadb-verif up -d --build --wait wordpress
sudo docker compose -p inception-mariadb-verif exec -T --user www-data wordpress \
  wp --path=/var/www/wordpress --url=https://gpelmard42.42.fr \
  user list --fields=user_login,roles
```

Compose a créé deux volumes neufs pour le projet `inception-mariadb-verif`. MariaDB et WordPress sont passés à `Healthy`. WP-CLI a affiché `gpelmard42` avec le rôle `administrator` et `lecteur42` avec le rôle `subscriber`, ce qui confirme l’installation automatique sur la nouvelle base.

### Vérifier le site principal avec le démarrage MariaDB corrigé

Dans `~/Inception/srcs`, le projet de test a été arrêté. `sudo docker compose up -d --build --wait` a relancé le site principal avec ses volumes existants. Les trois services sont passés à `Healthy`. `sudo docker compose exec -T mariadb cat /proc/1/comm` a affiché `mariadbd`, ce qui confirme que MariaDB est le processus principal du conteneur. La requête HTTPS vers `https://gpelmard42.42.fr/` avec le certificat local a répondu `HTTP/1.1 200 OK`.

### Mettre à jour les sources sur le disque portable

Depuis Fedora, `scp -P 2222` a copié `start.sh` et `init.sh` de la VM vers `Disque Dur Montage/Inception/Inception-sources/srcs/requirements/mariadb/tools/`. Sur le disque, `sh -n` valide la syntaxe des deux fichiers. `start.sh` contient `exec mariadbd --user=mysql --init-file="$init_file"` à la ligne 20 et `init.sh` contient `cat <<SQL` à la ligne 27.

### Vérifier quel export OVA se trouve sur le disque portable

Le disque portable contient `Inception/Inception-VM/inception_local.ova`, daté du 27 novembre 2026 à 08 h 24 et pesant 2 204 420 608 octets. Les deux scripts MariaDB ont été lus dans le disque virtuel de cette archive et correspondent octet pour octet aux scripts corrigés dans `Inception-sources`. C’est le nouvel export. L’ancienne copie de 2 224 026 624 octets se trouve dans le dossier de travail sur Fedora.

### Démarrer la répétition de soutenance

L’OVA corrigée a été importée sous `inception_local 1`. Le journal VirtualBox confirme que la VM importée a démarré. Depuis Fedora, `ssh -p 2222 gpelmard42@127.0.0.1` a ouvert une session Debian dans cette VM.

Pour simuler le dépôt 42 hors campus, un bundle Git local a été créé avec les 17 fichiers de `Inception-sources` du disque portable. Un clone de contrôle sur Fedora contient le commit `6aaecad` et les 17 fichiers. Après transfert du bundle, `git clone --branch main ~/inception-repetition.bundle ~/evaluation` a créé le clone dans la VM importée. À sa racine, `ls` affiche `DEV_DOC.md`, `Makefile`, `README.md`, `srcs` et `USER_DOC.md`.

### Vérifier le clone et l’état initial de Docker

Dans `~/evaluation`, `git log -1 --oneline` affiche `6aaecad` sur `main` et `origin/main`. Depuis `srcs`, `sudo docker compose config -q` valide la configuration. `docker info` indique `/home/gpelmard42/data/docker` comme répertoire de stockage. `docker ps -a` et `docker volume ls` montrent que l’OVA a conservé le projet `srcs` en cours d’exécution ainsi que les conteneurs arrêtés et les volumes des essais précédents.

Dans VirtualBox, l’instantané `avant nettoyage docker` a été créé pour `inception_local 1`. Le journal confirme le retour de la VM à l’état `RUNNING` après la prise de l’instantané.

## 22. Étapes à venir jusqu’à la soutenance

| Étape à réaliser | Exemple de résultat à vérifier |
|---|---|
| Tester le démarrage depuis un clone du dépôt de rendu. | `make` démarre les trois services avec des images et volumes neufs. |
| Répéter les gestes en suivant la grille. | Le navigateur ouvre le site, l’abonné ajoute un commentaire, l’administrateur modifie une page et la modification survit au redémarrage de la VM. |
| Refaire une modification de configuration en direct. | Après édition, la reconstruction et le redémarrage laissent le service accessible avec le nouveau réglage. |

## Repères utiles dans la VM

| Commande | Exemple d’utilisation |
|---|---|
| `pwd` | Vérifier que le terminal est dans `~/Inception/srcs` avant une commande Compose. |
| `cd ..` | Depuis `requirements`, remonter à `srcs`. |
| `ls -a ~` | Retrouver `.inception-tls` dans ton dossier personnel. `-a` inclut les noms qui commencent par un point. |
| `ls -l` | Vérifier les propriétaires et permissions des fichiers dans le dossier courant. |
| `sudo docker compose ps -a` | Voir si les conteneurs tournent et quels ports sont publiés. |

## Mini-examen

1. Quelles commandes te permettent de montrer que la VM et le conteneur utilisent le même noyau ? Comment vois-tu que leurs fichiers viennent de deux versions de Debian différentes ?
2. Si tu modifies le Dockerfile de MariaDB, quelle commande reconstruit son image et relance uniquement son service ?
3. Que vérifient respectivement `--resolve` et `--cacert` dans ton test HTTPS ?
4. Que prouvent `mariadbd --version` et `SELECT VERSION();` dans tes deux tests MariaDB ?

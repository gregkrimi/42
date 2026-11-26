# Inception — mon carnet de projet

**Point de reprise.** La persistance de MariaDB est validée et un client temporaire a joint le serveur sur le réseau Docker. Le secret est monté dans `/run/secrets/db_password`, et `DB_NAME` et `DB_USER` valent bien `wordpress` dans le conteneur. La prochaine étape est de préparer le script qui utilisera ces paramètres pour initialiser la base.

Le carnet suit l’ordre dans lequel tu as travaillé, depuis Fedora jusqu’à la première requête SQL. Il reprend les fichiers que tu as écrits, les commandes que tu as utilisées et les résultats qui t’ont permis de vérifier chaque étape. Le [sujet Inception version 5.3](en.subject.pdf) sert de référence pour les contraintes de la soutenance.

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

## 15. Étapes à venir jusqu’à la soutenance

| Étape à réaliser | Exemple de résultat à vérifier |
|---|---|
| Ajouter le volume nommé des fichiers WordPress sous `/home/gpelmard42/data`. Le volume MariaDB a déjà passé le test de persistance. | Créer un fichier de test, recréer le conteneur et vérifier que le fichier est toujours là. |
| Initialiser la base et créer le compte SQL de WordPress. Configurer les variables dans `.env` et fournir les valeurs confidentielles avec les secrets. | Depuis le réseau Docker, le futur service WordPress peut se connecter à MariaDB avec son compte. |
| Construire le service WordPress avec PHP-FPM, puis relier NGINX à PHP-FPM. | Une requête HTTPS renvoie une page WordPress. On pourra créer un article puis vérifier qu’il survit à une recréation des conteneurs. |
| Configurer le nom `gpelmard42.42.fr`, vérifier le port 443 et les règles de redémarrage. | Le nom mène à l’installation locale et l’accès au site passe par NGINX en HTTPS. |
| Préparer le `Makefile`, valider un lancement depuis le dépôt et compléter les documents demandés. | Après configuration des secrets, le `Makefile` lance le projet. Le `README.md`, `USER_DOC.md` et `DEV_DOC.md` permettent de retrouver la procédure. |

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

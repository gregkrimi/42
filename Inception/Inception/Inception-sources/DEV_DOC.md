# Documentation développeur

## Préparer une VM neuve

Installer Debian 13 dans une machine virtuelle. Les chemins de ce guide supposent que le compte de la VM est `gpelmard42` et que le dépôt se trouve dans `~/Inception`. Les images des trois services sont construites à partir de Debian 12.

    sudo apt-get update
    sudo apt-get install -y docker.io docker-compose make openssl curl git
    sudo systemctl enable --now docker

Dans `/etc/hosts` de la VM, ajouter cette entrée pour accéder au site par son nom.

    127.0.0.1 gpelmard42.42.fr

## Configurer le stockage Docker

Sur une VM neuve, créer le dossier de stockage avant de lancer le projet.

    sudo mkdir -p -m 700 /home/gpelmard42/data/docker
    sudo mkdir -p /etc/docker

Ajouter le réglage `data-root` à `/etc/docker/daemon.json`. S’il contient déjà d’autres réglages, les conserver dans le même objet JSON.

    {
      "data-root": "/home/gpelmard42/data/docker"
    }

Valider la configuration, redémarrer Docker et vérifier son répertoire de données.

    sudo dockerd --validate --config-file=/etc/docker/daemon.json
    sudo systemctl restart docker
    sudo docker info --format '{{.DockerRootDir}}'

Sur une VM qui contient déjà des données Docker à conserver, prévoir leur migration avant de changer `data-root`.

## Préparer les variables, les secrets et le certificat

Renseigner `~/Inception/srcs/.env` avec les paramètres du site. Ce fichier contient les noms et les adresses utilisés par Compose.

    DB_HOST=mariadb
    DB_NAME=wordpress
    DB_USER=wordpress
    WP_URL=https://gpelmard42.42.fr
    WP_TITLE="Inception 42"
    WP_OWNER_USER=gpelmard42
    WP_OWNER_EMAIL=gpelmard42@example.test
    WP_MEMBER_USER=lecteur42
    WP_MEMBER_EMAIL=lecteur42@example.test

Sur une installation neuve, créer les fichiers secrets dans le dossier personnel du compte de la VM.

    mkdir -p -m 700 ~/.inception-secrets ~/.inception-tls
    (
      umask 077
      set -C
      openssl rand -hex 24 > ~/.inception-secrets/db_password
      openssl rand -hex 24 > ~/.inception-secrets/wp_owner_password
      openssl rand -hex 24 > ~/.inception-secrets/wp_member_password
    )

Créer le certificat autosigné et sa clé privée pour une installation neuve.

    (
      umask 077
      cd ~/.inception-tls &&
        openssl req -x509 -newkey rsa:2048 -noenc -days 365 \
          -keyout site.key -out site.crt \
          -subj "/CN=gpelmard42.42.fr" \
          -addext "subjectAltName=DNS:gpelmard42.42.fr"
    )

Compose monte les secrets sous `/run/secrets/` dans les services qui les utilisent. Conserver les mots de passe et la clé privée hors du dépôt Git.

## Construire et lancer le projet

Depuis la racine du dépôt, `make` construit les images et démarre les services.

    cd ~/Inception
    make
    make ps

Pour vérifier Compose et lancer les services directement, utiliser le dossier `srcs`.

    cd ~/Inception/srcs
    sudo docker compose config -q
    sudo docker compose up -d --build

Compose attend que MariaDB soit prête avant de démarrer WordPress. Le script de démarrage WordPress installe le site et ses deux comptes si nécessaire, puis lance PHP-FPM. NGINX démarre une fois PHP-FPM joignable.

## Maintenir les conteneurs et les volumes

Depuis la racine, `make ps` affiche l’état des services, `make stop` les arrête et `make down` retire les conteneurs et le réseau en conservant les volumes. Pour consulter les journaux depuis `srcs` :

    sudo docker compose logs --tail=50 mariadb wordpress nginx

Docker stocke les deux volumes nommés sous `/home/gpelmard42/data/docker/volumes/`.

| Volume | Montage dans les conteneurs | Données |
|---|---|---|
| `srcs_mariadb_data` | `/var/lib/mysql` dans MariaDB | Base, articles, comptes et réglages |
| `srcs_wordpress_data` | `/var/www/wordpress` dans WordPress et en lecture seule dans NGINX | Fichiers du site et médias |

Pour retrouver leurs répertoires exacts sur la VM :

    sudo docker volume ls
    sudo docker volume inspect \
      --format '{{.Name}} -> {{.Mountpoint}}' \
      srcs_mariadb_data srcs_wordpress_data

La recréation des conteneurs conserve les données des volumes nommés. Réserver `docker compose down -v` à une réinitialisation volontaire qui supprime ces données.

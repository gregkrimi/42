# Fiche mémo Inception

## 1. Se connecter à la VM

Depuis un terminal **Fedora**, avec la VM allumée.

```bash
ssh -p 2222 gpelmard42@127.0.0.1
```

L’invite `gpelmard42@Inception` indique que je suis dans Debian. Les commandes suivantes se font dans la VM.

## 2. Cloner le dépôt rendu

Le jour J, je remplace `ADRESSE_GIT_42` par l’adresse copiée sur l’Intra.

```bash
git clone 'ADRESSE_GIT_42' ~/evaluation
cd ~/evaluation
git remote -v
git log -1 --oneline
ls -la
```

Je montre le dépôt d’origine, le commit et les fichiers à la racine. `cat README.md` permet de montrer la première ligne et les sections demandées.

## 3. Nettoyer Docker avant le premier `make`

Dans la VM dédiée à la démo, cette étape **supprime les ressources Docker et les données de leurs volumes**. Je lance d’abord `sudo -i` et j’attends l’invite `root@Inception:~#`.

```bash
docker stop $(docker ps -qa)
docker rm $(docker ps -qa)
docker rmi -f $(docker images -qa)
docker volume rm $(docker volume ls -q)
docker network rm $(docker network ls -q) 2>/dev/null
exit
```

## 4. Construire, démarrer et montrer les services

```bash
cd ~/evaluation
make
make ps
ls -l srcs/requirements/{nginx,wordpress,mariadb}/Dockerfile
grep -Hn -m 1 '^FROM ' srcs/requirements/{nginx,wordpress,mariadb}/Dockerfile
sudo docker image ls
sudo docker network ls
```

Je montre les trois images, les trois conteneurs, NGINX sur `443->443/tcp` et le réseau `srcs_inception` en `bridge`. `make ps` exécute `docker compose ps` depuis `srcs`.

## 5. Vérifier HTTP, HTTPS et TLS

```bash
curl -sSI --max-time 5 http://gpelmard42.42.fr/
curl -fsSI --cacert ~/.inception-tls/site.crt https://gpelmard42.42.fr/
openssl s_client -connect gpelmard42.42.fr:443 \
  -servername gpelmard42.42.fr -verify_hostname gpelmard42.42.fr \
  -CAfile ~/.inception-tls/site.crt -verify_return_error -tls1_3 -brief </dev/null
```

Je montre l’échec sur le port 80, `200 OK` en HTTPS, puis `TLSv1.3` et `Verification: OK`. Dans Firefox, **Ctrl+Maj+E → recharger → requête principale → Sécurité** affiche aussi le protocole.

## 6. Vérifier WordPress et son volume

```bash
cd ~/evaluation/srcs
sudo docker compose ps
sudo docker volume ls
sudo docker volume inspect srcs_wordpress_data
```

Je montre le champ `Mountpoint` sous `/home/gpelmard42/data/`. Dans Firefox, je me connecte avec `lecteur42` pour commenter **Hello world!**, puis avec `gpelmard42` pour modifier **Sample Page**. Les mots de passe WordPress se trouvent dans `~/.inception-secrets/wp_member_password` et `~/.inception-secrets/wp_owner_password` sur Debian.

## 7. Montrer le volume MariaDB et ouvrir la base

```bash
cd ~/evaluation/srcs
sudo docker compose ps
sudo docker volume ls
sudo docker volume inspect srcs_mariadb_data
sudo docker compose exec mariadb mariadb --protocol=socket wordpress
```

Je montre le champ `Mountpoint` sous `/home/gpelmard42/data/`. À l’invite `MariaDB [wordpress]>`, je tape les requêtes suivantes.

```sql
SHOW TABLES;
SELECT COUNT(*) FROM wp_posts;
EXIT;
```

## 8. Prouver la persistance

```bash
uptime -s
sudo reboot
```

Après le redémarrage, je me reconnecte avec la commande SSH de l’étape 1.

```bash
cd ~/evaluation/srcs
uptime -s
sudo docker compose up -d
sudo docker compose ps
```

Je recharge `https://gpelmard42.42.fr/?page_id=2` et je montre que la phrase ajoutée est toujours visible.

## 9. Appliquer et vérifier une modification en direct

Je prends le cas demandé par l’évaluateur ci-dessous. Les exemples partent de la configuration du rendu. Après les modifications indiquées, je montre le diff et je reconstruis depuis la racine du clone.

```bash
cd ~/evaluation
git diff
make && make ps
```

### NGINX écoute sur 8080 dans le conteneur

1. Dans `srcs/requirements/nginx/conf/site.conf`, remplacer `listen 443 ssl;` par `listen 8080 ssl;`.
2. Dans `srcs/docker-compose.yml`, sous `nginx`, remplacer `"443:443"` par `"443:8080"`. Le port de la VM est à gauche, celui du conteneur à droite.
3. Relancer `make && make ps` et montrer `443->8080/tcp`. Ouvrir `https://gpelmard42.42.fr/` dans Firefox.

Si le correcteur demande d’ouvrir **`https://gpelmard42.42.fr:8080/`**, il faut publier le port 8080 de la VM. Avec le réglage `listen 8080 ssl;`, mettre `"8080:8080"` dans Compose. Mettre aussi `WP_URL=https://gpelmard42.42.fr:8080` dans `srcs/.env` pour l’initialisation sur des volumes neufs. Après `make`, mettre à jour les adresses de l’installation WordPress existante depuis `srcs`.

```bash
cd ~/evaluation/srcs
site_url='https://gpelmard42.42.fr:8080'
sudo docker compose exec -T --user www-data wordpress \
  wp --path=/var/www/wordpress option update home "$site_url" &&
sudo docker compose exec -T --user www-data wordpress \
  wp --path=/var/www/wordpress option update siteurl "$site_url"
```

Montrer `8080->8080/tcp` et le site dans Firefox sur `https://gpelmard42.42.fr:8080/`.

### WordPress utilise PHP-FPM sur 9001

1. Dans `srcs/requirements/wordpress/conf/zz-inception.conf`, mettre `listen = 0.0.0.0:9001`.
2. Dans `srcs/docker-compose.yml`, sous `wordpress`, remplacer `/dev/tcp/127.0.0.1/9000` par `/dev/tcp/127.0.0.1/9001` dans le contrôle de santé.
3. Dans `srcs/requirements/nginx/conf/site.conf`, mettre `fastcgi_pass wordpress:9001;`.
4. Relancer `make && make ps`. WordPress doit être `healthy`. Depuis `srcs`, tester le nouveau port et recharger une page dans Firefox.

```bash
cd ~/evaluation/srcs
sudo docker compose exec -T wordpress bash -c ': < /dev/tcp/127.0.0.1/9001' &&
  echo 'PHP-FPM écoute sur 9001'
```

### MariaDB écoute sur 3307

1. Dans `srcs/requirements/mariadb/conf/99-inception.cnf`, ajouter `port = 3307` sous `[mariadbd]`.
2. Dans `srcs/.env`, mettre `DB_HOST=mariadb:3307` pour la connexion WordPress.
3. Dans `srcs/docker-compose.yml`, sous `mariadb`, ajouter `"--port=3307"` à la commande `mariadb-admin` du contrôle de santé.
4. Relancer `make && make ps`. Depuis `srcs`, montrer le port du serveur et l’adresse utilisée par WordPress.

```bash
cd ~/evaluation/srcs
sudo docker compose exec -T mariadb mariadb --protocol=socket -e 'SELECT @@port;'
sudo docker compose exec -T wordpress printenv DB_HOST
```

Montrer `3307` et `mariadb:3307`, puis recharger **Sample Page** pour vérifier que WordPress lit toujours la base.

## Dépannage rapide

| Ce que je veux faire | Commande |
|---|---|
| Vérifier le fichier Compose depuis `srcs` | `sudo docker compose config -q` |
| Redémarrer NGINX depuis `srcs` | `sudo docker compose restart nginx` |
| Voir les dernières lignes du journal NGINX depuis `srcs` | `sudo docker compose logs --tail=30 nginx` |
| Arrêter les trois services depuis la racine du clone | `make stop` |

Le déroulé détaillé et les réponses à l’oral sont dans le [carnet de bord](CARNET_DE_BORD_EVALUATION.md).

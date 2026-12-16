# Documentation utilisateur

## Services

- **NGINX** reçoit les requêtes HTTPS sur le port 443.
- **WordPress et PHP-FPM** génèrent les pages du site et du tableau de bord.
- **MariaDB** conserve les articles, les comptes et les réglages.

## Démarrer et arrêter le site

Depuis `~/Inception` dans la VM Debian, lancer `make`.

`make stop` arrête les services. `make down` retire les conteneurs et le réseau du projet. Les deux commandes conservent les données dans les volumes nommés. Pour relancer le site, exécuter `make`.

## Accéder au site et à l’administration

- [Accueil du site](https://gpelmard42.42.fr/)
- [Administration WordPress](https://gpelmard42.42.fr/wp-admin/)

Dans la VM, `/etc/hosts` associe le nom du site à `127.0.0.1`. Pour accéder au site depuis un navigateur, la machine qui exécute ce navigateur doit pouvoir joindre la VM et résoudre le nom du site. Le certificat de test se trouve dans `~/.inception-tls/site.crt`.

## Gérer les identifiants

L’administrateur WordPress est `gpelmard42`. L’abonné est `lecteur42`. Les mots de passe utilisés à l’installation sont conservés dans `~/.inception-secrets/wp_owner_password` et `~/.inception-secrets/wp_member_password`. Le secret SQL se trouve dans `~/.inception-secrets/db_password`. Conserver ces fichiers hors du dépôt Git.

Pour changer le mot de passe d’un compte existant, ouvrir son profil WordPress et enregistrer le nouveau mot de passe. Mettre aussi à jour le fichier d’initialisation correspondant si une future installation doit réutiliser ce mot de passe.

## Vérifier le fonctionnement

Depuis `~/Inception`, lancer les commandes suivantes.

    make ps
    curl -fsSI --cacert ~/.inception-tls/site.crt https://gpelmard42.42.fr/

MariaDB et WordPress doivent apparaître `healthy`. NGINX doit apparaître `Up`, et l’accueil doit répondre `200 OK` en HTTPS.

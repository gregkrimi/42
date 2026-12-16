FROM debian:12
RUN apt-get update && apt-get install -y mariadb-server
RUN install -d -o mysql -g mysql /run/mysqld
COPY conf/99-inception.cnf /etc/mysql/mariadb.conf.d/99-inception.cnf
COPY tools/init.sh /usr/local/bin/init-mariadb
COPY tools/start.sh /usr/local/bin/start-mariadb
CMD ["sh", "/usr/local/bin/start-mariadb"]



#Plus précisément, apt-get install -y mariadb-server exécute le script d’installation du paquet Debian.
#Ce script contient une commande adduser qui crée le compte système mysql s’il manque.


#- RUN install -d crée le dossier /run/mysqld pendant la construction de l’image.
# -o mysql donne le dossier à l’utilisateur mysql, et -g mysql l’attribue au groupe du même nom.
# MariaDB a besoin d’y écrire pour préparer les connexions locales.
#- CMD lance mariadbd, le serveur, au démarrage du conteneur.
# --user=mysql lui demande de fonctionner avec le compte Linux mysql.
# C’est le compte qui fait tourner le programme.

#!/bin/sh
set -eu

: "${DB_NAME:?DB_NAME manquant}"
: "${DB_USER:?DB_USER manquant}"

db_password=$(cat /run/secrets/db_password)
: "${db_password:?Fichier db_password vide}"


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
db_grant_name=$(printf '%s\n' "$DB_NAME" | sed 's/_/\\_/g')
mariadb --protocol=socket <<SQL
CREATE DATABASE IF NOT EXISTS \`${DB_NAME}\` CHARACTER SET utf8mb4;
CREATE USER IF NOT EXISTS '${DB_USER}'@'%' IDENTIFIED BY '${db_password}';
ALTER USER '${DB_USER}'@'%' IDENTIFIED BY '${db_password}';
GRANT ALL PRIVILEGES ON \`${db_grant_name}\`.* TO '${DB_USER}'@'%';
SQL

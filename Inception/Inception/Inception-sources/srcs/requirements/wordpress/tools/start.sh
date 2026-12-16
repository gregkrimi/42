#!/bin/sh
set -eu

site_dir=/var/www/wordpress
mkdir -p "$site_dir"

if [ ! -f "$site_dir/.inception-core-ready" ] && [ ! -f "$site_dir/wp-config.php" ]; then
    cp -a /usr/src/wordpress/. "$site_dir/"
    touch "$site_dir/.inception-core-ready"
fi
install -d -m 0750 -o root -g www-data /run/wordpress
install -m 0400 -o www-data -g www-data \
    /run/secrets/db_password /run/wordpress/db_password
if [ ! -f "$site_dir/wp-config.php" ]; then
    install -m 0640 -o root -g www-data \
        /usr/local/share/wordpress/wp-config.php "$site_dir/.wp-config.php.tmp"
    mv "$site_dir/.wp-config.php.tmp" "$site_dir/wp-config.php"
fi
sh /usr/local/bin/setup-wordpress
exec php-fpm8.2 -F -O

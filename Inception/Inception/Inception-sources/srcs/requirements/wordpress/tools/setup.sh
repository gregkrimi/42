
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

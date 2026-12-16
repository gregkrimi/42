#!/bin/sh
set -eu

data_dir=/var/lib/mysql

if [ ! -d "$data_dir/mysql" ]; then
    mariadb-install-db --user=mysql --datadir="$data_dir" --skip-test-db
fi
mariadbd --user=mysql --skip-networking &
temporary_pid=$!

stop_temporary_server() {
    kill "$temporary_pid" 2>/dev/null || :
    wait "$temporary_pid" 2>/dev/null || :
}

trap stop_temporary_server EXIT
trap 'exit 1' INT TERM
attempts=0
until timeout 2s mariadb --protocol=socket -e "SELECT 1;" >/dev/null 2>&1; do
    attempts=$((attempts + 1))
    if [ "$attempts" -ge 30 ] || ! kill -0 "$temporary_pid" 2>/dev/null; then
        echo "Le serveur MariaDB temporaire ne répond pas." >&2
        exit 1
    fi
    sleep 1
done
sh /usr/local/bin/init-mariadb

mariadb-admin --protocol=socket shutdown
wait "$temporary_pid"
trap - EXIT INT TERM

exec mariadbd --user=mysql

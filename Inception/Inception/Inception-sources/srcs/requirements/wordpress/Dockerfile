
FROM debian:12

RUN apt-get update \
    && apt-get install -y ca-certificates curl php8.2-fpm php8.2-mysql php8.2-gd

RUN curl -fsSL https://github.com/wp-cli/wp-cli/releases/download/v2.12.0/wp-cli-2.12.0.phar \
      -o /usr/local/bin/wp \
    && chmod +x /usr/local/bin/wp

RUN mkdir -p /usr/src/wordpress \
    && wp core download --allow-root --version=7.1.5 --path=/usr/src/wordpress

RUN mkdir -p /run/php

COPY conf/zz-inception.conf /etc/php/8.2/fpm/pool.d/zz-inception.conf
COPY tools/start.sh /usr/local/bin/start-wordpress
COPY conf/wp-config.php /usr/local/share/wordpress/wp-config.php
COPY tools/setup.sh /usr/local/bin/setup-wordpress

CMD ["sh", "/usr/local/bin/start-wordpress"]

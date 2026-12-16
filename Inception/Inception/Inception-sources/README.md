*This project has been created as part of the 42 curriculum by gpelmard42.*

# Inception

## Description

Inception is a 42 system administration project that runs a WordPress site in a Debian virtual machine. It demonstrates how to build service images, connect containers, serve a site over HTTPS, and keep application data when containers are replaced.

### Architecture and design choices

- **NGINX** is the public entry point. It listens on port 443 with TLS 1.2 and 1.3, serves static files, and forwards PHP requests to PHP-FPM.
- **WordPress and PHP-FPM** run together in their own container. The startup scripts prepare the site files and install the site and its two users on a fresh database.
- **MariaDB** stores posts, accounts, and settings. Its startup scripts prepare the database and the WordPress SQL account.
- **Docker Compose** connects the three services on a dedicated bridge network. Health checks order startup, and Docker applies a restart policy to each container.

The repository contains the root `Makefile`, the Compose configuration in `srcs/`, and a Dockerfile for each service under `srcs/requirements/`. Each image is built from Debian 12. The service directories also contain their configuration files and startup scripts.

| Topic | First approach | Second approach | Choice in this project |
|---|---|---|---|
| Virtual machines and Docker | A VM runs a guest operating system with its own kernel. | Docker containers share the kernel of the machine that runs Docker. | A Debian VM hosts Docker. Each service runs in a separate container. |
| Secrets and environment variables | Secrets give selected services access to credentials through files. | Environment variables provide configuration values to processes. | Compose secrets supply passwords and the TLS key. `srcs/.env` supplies names and settings. |
| Docker and host networking | A bridge network gives containers their own network interfaces and service names. | Host networking shares the host network namespace. | A dedicated bridge connects the services. Only NGINX publishes a port on the VM. |
| Named volumes and bind mounts | Docker manages a named volume and its storage path. | A bind mount exposes a specific path from the host filesystem. | Two named volumes keep the database and site files under `/home/gpelmard42/data/`. |

## Instructions

Prepare the Debian VM, Docker storage, hostname, `.env`, secrets, and TLS certificate as described in the [developer documentation](DEV_DOC.md).

From the repository root, build and start the services.

    make
    make ps

In the VM, verify the HTTPS response using the local certificate.

    curl -fsSI --cacert ~/.inception-tls/site.crt https://gpelmard42.42.fr/

`make stop` stops the services. `make down` removes the containers and network while keeping the named volumes. See the [user documentation](USER_DOC.md) for website access and account management.

## Resources

- [Docker Compose documentation](https://docs.docker.com/compose/)
- [Docker named volumes](https://docs.docker.com/engine/storage/volumes/)
- [NGINX FastCGI documentation](https://nginx.org/en/docs/http/ngx_http_fastcgi_module.html)
- [WP-CLI command reference](https://developer.wordpress.org/cli/commands/)
- [MariaDB Server documentation](https://mariadb.com/docs/server/)

### Use of AI

AI was used as a tutor and drafting aid. It explained Docker and the request path through the services, helped draft Dockerfiles, Compose settings and startup scripts, suggested diagnostic commands, and helped organize the documentation. The learner applied the changes in the Debian VM and ran the checks for HTTPS, account creation, automatic restart, and volume persistence.

*This project has been created as part of the 42 curriculum by YOUR_42_LOGIN.*

# Inception — project and learning journal

> Work in progress. Replace `YOUR_42_LOGIN` above with your actual 42 login before submission. The infrastructure has not been implemented or tested yet.

## Description

Inception is a system administration project: the goal is to build and operate a small WordPress infrastructure using Docker inside a virtual machine.

A working website is one result. The learning objective is to understand how its services communicate, how their configuration controls their behavior, how data survives container replacement, and how to diagnose failures independently.

The reference is the local [Inception subject, version 5.3](en.subject.pdf). The learner has confirmed that this is their current subject on the 42 Intra. Requirements below come from that document; technical choices and learning progress are identified separately.

This README also records the training plan. Lessons and corrections take place in French in the tutoring conversation. This file is written in English because the subject requires it for the submitted README.

## Project description

### Planned architecture

```text
Visitor's browser
       |
       | HTTPS — port 443
       v
+---------------- Linux virtual machine ----------------+
| Three containers connected through a Docker network   |
|                                                      |
| [NGINX] <--> [PHP-FPM + WordPress] <--> [MariaDB]       |
|    |                   |                  |          |
|    +--------+----------+                  |          |
|             |                             |          |
| [Named volume: site files]  [Named volume: database]   |
+------------------------------------------------------+
```

The arrows between services represent requests and responses. The connections to volumes represent access to stored files.

| Component | Role |
| --- | --- |
| Virtual machine | A software-created computer with its own operating system and kernel. It hosts the project as required by the subject. |
| Linux and Debian | Linux is the kernel that manages system resources. Debian is a distribution built around it, with tools and software packages. Debian is the planned base for the service images. |
| Docker | Builds images and creates containers: isolated environments in which the services run. |
| Docker Compose | Describes and manages the services, their network, and their storage together. |
| NGINX | Receives web requests, handles HTTPS, serves static files, and forwards PHP requests to PHP-FPM. |
| WordPress | The content management application used to publish articles and manage the website. |
| PHP | The programming language used for much of WordPress. Its instructions run on the server. |
| PHP-FPM | Manages the processes that execute PHP code. A process is a running program. |
| MariaDB | Stores and retrieves structured information, including WordPress articles, settings, and user accounts. |
| Named volumes | Keep site files and database files independently of individual containers. |

### Why Docker is used

An image packages the files and default settings needed to create a container. A Dockerfile describes how to build that image. A container is an instance created from it, with its own execution environment and writable layer.

Docker separates the services and makes their installation reproducible from written instructions. Compose records how the services fit together. Persistent application data belongs in volumes so that replacing a container does not discard it.

The planned choices are Debian-based custom images, one container per required service, a dedicated Docker network, and two named volumes. The exact Debian release and configuration will be selected and explained during implementation; the subject requires the penultimate stable release of Debian or Alpine.

### Comparisons to understand and defend

| Comparison | Difference and relevance to this project |
| --- | --- |
| Virtual machines vs Docker containers | A VM runs its own kernel. Linux containers share their host's Linux kernel while isolating their execution environments. Inception uses both: containers run inside the required VM. |
| Secrets vs environment variables | Environment variables provide configuration values to programs. Docker secrets provide sensitive values as files made available to selected services. A `.env` file is required, but it is not an encrypted secret store. Secret files must also be kept out of Git. |
| Docker network vs host network | A dedicated Docker network connects containers while allowing only selected ports to be published. Host networking shares the host's network namespace. The subject forbids host networking. |
| Docker volumes vs bind mounts | A named volume is a Docker-managed storage resource with a lifecycle separate from its containers. A bind mount directly exposes a host path inside a container. Version 5.3 requires named volumes for both persistent stores and prohibits bind mounts for them. |

## Subject requirements to track

This is a working checklist, not a replacement for reading the subject. An unchecked item means compliance has not yet been demonstrated.

- [ ] Run the entire project inside a virtual machine.
- [ ] Put the required project configuration in `srcs/`.
- [ ] Provide a root `Makefile` that builds and sets up the application through `docker-compose.yml`.
- [ ] Use Docker Compose and write one Dockerfile per service.
- [ ] Build the service images from the permitted Debian or Alpine base; do not use ready-made NGINX, WordPress, or MariaDB images.
- [ ] Use the penultimate stable release of the chosen base distribution and avoid the `latest` tag.
- [ ] Give each image the same name as its corresponding service.
- [ ] Run NGINX, WordPress with PHP-FPM, and MariaDB in their respective containers.
- [ ] Make NGINX the only entry point for the mandatory infrastructure, on port 443, allowing TLS 1.2 or TLS 1.3 only.
- [ ] Configure `<login>.42.fr` to resolve to the appropriate local IP address, using the learner's actual login.
- [ ] Connect the services through an explicitly configured Docker network; do not use host networking or legacy links.
- [ ] Configure containers to restart after a crash.
- [ ] Run the actual services correctly rather than keeping containers alive with an artificial infinite loop, `tail -f`, or `sleep infinity`.
- [ ] Use two named volumes, one for WordPress site files and one for database data; do not use bind mounts for these stores.
- [ ] Store both volumes' data under `/home/<login>/data` on the Docker host, which is the VM in this project.
- [ ] Create two WordPress users, including an administrator whose username complies with the subject's restrictions on `admin` and `administrator` variants.
- [ ] Use environment variables and a `.env` file; never put passwords in Dockerfiles.
- [ ] Keep credentials, API keys, and passwords out of Git. Docker secrets are strongly recommended by the subject.
- [ ] Complete the English README, including the required comparisons and a truthful description of AI use.
- [ ] Provide root `USER_DOC.md` and `DEV_DOC.md` documentation as required by version 5.3.
- [ ] Verify service behavior, HTTPS, data persistence, and the ability to rebuild before evaluation.

The configuration requirements are mainly on the subject's numbered pages 4 and 7–11. README requirements are on pages 12–13; the additional documentation requirements are on page 14. Bonuses will be considered after the mandatory part works correctly.

## Instructions

### Current repository state

```text
Inception/
├── en.subject.pdf   # Confirmed subject: version 5.3
└── README.md        # Project outline and learning journal
```

There is currently no Makefile, Compose configuration, or service implementation. No installation, build, or startup command has been validated. Those instructions will be added as the corresponding files are written and understood.

For now, read the first lesson below and answer its questions in the tutoring conversation. No terminal command is needed for that exercise.

### How the training proceeds

1. Begin each concept with a simple definition and its purpose in Inception.
2. Explain the mechanism, introduce new terms, and use a concrete example or diagram.
3. Introduce commands only when useful; explain their arguments and effects before execution.
4. Discuss common mistakes and questions an evaluator might ask.
5. Let the learner attempt the exercise before showing a correction.
6. Review errors, update the learning journal, and proceed only when understanding is demonstrated.

Each chapter ends with a short assessment. The training ends with a complete mock evaluation. Repository changes require the learner's explicit authorization; creating this README has been authorized. The project will be implemented progressively, with each file explained line by line.

## Learning roadmap

| Chapter | Topics | Status |
| --- | --- | --- |
| 1. Understanding Inception | Purpose, subject requirements, architecture, service responsibilities | First lesson presented; answers pending |
| 2. Linux fundamentals | Debian, filesystem, terminal, users, groups, permissions, processes, services, packages, shell basics | Not started |
| 3. Networking fundamentals | Clients and servers, IP addresses, localhost, ports, TCP/UDP, DNS, HTTP/HTTPS, TLS certificates | Not started |
| 4. Docker fundamentals | VMs, images, containers, Dockerfiles, networks, volumes, environment variables, builds, lifecycle, commands | Not started |
| 5. Docker Compose | YAML configuration, services, networks, volumes, dependencies, ports, restart policies, `.env` | Not started |
| 6. NGINX | Web serving, request handling, proxying, FastCGI, HTTPS, certificates, configuration | Not started |
| 7. MariaDB | Databases, SQL, accounts, privileges, initialization, persistence, application connections | Not started |
| 8. WordPress and PHP | Content management, PHP execution, PHP-FPM, database access, automated installation | Not started |
| 9. Shell scripts | Variables, conditions, loops, functions, arguments, environment, errors, executable permissions, initialization | Not started |
| 10. Following a request | Browser to NGINX, PHP-FPM and WordPress, database interaction, response path | Not started |
| 11. Building the project | Directory layout, Makefile, Compose, Dockerfiles, service configuration, scripts, storage, networking, certificates | Not started |
| 12. Debugging | Startup failures, logs, database access, NGINX, PHP-FPM, permissions, network, volumes, certificates, persistence | Not started |
| 13. Evaluation preparation | Requirement checks, architecture explanations, technical choices, faulty configurations, practical changes, mock defense | Not started |

## First lesson — service responsibilities

A website works through cooperation between programs. A **client** sends a request; a **server** receives it and sends a response. In this example, the browser is the client and NGINX is the web server.

Imagine a library: NGINX is the reception desk, WordPress is the librarian preparing an answer, and MariaDB is the catalog storing information. PHP-FPM manages the execution of WordPress's PHP instructions.

When a visitor requests an article:

1. The browser sends a web request through an HTTPS connection to NGINX. HTTPS uses TLS to protect the connection.
2. NGINX forwards the PHP work to PHP-FPM using FastCGI, a protocol for communication between those programs.
3. PHP-FPM has a worker process execute WordPress's PHP code.
4. WordPress requests the required information from MariaDB, such as the article's title and text.
5. WordPress prepares a response, which returns through PHP-FPM and NGINX.
6. The browser receives the response and displays the page.

For an existing static file, such as an image, NGINX can respond directly. Not every request needs PHP execution or a database query.

WordPress site files and database files are different kinds of data. The site-files volume holds items such as application code and uploaded images. The database volume holds MariaDB's storage of articles, accounts, and settings. Both must persist when containers are replaced.

Common mistakes to avoid:

- Confusing WordPress with PHP-FPM: one is the application; the other manages PHP execution.
- Assuming NGINX executes PHP itself: in this architecture, it passes that work to PHP-FPM.
- Assuming all requests reach MariaDB: a static file can be served directly by NGINX.
- Treating a volume as a backup: a volume survives container replacement, but deleting its contents still deletes the data.

### Exercise — awaiting the learner's attempt

Answer in French, using your own words:

1. In two or three sentences, what must you build for Inception?
2. When a browser requests an article, what are the respective roles of NGINX, WordPress with PHP-FPM, and MariaDB?
3. Why does the project need separate storage for website files and database data?
4. A classmate says: “Every request must go through MariaDB, even to retrieve an image already stored on disk.” Do you agree? Explain why.

No correction is included yet: the learner must attempt the exercise first. Unclear terms should be identified and reviewed before progressing.

## Progress journal

| Item | Current record |
| --- | --- |
| Subject reference | Version 5.3; confirmed by the learner as the current Intra subject |
| Starting level | Beginner; no prior knowledge assumed |
| Current position | Chapter 1, first lesson |
| Concepts introduced | Service roles, client/request/response, overall architecture, containers, persistent storage |
| Understanding verified | None yet; reading a lesson does not demonstrate mastery |
| Successful exercises | None yet |
| Pending work | Answers to the four first-lesson questions |
| Topics to review | To identify from the learner's answers |
| Weak areas | Not assessed yet |
| Chapter assessments | None completed |
| Implementation and testing | Not started |

The next tutoring step is to correct these answers, clarify any confusion, and update this journal when a file update is authorized. Do not advance automatically to chapter 2.

## Resources

- [Local Inception subject, version 5.3](en.subject.pdf) — authoritative assignment reference confirmed for this learner.
- [Docker overview](https://docs.docker.com/get-started/docker-overview) — images, containers, and Docker's role.
- [What is Docker Compose?](https://docs.docker.com/get-started/docker-concepts/the-basics/what-is-docker-compose/) — describing an application composed of several services.
- [NGINX beginner's guide](https://nginx.org/en/docs/beginners_guide.html) — static files, request forwarding, and FastCGI.
- [NGINX HTTPS configuration](https://nginx.org/en/docs/http/configuring_https_servers.html) — TLS configuration and certificate use.
- [PHP-FPM manual](https://www.php.net/manual/en/book.fpm.php) — the PHP process manager used by this project.
- [About WordPress](https://wordpress.org/about/) — the application and its underlying technologies.

### AI use

AI has been used to read the local subject, explain the initial architecture, organize a progressive learning plan, prepare introductory questions, and draft this README. It has not implemented, deployed, or tested the infrastructure. The learner has not yet submitted exercise answers demonstrating understanding.

Future AI assistance and implementation work must be described accurately as they occur. Generated explanations and code must be checked, understood, and reviewed with peers, following the subject's learning guidance.

COMPOSE := cd srcs && sudo docker compose

.PHONY: all up stop down ps

all: up

up:
	$(COMPOSE) up -d --build

stop:
	$(COMPOSE) stop

down:
	$(COMPOSE) down

ps:
	$(COMPOSE) ps

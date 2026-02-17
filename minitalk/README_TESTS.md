# README Tests Minitalk

Ce fichier explique comment utiliser le script `test_minitalk.sh`.

## 1. Prerequis

- Etre dans le dossier du projet (racine `minitalk`)
- Avoir compile les binaires `server` et `client`
- Avoir les commandes systeme suivantes:
  - `bash`
  - `timeout`
  - `mktemp`
  - `grep`, `wc`, `tail`

## 2. Compilation

```bash
make
```

Le script verifie que `./server` et `./client` existent et sont executables.

## 3. Lancer la suite de tests

```bash
chmod +x test_minitalk.sh
./test_minitalk.sh
```

## 4. Ce que fait le script

- Lance `./server` en arriere-plan
- Envoie plusieurs messages avec `./client`
- Verifie:
  - cas simples (hello, phrase, symboles, etc.)
  - verification UTF-8 (emoji)
  - correspondance exacte message envoye / message affiche serveur
  - longueur moyenne/longue
  - mauvais arguments / mauvais PID (pas de blocage)
  - multi-clients en serie (sans `&`) avec timeout 1s/client
    - 2 clients => 2s max
    - 20 clients => 20s max
    - 200 clients => 200s max
  - stress (100 messages)
- Affiche un resume final:
  - `PASS`
  - `FAIL`

## 5. Lire les resultats

- Si tout passe: code retour `0`
- Si au moins un test echoue: code retour `1`
- En cas d'echec, un chemin de log serveur est affiche:
  - `Server log saved at: /tmp/...`

Tu peux ouvrir ce fichier log pour comprendre quel message manque ou quel test a casse.

## 6. Lancer apres une modification

Workflow conseille:

```bash
make re
./test_minitalk.sh
```

## 7. Note utile

Le test `bad_args_no_params` ne depend pas du texte d'erreur.
Il valide seulement que `./client` avec de mauvais arguments ne reste pas bloque (pas de hang).

## 8. Tests effectues par le script

Tests unitaires/fonctionnels:

- `basic_hello`: envoi simple `"hello"`
- `one_char`: envoi d'un seul caractere
- `empty_string`: envoi d'une chaine vide
- `spaces`: envoi d'espaces uniquement
- `sentence`: envoi d'une phrase
- `numbers`: envoi de chiffres
- `symbols`: envoi de symboles speciaux
- `emoji_utf8`: envoi de 2 emoji UTF-8 (validation transmission multioctet)
- `mixed`: envoi mixte (lettres/chiffres/symboles)
- `medium_len`: envoi d'une chaine de 80 caracteres
- `long_len_500`: envoi d'une chaine de 500 caracteres
- `bad_args_no_params`: execution `./client` sans arguments (verification no hang)
- `bad_pid_no_hang`: envoi avec PID invalide (verification no hang)
- `multi_two_clients_seq`: 2 clients en serie, timeout 1s/client
- `multi_twenty_clients_seq`: 20 clients en serie, timeout 1s/client
- `multi_two_hundred_clients_seq`: 200 clients en serie, timeout 1s/client
- `stress_100_messages`: 100 envois consecutifs

## 9. Utiliser ce script pour d'autres eleves

Si tu veux tester le projet d'un autre eleve avec ce script, verifie ces points:

1. Place `test_minitalk.sh` a la racine de son repo.
2. Compile son projet:

```bash
make
```

3. Verifie les binaires testes dans `test_minitalk.sh`:
   - `SERVER_BIN="./server"`
   - `CLIENT_BIN="./client"`

Si son projet utilise d'autres noms (ex: `server_bonus`, `client_bonus`), change ces 2 variables.

4. Le script ne depend pas de la sortie client (`ok!` ou autre).
La validation principale se fait via le log serveur: le message envoye doit etre retrouve exactement une fois.

5. Verifie les timeouts selon sa machine:
   - envoi unitaire: `run_client` utilise `timeout 5s`
   - tests multi-clients en serie: `timeout 1s` par client

Si sa machine est lente, augmente ces valeurs.

6. Lance les tests:

```bash
chmod +x test_minitalk.sh
./test_minitalk.sh
```

7. En cas d'echec, lis le log serveur affiche en fin de script (`/tmp/...`).

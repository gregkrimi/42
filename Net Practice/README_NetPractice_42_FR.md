# NetPractice 42 — README FR

> Objectif : comprendre comment résoudre NetPractice **sans recopier bêtement des IP GitHub**.
>
> Les valeurs exactes peuvent changer selon ton sujet / ton niveau.  
> La méthode reste toujours la même : **même réseau, masque, route, gateway, pas d’overlap**.

---

## 0. C’est quoi NetPractice ?

NetPractice est un projet réseau de 42 composé de 10 niveaux.  
Tu dois remplir des champs IP / masques / routes pour que les machines communiquent.

Dans chaque niveau, tu as souvent :

```txt
Client A ---- Switch ---- Client B
```

ou :

```txt
Client A ---- Router ---- Internet
```

Le but : faire en sorte que les paquets sachent :

1. **où aller**
2. **par quelle passerelle passer**
3. **comment revenir**

---

# 1. Les 4 règles à connaître

## Règle 1 — Deux machines directement connectées doivent être dans le même réseau

Exemple :

```txt
Client A: 192.168.1.10 /24
Client B: 192.168.1.20 /24
```

Avec `/24`, le réseau est :

```txt
192.168.1.0
```

Donc A et B sont dans le même réseau.

✅ OK.

Contre-exemple :

```txt
Client A: 192.168.1.10 /24
Client B: 192.168.2.20 /24
```

Réseau de A :

```txt
192.168.1.0
```

Réseau de B :

```txt
192.168.2.0
```

❌ Pas le même réseau.

---

## Règle 2 — La première et la dernière adresse d’un réseau sont interdites

Exemple avec :

```txt
192.168.1.0/24
```

Plage complète :

```txt
192.168.1.0   -> adresse réseau     ❌ interdit pour une machine
192.168.1.1   -> utilisable          ✅
...
192.168.1.254 -> utilisable          ✅
192.168.1.255 -> broadcast           ❌ interdit pour une machine
```

Donc pour une machine, tu peux utiliser :

```txt
192.168.1.1 à 192.168.1.254
```

---

## Règle 3 — Un routeur sépare plusieurs réseaux

Un routeur a plusieurs interfaces.

Exemple :

```txt
Client A ---- R1 ---- Client B
```

Le côté gauche et le côté droit doivent être dans **deux réseaux différents**.

```txt
Client A: 10.0.0.2/24
R1 gauche: 10.0.0.1/24

R1 droite: 20.0.0.1/24
Client B: 20.0.0.2/24
```

Visuel :

```txt
Réseau 1: 10.0.0.0/24
Client A -------- R1 gauche

Réseau 2: 20.0.0.0/24
R1 droite ------- Client B
```

✅ OK, les deux côtés du routeur ne se mélangent pas.

---

## Règle 4 — Pour sortir de son réseau, un client a besoin d’une route

Une route dit :

```txt
Destination  -> Gateway
```

Traduction :

```txt
Pour aller vers cette destination,
passe par cette passerelle.
```

Exemple :

```txt
Client A:
IP: 10.0.0.2/24

Route:
destination: default
gateway: 10.0.0.1
```

Cela veut dire :

```txt
Si Client A ne connaît pas la destination,
il envoie au routeur 10.0.0.1.
```

`default` veut dire :

```txt
0.0.0.0/0
```

Donc :

```txt
toutes les destinations
```

---

# 2. Mini table des masques utiles

| CIDR | Masque | Nombre d’IP | IP utilisables | Exemple de plage |
|---|---|---:|---:|---|
| /24 | 255.255.255.0 | 256 | 254 | .0 à .255 |
| /25 | 255.255.255.128 | 128 | 126 | .0-.127 ou .128-.255 |
| /26 | 255.255.255.192 | 64 | 62 | .0-.63, .64-.127, etc. |
| /27 | 255.255.255.224 | 32 | 30 | .0-.31, .32-.63, etc. |
| /28 | 255.255.255.240 | 16 | 14 | .0-.15, .16-.31, etc. |
| /29 | 255.255.255.248 | 8 | 6 | .0-.7, .8-.15, etc. |
| /30 | 255.255.255.252 | 4 | 2 | parfait pour routeur-routeur |

---

# 3. Comment calculer un réseau rapidement

## Exemple : IP `192.168.73.221` avec masque `/27`

`/27` = `255.255.255.224`

Le bloc vaut :

```txt
256 - 224 = 32
```

Donc les réseaux avancent par blocs de 32 :

```txt
192.168.73.0   - 192.168.73.31
192.168.73.32  - 192.168.73.63
192.168.73.64  - 192.168.73.95
192.168.73.96  - 192.168.73.127
192.168.73.128 - 192.168.73.159
192.168.73.160 - 192.168.73.191
192.168.73.192 - 192.168.73.223
192.168.73.224 - 192.168.73.255
```

L’IP `221` est dans :

```txt
192.168.73.192 - 192.168.73.223
```

Donc :

```txt
adresse réseau: 192.168.73.192
broadcast:      192.168.73.223
utilisables:    192.168.73.193 à 192.168.73.222
```

---

# 4. Méthode pour résoudre chaque niveau

Pour chaque niveau, fais toujours dans cet ordre :

```txt
1. Je regarde qui doit parler avec qui.
2. Je découpe le dessin en réseaux.
3. Pour chaque câble/switch :
   - même réseau
   - même masque logique
   - IP différentes
   - pas network/broadcast
4. Pour chaque routeur :
   - chaque interface appartient au réseau de son côté
   - deux interfaces différentes du routeur ne doivent pas être dans le même réseau
5. Pour chaque machine qui sort de son réseau :
   - route default
   - gateway = IP du routeur du même réseau
6. Pour Internet :
   - il faut une route de retour vers le réseau du client
```

---

# 5. Exemple complet niveau simple : deux clients

## Situation

```txt
Client A ---------------- Client B

A: 104.96.23.11 /24
B: champ vide /24
```

## Étape 1 — Trouver le réseau

`/24` veut dire :

```txt
255.255.255.0
```

Donc le réseau est :

```txt
104.96.23.0/24
```

Plage :

```txt
104.96.23.0   ❌ réseau
104.96.23.1   ✅
...
104.96.23.254 ✅
104.96.23.255 ❌ broadcast
```

## Étape 2 — Choisir une IP pour B

A utilise déjà :

```txt
104.96.23.11
```

Donc B peut être :

```txt
104.96.23.12
```

## Solution

```txt
A: 104.96.23.11 /24
B: 104.96.23.12 /24
```

## Image mentale

```txt
Réseau 104.96.23.0/24

104.96.23.11  <------>  104.96.23.12
Client A                Client B
```

---

# 6. Exemple complet avec `/27`

## Situation

```txt
Client A: 192.168.73.221
Client B: champ vide
Masque:   255.255.255.224
```

## Étape 1 — Convertir le masque

```txt
255.255.255.224 = /27
```

Bloc :

```txt
256 - 224 = 32
```

Plages :

```txt
.0   - .31
.32  - .63
.64  - .95
.96  - .127
.128 - .159
.160 - .191
.192 - .223
.224 - .255
```

`221` est dans :

```txt
192.168.73.192 - 192.168.73.223
```

## Étape 2 — Enlever les adresses interdites

```txt
192.168.73.192 ❌ réseau
192.168.73.223 ❌ broadcast
192.168.73.221 ❌ déjà pris par A
```

## Solution possible

```txt
Client B: 192.168.73.222
Masque:   255.255.255.224
```

## Image mentale

```txt
Réseau 192.168.73.192/27

.192 réseau ❌
.193 ✅
...
.221 Client A
.222 Client B
.223 broadcast ❌
```

---

# 7. Exemple complet avec routeur

## Situation

```txt
Client A ---- R1 ---- Client B
```

On choisit deux réseaux :

```txt
Côté gauche: 10.0.0.0/24
Côté droit:  20.0.0.0/24
```

## Solution IP

```txt
Client A:   10.0.0.2/24
R1 gauche:  10.0.0.1/24

R1 droite:  20.0.0.1/24
Client B:   20.0.0.2/24
```

## Routes

Client A veut aller vers Client B.  
Client B n’est pas dans le réseau `10.0.0.0/24`.

Donc Client A doit passer par R1 gauche :

```txt
Client A route:
destination: default
gateway:     10.0.0.1
```

Client B veut répondre à Client A.  
Client A n’est pas dans le réseau `20.0.0.0/24`.

Donc Client B doit passer par R1 droite :

```txt
Client B route:
destination: default
gateway:     20.0.0.1
```

## Image mentale

```txt
10.0.0.0/24                         20.0.0.0/24

Client A                            Client B
10.0.0.2                            20.0.0.2
   |                                    |
   | gateway 10.0.0.1                  | gateway 20.0.0.1
   v                                    v
R1 gauche ---------------------- R1 droite
10.0.0.1                         20.0.0.1
```

---

# 8. Exemple complet avec Internet

## Situation

```txt
Client A ---- R1 ---- Internet
```

## IP

```txt
Client A: 32.178.251.130/25
R1 LAN:   32.178.251.129/25
R1 NET:   32.178.251.226
Internet: connecté à R1 NET
```

## Route du client

Client A veut aller sur Internet :

```txt
Client A route:
destination: default
gateway:     32.178.251.129
```

## Route de retour d’Internet

Internet doit savoir revenir vers le réseau de Client A.

Client A est :

```txt
32.178.251.130/25
```

Avec `/25`, les plages sont :

```txt
32.178.251.0   - 32.178.251.127
32.178.251.128 - 32.178.251.255
```

`130` est dans :

```txt
32.178.251.128/25
```

Donc Internet doit avoir :

```txt
destination: 32.178.251.128/25
gateway:     IP de R1 côté Internet
```

---

# 9. Résumé des niveaux NetPractice

> Les IP exactes changent parfois.  
> Cette partie te donne la logique de solution, pas juste des nombres à copier.

## Level 1 — Même réseau simple

Objectif :

```txt
Deux clients connectés directement.
```

À faire :

```txt
- même réseau
- même masque
- IP différente
- pas adresse réseau
- pas broadcast
```

---

## Level 2 — Même réseau avec masque plus petit

Objectif :

```txt
Trouver une IP dans la même plage qu’un autre client.
```

Exemple avec `/27` :

```txt
IP donnée: 192.168.73.221
Masque:   255.255.255.224
Plage:    192.168.73.192 - 192.168.73.223
Solution possible: 192.168.73.222
```

---

## Level 3 — Switch

Un switch ne sépare pas les réseaux.

Donc :

```txt
Client A ---- Switch ---- Client B ---- Client C
```

Tout le monde doit être dans le même réseau.

À vérifier :

```txt
- tous les masques compatibles
- toutes les IP dans la même plage
- aucune IP identique
```

---

## Level 4 — Routeur simple

Un routeur sépare les réseaux.

```txt
Client A ---- Router ---- autre côté
```

Côté Client A :

```txt
Client A et interface du routeur = même réseau
```

Autre côté :

```txt
réseau différent
```

---

## Level 5 — Routes

Tu commences à remplir :

```txt
destination
gateway
```

Règle simple :

```txt
gateway = prochaine interface de routeur dans le même réseau que moi
```

Surtout pas l’IP du client lui-même.

---

## Level 6 — Internet

Internet doit pouvoir répondre.

Donc tu dois souvent remplir :

```txt
Client:
destination default
gateway routeur

Internet:
destination réseau du client
gateway routeur côté Internet
```

---

## Level 7 — Overlap

Piège principal :

```txt
Deux réseaux séparés par un routeur ne doivent pas se chevaucher.
```

Mauvais :

```txt
Réseau 1: 93.198.14.0/24
Réseau 2: 93.198.14.0/24
```

Bon :

```txt
Réseau 1: 93.198.14.0/28
Réseau 2: 93.198.14.64/28
Réseau 3: 93.198.14.240/28
```

---

## Level 8 — Plusieurs sous-réseaux dans une grosse plage

Tu as souvent une grande destination, par exemple :

```txt
49.175.13.0/26
```

Cela couvre :

```txt
49.175.13.0 - 49.175.13.63
```

Tu dois découper dedans, par exemple en `/28` :

```txt
49.175.13.0  - 49.175.13.15
49.175.13.16 - 49.175.13.31
49.175.13.32 - 49.175.13.47
49.175.13.48 - 49.175.13.63
```

Puis tu mets chaque petit réseau sur une partie différente du dessin.

---

## Level 9 — Plusieurs objectifs

Méthode :

```txt
1. Lis les goals un par un.
2. Pour chaque goal, demande :
   - d’où part le paquet ?
   - où doit-il aller ?
   - par quel routeur ?
   - comment revient-il ?
3. Remplis seulement les routes nécessaires.
```

Tous les champs de route ne sont pas forcément à remplir.

---

## Level 10 — Gros découpage

C’est souvent le niveau où tu dois éviter les overlaps.

Méthode :

```txt
1. Repère toutes les interfaces déjà fixées.
2. Liste chaque réseau séparé par routeur.
3. Calcule les plages déjà occupées.
4. Choisis les plages restantes.
5. Ajoute les routes de retour.
```

Exemple de découpage possible :

```txt
Réseau A: 70.101.30.0/25       -> .0 à .127
Réseau B: 70.101.30.128/26     -> .128 à .191
Réseau C: 70.101.30.192/26     -> .192 à .255
```

Mais attention : si tu as un lien routeur-routeur en `/30`, il prend seulement 4 IP :

```txt
70.101.30.252/30
Plage: .252 à .255
Utilisables: .253 et .254
```

---

# 10. Checklist avant de cliquer sur “Check again”

Coche mentalement :

```txt
[ ] Deux machines sur le même câble/switch ont le même réseau.
[ ] Deux interfaces différentes d’un routeur ne sont pas dans le même réseau.
[ ] Aucune IP n’est utilisée deux fois.
[ ] Aucune machine n’utilise l’adresse réseau.
[ ] Aucune machine n’utilise le broadcast.
[ ] Les gateways sont dans le même réseau que l’émetteur.
[ ] Les routes default pointent vers le prochain routeur.
[ ] Internet a une route de retour vers le réseau du client.
[ ] Les réseaux ne se chevauchent pas.
```

---

# 11. Astuce ultra importante

Quand tu vois :

```txt
destination: 192.168.1.50/24
```

Ce n’est pas vraiment “la machine 192.168.1.50”.

Avec `/24`, ça veut dire :

```txt
destination: 192.168.1.0/24
```

Car le masque garde seulement la partie réseau.

---

# 12. Mini exercices pour t’entraîner

## Exercice 1

```txt
A: 10.0.0.10/24
B: ?
```

Solution possible :

```txt
B: 10.0.0.11/24
```

Pas :

```txt
10.0.0.0   ❌ réseau
10.0.0.255 ❌ broadcast
10.0.0.10  ❌ déjà pris
```

---

## Exercice 2

```txt
A: 192.168.1.70/26
B: ?
```

`/26` = blocs de 64 :

```txt
.0 - .63
.64 - .127
.128 - .191
.192 - .255
```

`70` est dans :

```txt
192.168.1.64 - 192.168.1.127
```

Solution possible :

```txt
B: 192.168.1.71/26
```

Interdits :

```txt
192.168.1.64  ❌ réseau
192.168.1.127 ❌ broadcast
192.168.1.70  ❌ déjà pris
```

---

## Exercice 3

```txt
Client: 172.16.5.2/24
Routeur: 172.16.5.1/24
```

Route du client :

```txt
destination: default
gateway: 172.16.5.1
```

---

# 13. Ce qu’il faut retenir pour la soutenance

Tu dois pouvoir expliquer simplement :

```txt
Une IP appartient à un réseau selon son masque.
Le masque dit quelle partie est réseau et quelle partie est host.
Deux machines sans routeur doivent être dans le même réseau.
Un routeur connecte plusieurs réseaux différents.
Une route indique où envoyer les paquets qui sortent du réseau.
La gateway est la prochaine interface de routeur.
Internet doit aussi savoir répondre, donc il faut une route retour.
```

---

# 14. Sources consultées

Ressources GitHub / guides utiles trouvés :

- `lpaube/NetPractice` — guide NetPractice avec niveaux et explications.
- `ricardoreves/42-net-practice` — README + configs JSON des niveaux.
- `caroldaniel/42sp-cursus-netpractice` — guide notions réseau pour NetPractice.
- `tblaase/Net_Practice` — guide + solutions + avertissement sur les mauvaises solutions acceptées.
- GitBook 42 cursus — guide NetPractice Rank 04.

---

# 15. Phrase simple à garder en tête

```txt
Même câble = même réseau.
Routeur = réseaux différents.
Sortir du réseau = route + gateway.
Internet doit pouvoir revenir.
```

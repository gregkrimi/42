# NetPractice 42 — Pack d'entraînement avec exercices + corrections

> Objectif : t'entraîner sur les 10 niveaux de NetPractice avec des exercices progressifs.
>
> Important : les valeurs exactes peuvent changer selon la version du sujet ou le fichier généré par NetPractice. Donc ce README donne des exercices **équivalents** et des **solutions possibles**, pas une vérité unique à copier bêtement.

---

## 0. Les 4 règles à retenir

```txt
1. Même câble / même switch = même réseau IP.
2. Routeur = séparation entre plusieurs réseaux.
3. Une gateway doit être dans le même réseau que la machine.
4. Si la destination n'est pas dans mon réseau, j'utilise une route.
```

Image mentale :

```txt
Même réseau :
PC A ---------------- PC B
192.168.1.10/24      192.168.1.20/24
=> communication directe

Réseaux différents :
PC A ---- Routeur ---- PC B
10.0.0.2/24           20.0.0.2/24
=> besoin d'une gateway / route
```

---

## 1. Mini-table CIDR utile

```txt
/24 = 255.255.255.0     = 256 adresses = 254 machines
/25 = 255.255.255.128   = 128 adresses = 126 machines
/26 = 255.255.255.192   = 64 adresses  = 62 machines
/27 = 255.255.255.224   = 32 adresses  = 30 machines
/28 = 255.255.255.240   = 16 adresses  = 14 machines
/29 = 255.255.255.248   = 8 adresses   = 6 machines
/30 = 255.255.255.252   = 4 adresses   = 2 machines
```

Formule :

```txt
bits machines = 32 - CIDR
adresses totales = 2^(bits machines)
machines utilisables = adresses totales - 2
```

Pourquoi `- 2` ?

```txt
1 adresse réseau
1 adresse broadcast
```

---

# Exercice 1 — Deux petits réseaux simples

## Énoncé

Tu as deux réseaux séparés.

```txt
Réseau 1 :
Client A ---------------- Client B
A1 = 104.96.23.11/24      B1 = ?/24

Réseau 2 :
Client C ---------------- Client D
C1 = ?/16                 D1 = 211.191.60.74/16
```

Objectif :

```txt
A doit communiquer avec B.
C doit communiquer avec D.
```

## À remplir

```txt
B1 IP = ?
C1 IP = ?
```

## Méthode

Pour A/B :

```txt
A1 = 104.96.23.11/24
/24 => réseau = 104.96.23.0
plage utilisable = 104.96.23.1 à 104.96.23.254
```

Donc B doit être en `104.96.23.X`.

Pour C/D :

```txt
D1 = 211.191.60.74/16
/16 => réseau = 211.191.0.0
plage utilisable = 211.191.0.1 à 211.191.255.254
```

Donc C doit être en `211.191.X.X`.

## Correction possible

```txt
B1 = 104.96.23.12/24
C1 = 211.191.60.75/16
```

## Pourquoi ça marche ?

```txt
104.96.23.11/24 et 104.96.23.12/24
=> même réseau 104.96.23.0/24

211.191.60.75/16 et 211.191.60.74/16
=> même réseau 211.191.0.0/16
```

---

# Exercice 2 — /27 et /30

## Énoncé

```txt
Réseau A/B :
Client A ---------------- Client B
A1 = 192.168.73.221/?     B1 = ?/27

Réseau C/D :
Client C ---------------- Client D
C1 = 192.168.73.1/?       D1 = 192.168.73.2/?
```

Objectif :

```txt
A communique avec B.
C communique avec D.
```

## À remplir

```txt
A1 mask = ?
B1 IP   = ?
C1 mask = ?
D1 mask = ?
```

## Méthode pour A/B

`/27` veut dire :

```txt
32 - 27 = 5 bits machines
2^5 = 32 adresses par bloc
```

Les blocs du dernier octet sont :

```txt
0-31
32-63
64-95
96-127
128-159
160-191
192-223
224-255
```

`221` tombe dans :

```txt
192-223
```

Donc :

```txt
réseau    = 192.168.73.192/27
broadcast = 192.168.73.223
machines  = 192.168.73.193 à 192.168.73.222
```

## Correction possible

```txt
A1 = 192.168.73.221/27
B1 = 192.168.73.222/27

C1 = 192.168.73.1/30
D1 = 192.168.73.2/30
```

## Pourquoi C/D marche avec /30 ?

`/30` = blocs de 4 adresses.

```txt
192.168.73.0/30
192.168.73.0 = réseau
192.168.73.1 = machine possible
192.168.73.2 = machine possible
192.168.73.3 = broadcast
```

Donc `.1` et `.2` sont les deux seules machines possibles dans ce mini-réseau.

---

# Exercice 3 — Premier switch

## Énoncé

Un switch relie plusieurs machines du **même réseau**.

```txt
             Switch S1
          /     |      \
Client A       Client B       Client C
A1 = ?/25      B1 = 104.198.40.123/25   C1 = 104.198.40.124/?
```

Objectif :

```txt
A, B et C doivent communiquer ensemble.
```

## À remplir

```txt
A1 IP   = ?
C1 mask = ?
```

## Méthode

B est en :

```txt
104.198.40.123/25
```

`/25` = blocs de 128 :

```txt
104.198.40.0   à 104.198.40.127
104.198.40.128 à 104.198.40.255
```

`123` tombe dans :

```txt
104.198.40.0/25
```

Plage utilisable :

```txt
104.198.40.1 à 104.198.40.126
```

## Correction possible

```txt
A1 = 104.198.40.122/25
B1 = 104.198.40.123/25
C1 = 104.198.40.124/25
```

## Pourquoi ça marche ?

Les 3 machines sont dans :

```txt
104.198.40.0/25
```

Donc avec le switch, elles peuvent communiquer directement.

---

# Exercice 4 — Routeur présent, mais pas encore de routes

## Énoncé

```txt
                Switch S1
          /        |        \
Client A        Client B       Routeur R1
A1 = ?/24       B1 = 102.204.117.131/24   R1 = 102.204.117.130/24
```

Objectif :

```txt
A doit communiquer avec B et R1.
```

## À remplir

```txt
A1 IP = ?
```

## Méthode

B et R1 sont en :

```txt
102.204.117.X/24
```

Donc A doit aussi être en :

```txt
102.204.117.X/24
```

Attention :

```txt
102.204.117.0   = réseau
102.204.117.255 = broadcast
102.204.117.130 = déjà pris par R1
102.204.117.131 = déjà pris par B
```

## Correction possible

```txt
A1 = 102.204.117.132/24
```

## Pourquoi pas besoin de gateway ?

Parce que A, B et R1 sont tous dans le même réseau :

```txt
102.204.117.0/24
```

Donc communication directe.

---

# Exercice 5 — Première table de routage

## Énoncé

Deux clients doivent sortir de leur réseau par un routeur.

```txt
Client A ---------------- R1
A1 = 54.86.233.125/25     R1 = ?/?

Client B ---------------- R2
B1 = 140.219.150.253/18   R2 = ?/?
```

Objectif :

```txt
A doit avoir une route vers R1.
B doit avoir une route vers R2.
```

## À remplir

```txt
R1 IP/mask = ?
R2 IP/mask = ?
Route A destination = ?
Route A gateway     = ?
Route B destination = ?
Route B gateway     = ?
```

## Méthode pour A

A est :

```txt
54.86.233.125/25
```

`/25` :

```txt
54.86.233.0   à 54.86.233.127
```

Plage utilisable :

```txt
54.86.233.1 à 54.86.233.126
```

Donc R1 peut être :

```txt
54.86.233.126/25
```

## Méthode pour B

B est :

```txt
140.219.150.253/18
```

`/18` = masque `255.255.192.0`.

Dans le 3e octet, les blocs avancent par 64 :

```txt
0-63
64-127
128-191
192-255
```

`150` tombe dans :

```txt
128-191
```

Donc réseau :

```txt
140.219.128.0/18
```

R2 peut être :

```txt
140.219.150.254/18
```

## Correction possible

```txt
R1 = 54.86.233.126/25
R2 = 140.219.150.254/18

Route Client A :
destination = default
gateway     = 54.86.233.126

Route Client B :
destination = default
gateway     = 140.219.150.254
```

## Pourquoi `default` ?

`default` veut dire :

```txt
Si je veux aller vers une destination qui n'est pas dans mon réseau,
j'envoie à ma gateway.
```

La gateway doit toujours être dans le même réseau que le client.

---

# Exercice 6 — Internet + route de retour

## Énoncé

```txt
Client A ---- R1 ---- Internet

A1       = ?/25
R1 gauche= 32.178.251.226/25
R1 droite= 38.178.251.88/30
Internet = 38.178.251.89/30
```

Objectif :

```txt
A doit parler à Internet.
Internet doit pouvoir répondre à A.
```

## À remplir

```txt
A1 IP = ?
Route A destination = ?
Route A gateway     = ?
Route R1 destination = ?
Route R1 gateway     = ?
Route Internet destination = ?
Route Internet gateway     = ?
```

## Méthode

R1 gauche est :

```txt
32.178.251.226/25
```

`/25` donne deux blocs :

```txt
32.178.251.0   à 32.178.251.127
32.178.251.128 à 32.178.251.255
```

`.226` tombe dans :

```txt
32.178.251.128/25
```

Donc A doit être dans ce réseau.

## Correction possible

```txt
A1 = 32.178.251.227/25

Route A :
destination = default
gateway     = 32.178.251.226

Route R1 :
destination = default
gateway     = 38.178.251.89

Route Internet :
destination = 32.178.251.128/25
gateway     = 38.178.251.88
```

## Chemin aller

```txt
A veut aller sur Internet.
A voit que ce n'est pas dans 32.178.251.128/25.
A envoie à sa gateway 32.178.251.226.
R1 envoie vers Internet via 38.178.251.89.
```

## Chemin retour

```txt
Internet veut répondre à A.
A est dans 32.178.251.128/25.
Internet utilise sa route vers 32.178.251.128/25 via 38.178.251.88.
```

Point ultra important :

```txt
Le chemin aller ne suffit pas.
Il faut aussi le chemin retour.
```

---

# Exercice 7 — Éviter les overlaps

## Énoncé

```txt
Client A ---- R1 ---- R2 ---- Client C
```

On veut 3 réseaux séparés :

```txt
1. A  <-> R1
2. R1 <-> R2
3. R2 <-> C
```

Base disponible :

```txt
106.198.14.0/24
```

Objectif :

```txt
A doit communiquer avec C.
Les 3 réseaux ne doivent pas se chevaucher.
```

## À remplir

```txt
A1  IP/mask = ?
R11 IP/mask = ?
R12 IP/mask = ?
R21 IP/mask = ?
R22 IP/mask = ?
C1  IP/mask = ?
Routes de A, R1, R2, C = ?
```

## Méthode

Comme chaque lien ne contient que 2 interfaces, `/30` est parfait.

`/30` = 4 adresses :

```txt
réseau
machine 1
machine 2
broadcast
```

On découpe :

```txt
106.198.14.0/30     = A  <-> R1
106.198.14.148/30   = R1 <-> R2
106.198.14.252/30   = R2 <-> C
```

## Correction possible

```txt
Réseau A-R1 : 106.198.14.0/30
R11 = 106.198.14.1/30
A1  = 106.198.14.2/30

Réseau R1-R2 : 106.198.14.148/30
R12 = 106.198.14.149/30
R21 = 106.198.14.150/30

Réseau R2-C : 106.198.14.252/30
C1  = 106.198.14.253/30
R22 = 106.198.14.254/30
```

Routes :

```txt
Client A :
destination = default
gateway     = 106.198.14.1

Client C :
destination = default
gateway     = 106.198.14.254

R1 :
destination = default
gateway     = 106.198.14.150

R2 :
destination = default
gateway     = 106.198.14.149
```

## Pourquoi ça marche ?

Aller A vers C :

```txt
A -> R11 -> R12 -> R21 -> R22 -> C
```

Retour C vers A :

```txt
C -> R22 -> R21 -> R12 -> R11 -> A
```

Pas d'overlap :

```txt
106.198.14.0/30     = .0 à .3
106.198.14.148/30   = .148 à .151
106.198.14.252/30   = .252 à .255
```

---

# Exercice 8 — Plusieurs sous-réseaux derrière un routeur

## Énoncé

```txt
Internet ---- R1 ---- R2 ---- Client C
                    \
                     ---- Client D
```

Internet a une route de retour vers :

```txt
49.175.13.0/26
```

Donc tous les réseaux derrière R1/R2 doivent rentrer dans :

```txt
49.175.13.0 à 49.175.13.63
```

Objectif :

```txt
C et D doivent communiquer avec Internet.
Les réseaux ne doivent pas se chevaucher.
```

## Méthode

On découpe le `/26` en blocs `/28`.

`/28` = 16 adresses par réseau :

```txt
49.175.13.0/28    = .0  à .15
49.175.13.16/28   = .16 à .31
49.175.13.32/28   = .32 à .47
49.175.13.48/28   = .48 à .63
```

On utilise 3 blocs :

```txt
R1-R2 : 49.175.13.0/28
R2-C  : 49.175.13.16/28
R2-D  : 49.175.13.32/28
```

## Correction possible

```txt
Réseau R1-R2 : 49.175.13.0/28
R1 = 49.175.13.1/28
R2 = 49.175.13.2/28

Réseau R2-C : 49.175.13.16/28
R2 = 49.175.13.17/28
C  = 49.175.13.18/28

Réseau R2-D : 49.175.13.32/28
R2 = 49.175.13.33/28
D  = 49.175.13.34/28
```

Routes :

```txt
Client C :
destination = default
gateway     = 49.175.13.17

Client D :
destination = default
gateway     = 49.175.13.33

R2 :
destination = default
gateway     = 49.175.13.1

Internet :
destination = 49.175.13.0/26
gateway     = IP côté Internet de R1
```

## Pourquoi Internet utilise `/26` ?

Parce que `/26` couvre tout :

```txt
49.175.13.0 à 49.175.13.63
```

Donc une seule route peut couvrir plusieurs petits réseaux internes.

---

# Exercice 9 — Attention aux IP privées avec Internet

## Énoncé

Tu as plusieurs réseaux qui doivent communiquer avec Internet.

Piège : si un réseau doit être joignable depuis Internet dans NetPractice, évite les IP privées.

IP privées à éviter côté Internet :

```txt
10.0.0.0/8
172.16.0.0/12
192.168.0.0/16
```

Topologie simplifiée :

```txt
A/B ---- R1 ---- R2 ---- C
              \
               ---- D
```

Données :

```txt
A = 37.198.201.3/25
B = 37.198.201.2/25
R1 côté A/B = 37.198.201.1/25

Lien R1-R2 = 80.175.18.252/30

D = 49.198.224.31/18
```

Objectif :

```txt
A, B, C et D doivent pouvoir communiquer avec Internet.
```

## Mauvaise idée

```txt
C = 10.0.0.1/24
R2 = 10.0.0.254/24
```

Pourquoi ?

```txt
10.0.0.0/8 est une plage privée.
Internet ne route pas ce réseau dans NetPractice.
```

## Correction possible

```txt
Réseau A/B/R1 : 37.198.201.0/25
A   = 37.198.201.3/25
B   = 37.198.201.2/25
R11 = 37.198.201.1/25

Réseau R1-R2 : 80.175.18.252/30
R13 = 80.175.18.254/30
R21 = 80.175.18.253/30

Réseau R2-C : 11.0.0.0/24
C   = 11.0.0.1/24
R22 = 11.0.0.254/24

Réseau R2-D : 49.198.224.0/18
D   = 49.198.224.31/18
R23 = 49.198.224.32/18
```

Routes clients :

```txt
A : default via 37.198.201.1
B : default via 37.198.201.1
C : default via 11.0.0.254
D : default via 49.198.224.32
```

Routes routeurs :

```txt
R2 : default via 80.175.18.254

R1 : destination 11.0.0.0/24     via 80.175.18.253
R1 : destination 49.198.224.0/18  via 80.175.18.253
R1 : default vers Internet
```

Routes Internet :

```txt
Internet : destination 37.198.201.0/25 via R1
Internet : destination 11.0.0.0/24      via R1
Internet : destination 49.198.224.0/18  via R1
```

## Point à retenir

Dans un vrai réseau domestique, ta machine peut avoir `192.168.1.X` et sortir sur Internet grâce au NAT de ta box.

Mais dans NetPractice, il faut souvent penser :

```txt
Internet doit pouvoir faire le chemin retour vers l'IP affichée.
```

Donc les IP privées peuvent poser problème dans les niveaux Internet.

---

# Exercice 10 — Niveau complet : 4 réseaux + routes

## Énoncé

```txt
                  Internet
                      |
                     R1
                   /    \
              Switch    R2
              /   \     /  \
            H1    H2   H3  H4
```

On veut 4 réseaux :

```txt
1. H1/H2/Switch/R1
2. R1/R2
3. R2/H3
4. R2/H4
```

Tout doit être couvert par :

```txt
128.160.23.0/24
```

Objectif :

```txt
H1, H2, H3 et H4 doivent pouvoir communiquer avec Internet.
Les réseaux ne doivent pas se chevaucher.
Les routes aller et retour doivent exister.
```

## Découpage choisi

```txt
H1/H2/R1 : 128.160.23.0/25
R2/H4    : 128.160.23.128/26
R2/H3    : 128.160.23.192/30
R1/R2    : 128.160.23.252/30
```

Vérification des plages :

```txt
128.160.23.0/25     = .0   à .127
128.160.23.128/26   = .128 à .191
128.160.23.192/30   = .192 à .195
128.160.23.252/30   = .252 à .255
```

Elles ne se chevauchent pas.

## Correction possible

Réseau H1/H2/R1 :

```txt
R11 = 128.160.23.1/25
H1  = 128.160.23.2/25
H2  = 128.160.23.3/25
```

Réseau R1/R2 :

```txt
R13 = 128.160.23.253/30
R21 = 128.160.23.254/30
```

Réseau R2/H4 :

```txt
R23 = 128.160.23.129/26
H4  = 128.160.23.130/26
```

Réseau R2/H3 :

```txt
H3  = 128.160.23.193/30
R22 = 128.160.23.194/30
```

Routes des hôtes :

```txt
H1 : default via 128.160.23.1
H2 : default via 128.160.23.1
H3 : default via 128.160.23.194
H4 : default via 128.160.23.129
```

Routes des routeurs :

```txt
R2 : default via 128.160.23.253

R1 : destination 128.160.23.128/25 via 128.160.23.254
R1 : default vers Internet
```

Pourquoi `128.160.23.128/25` ?

```txt
128.160.23.128/25 couvre .128 à .255
```

Donc ça couvre à la fois :

```txt
R2/H4 = 128.160.23.128/26
R2/H3 = 128.160.23.192/30
R1/R2 = 128.160.23.252/30
```

Route Internet :

```txt
Internet : destination 128.160.23.0/24 via R1
```

## Chemin H3 vers Internet

```txt
H3
128.160.23.193
   |
   | default via 128.160.23.194
   v
R2
   |
   | default via 128.160.23.253
   v
R1
   |
   v
Internet
```

## Chemin retour Internet vers H3

```txt
Internet
   |
   | destination 128.160.23.0/24 via R1
   v
R1
   |
   | destination 128.160.23.128/25 via R2
   v
R2
   |
   | H3 est directement dans 128.160.23.192/30
   v
H3
```

---

# Checklist finale avant de cliquer sur Check again

```txt
[ ] Chaque interface a une IP unique.
[ ] Je n'ai pas donné l'adresse réseau à une machine.
[ ] Je n'ai pas donné le broadcast à une machine.
[ ] Les machines sur le même switch sont dans le même réseau.
[ ] Chaque gateway est dans le même réseau que la machine qui l'utilise.
[ ] Chaque route pointe vers le prochain routeur, pas vers la destination finale.
[ ] Le chemin retour existe.
[ ] Les réseaux séparés par des routeurs ne se chevauchent pas.
[ ] Si Internet est impliqué, j'évite les IP privées côté réseaux à joindre depuis Internet.
```

---

# Méthode ultra simple pour résoudre un niveau NetPractice

## Étape 1

Repère les groupes directement connectés :

```txt
même câble / même switch = même réseau
routeur = séparation
```

## Étape 2

Pour chaque groupe, calcule :

```txt
réseau
broadcast
plage utilisable
```

## Étape 3

Mets des IP valides :

```txt
pas réseau
pas broadcast
pas doublon
même réseau si lien direct
```

## Étape 4

Ajoute les routes :

```txt
Si destination hors réseau local : gateway
```

## Étape 5

Vérifie le retour :

```txt
A peut aller vers B ?
B peut revenir vers A ?
```

---

# Mini-exercice bonus depuis ton vrai PC

Tu avais une vraie route comme :

```txt
default via 192.168.1.203 dev wlp0s20f3 src 192.168.1.17
```

Traduction NetPractice :

```txt
Ton PC : 192.168.1.17/24
Gateway : 192.168.1.203
Route : default via 192.168.1.203
```

Donc ton réseau réel :

```txt
192.168.1.0/24
```

Broadcast :

```txt
192.168.1.255
```

Machines possibles :

```txt
192.168.1.1 à 192.168.1.254
```

---

# Sources utilisées pour préparer ce README

- Repos publics GitHub contenant des guides et/ou configurations d'entraînement NetPractice.
- Les fichiers `level1.json` à `level10.json` d'un repo public montrent bien une structure d'entraînement avec 10 niveaux.
- Plusieurs guides NetPractice expliquent les mêmes notions : IP, masque, switch, routeur, routes, `default`, overlaps et Internet.

Ce README reste volontairement pédagogique : il donne des exercices que tu peux refaire à la main, pas seulement une liste à recopier.

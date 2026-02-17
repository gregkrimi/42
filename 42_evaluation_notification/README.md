# 42 evaluation notification (instant)

Ce repo contient un userscript Tampermonkey qui detecte une nouvelle evaluation sur l'intra 42 et envoie une notification:

- locale (desktop)
- Telegram (optionnel)
- Discord (optionnel)

## Installation

1. Installe Tampermonkey:
   - Chrome/Brave/Edge: extension Tampermonkey
   - Firefox: extension Tampermonkey
2. Ouvre Tampermonkey, cree un nouveau script.
3. Copie-colle le contenu de `userscript/42-evaluation-alert.user.js`.
4. Sauvegarde le script.
5. Ouvre `https://intra.42.fr`, `https://profile.intra.42.fr` ou `https://profile-v3.intra.42.fr` et accepte les notifications navigateur.

## Config Telegram / Discord

Dans `userscript/42-evaluation-alert.user.js`, edite `ALERT_CHANNELS`:

```js
const ALERT_CHANNELS = {
  desktop: true,
  telegram: {
    enabled: true,
    botToken: "123456:ABCDEF...",
    chatId: "123456789",
  },
  discord: {
    enabled: true,
    webhookUrl: "https://discord.com/api/webhooks/...",
  },
};
```

### Telegram

1. Ouvre `@BotFather` dans Telegram.
2. Cree un bot avec `/newbot`, recupere le token.
3. Ecris au bot (au moins un message).
4. Recupere ton `chatId`:
   - ouvre: `https://api.telegram.org/bot<TON_TOKEN>/getUpdates`
   - lis `message.chat.id` dans la reponse JSON.
5. Renseigne `botToken` + `chatId`, puis `enabled: true`.

### Discord

1. Dans ton serveur: `Channel settings` -> `Integrations` -> `Webhooks`.
2. Cree un webhook et copie l'URL.
3. Colle cette URL dans `webhookUrl`, puis `enabled: true`.

## Utilisation

1. Garde un onglet Intra 42 ouvert (epingle si besoin).
2. Le script verifie la page toutes les 30 secondes + a chaque changement de DOM.
3. Quand une nouvelle evaluation apparait, la notification est envoyee vers les canaux actives.
4. Test manuel: appuie sur `Alt+Shift+E` pour envoyer une notif de test sur tous les canaux actifs.
5. Debug manuel: appuie sur `Alt+Shift+L` pour afficher dans la console les candidats detectes.
6. Premier lancement: il apprend l'etat courant sans notifier l'historique, puis alerte sur les nouvelles apparitions.

## Parametres utiles

Dans `userscript/42-evaluation-alert.user.js`:

- `CHECK_INTERVAL_MS`: frequence de polling (defaut: 30000 ms).
- `KEYWORDS`: mots/phrases utilises pour detecter les blocs (tu peux ajouter tes propres variantes, ex: `your code will be reviewed by`, `you will review`).
- `BLACKLIST_PHRASES`: phrases a ignorer completement (ex: `pending evaluations`).
- `SIGNATURE_TTL_MS`: duree de retention d'une signature anti-spam (defaut: 12h).
- `DEBUG.enabled`: active/desactive les logs console.
- `DEBUG.verboseCandidates`: affiche les premiers textes candidats a chaque scan.

Le script normalise les compteurs de temps (`45 min`, `44 min`, etc.) avant de creer la signature, pour eviter le spam quand le timer descend.
Le nom de la personne n'est pas normalise: si le nom change, une nouvelle alerte est envoyee.

## Logs

Les logs utilisent le prefixe `[42-eval-alert]` dans la console navigateur (F12).

Messages principaux:

- `Surveillance activee ...`: le script tourne bien.
- `Analyse de la page demarree/terminee`: un cycle de scan vient d'etre lance.
- `Aucune nouvelle evaluation detectee`: rien de neuf.
- `Nouvelle evaluation detectee (...)`: une nouvelle alerte a ete trouvee.
- `Notification locale envoyee ...`: notif desktop envoyee.
- `Envoi Telegram en cours...` puis `Envoi TELEGRAM reussi.`: Telegram OK.
- `Envoi Discord en cours...` puis `Envoi DISCORD reussi.`: Discord OK.
- `Echec envoi TELEGRAM/DISCORD ...`: erreur de config ou reseau.
- `Diagnostic manuel (Alt+Shift+L) ...`: liste de ce que le script reconnait sur la page.

## Limites

- Le script depend du texte present dans l'interface Intra.
- Si 42 change fortement le layout/texte, il faudra ajuster `KEYWORDS` ou la logique de detection.

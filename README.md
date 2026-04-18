# Serveur de jeu Socket en C

## Présentation

Ce projet implémente une architecture client-serveur simple en C utilisant des sockets TCP.

Il illustre la communication réseau, la synchronisation entre plusieurs clients et la logique de jeu de base gérée par un serveur.

L'application a été développée en deux étapes :

1. Un mode mono-client où le serveur joue contre le client.

2. Un mode multi-clients où le serveur sert d'arbitre entre deux clients.

---

## Fonctionnalités

### Mode mono-client
- Le client envoie un choix (un entier entre 0 et 2).

- Le serveur génère un choix aléatoire.

- Le serveur évalue le résultat et le renvoie au client.

- La partie se déroule sur trois manches maximum.

- Le client peut choisir de continuer ou d'interrompre la session.

- Fermeture correcte du socket à la fin de la communication.

### Mode multi-clients

- Deux clients se connectent au serveur.

- Le serveur synchronise les deux connexions.

- Chaque client envoie son choix. - Le serveur joue le rôle d'arbitre :

- Il compare les deux entrées

- Il détermine le résultat

- Il envoie le résultat aux deux clients

- Il gère le cycle de vie de la session et la déconnexion propre.

---

## Détails techniques

- Langage : C

- Communication : Sockets TCP

- Appels système utilisés :

- `socket`

- `bind`

- `listen`

- `accept`

- `connect`

- `send` / `recv`

- Modèle d'E/S bloquantes

---

## Structure du projet

- `server.c` : Gère les connexions, la logique du jeu et l'arbitrage

- `client.c` : Envoie les entrées du joueur et reçoit les résultats

---

## Exécution

### Compilation
```bash

gcc server.c -o server

gcc client.c -o client
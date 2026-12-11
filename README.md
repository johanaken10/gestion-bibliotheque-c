# 📚 Bibliothèque A & M — Application de Gestion en Langage C

Application console de gestion complète d'une bibliothèque, développée en langage procédural (**C**) à l'aide de **listes chaînées simplement liées**, d'allocation dynamique de mémoire et d'une architecture modulaire.

Projet académique réalisé à la **HELHa (Haute École Louvain en Hainaut)** dans le cadre du cours **MIID2031 — Langage procédural** (Année académique 2026–2027).

---

## 👥 Auteurs & Supervision

* **Étudiantes :**
  * Diallo Aissatou Mamadou
  * Johana Mafouo Kenne
* **Supervision :**
  * Mme Audrey Kindermans
  * M. Julien Honnorez

---

## 🎯 Objectifs du projet

* Mettre en pratique les **listes chaînées** (création de maillons, parcours, insertion en tête, insertion en fin, insertion à une position spécifique, recherche et suppression).
* Maîtriser l'allocation dynamique (`malloc`) et la libération propre de la mémoire (`free`), ainsi que l'utilisation des **pointeurs de pointeurs** (`**tete`).
* Concevoir une **architecture modulaire** claire en séparant les définitions (`.h`) des implémentations (`.c`).
* Assurer la **persistance des données** entre les exécutions grâce aux fichiers `.dat`.

---

## ✨ Fonctionnalités principales

L'application s'articule autour de deux espaces de travail accessibles dès le menu d'accueil :

### 1. Espace Bibliothécaire (`[1]`)
* **Catalogue d'ouvrages :** Ajouter un ouvrage (en fin ou à une position précise), modifier ses informations, rechercher par ISBN, supprimer un ouvrage (avec vérification préalable du stock) et afficher la liste détaillée.
* **Stock & Exemplaires :** Ajouter un exemplaire physique, vérifier l'état du stock (disponible, emprunté, réservé) et lister les exemplaires.
* **Gestion des membres :** Inscrire un nouveau membre, rechercher par identifiant, afficher la liste des inscrits et supprimer un membre (bloqué s'il possède un emprunt ou une réservation active).
* **Fournisseurs & Commandes :** Consulter les fournisseurs, passer une commande, afficher les commandes et réceptionner une livraison (génération automatique des exemplaires correspondants).
* **Suivi des prêts :** Visualiser l'ensemble des emprunts et des réservations, et enregistrer le retour d'un ouvrage.

### 2. Espace Membre (`[2]`)
* **Identification :** Connexion sécurisée via l'identifiant unique du membre (`idMembre`).
* **Catalogue disponible :** Consulter uniquement les ouvrages disposant d'au moins un exemplaire libre.
* **Emprunts & Réservations :** Emprunter un ouvrage disponible ou réserver un ouvrage temporairement indisponible.
* **Historique personnel :** Consulter ses emprunts en cours/passés et ses réservations actives.

---

## 🏗️ Architecture & Structure du projet

Le programme repose sur **7 listes chaînées indépendantes** (`Ouvrage`, `Exemplaire`, `Membre`, `Emprunt`, `Réservation`, `Fournisseur`, `Commande`), chacune dotée de son propre pointeur de tête. Les entités sont reliées entre elles par leurs **identifiants uniques** (`ISBN`, `idMembre`, `idExemplaire`, `idFournisseur`) plutôt que par des pointeurs directs, évitant ainsi tout pointeur invalide lors d'une suppression.

```text
projetC/
├── BibliothequeAetM.h                  # Définitions des 7 structures et prototypes des fonctions
├── main.c                              # Point d'entrée, menus interactifs, chargement et sauvegarde
├── 09AissatouMafouo-ouvrage.c          # Gestion du catalogue des ouvrages
├── 09AissatouMafouo-exemplaire.c       # Gestion du stock et des exemplaires
├── 09AissatouMafouo-membre.c           # Gestion des membres, emprunts, retours et réservations
├── 09AissatouMafouo-fournisseur.c      # Gestion des fournisseurs et des commandes
├── 09AissatouMafouo-ouvrages.dat       # Données persistantes des ouvrages
├── 09AissatouMafouo-exemplaires.dat    # Données persistantes des exemplaires
├── 09AissatouMafouo-membres.dat        # Données persistantes des membres
├── 09AissatouMafouo-emprunts.dat       # Données persistantes des emprunts
├── 09AissatouMafouo-reservations.dat   # Données persistantes des réservations
├── 09AissatouMafouo-fournisseurs.dat   # Données persistantes des fournisseurs
├── 09AissatouMafouo-commandes.dat      # Données persistantes des commandes
├── Makefile.win                        # Fichier de compilation (Dev-C++ / MinGW)
└── projetGestionBibliotheque.dev       # Fichier projet Dev-C++
```

---

## 🚀 Installation et exécution

### Prérequis
* Un compilateur C standard (`GCC` / `MinGW`) ou l'IDE **Dev-C++**.

### Compilation en ligne de commande (GCC)
Placez-vous dans le dossier contenant les fichiers sources et exécutez :

```bash
gcc main.c 09AissatouMafouo-ouvrage.c 09AissatouMafouo-exemplaire.c 09AissatouMafouo-membre.c 09AissatouMafouo-fournisseur.c -o BibliothequeAM
```

### Lancement
Assurez-vous que tous les fichiers `.dat` se trouvent dans le **même répertoire** que l'exécutable généré, puis lancez :

* **Sous Windows :**
  ```cmd
  BibliothequeAM.exe
  ```
* **Sous Linux / macOS :**
  ```bash
  ./BibliothequeAM
  ```

> ⚠️ **Important :** Pour garantir la sauvegarde des modifications dans les fichiers `.dat` et la libération complète de la mémoire (`free`), quittez toujours l'application proprement via l'option `[0] Quitter` du menu principal.

---

## 🔒 Règles de gestion implémentées

1. **Unicité de l'ISBN :** Impossible d'ajouter deux ouvrages ayant le même numéro ISBN.
2. **Disponibilité au prêt :** Un emprunt n'est autorisé que si au moins un exemplaire de l'ouvrage a le statut `Disponible` ; dans le cas contraire, une réservation est proposée.
3. **Protection à la suppression (Ouvrage) :** Un ouvrage ne peut pas être supprimé tant que des exemplaires sont empruntés ou réservés, ou si une incohérence de stock est détectée.
4. **Protection à la suppression (Membre) :** Un membre ne peut pas être supprimé s'il possède un emprunt en cours ou une réservation en attente.

---

## 🔮 Pistes d'amélioration

* Recherche multicritères dans le catalogue (par titre, auteur ou catégorie).
* Tri alphabétique ou chronologique des listes chaînées.
* Calcul automatique des pénalités en cas de dépassement de la date de retour.
* Permettre au membre de s'inscrire de lui meme. 

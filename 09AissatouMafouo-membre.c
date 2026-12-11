#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "09AissatouMafouo.h"

/* ---------------------------------------------------------------
   FONCTIONS DE CHARGEMENT DEPUIS LES FICHIERS (.dat)
   --------------------------------------------------------------- */

/* Charge la liste des membres depuis le fichier .dat (insertion en fin de liste) */
int chargerMembres(Membre **tete) {
    FILE *fdat;
    Membre *nouveau, *dernier = NULL; /* 'dernier' permet d'ajouter en queue en O(1) */
    int idMembre;

    fdat = fopen("09AissatouMafouo-membres.dat", "r");
    if (fdat == NULL) {
        printf("Fichier 09AissatouMafouo-membres.dat introuvable : aucun membre.\n");
        return 0;
    }

    /* Lecture anticipée du premier identifiant pour piloter la boucle sur le fichier */
    fscanf(fdat, "%d", &idMembre);
    while (!feof(fdat)) {
        nouveau = malloc(sizeof(Membre));
        if (nouveau == NULL) {
            printf("Erreur : memoire insuffisante.\n");
            fclose(fdat);
            return -1;
        }
        nouveau->idMembre = idMembre;
        /* Lecture des 4 champs texte restants du membre sur la ligne */
        fscanf(fdat, "%49s %49s %19s %99s", nouveau->nom, nouveau->prenom,
               nouveau->telephone, nouveau->courriel);
        nouveau->suivant = NULL;

        /* Chainage en fin de liste : premier maillon ou suite de 'dernier' */
        if (dernier == NULL) {
            *tete = nouveau;
        } else {
            dernier->suivant = nouveau;
        }
        dernier = nouveau;

        /* Tente de lire l'identifiant du membre suivant pour le prochain tour */
        fscanf(fdat, "%d", &idMembre);
    }
    fclose(fdat);
    return 1;
}

/* Charge la liste des emprunts depuis le fichier .dat */
int chargerEmprunts(Emprunt **tete) {
    FILE *fdat;
    Emprunt *nouveau, *dernier = NULL; /* Garde la fin de liste pour conserver l'ordre */
    int idEmprunt;

    fdat = fopen("09AissatouMafouo-emprunts.dat", "r");
    if (fdat == NULL) {
        printf("Fichier 09AissatouMafouo-emprunts.dat introuvable : aucun emprunt.\n");
        return 0;
    }

    /* Lecture anticipée de l'identifiant d'emprunt */
    fscanf(fdat, "%d", &idEmprunt);
    while (!feof(fdat)) {
        nouveau = malloc(sizeof(Emprunt));
        if (nouveau == NULL) {
            printf("Erreur : memoire insuffisante.\n");
            fclose(fdat);
            return -1;
        }
        nouveau->idEmprunt = idEmprunt;
        //l'identifiant est deja lu : on ne le relit pas ici
        fscanf(fdat, "%d %d %14s %14s %19s", &nouveau->idMembre, &nouveau->idExemplaire,
               nouveau->dateEmprunt, nouveau->dateRetour, nouveau->statut);
        nouveau->suivant = NULL;

        /* Insertion en queue de la liste chainee */
        if (dernier == NULL) {
            *tete = nouveau;
        } else {
            dernier->suivant = nouveau;
        }
        dernier = nouveau;

        /* Lecture anticipée de l'identifiant suivant */
        fscanf(fdat, "%d", &idEmprunt);
    }
    fclose(fdat);
    return 1;
}

/* Charge la liste des reservations depuis le fichier .dat */
int chargerReservations(Reservation **tete) {
    FILE *fdat;
    Reservation *nouveau, *dernier = NULL; /* Garde la fin de liste pour conserver l'ordre */
    int idReservation;

    fdat = fopen("09AissatouMafouo-reservations.dat", "r");
    if (fdat == NULL) {
        printf("Fichier 09AissatouMafouo-reservations.dat introuvable : aucune reservation.\n");
        return 0;
    }

    /* Lecture anticipée de l'identifiant de reservation */
    fscanf(fdat, "%d", &idReservation);
    while (!feof(fdat)) {
        nouveau = malloc(sizeof(Reservation));
        if (nouveau == NULL) {
            printf("Erreur : memoire insuffisante.\n");
            fclose(fdat);
            return -1;
        }
        nouveau->idReservation = idReservation;
        //l'identifiant est deja lu : on ne le relit pas ici
        fscanf(fdat, "%d %19s %14s %14s %19s", &nouveau->idMembre, nouveau->isbn,
               nouveau->dateReservation, nouveau->dateExpiration, nouveau->statut);
        nouveau->suivant = NULL;

        /* Insertion en queue de la liste chainee */
        if (dernier == NULL) {
            *tete = nouveau;
        } else {
            dernier->suivant = nouveau;
        }
        dernier = nouveau;

        /* Lecture anticipée de l'identifiant suivant */
        fscanf(fdat, "%d", &idReservation);
    }
    fclose(fdat);
    return 1;
}

/* ---------------------------------------------------------------
   FONCTIONS DE SAUVEGARDE
   --------------------------------------------------------------- */

/* Ecrit tous les membres de la liste dans le fichier .dat (ecrasement avec "w") */
int sauvegarderMembres(Membre *tete)
{
    FILE *fres;
    Membre *courant;

    fres = fopen("09AissatouMafouo-membres.dat", "w");
    if (fres == NULL)
    {
        printf("Erreur : impossible d'ecrire le fichier des membres.\n");
        return 0;
    }

    /* Parcours complet de la liste pour enregistrer chaque membre sur une ligne */
    courant = tete;
    while (courant != NULL)
    {
        fprintf(fres, "%d %s %s %s %s\n", courant->idMembre, courant->nom,
                courant->prenom, courant->telephone, courant->courriel);
        courant = courant->suivant;
    }
    fclose(fres);
    return 1;
}

/* Ecrit tous les emprunts de la liste dans le fichier .dat */
int sauvegarderEmprunts(Emprunt *tete)
{
    FILE *fres;
    Emprunt *courant;

    fres = fopen("09AissatouMafouo-emprunts.dat", "w");
    if (fres == NULL)
    {
        printf("Erreur : impossible d'ecrire le fichier des emprunts.\n");
        return 0;
    }

    /* Parcours complet de la liste pour enregistrer chaque emprunt */
    courant = tete;
    while (courant != NULL)
    {
        fprintf(fres, "%d %d %d %s %s %s\n", courant->idEmprunt, courant->idMembre,
                courant->idExemplaire, courant->dateEmprunt, courant->dateRetour,
                courant->statut);
        courant = courant->suivant;
    }
    fclose(fres);
    return 1;
}

/* Ecrit toutes les reservations de la liste dans le fichier .dat */
int sauvegarderReservations(Reservation *tete)
{
    FILE *fres;
    Reservation *courant;

    fres = fopen("09AissatouMafouo-reservations.dat", "w");
    if (fres == NULL)
    {
        printf("Erreur : impossible d'ecrire le fichier des reservations.\n");
        return 0;
    }

    /* Parcours complet de la liste pour enregistrer chaque reservation */
    courant = tete;
    while (courant != NULL)
    {
        fprintf(fres, "%d %d %s %s %s %s\n", courant->idReservation, courant->idMembre,
                courant->isbn, courant->dateReservation, courant->dateExpiration,
                courant->statut);
        courant = courant->suivant;
    }
    fclose(fres);
    return 1;
}

/* ---------------------------------------------------------------
   HISTORIQUES ET LISTES D'EMPRUNTS / RESERVATIONS
   --------------------------------------------------------------- */

/* Affiche tous les emprunts associes a un membre donne */
void afficherHistoriqueEmpruntsMembre(const Emprunt *teteEmprunt, int idMembre){

    if (teteEmprunt == NULL) {
        printf("Aucun emprunt enregistre.\n");
        return;
    }
    printf("--- Historique des emprunts (Membre %d) ---\n", idMembre);
    int trouve = 0; /* Compteur d'emprunts correspondant au membre */
    const Emprunt *courant = teteEmprunt;
    while (courant != NULL) {
        if (courant->idMembre == idMembre) {
            printf("Emprunt %d | Exemplaire: %d | Du %s au %s | Statut: %s\n",
                   courant->idEmprunt,
                   courant->idExemplaire,
                   courant->dateEmprunt,
                   courant->dateRetour,
                   courant->statut);
            trouve = trouve + 1;
        }
        courant = courant->suivant;
    }
    if (trouve == 0) {
        printf("Aucun emprunt trouve pour le membre %d.\n", idMembre);
    }
}

/* Affiche toutes les reservations associees a un membre donne */
void afficherHistoriqueReservationsMembre(const Reservation *teteReservation, int idMembre){
    if (teteReservation == NULL) {
        printf("Aucune reservation enregistree.\n");
        return;
    }
    printf("--- Historique des reservations (Membre %d) ---\n", idMembre);
    int trouve = 0; /* Compteur de reservations correspondant au membre */
    const Reservation *courant = teteReservation;
    while (courant != NULL) {
        if (courant->idMembre == idMembre) {
            printf("Reservation %d | ISBN: %s | Du %s au %s | Statut: %s\n",
                   courant->idReservation,
                   courant->isbn,
                   courant->dateReservation,
                   courant->dateExpiration,
                   courant->statut);
            trouve = trouve + 1;
        }
        courant = courant->suivant;
    }
    if (trouve == 0) {
        printf("Aucune reservation trouvee pour le membre %d.\n", idMembre);
    }
}

/* Affiche l'integralite des emprunts de la bibliotheque */
void afficherListeEmprunts(const Emprunt *teteEmprunt){
    if (teteEmprunt == NULL) {
        printf("Aucun emprunt enregistre.\n");
        return;
    }
    const Emprunt *courant = teteEmprunt;
    while (courant != NULL) {
        printf("IdEmprunt: %d | IdMembre: %d | IdExemplaire: %d | DateEmprunt: %s | DateRetour: %s | Statut: %s\n",
               courant->idEmprunt,
               courant->idMembre,
               courant->idExemplaire,
               courant->dateEmprunt,
               courant->dateRetour,
               courant->statut);
        courant = courant->suivant;
    }
}

/* Affiche l'integralite des reservations de la bibliotheque */
void afficherListeReservations(const Reservation *teteReservation){
    if (teteReservation == NULL) {
        printf("Aucune reservation enregistree.\n");
        return;
    }
    const Reservation *courant = teteReservation;
    while (courant != NULL) {
        printf("IdReservation: %d | IdMembre: %d | ISBN: %s | DateReservation: %s | DateExpiration: %s | Statut: %s\n",
               courant->idReservation,
               courant->idMembre,
               courant->isbn,
               courant->dateReservation,
               courant->dateExpiration,
               courant->statut);
        courant = courant->suivant;
    }
}

/* ---------------------------------------------------------------
   MEMBRES
   --------------------------------------------------------------- */

// Renvoie le maillon du membre correspondant a l'identifiant, ou NULL
Membre *rechercherMembre(Membre *debut, int idMembre)
{
    Membre *courant = debut;

    /* S'arrete des que l'ID correspond ou que la fin de liste est atteinte */
    while (courant != NULL && courant->idMembre != idMembre)
        courant = courant->suivant;
    return courant;
}

// Ajoute un membre a la fin de la liste (l'identifiant est genere automatiquement)
// Retour : 1 = ajoute, -1 = erreur
int ajouterMembre(Membre **debut)
{
    Membre *nouveau, *courant;
    int maxId = 0;

    if (debut == NULL)
    {
        return -1;
    }

    nouveau = malloc(sizeof(Membre));
    if (nouveau == NULL)
    {
        printf("Erreur: memoire insuffisante.\n");
        return -1;
    }

    //nouvel identifiant = plus grand identifiant existant + 1
    courant = *debut;
    while (courant != NULL)
    {
        if (courant->idMembre > maxId)
        {
            maxId = courant->idMembre;
        }
        courant = courant->suivant;
    }
    nouveau->idMembre = maxId + 1;

    /* Saisie des informations du nouveau membre */
    printf("Nom : ");
    scanf(" %49s", nouveau->nom);
    printf("Prenom : ");
    scanf(" %49s", nouveau->prenom);
    printf("Telephone : ");
    scanf(" %19s", nouveau->telephone);
    printf("Courriel : ");
    scanf(" %99s", nouveau->courriel);
    nouveau->suivant = NULL;

    /* Insertion en tete si la liste est vide, sinon parcours jusqu'au dernier maillon */
    if (*debut == NULL)
    {
        *debut = nouveau;
    }
    else
    {
        courant = *debut;
        while (courant->suivant != NULL)
        {
            courant = courant->suivant;
        }
        courant->suivant = nouveau;
    }
    printf("Le membre a ete ajoute. Son identifiant est : %d\n", nouveau->idMembre);
    return 1;
}

// Supprime un membre, sauf s'il a un emprunt en cours ou une reservation en attente
// Retour : 1 = supprime, 0 = refuse ou introuvable, -1 = erreur
int supprimerMembre(Membre **debut, int idMembre, const Emprunt *teteEmprunt,
                    const Reservation *teteReservation)
{
    Membre *courant, *precedent = NULL;
    const Emprunt *emp;
    const Reservation *res;

    if (debut == NULL)
    {
        return -1;
    }
    if (*debut == NULL)
    {
        printf("La liste des membres est vide.\n");
        return 0;
    }

    //recherche du membre en gardant le precedent pour pouvoir le retirer de la chaine
    courant = *debut;
    while (courant != NULL && courant->idMembre != idMembre)
    {
        precedent = courant;
        courant = courant->suivant;
    }
    if (courant == NULL)
    {
        printf("Membre introuvable.\n");
        return 0;
    }

    //on verifie qu'il n'a pas d'emprunt en cours
    emp = teteEmprunt;
    while (emp != NULL)
    {
        if (emp->idMembre == idMembre && strcmp(emp->statut, "En_cours") == 0)
        {
            printf("Suppression impossible : ce membre a un emprunt en cours.\n");
            return 0;
        }
        emp = emp->suivant;
    }

    //ni de reservation en attente
    res = teteReservation;
    while (res != NULL)
    {
        if (res->idMembre == idMembre && strcmp(res->statut, "En_attente") == 0)
        {
            printf("Suppression impossible : ce membre a une reservation en attente.\n");
            return 0;
        }
        res = res->suivant;
    }

    //on relie le precedent au suivant (ou on met a jour la tete si c'etait le premier), puis on libere le maillon
    if (precedent == NULL)
        *debut = courant->suivant;
    else
        precedent->suivant = courant->suivant;
    free(courant);
    printf("Le membre a ete supprime.\n");
    return 1;
}

// Demande un identifiant et affiche le membre correspondant
void rechercherUnMembre(Membre *debut)
{
    int idMembre;
    Membre *trouve;

    if (debut == NULL)
    {
        printf("La liste des membres est vide.\n");
        return;
    }

    printf("ID du membre recherche : ");
    scanf("%d", &idMembre);

    trouve = rechercherMembre(debut, idMembre);
    if (trouve != NULL)
        afficherMembre(trouve);
    else
        printf("Membre introuvable.\n");
}

// Affiche un seul membre
void afficherMembre(Membre *maillon)
{
    if (maillon == NULL)
    {
        printf("Membre introuvable.\n");
        return;
    }

    printf("----------------------------------------\n");
    printf("IdMembre  : %d\n", maillon->idMembre);
    printf("Nom       : %s\n", maillon->nom);
    printf("Prenom    : %s\n", maillon->prenom);
    printf("Telephone : %s\n", maillon->telephone);
    printf("Courriel  : %s\n", maillon->courriel);
}

// Affiche tous les membres
void afficherListeMembres(Membre *debut)
{
    Membre *courant;
    int nombre = 0;

    if (debut == NULL)
    {
        printf("La liste des membres est vide.\n");
        return;
    }

    /* Parcours de toute la liste en comptant le nombre total de membres */
    courant = debut;
    while (courant != NULL)
    {
        afficherMembre(courant);
        nombre++;
        courant = courant->suivant;
    }
    printf("----------------------------------------\n");
    printf("Nombre de membres : %d\n", nombre);
}

/* ---------------------------------------------------------------
   RETOUR D'UN EMPRUNT
   Retour : 1 = retour enregistre, 0 = impossible
   --------------------------------------------------------------- */
int retourEmprunt(Emprunt *teteEmprunts, Exemplaire *teteExemplaires, int idEmprunt) {
    Emprunt *courantEmprunt = teteEmprunts;
    Exemplaire *courantExemplaire = teteExemplaires;
    int trouve = 0;

    if (teteEmprunts == NULL) {
        printf("Aucun emprunt enregistre.\n");
        return 0;
    }

    /* 1. Rechercher l'emprunt correspondant a l'identifiant saisi */
    while (courantEmprunt != NULL && trouve == 0) {
        if (courantEmprunt->idEmprunt == idEmprunt) {
            trouve = 1;
        } else {
            courantEmprunt = courantEmprunt->suivant;
        }
    }

    if (trouve == 0) {
        printf("Emprunt introuvable.\n");
        return 0;
    }

    /* 2. Verifier que l'emprunt est bien en cours */
    if (strcmp(courantEmprunt->statut, "En_cours") != 0) {
        printf("Cet emprunt a deja ete rendu.\n");
        return 0;
    }

    /* 3. Marquer l'emprunt comme rendu */
    strcpy(courantEmprunt->statut, "Rendu");

    /* 4. Rechercher l'exemplaire associe et le remettre disponible */
    while (courantExemplaire != NULL) {
        if (courantExemplaire->idExemplaire == courantEmprunt->idExemplaire) {
            strcpy(courantExemplaire->statut, "Disponible");
            printf("Retour effectue : l'exemplaire %d est de nouveau disponible.\n",
                   courantExemplaire->idExemplaire);
            return 1;
        }
        courantExemplaire = courantExemplaire->suivant;
    }

    printf("Emprunt mis a jour, mais exemplaire associe introuvable.\n");
    return 1;
}

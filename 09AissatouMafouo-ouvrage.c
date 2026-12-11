#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "09AissatouMafouo.h"

/*chargement et sauvegarde des ouvrages*/

/* Charge les ouvrages depuis le fichier .dat et construit la liste chainee en queue */
int chargerOuvrages(Ouvrage **tete)
{
    FILE *fdat;
    Ouvrage *dernier = NULL; /* Conserve le dernier maillon pour ajouter en fin de liste */
    char isbn[20], titre[150], auteur[100], editeur[100];
    int anneePublication, nombrePages;
    char langue[50], categorie[60];

    if (tete == NULL)
    {
        return -1;
    }

    fdat = fopen("09AissatouMafouo-ouvrages.dat", "r");
    if (fdat == NULL)
    {
        printf("Fichier 09AissatouMafouo-ouvrages.dat introuvable : aucun ouvrage.\n");
        return 0;
    }

    /* Reinitialise la tete de liste avant de charger le fichier */
    *tete = NULL;

    /* Lit une ligne formatee avec ';' comme separateur (8 champs attendus) */
    while (fscanf(fdat, " %19[^;];%149[^;];%99[^;];%99[^;];%d;%d;%49[^;];%59[^\r\n]",
                  isbn, titre, auteur, editeur,
                  &anneePublication, &nombrePages,
                  langue, categorie) == 8)
    {
        Ouvrage *nouveau = malloc(sizeof(Ouvrage));
        if (nouveau == NULL)
        {
            printf("Erreur : memoire insuffisante.\n");
            fclose(fdat);
            return -1;
        }

        /* Recopie des champs lus dans le nouveau maillon */
        strcpy(nouveau->isbn, isbn);
        strcpy(nouveau->titre, titre);
        strcpy(nouveau->auteur, auteur);
        strcpy(nouveau->editeur, editeur);
        nouveau->anneePublication = anneePublication;
        nouveau->nombrePages = nombrePages;
        strcpy(nouveau->langue, langue);
        strcpy(nouveau->categorie, categorie);
        nouveau->suivant = NULL;

        /* Vide le reste de la ligne (retour a la ligne \r ou \n) */
        fscanf(fdat, "%*[^\r\n]");
        fscanf(fdat, "%*[\r\n]");

        /* Chainage en fin de liste pour conserver l'ordre du fichier */
        if (dernier == NULL)
        {
            *tete = nouveau;
        }
        else
        {
            dernier->suivant = nouveau;
        }
        dernier = nouveau;
    }

    fclose(fdat);
    return 1;
}

/* Sauvegarde tous les ouvrages de la liste dans le fichier .dat (ecrasement avec "w") */
int sauvegarderOuvrages( Ouvrage *tete)
{
    FILE *fres;
    const Ouvrage *courant;

    fres = fopen("09AissatouMafouo-ouvrages.dat", "w");
    if (fres == NULL)
    {
        printf("Erreur : impossible d'ecrire le fichier des ouvrages.\n");
        return 0;
    }

    /* Parcours de la liste chainee et ecriture d'un ouvrage par ligne */
    courant = tete;
    while (courant != NULL)
    {
        fprintf(fres, "%s;%s;%s;%s;%d;%d;%s;%s\n",
                courant->isbn, courant->titre, courant->auteur, courant->editeur,
                courant->anneePublication, courant->nombrePages,
                courant->langue, courant->categorie);
        courant = courant->suivant;
    }

    fclose(fres);
    return 1;
}

/*
   AJOUT D'UN OUVRAGE
   Retour : 1 = ajoute, 0 = ISBN deja present, -1 = erreur
    */
int ajouterOuvrage(Ouvrage **tete, const Ouvrage *O) {
    //Verifier que les pointeurs passes en argument ne sont pas nuls
    if (tete == NULL || O == NULL) {
        return -1;
    }
  
    //Allocation en memoire d'un nouveau maillon pour un ouvrage
    Ouvrage *nouveau = malloc(sizeof(Ouvrage));
    if (nouveau == NULL) {
        printf("Erreur d'allocation\n");
        return -1;
    }
    //on copie les informations de *O dans notre maillon
    *nouveau = *O;
    nouveau->suivant = NULL;
    
    //Si la liste est vide notre nouveau maillon devient le premier element de la liste
    if (*tete == NULL) {
        *tete = nouveau;
        printf("L'ouvrage a ete bien ajoute\n");
        return 1;
    }
       Ouvrage *courant = *tete;
    while (courant != NULL) {
        //Comparaison de l'isbn existant avec celui du nouvel ouvrage
        if (strcmp(courant->isbn, O->isbn) == 0) {
            //dans le cas ou l'isbn existe deja on libere la memoire allouee avec free
            printf("Cet ouvrage est deja present dans la liste\n");
            free(nouveau);
            return 0;
        }
        if (courant->suivant == NULL) {
            break;
        }
        courant = courant->suivant;
    }
   
    /* Insertion en fin de liste apres verification de l'unicite de l'ISBN */
    courant->suivant = nouveau;
    printf("L'ouvrage a ete bien ajoute\n");
    return 1;
}

//ajouter un ouvrage a une position specifique
int ajouterOuvragePositionSpecifique(Ouvrage **tete, const Ouvrage *O, int position) {
    if (tete == NULL || O == NULL) {
        return -1;
    }
    //On compte les ouvrages et on verifie que l'isbn n'existe pas deja
    int nb = 0;
    Ouvrage *courant = *tete;
    while (courant != NULL) {
        if (strcmp(courant->isbn, O->isbn) == 0) {
            printf("Cet ouvrage est deja present dans la liste\n");
            return 0;
        }
        nb++;
        courant = courant->suivant;
    }
    //La position doit etre comprise entre 1 et nb + 1
    if (position >= 1 && position <= nb + 1) {
        Ouvrage *nouveau = malloc(sizeof(Ouvrage));
        if (nouveau == NULL) {
            printf("Erreur d'allocation memoire\n");
            return -1;
        }
        *nouveau = *O;
        nouveau->suivant = NULL;

        if (position != 1) {
            courant = *tete;
            int i;
            //on se deplace jusqu'au maillon situe juste avant la position
            for (i = 1; i < position - 1; i++) {
                courant = courant->suivant;
            }
            //on change les deux pointeurs
            nouveau->suivant = courant->suivant;
            courant->suivant = nouveau;
        } else {
            //le nouvel ouvrage devient le premier de la liste
            nouveau->suivant = *tete;
            *tete = nouveau;
        }
        printf("L'ouvrage a ete ajoute a la position %d\n", position);
        return 1;
    } else {
        printf("Position invalide : choisissez une valeur entre 1 et %d\n", nb + 1);
        return 0;
    }
}

/*
   MODIFICATION
   Retour : 1 = modifie, 0 = ouvrage introuvable, -1 = erreur
   --------------------------------------------------------------- */
int modifierOuvrage(Ouvrage *tete, const char *isbn) {
    if (tete == NULL || isbn == NULL) {
        return -1;
    }
    /* Recherche du maillon cible avant de proposer les champs modifiables */
    Ouvrage *ouvrage = rechercherOuvrage(tete, isbn);
    if (ouvrage == NULL) {
        return 0;
    }

    int choix;
    /* Boucle de modification champ par champ jusqu'au choix 0 */
    do {
        printf("\nQue souhaitez-vous modifier pour cet ouvrage (%s) ?\n", ouvrage->isbn);
        printf("1. Titre\n");
        printf("2. Auteur\n");
        printf("3. Editeur\n");
        printf("4. Annee de publication\n");
        printf("5. Nombre de pages\n");
        printf("6. Langue\n");
        printf("7. Categorie\n");
        printf("0. Terminer\n");
        printf("Champ a modifier : ");
        if (scanf("%d", &choix) != 1) {
            choix = 0;
        }
        switch (choix) {
            case 1:
                printf("Nouveau titre : ");
                scanf(" %149[^\n]", ouvrage->titre);
                break;
            case 2:
                printf("Nouvel auteur : ");
                scanf(" %99[^\n]", ouvrage->auteur);
                break;
            case 3:
                printf("Nouvel editeur : ");
                scanf(" %99[^\n]", ouvrage->editeur);
                break;
            case 4:
                printf("Nouvelle annee : ");
                scanf("%d", &ouvrage->anneePublication);
                break;
            case 5:
                printf("Nouveau nombre de pages : ");
                scanf("%d", &ouvrage->nombrePages);
                break;
            case 6:
                printf("Nouvelle langue : ");
                scanf(" %49[^\n]", ouvrage->langue);
                break;
            case 7:
                printf("Nouvelle categorie : ");
                scanf(" %59[^\n]", ouvrage->categorie);
                break;
            case 0:
                break;
            default:
                printf("Choix invalide\n");
        }
    } while (choix != 0);

    printf("L'ouvrage a ete modifie avec succes\n");
    return 1;
}

// ---------------------------------------------------------------
// RECHERCHE ET AFFICHAGE
// ---------------------------------------------------------------

// Demande un ISBN et affiche l'ouvrage s'il existe dans le stock
void rechercherUnOuvrage(Ouvrage *tete)
{
    char isbn[20];

    if (tete == NULL)
    {
        printf("Le stock est vide.\n");
        return;
    }

    printf("ISBN de l'ouvrage recherche : ");
    scanf(" %19s", isbn);

    Ouvrage *trouve = rechercherOuvrage(tete, isbn);
    if (trouve != NULL)
        afficherOuvrage(trouve);
    else
        printf("Ouvrage introuvable.\n");
}

// Affiche un seul ouvrage (on recoit l'adresse de son maillon)
void afficherOuvrage(Ouvrage *maillon)
{
    if (maillon == NULL)
    {
        printf("Ouvrage introuvable.\n");
        return;
    }
    printf("----------------------------------------\n");
    printf("ISBN                 : %s\n", maillon->isbn);
    printf("Titre                : %s\n", maillon->titre);
    printf("Auteur               : %s\n", maillon->auteur);
    printf("Editeur              : %s\n", maillon->editeur);
    printf("Annee de publication : %d\n", maillon->anneePublication);
    printf("Nombre de pages      : %d\n", maillon->nombrePages);
    printf("Langue               : %s\n", maillon->langue);
    printf("Categorie            : %s\n", maillon->categorie);
}

// Affiche la liste des ouvrages detailles
void afficherListeOuvrages(Ouvrage *tete)
{
    Ouvrage *courant;
    int nombre = 0; /* Compteur d'ouvrages affiches */

    if (tete == NULL)
    {
        printf("Le stock est vide.\n");
        return;
    }
    courant = tete;
    while (courant != NULL)
    {
        afficherOuvrage(courant);
        nombre++;
        courant = courant->suivant;
    }
    printf("----------------------------------------\n");
    printf("Nombre d'ouvrages dans le stock : %d\n", nombre);
}

//ces deux fonctions sont utilisees pour l'affichage de la liste des ouvrages disponibles pour le membre
int ouvrageEstDisponible(Exemplaire *teteExemplaire, const char *isbn)
{
    Exemplaire *courantEx = teteExemplaire;

    /* Renvoie 1 des qu'un exemplaire de cet ISBN a le statut "Disponible" */
    while (courantEx != NULL)
    {
        if (strcmp(courantEx->isbn, isbn) == 0 && strcmp(courantEx->statut, "Disponible") == 0)
        {
            return 1;
        }
        courantEx = courantEx->suivant;
    }

    return 0;
}

// Affiche uniquement les ouvrages qui ont au moins un exemplaire disponible (espace membre)
void afficherOuvragesDisponibles(Ouvrage *teteOuvrage, Exemplaire *teteExemplaire)
{
    Ouvrage *courant;
    int nbDisponibles = 0;

    if (teteOuvrage == NULL)
    {
        printf("Aucun ouvrage enregistre dans la bibliotheque.\n");
        return;
    }

    courant = teteOuvrage;
    while (courant != NULL)
    {
        if (ouvrageEstDisponible(teteExemplaire, courant->isbn) == 1)
        {
            afficherOuvrage(courant);
            nbDisponibles++;
        }
        courant = courant->suivant;
    }

    if (nbDisponibles == 0)
    {
        printf("Aucun ouvrage disponible pour le moment.\n");
    }
    else
    {
        printf("----------------------------------------\n");
        printf("Nombre d'ouvrages disponibles : %d\n", nbDisponibles);
    }
}

//supprimer un ouvrage

int supprimerOuvrage(Ouvrage **tete, const Exemplaire *teteExemplaire, const Ouvrage *O)
{
    if(tete == NULL || O == NULL)
    {
        return -1;
    }

    if(*tete == NULL)
    {
        printf("La liste des ouvrages est vide.\n");
        return 0;
    }

    //cherche le maillon a supprimer en gardant le precedent
    Ouvrage *courant = *tete;
    Ouvrage *precedent = NULL;

    while(courant != NULL && strcmp(courant->isbn, O->isbn) != 0)
    {
        precedent = courant;
        courant = courant->suivant;
    }
    if(courant == NULL)
    {
        printf("Ouvrage introuvable.\n");
        return 0;
    }

    //pas de suppression si le stock est incoherent
    if(verifierStock(courant, teteExemplaire) != 1)
    {
        printf("Suppression impossible: stock incoherent.\n");
        return 0;
    }

    //pas de suppression s'il reste des exemplaires empruntes ou reserves
    int horsStock = 0;
    const Exemplaire *exCourant = teteExemplaire;

    while(exCourant != NULL)
    {
        if(strcmp(exCourant->isbn, courant->isbn) == 0 && strcmp(exCourant->statut, "Disponible") != 0)
        {
            horsStock ++;
        }

        exCourant = exCourant->suivant;
    }

    if(horsStock > 0)
    {
        printf("Erreur de suppression: des exemplaires sont empruntes ou reserves.\n");
        return 0;
    }

    //relier le precedent au suivant
    if(precedent == NULL)
    {
        *tete = courant->suivant;
    }
    else
    {
        precedent->suivant = courant->suivant;
    }
    free(courant);
    printf("L'ouvrage a ete supprime.\n'");
    return 1;
}


/* RECHERCHE : renvoie le maillon correspondant a l'ISBN, ou NULL
   (aucun affichage : c'est l'appelant qui decide du message)*/
Ouvrage *rechercherOuvrage(Ouvrage *tete, const char *isbn) {
    if (tete == NULL || isbn == NULL) {
        return NULL;
    }

    Ouvrage *courant = tete;
    while (courant != NULL) {
        if (strcmp(courant->isbn, isbn) == 0) {
            return courant;
        }
        courant = courant->suivant;
    }

    return NULL;
}

/* 
   EMPRUNT
   Retour : 1 = emprunt enregistre, 0 = impossible, -1 = erreur
    */
int emprunterOuvrage(Ouvrage *teteOuvrage, Exemplaire *teteExemplaire, Emprunt **teteEmprunt,
                     const Membre *teteMembre, int idMembre, const char *isbn,
                     const char *dateEmprunt, const char *dateRetour) {
    if (teteEmprunt == NULL || isbn == NULL || dateEmprunt == NULL || dateRetour == NULL) {
        return -1;
    }

    /* Verification de l'existence de l'ouvrage */
    Ouvrage *cibleOuvrage = rechercherOuvrage(teteOuvrage, isbn);
    if (cibleOuvrage == NULL) {
        printf("Ouvrage introuvable\n");
        return 0;
    }

    //on cherche un exemplaire disponible de cet ouvrage
    Exemplaire *exCourant = teteExemplaire;
    Exemplaire *exDispo = NULL;
    while (exCourant != NULL) {
        if (strcmp(exCourant->isbn, cibleOuvrage->isbn) == 0 &&
            strcmp(exCourant->statut, "Disponible") == 0) {
            exDispo = exCourant;
            break;
        }
        exCourant = exCourant->suivant;
    }
    if (exDispo == NULL) {
        printf("Aucun exemplaire disponible pour cet ISBN\n");
        return 0;
    }

    //on verifie que le membre existe
    const Membre *membreCourant = teteMembre;
    const Membre *membreTrouve = NULL;
    while (membreCourant != NULL) {
        if (membreCourant->idMembre == idMembre) {
            membreTrouve = membreCourant;
            break;
        }
        membreCourant = membreCourant->suivant;
    }
    if (membreTrouve == NULL) {
        printf("Membre introuvable\n");
        return 0;
    }

    //nouvel identifiant d'emprunt = plus grand identifiant existant + 1
    int maxIdemp = 0;
    const Emprunt *empCourant = *teteEmprunt;
    while (empCourant != NULL) {
        if (empCourant->idEmprunt > maxIdemp) {
            maxIdemp = empCourant->idEmprunt;
        }
        empCourant = empCourant->suivant;
    }
    int nouvelId = maxIdemp + 1;

    Emprunt *nouvelEmprunt = malloc(sizeof(Emprunt));
    if (nouvelEmprunt == NULL) {
        return -1;
    }

    /* Mise a jour du statut de l'exemplaire et insertion de l'emprunt en tete de liste */
    strcpy(exDispo->statut, "Emprunte");

    nouvelEmprunt->idEmprunt = nouvelId;
    nouvelEmprunt->idMembre = membreTrouve->idMembre;
    nouvelEmprunt->idExemplaire = exDispo->idExemplaire;
    strcpy(nouvelEmprunt->dateEmprunt, dateEmprunt);
    strcpy(nouvelEmprunt->dateRetour, dateRetour);
    strcpy(nouvelEmprunt->statut, "En_cours");

    nouvelEmprunt->suivant = *teteEmprunt;
    *teteEmprunt = nouvelEmprunt;

    printf("L'emprunt a ete enregistre\n");
    return 1;
}

/* 
   RESERVATION
   Si un exemplaire est disponible, on propose d'emprunter directement.
   Retour : 1 = reservation (ou emprunt) enregistre, 0 = impossible, -1 = erreur
    */
int reserverOuvrage(Ouvrage *teteOuvrage, Exemplaire *teteExemplaire, Emprunt **teteEmprunt,
                    Reservation **teteReservation, const Membre *teteMembre, int idMembre,
                    const char *isbn, const char *dateReservation, const char *dateExpiration) {

    if (teteEmprunt == NULL || teteReservation == NULL || isbn == NULL ||
        dateReservation == NULL || dateExpiration == NULL) {
        return -1;
    }

    Ouvrage *ouvrage = rechercherOuvrage(teteOuvrage, isbn);
    if (ouvrage == NULL) {
        printf("Ouvrage introuvable\n");
        return 0;
    }

    //on verifie que le membre existe
    const Membre *membreCourant = teteMembre;
    const Membre *membreTrouve = NULL;
    while (membreCourant != NULL) {
        if (membreCourant->idMembre == idMembre) {
            membreTrouve = membreCourant;
            break;
        }
        membreCourant = membreCourant->suivant;
    }
    if (membreTrouve == NULL) {
        printf("Membre introuvable\n");
        return 0;
    }

    //si un exemplaire est disponible, on propose l'emprunt plutot que la reservation
    const Exemplaire *exCourant = teteExemplaire;
    while (exCourant != NULL) {

        if (strcmp(exCourant->isbn, ouvrage->isbn) == 0 &&
            strcmp(exCourant->statut, "Disponible") == 0) {
            int choix = 0;
            printf("Un exemplaire de cet ouvrage est disponible.\n");
            printf("Souhaitez-vous l'emprunter ? (1 = oui, 0 = non) : ");
            scanf("%d", &choix);

            switch (choix) {
                case 1: {
                    char dateEmprunt[15];
                    char dateRetour[15];
                    printf("Date d'emprunt (JJ/MM/AAAA) : ");
                    scanf(" %14s", dateEmprunt);
                    printf("Date de retour (JJ/MM/AAAA) : ");
                    scanf(" %14s", dateRetour);

                    return emprunterOuvrage(teteOuvrage, teteExemplaire, teteEmprunt,
                                            teteMembre, idMembre, isbn,
                                            dateEmprunt, dateRetour);
                }
                case 0:
                    printf("Pas d'emprunt effectue.\n");
                    return 0;
                default:
                    printf("Choix invalide\n");
                    return 0;
            }
        }
        exCourant = exCourant->suivant;
    }

    //aucun exemplaire disponible : on enregistre la reservation
    int maxIdReser = 0;
    const Reservation *reserCourant = *teteReservation;
    while (reserCourant != NULL) {
        if (reserCourant->idReservation > maxIdReser) {
            maxIdReser = reserCourant->idReservation;
        }
        reserCourant = reserCourant->suivant;
    }
    int nouvelId = maxIdReser + 1;

    Reservation *nouvelleReservation = malloc(sizeof(Reservation));
    if (nouvelleReservation == NULL) {
        return -1;
    }
    /* Initialisation de la reservation et insertion en tete de liste */
    strcpy(nouvelleReservation->statut, "En_attente");
    nouvelleReservation->idReservation = nouvelId;
    nouvelleReservation->idMembre = membreTrouve->idMembre;
    strcpy(nouvelleReservation->isbn, isbn);
    strcpy(nouvelleReservation->dateReservation, dateReservation);
    strcpy(nouvelleReservation->dateExpiration, dateExpiration);

    nouvelleReservation->suivant = *teteReservation;
    *teteReservation = nouvelleReservation;

    printf("La reservation a ete enregistree\n");
    return 1;
}

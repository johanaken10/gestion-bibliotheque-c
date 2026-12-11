#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "09AissatouMafouo.h"

/* 
   AJOUT D'UN EXEMPLAIRE
   L'identifiant est genere (plus grand + 1) et le statut est "Disponible".
   Retour : 1 = ajoute, 0 = ouvrage introuvable, -1 = erreur
   */
int ajouterExemplaire(Exemplaire **teteExemplaire, Ouvrage *teteOuvrage, const Exemplaire *E){
    if (teteExemplaire == NULL || E == NULL) {
        return -1;
    }

    //on verifie que l'ouvrage existe dans le catalogue avant de creer l'exemplaire
    int trouve = 0;
    Ouvrage *courant = teteOuvrage;
    while (courant != NULL && trouve == 0) {
        if (strcmp(courant->isbn, E->isbn) == 0) {
            trouve = 1;
        }
        courant = courant->suivant;
    }
    if (trouve == 0) {
        printf("Ouvrage introuvable\n");
        return 0;
    }

    //nouvel identifiant = plus grand identifiant existant + 1
    Exemplaire *excourant = *teteExemplaire;
    int maxId = 0;
    while (excourant != NULL) {
        if (excourant->idExemplaire > maxId) {
            maxId = excourant->idExemplaire;
        }
        excourant = excourant->suivant;
    }
    int nouvelId = maxId + 1;

    Exemplaire *nouveau = malloc(sizeof(Exemplaire));
    if (nouveau == NULL) {
        printf("Erreur d'allocation\n");
        return -1;
    }

    /* Initialisation des champs et insertion en tete de liste */
    nouveau->idExemplaire = nouvelId;
    strcpy(nouveau->isbn, E->isbn);
    strcpy(nouveau->statut, "Disponible");
    strcpy(nouveau->dateAcquisition, E->dateAcquisition);

    nouveau->suivant = *teteExemplaire;
    *teteExemplaire = nouveau;

    printf("L'exemplaire a ete enregistre (identifiant %d)\n", nouvelId);
    return 1;
}

/* Verifie la coherence du stock d'un ouvrage selon le statut de ses exemplaires */
int verifierStock(const Ouvrage *O, const Exemplaire *teteExemplaires)
{
	if(O == NULL)
	{
		printf("Erreur: ouvrgage introuvable\n");
		return -1;
	}
	
	int total = 0;
	int disponibles = 0;
	int empruntes = 0;
	int reserves = 0;
	
	//parcourie les exemplaires pour compter ceux correspondant a l'ISBN de l'ouvrage
	const Exemplaire *courant = teteExemplaires;
	while(courant != NULL)
	{
		if(strcmp(courant->isbn, O->isbn) == 0)
		{
			total++;
            if (strcmp(courant->statut, "Disponible") == 0 || strcmp(courant->statut, "disponible") == 0)
            {
                disponibles++;
            }
            else if (strcmp(courant->statut, "Emprunte") == 0 || strcmp(courant->statut, "emprunte") == 0)
            {
                empruntes++;
            }
            else if (strcmp(courant->statut, "Reserve") == 0 || strcmp(courant->statut, "reserve") == 0)
            {
                reserves++;
            }
		}
		
		courant = courant->suivant;
	}
	
	/* Si la somme des statuts connus differe du total, un exemplaire a un statut invalide */
	if(disponibles + empruntes + reserves != total)
	{
		printf("Incoherence: un exemplaire de \"%s\" a un statut inconnu\n", O->titre);
		return 0;
	}
	
	printf("Stock de \"%s\" : %d au total, %d disponible(s), %d emprunte(s), %d reserves(s).\n", O->titre, total, disponibles, empruntes, reserves);
	return 1;
}

  /* CHARGEMENT / SAUVEGARDE
   Format (une ligne par exemplaire) : id isbn statut dateAcquisition
    */
int chargerExemplaires(Exemplaire **tete)
{
    FILE *fdat = fopen("09AissatouMafouo-exemplaires.dat", "r");
    if (fdat == NULL)
    {
        printf("Fichier 09AissatouMafouo-exemplaires.dat introuvable : aucun exemplaire.\n");
        return 0;
    }

    /* Reinitialise la tete et garde 'dernier' pour insérer en fin de liste */
    *tete = NULL;
    Exemplaire *dernier = NULL;
    int id;
    char isbn[20], statut[20], dateAcquisition[15];

    while (fscanf(fdat, "%d %19s %19s %14s", &id, isbn, statut, dateAcquisition) == 4)
    {
        Exemplaire *nouveau = malloc(sizeof(Exemplaire));
        if (nouveau == NULL)
        {
            printf("Erreur : memoire insuffisante.\n");
            fclose(fdat);
            return -1;
        }

        nouveau->idExemplaire = id;
        strcpy(nouveau->isbn, isbn);
        strcpy(nouveau->statut, statut);
        strcpy(nouveau->dateAcquisition, dateAcquisition);
        nouveau->suivant = NULL;

        /* Chainage en queue pour conserver l'ordre du fichier */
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

/* Sauvegarde tous les exemplaires de la liste dans le fichier .dat (ecrasement avec "w") */
int sauvegarderExemplaires(Exemplaire *tete)
{
    FILE *fres;
    Exemplaire *courant;

    fres = fopen("09AissatouMafouo-exemplaires.dat", "w");
    if (fres == NULL)
    {
        printf("Erreur : impossible d'ecrire le fichier des exemplaires.\n");
        return 0;
    }

    /* Parcours de la liste chainee et ecriture d'un exemplaire par ligne */
    courant = tete;
    while (courant != NULL)
    {
        fprintf(fres, "%d %s %s %s\n", courant->idExemplaire, courant->isbn,
                courant->statut, courant->dateAcquisition);
        courant = courant->suivant;
    }
    fclose(fres);
    return 1;
}

/* Affiche tous les exemplaires enregistres avec leur statut actuel */
void afficherListeExemplaires(const Exemplaire *teteExemplaire)
{
    if (teteExemplaire == NULL)
    {
        printf("Aucun exemplaire enregistre.\n");
        return;
    }

    const Exemplaire *courant = teteExemplaire;
    while (courant != NULL)
    {
        printf("IdExemplaire: %d | ISBN: %s | Statut: %s\n",
               courant->idExemplaire,
               courant->isbn,
               courant->statut);
        courant = courant->suivant;
    }
}

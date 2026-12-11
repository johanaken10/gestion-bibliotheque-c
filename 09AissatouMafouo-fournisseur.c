#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "09AissatouMafouo.h"

/* 
   AFFICHAGE
   */

/* Affiche tous les fournisseurs enregistres ainsi que leurs coordonnees */
void afficherListeFournisseur(const Fournisseur *teteFournisseur){
    if (teteFournisseur == NULL) {
        printf("Aucun fournisseur enregistre.\n");
        return;
    }
    const Fournisseur *courant = teteFournisseur;
    while (courant != NULL) {
        printf("ID: %d | Nom: %s | Tel: %s | Email: %s\n",
               courant->idFournisseur,
               courant->nom,
               courant->telephone,
               courant->email);
        printf("Adresse: %s, %s (%s)\n",
               courant->adresse,
               courant->ville,
               courant->pays);

        courant = courant->suivant;
    }
}

/* Affiche l'integralite des commandes passees aupres des fournisseurs */
void afficherListeCommandes(const Commande *teteCommande){
    if (teteCommande == NULL) {
        printf("Aucune commande enregistree.\n");
        return;
    }
    const Commande *courant = teteCommande;
    while (courant != NULL) {
        printf("IdCommande: %d | IdFournisseur: %d | ISBN: %s | Quantite: %d | Date: %s | Statut: %s\n",
               courant->idCommande,
               courant->idFournisseur,
               courant->isbn,
               courant->quantite,
               courant->dateCommande,
               courant->statut);
        courant = courant->suivant;
    }
}

/* 
   COMMANDE A UN FOURNISSEUR
   Retour : 1 = commande enregistree, 0 = impossible, -1 = erreur
    */
    
int passerCommande(const Fournisseur *teteFournisseur, Ouvrage *teteOuvrage,
                   Commande **teteCommande, int idFournisseur,
                   const char *isbn, int quantite, const char *dateCommande){

    if (teteCommande == NULL || isbn == NULL || dateCommande == NULL) {
        return -1;
    }
    /* Refuse toute commande de quantite nulle ou negative */
    if (quantite <= 0) {
        printf("Quantite invalide : elle doit etre superieure a 0.\n");
        return 0;
    }

    //on verifie que le fournisseur existe dans la liste
    const Fournisseur *fCourant = teteFournisseur;
    const Fournisseur *fTrouve = NULL;
    while (fCourant != NULL) {
        if (fCourant->idFournisseur == idFournisseur) {
            fTrouve = fCourant;
            break;
        }
        fCourant = fCourant->suivant;
    }
    if (fTrouve == NULL) {
        printf("Fournisseur introuvable.\n");
        return 0;
    }

    //on verifie que l'ouvrage existe dans le catalogue
    Ouvrage *ouvrage = rechercherOuvrage(teteOuvrage, isbn);
    if (ouvrage == NULL) {
        printf("Ouvrage introuvable.\n");
        return 0;
    }

    //nouvel identifiant = plus grand identifiant existant + 1
    int maxId = 0;
    const Commande *cmdCourante = *teteCommande;
    while (cmdCourante != NULL) {
        if (cmdCourante->idCommande > maxId) {
            maxId = cmdCourante->idCommande;
        }
        cmdCourante = cmdCourante->suivant;
    }

    Commande *nouvelleCmd = malloc(sizeof(Commande));
    if (nouvelleCmd == NULL) {
        return -1;
    }

    /* Creation de la commande en statut "En_attente" et insertion en tete de liste */
    nouvelleCmd->idCommande = maxId + 1;
    nouvelleCmd->idFournisseur = fTrouve->idFournisseur;
    strcpy(nouvelleCmd->isbn, isbn);
    nouvelleCmd->quantite = quantite;
    strcpy(nouvelleCmd->dateCommande, dateCommande);
    strcpy(nouvelleCmd->statut, "En_attente");

    nouvelleCmd->suivant = *teteCommande;
    *teteCommande = nouvelleCmd;

    printf("Commande %d enregistree avec succes\n", nouvelleCmd->idCommande);
    return 1;
}

/* Marque une commande en attente comme recue et genere les exemplaires correspondants */
int recevoirCommande(Commande *teteCommande, Exemplaire **teteExemplaire, int idCommande, const char *dateAcquisition)
{
	Commande *courantCmd = teteCommande;
	
	if (teteCommande == NULL)
	{
		printf("Aucune commande enregistree.");
		return 0;
	}
	
	if (teteExemplaire == NULL || dateAcquisition == NULL)
	{
		return -1;
	}	
	
	/* Recherche de la commande cible par son identifiant */
	while (courantCmd != NULL && courantCmd->idCommande != idCommande)
	{
		courantCmd = courantCmd->suivant;
	}
	
	if (courantCmd == NULL)
	{
		printf("Commande %d introuvable.", idCommande);
		return 0;
	}
	
	/* Empeche de recevoir deux fois une meme commande */
	if (strcmp(courantCmd->statut, "En_attente") != 0)
	{
		printf("La commande %d a deja ete traitee (statut : %s).",
		idCommande, courantCmd->statut);
		return 0;
	}
	
	strcpy(courantCmd->statut, "Recue");
	int i;
	
	/* Cree autant d'exemplaires "Disponible" que la quantite commandee */
	for (i = 0; i < courantCmd->quantite; i++)
	{
		int maxIdEx = 0;
		const Exemplaire *exCourant = *teteExemplaire;
		while (exCourant != NULL)
		{
			if (exCourant->idExemplaire > maxIdEx)
			{
				maxIdEx = exCourant->idExemplaire;
			}
			
			exCourant = exCourant->suivant;
		}
		
		Exemplaire *nouvelEx = malloc(sizeof(Exemplaire));
		
		if (nouvelEx == NULL)
		{
			return -1;
		}
		nouvelEx->idExemplaire = maxIdEx + 1;
		strcpy(nouvelEx->isbn, courantCmd->isbn);
		strcpy(nouvelEx->statut, "Disponible");
		strcpy(nouvelEx->dateAcquisition, dateAcquisition);
		nouvelEx->suivant = *teteExemplaire;
		*teteExemplaire = nouvelEx;
	}
	
	printf("Commande %d recue : %d exemplaire(s) ajoute(s).", idCommande, courantCmd->quantite);
	return 1;
}

/* 
   CHARGEMENT / SAUVEGARDE
   fournisseurs : id nom telephone email adresse pays ville
   commandes    : idCommande idFournisseur isbn quantite dateCommande statut
   (pas d'espace dans les valeurs : utiliser _ ou - dans le fichier)
    */

/* Charge la liste des fournisseurs depuis le fichier .dat (insertion en queue) */
int chargerFournisseurs(Fournisseur **tete) {
    FILE *fdat;
    Fournisseur *nouveau, *dernier = NULL;
    int idFournisseur;

    fdat = fopen("09AissatouMafouo-fournisseurs.dat", "r");
    if (fdat == NULL) {
        printf("Fichier 09AissatouMafouo-fournisseurs.dat introuvable : aucun fournisseur.\n");
        return 0;
    }

    /* Lecture anticipee du premier identifiant pour piloter la boucle */
    fscanf(fdat, "%d", &idFournisseur);
    while (!feof(fdat)) {
        nouveau = malloc(sizeof(Fournisseur));
        if (nouveau == NULL) {
            printf("Erreur : memoire insuffisante.\n");
            fclose(fdat);
            return -1;
        }
        nouveau->idFournisseur = idFournisseur;
        fscanf(fdat, "%79s %19s %79s %149s %49s %49s", nouveau->nom, nouveau->telephone,
               nouveau->email, nouveau->adresse, nouveau->pays, nouveau->ville);
        nouveau->suivant = NULL;

        /* Chainage en fin de liste pour garder l'ordre du fichier */
        if (dernier == NULL) {
            *tete = nouveau;
        } else {
            dernier->suivant = nouveau;
        }
        dernier = nouveau;

        fscanf(fdat, "%d", &idFournisseur);
    }
    fclose(fdat);
    return 1;
}

/* Charge la liste des commandes depuis le fichier .dat (insertion en queue) */
int chargerCommandes(Commande **tete) {
    FILE *fdat;
    Commande *nouveau, *dernier = NULL;
    int idCommande;

    fdat = fopen("09AissatouMafouo-commandes.dat", "r");
    if (fdat == NULL) {
        printf("Fichier 09AissatouMafouo-commandes.dat introuvable : aucune commande.\n");
        return 0;
    }

    /* Lecture anticipee du premier identifiant de commande */
    fscanf(fdat, "%d", &idCommande);
    while (!feof(fdat)) {
        nouveau = malloc(sizeof(Commande));
        if (nouveau == NULL) {
            printf("Erreur : memoire insuffisante.\n");
            fclose(fdat);
            return -1;
        }
        nouveau->idCommande = idCommande;
        fscanf(fdat, "%d %19s %d %14s %19s", &nouveau->idFournisseur, nouveau->isbn,
               &nouveau->quantite, nouveau->dateCommande, nouveau->statut);
        nouveau->suivant = NULL;

        /* Chainage en fin de liste pour garder l'ordre du fichier */
        if (dernier == NULL) {
            *tete = nouveau;
        } else {
            dernier->suivant = nouveau;
        }
        dernier = nouveau;

        fscanf(fdat, "%d", &idCommande);
    }
    fclose(fdat);
    return 1;
}

/* Sauvegarde tous les fournisseurs dans le fichier .dat (ecrasement avec "w") */
int sauvegarderFournisseurs(Fournisseur *tete)
{
    FILE *fres;
    Fournisseur *courant;

    fres = fopen("09AissatouMafouo-fournisseurs.dat", "w");
    if (fres == NULL)
    {
        printf("Erreur : impossible d'ecrire le fichier des fournisseurs.\n");
        return 0;
    }

    courant = tete;
    while (courant != NULL)
    {
        fprintf(fres, "%d %s %s %s %s %s %s\n", courant->idFournisseur, courant->nom,
                courant->telephone, courant->email, courant->adresse, courant->pays,
                courant->ville);
        courant = courant->suivant;
    }
    fclose(fres);
    return 1;
}

/* Sauvegarde toutes les commandes dans le fichier .dat (ecrasement avec "w") */
int sauvegarderCommandes(Commande *tete)
{
    FILE *fres;
    Commande *courant;

    fres = fopen("09AissatouMafouo-commandes.dat", "w");
    if (fres == NULL)
    {
        printf("Erreur : impossible d'ecrire le fichier des commandes.\n");
        return 0;
    }

    courant = tete;
    while (courant != NULL)
    {
        fprintf(fres, "%d %d %s %d %s %s\n", courant->idCommande, courant->idFournisseur,
                courant->isbn, courant->quantite, courant->dateCommande, courant->statut);
        courant = courant->suivant;
    }
    fclose(fres);
    return 1;
}

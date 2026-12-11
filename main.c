#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "09AissatouMafouo.h"

#ifdef _WIN32
#include <windows.h>   /* pour colorer le texte dans la console Windows */
#endif

/* ---------------------------------------------------------------
   OUTILS
   --------------------------------------------------------------- */

// Change la couleur du texte affiche ensuite (7 = couleur normale)
// Couleurs : 9 bleu, 10 vert, 11 turquoise, 12 rouge, 13 violet, 14 jaune
void couleurTexte(int couleur)
{
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), couleur);
#else
    (void)couleur;   /* pas de couleur en dehors de Windows */
#endif
}

// Dessine une etagere avec une rangee de livres de hauteurs et couleurs differentes
void afficherEtagere(void)
{
    int hauteur[7] = {6, 8, 5, 8, 7, 5, 7};
    int couleur[7] = {12, 9, 10, 14, 13, 11, 12};
    char lettre[7] = {' ', 'A', ' ', '&', ' ', 'M', ' '};
    int maxH = 8;
    int r, b, k;

    printf("\n");
    /* Parcours ligne par ligne de haut en bas (r = 0..maxH-1) */
    for (r = 0; r < maxH; r++)
    {
        printf("  ");
        /* Parcours des 7 emplacements de livres sur la rangee */
        for (b = 0; b < 7; b++)
        {
            //k = numero de ligne dans le livre (0 = haut du livre)
            k = r - (maxH - hauteur[b]);
            couleurTexte(couleur[b]);
            if (k < 0)
                printf("        ");
            else if (k == 0)
                printf(".-----. ");
            else if (k == hauteur[b] - 1)
                printf("'-----' ");
            else if (k == 1 || k == hauteur[b] - 2)
                printf("|=====| ");
            else if (k == hauteur[b] / 2)
                printf("|  %c  | ", lettre[b]);
            else
                printf("|     | ");
        }
        couleurTexte(7);
        printf("\n");
    }
    couleurTexte(8);
    printf("==========================================================\n");
    couleurTexte(7);
}

// Affiche un titre encadre (utilise par tous les menus)
void afficherTitre(const char *titre)
{
    printf("==================================================\n");
    printf("   %s\n", titre);
    printf("==================================================\n");
}

// Liberation de la memoire de chaque liste (appelees a la fin du programme)
static void libererOuvrages(Ouvrage *tete)
{
    Ouvrage *suivant;
    while (tete != NULL)
    {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

static void libererExemplaires(Exemplaire *tete)
{
    Exemplaire *suivant;
    while (tete != NULL)
    {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

static void libererMembres(Membre *tete)
{
    Membre *suivant;
    while (tete != NULL)
    {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

static void libererEmprunts(Emprunt *tete)
{
    Emprunt *suivant;
    while (tete != NULL)
    {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

static void libererReservations(Reservation *tete)
{
    Reservation *suivant;
    while (tete != NULL)
    {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

static void libererFournisseurs(Fournisseur *tete)
{
    Fournisseur *suivant;
    while (tete != NULL)
    {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

static void libererCommandes(Commande *tete)
{
    Commande *suivant;
    while (tete != NULL)
    {
        suivant = tete->suivant;
        free(tete);
        tete = suivant;
    }
}

/* ---------------------------------------------------------------
   MENUS DU BIBLIOTHECAIRE
   --------------------------------------------------------------- */

/* Sous-menu de gestion des ouvrages (ajout, modification, suppression, recherche, affichage) */
void sousMenuOuvrages(Ouvrage **listeOuvrages, const Exemplaire *listeExemplaires)
{
    int choix;
    int res;

    do
    {
        system("cls");
        afficherTitre("GESTION DES OUVRAGES");
        printf("  [1] Ajouter un ouvrage\n");
        printf("  [2] Ajouter un ouvrage a une position specifique\n");
        printf("  [3] Modifier un ouvrage\n");
        printf("  [4] Supprimer un ouvrage\n");
        printf("  [5] Rechercher un ouvrage\n");
        printf("  [6] Afficher la liste detaillee des ouvrages\n");
        printf("  [0] Retour\n");
        printf("  Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
            {
                Ouvrage o;
                /* Saisie des attributs d'un nouvel ouvrage avant insertion en liste */
                printf("  ISBN : ");
                scanf(" %19s", o.isbn);
                printf("  Titre : ");
                scanf(" %149[^\n]", o.titre);
                printf("  Auteur : ");
                scanf(" %99[^\n]", o.auteur);
                printf("  Editeur : ");
                scanf(" %99[^\n]", o.editeur);
                printf("  Annee de publication : ");
                scanf("%d", &o.anneePublication);
                printf("  Nombre de pages : ");
                scanf("%d", &o.nombrePages);
                printf("  Langue : ");
                scanf(" %49[^\n]", o.langue);
                printf("  Categorie : ");
                scanf(" %59[^\n]", o.categorie);
                o.suivant = NULL;
                res = ajouterOuvrage(listeOuvrages, &o);
                if (res == -1)
                    printf("  Erreur lors de l'ajout.\n");
                break;
            }

            case 2:
            {
                Ouvrage o;
                int position;
                /* Saisie de l'ouvrage et de sa position cible (1 = en tete) */
                printf("  ISBN : ");
                scanf(" %19s", o.isbn);
                printf("  Titre : ");
                scanf(" %149[^\n]", o.titre);
                printf("  Auteur : ");
                scanf(" %99[^\n]", o.auteur);
                printf("  Editeur : ");
                scanf(" %99[^\n]", o.editeur);
                printf("  Annee de publication : ");
                scanf("%d", &o.anneePublication);
                printf("  Nombre de pages : ");
                scanf("%d", &o.nombrePages);
                printf("  Langue : ");
                scanf(" %49[^\n]", o.langue);
                printf("  Categorie : ");
                scanf(" %59[^\n]", o.categorie);
                o.suivant = NULL;
                printf("  Position (1 = en tete) : ");
                scanf("%d", &position);
                res = ajouterOuvragePositionSpecifique(listeOuvrages, &o, position);
                if (res == -1)
                    printf("  Erreur lors de l'ajout.\n");
                break;
            }

            case 3:
            {
                char isbn[20];
                printf("  ISBN de l'ouvrage a modifier : ");
                scanf(" %19s", isbn);
                res = modifierOuvrage(*listeOuvrages, isbn);
                if (res == 0)
                    printf("  Ouvrage introuvable.\n");
                break;
            }

            case 4:
            {
            	Ouvrage o ={0};
                //char isbn[20];
                /* Initialise une structure temporaire avec l'ISBN cible pour la suppression */
                printf("  ISBN de l'ouvrage a supprimer : ");
                scanf(" %19s", o.isbn);
                //res = supprimerOuvrage(listeOuvrages, listeExemplaires, isbn);
                res= supprimerOuvrage(listeOuvrages, listeExemplaires, &o);
                if (res == -1)
                    printf("  Suppression impossible.\n");
                break;
            }

            case 5:
                rechercherUnOuvrage(*listeOuvrages);
                break;

            case 6:
                afficherListeOuvrages(*listeOuvrages);
                break;

            case 0:
                printf("  Retour a l'espace bibliothecaire...\n");
                break;

            default:
                printf("  Choix invalide, veuillez reessayer.\n");
                break;
        }

        if (choix != 0)
            system("pause");
    } while (choix != 0);
}

/* Sous-menu de gestion des exemplaires et du controle de stock */
void sousMenuExemplairesStock(Exemplaire **listeExemplaires, Ouvrage *listeOuvrages,
                              Reservation *listeReservations)
{
    int choix;
    int res;

    do
    {
        system("cls");
        afficherTitre("GESTION DES EXEMPLAIRES ET DU STOCK");
        printf("  [1] Ajouter un exemplaire\n");
        printf("  [2] Verifier le stock\n");
        printf("  [3] Afficher la liste des exemplaires\n");
        printf("  [0] Retour\n");
        printf("  Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
            {
                Exemplaire e;
                printf("  ISBN de l'ouvrage : ");
                scanf(" %19s", e.isbn);
                printf("  Date d'acquisition (JJ/MM/AAAA) : ");
                scanf(" %14s", e.dateAcquisition);
                res = ajouterExemplaire(listeExemplaires, listeOuvrages, &e);
                if (res == -1)
                    printf("  Erreur lors de l'ajout.\n");
                break;
            }

            case 2:
			{
                /* Controle le stock de chaque ouvrage present dans le catalogue */
			    Ouvrage *courantOuvrage = listeOuvrages;
			    while (courantOuvrage != NULL)
			    {
			        verifierStock(courantOuvrage, *listeExemplaires);
			        courantOuvrage = courantOuvrage->suivant;
			    }
			    
			}
			break;
                /*//verifierStock(listeOuvrages, *listeExemplaires, listeReservations);
                res=verifierStock(listeOuvrages,*listeExemplaires);
                break;*/
            case 3:
    			  afficherListeExemplaires(*listeExemplaires);
    			  break;
            case 0:
                printf("  Retour a l'espace bibliothecaire...\n");
                break;

            default:
                printf("  Choix invalide, veuillez reessayer.\n");
                break;
        }

        if (choix != 0)
            system("pause");
    } while (choix != 0);
}

/* Sous-menu de gestion des membres inscrits */
void sousMenuMembres(Membre **listeMembres, Emprunt *listeEmprunts, Reservation *listeReservations)
{
    int choix;
    int res;

    do
    {
        system("cls");
        afficherTitre("GESTION DES MEMBRES");
        printf("  [1] Ajouter un membre\n");
        printf("  [2] Supprimer un membre\n");
        printf("  [3] Rechercher un membre\n");
        printf("  [4] Afficher la liste des membres\n");
        printf("  [0] Retour\n");
        printf("  Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
                res = ajouterMembre(listeMembres);
                if (res == -1)
                    printf("  Erreur lors de l'ajout.\n");
                break;

            case 2:
            {
                int idMembre;
                printf("  ID du membre a supprimer : ");
                scanf("%d", &idMembre);
                res = supprimerMembre(listeMembres, idMembre, listeEmprunts, listeReservations);
                if (res == -1)
                    printf("  Erreur lors de la suppression.\n");
                break;
            }

            case 3:
                rechercherUnMembre(*listeMembres);
                break;

            case 4:
                afficherListeMembres(*listeMembres);
                break;

            case 0:
                printf("  Retour a l'espace bibliothecaire...\n");
                break;

            default:
                printf("  Choix invalide, veuillez reessayer.\n");
                break;
        }

        if (choix != 0)
            system("pause");
    } while (choix != 0);
}

/* Sous-menu des fournisseurs, passation de commandes et reception d'exemplaires */
void sousMenuCommandes(Commande **listeCommandes, Fournisseur *listeFournisseurs,
                       Ouvrage **listeOuvrages, Exemplaire **listeExemplaires)
{
    int choix;
    int res;

    do
    {
        system("cls");
        afficherTitre("FOURNISSEURS ET COMMANDES");
        printf("  [1] Afficher la liste des fournisseurs\n");
        printf("  [2] Passer une commande a un fournisseur\n");
        printf("  [3] Afficher la liste des commandes\n");
        printf("  [4] Recevoir commande\n");
        printf("  [0] Retour\n");
        printf("  Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
                afficherListeFournisseur(listeFournisseurs);
                break;

            case 2:
            {
                int idFournisseur, quantite;
                char isbn[20], dateCommande[15];

                /* Affiche les fournisseurs disponibles pour faciliter le choix de l'ID */
                afficherListeFournisseur(listeFournisseurs);
                printf("  ID du fournisseur : ");
                scanf("%d", &idFournisseur);
                printf("  ISBN de l'ouvrage : ");
                scanf(" %19s", isbn);
                printf("  Quantite : ");
                scanf("%d", &quantite);
                printf("  Date de commande (JJ/MM/AAAA) : ");
                scanf(" %14s", dateCommande);

                res = passerCommande(listeFournisseurs, *listeOuvrages, listeCommandes,
                                     idFournisseur, isbn, quantite, dateCommande);
                if (res == -1)
                    printf("  Erreur lors de la commande.\n");
                break;
            }

            case 3:
                afficherListeCommandes(*listeCommandes);
                break;
            case 4:
			{
				int idCommande;
				char dateAcquisition[15];
				/* Enregistre la reception d'une commande et cree les exemplaires associes */
				printf(" ID de la commande recu : ");
				scanf("%d", &idCommande);
				printf(" Date d'acquisition (JJ/MM/AAAA) : ");
				scanf(" %14s", dateAcquisition);
				res = recevoirCommande(*listeCommandes, listeExemplaires, idCommande,dateAcquisition);
				break;
			}
            case 0:
                printf("  Retour a l'espace bibliothecaire...\n");
                break;

            default:
                printf("  Choix invalide, veuillez reessayer.\n");
                break;
        }

        if (choix != 0)
            system("pause");
    } while (choix != 0);
}

/* Sous-menu de consultation des emprunts/reservations et d'enregistrement des retours */
void sousMenuEmpruntsReservations(Emprunt *listeEmprunts, Reservation *listeReservations,
                                  Exemplaire *listeExemplaires)
{
    int choix;

    do
    {
        system("cls");
        afficherTitre("EMPRUNTS ET RESERVATIONS");
        printf("  [1] Afficher la liste des emprunts\n");
        printf("  [2] Afficher la liste des reservations\n");
        printf("  [3] Retour d'un emprunt\n");
        printf("  [0] Retour\n");
        printf("  Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
                afficherListeEmprunts(listeEmprunts);
                break;

            case 2:
                afficherListeReservations(listeReservations);
                break;

            case 3:
            {
                int idEmprunt = 0;

                printf("  ID de l'emprunt a retourner : ");
                scanf("%d", &idEmprunt);
                retourEmprunt(listeEmprunts, listeExemplaires, idEmprunt);
                break;
            }

            case 0:
                printf("  Retour a l'espace bibliothecaire...\n");
                break;

            default:
                printf("  Choix invalide, veuillez reessayer.\n");
                break;
        }

        if (choix != 0)
            system("pause");
    } while (choix != 0);
}

/* Point d'entree des fonctionnalites reservees au bibliothecaire */
void espaceBibliothecaire(Ouvrage **listeOuvrages, Exemplaire **listeExemplaires,
                          Membre **listeMembres, Emprunt **listeEmprunts,
                          Reservation **listeReservations, Commande **listeCommandes,
                          Fournisseur *listeFournisseurs)
{
    int choix;

    do
    {
        system("cls");
        afficherTitre("ESPACE BIBLIOTHECAIRE");
        printf("[1] Gestion des ouvrages\n");
        printf("[2] Gestion des exemplaires et du stock\n");
        printf("[3] Gestion des membres\n");
        printf("[4] Fournisseurs et commandes\n");
        printf("[5] Apercu des emprunts et des reservations\n");
        printf("[0] Retour au menu principal\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
                sousMenuOuvrages(listeOuvrages, *listeExemplaires);
                break;

            case 2:
                sousMenuExemplairesStock(listeExemplaires, *listeOuvrages, *listeReservations);
                break;

            case 3:
                sousMenuMembres(listeMembres, *listeEmprunts, *listeReservations);
                break;

            case 4:
			sousMenuCommandes(listeCommandes, listeFournisseurs, listeOuvrages, listeExemplaires);
			break;

            case 5:
                sousMenuEmpruntsReservations(*listeEmprunts, *listeReservations, *listeExemplaires);
                break;

            case 0:
                printf("Retour au menu principal...\n");
                break;

            default:
                printf("Choix invalide, veuillez reessayer.\n");
                system("pause");
                break;
        }
    } while (choix != 0);
}

/* ---------------------------------------------------------------
   MENU DU MEMBRE
   --------------------------------------------------------------- */

/* Espace reserve au membre apres identification par son identifiant */
void espaceMembre(Ouvrage *listeOuvrages, Exemplaire *listeExemplaires, Membre *listeMembres,
                  Emprunt **listeEmprunts, Reservation **listeReservations)
{
    int choix;
    int res;
    int idMembre;
    Membre *membre;

    //identification du membre
    printf("\nVotre identifiant de membre : ");
    scanf("%d", &idMembre);
    membre = rechercherMembre(listeMembres, idMembre);
    if (membre == NULL)
    {
        printf("Membre introuvable. Demandez a un bibliothecaire de vous inscrire.\n");
        system("pause");
        return;
    }

    do
    {
        system("cls");
        afficherTitre("ESPACE MEMBRE");
        printf("Connecte : %s %s\n\n", membre->prenom, membre->nom);
        printf("[1] Afficher la liste des ouvrages disponibles\n");
        printf("[2] Emprunter un ouvrage\n");
        printf("[3] Reserver un ouvrage\n");
        printf("[4] Afficher mon historique d'emprunts\n");
        printf("[5] Afficher mon historique de reservations\n");
        printf("[0] Retour au menu principal\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
                afficherOuvragesDisponibles(listeOuvrages, listeExemplaires);
                break;

            case 2:
            {
                char isbn[20], dateEmprunt[15], dateRetour[15];

                /* Saisie de l'emprunt puis verification de disponibilite via emprunterOuvrage */
                printf("ISBN de l'ouvrage : ");
                scanf(" %19s", isbn);
                printf("Date d'emprunt (JJ/MM/AAAA) : ");
                scanf(" %14s", dateEmprunt);
                printf("Date de retour (JJ/MM/AAAA) : ");
                scanf(" %14s", dateRetour);

                res = emprunterOuvrage(listeOuvrages, listeExemplaires, listeEmprunts,
                                       listeMembres, idMembre, isbn,
                                       dateEmprunt, dateRetour);
                if (res == -1)
                    printf("Erreur lors de l'emprunt.\n");
                break;
            }

            case 3:
            {
                char isbn[20], dateReservation[15], dateExpiration[15];

                /* Saisie d'une reservation (ou proposition d'emprunt si un exemplaire est libre) */
                printf("ISBN de l'ouvrage : ");
                scanf(" %19s", isbn);
                printf("Date de reservation (JJ/MM/AAAA) : ");
                scanf(" %14s", dateReservation);
                printf("Date d'expiration (JJ/MM/AAAA) : ");
                scanf(" %14s", dateExpiration);

                res = reserverOuvrage(listeOuvrages, listeExemplaires, listeEmprunts,
                                      listeReservations, listeMembres, idMembre, isbn,
                                      dateReservation, dateExpiration);
                if (res == -1)
                    printf("Erreur lors de la reservation.\n");
                break;
            }

            case 4:
                afficherHistoriqueEmpruntsMembre(*listeEmprunts, idMembre);
                break;

            case 5:
                afficherHistoriqueReservationsMembre(*listeReservations, idMembre);
                break;

            case 0:
                printf("Retour au menu principal\n");
                break;

            default:
                printf("Choix invalide, veuillez reessayer.\n");
                break;
        }

        if (choix != 0)
            system("pause");
    } while (choix != 0);
}

/* ---------------------------------------------------------------
   PROGRAMME PRINCIPAL
   --------------------------------------------------------------- */

int main()
{
    /* Pointeurs de tete des differentes listes chainees en memoire */
    Ouvrage *listeOuvrages = NULL;
    Exemplaire *listeExemplaires = NULL;
    Emprunt *listeEmprunts = NULL;
    Membre *listeMembres = NULL;
    Reservation *listeReservations = NULL;
    Fournisseur *listeFournisseurs = NULL;
    Commande *listeCommandes = NULL;
    int choix;

    //chargement des fichiers (chaque fonction affiche elle-meme un message si le fichier est absent)
    chargerOuvrages(&listeOuvrages);
    chargerExemplaires(&listeExemplaires);
    chargerMembres(&listeMembres);
    chargerEmprunts(&listeEmprunts);
    chargerReservations(&listeReservations);
    chargerFournisseurs(&listeFournisseurs);
    chargerCommandes(&listeCommandes);

    /* Boucle principale du programme jusqu'a la selection de [0] Quitter */
    do
    {
        system("cls");
        afficherEtagere();
        printf("**************************************************\n");
        printf("*                                                *\n");
        printf("*      BIENVENUE A LA BIBLIOTHEQUE A&M           *\n");
        printf("*                                                *\n");
        printf("**************************************************\n\n");
        afficherTitre("MENU PRINCIPAL");
        printf("[1] Espace bibliothecaire\n");
        printf("[2] Espace membre\n");
        printf("[0] Quitter\n");
        printf("Votre choix : ");
        scanf("%d", &choix);

        switch (choix)
        {
            case 1:
                espaceBibliothecaire(&listeOuvrages, &listeExemplaires, &listeMembres,
                                     &listeEmprunts, &listeReservations, &listeCommandes,
                                     listeFournisseurs);
                break;

            case 2:
                espaceMembre(listeOuvrages, listeExemplaires, listeMembres,
                             &listeEmprunts, &listeReservations);
                break;

            case 0:
                break;

            default:
                printf("Choix invalide, veuillez reessayer.\n");
                system("pause");
                break;
        }
    } while (choix != 0);

    //sauvegarde des donnees avant fermeture du programme
    printf("Sauvegarde des donnees en cours...\n");
    sauvegarderOuvrages(listeOuvrages);
    sauvegarderExemplaires(listeExemplaires);
    sauvegarderMembres(listeMembres);
    sauvegarderEmprunts(listeEmprunts);
    sauvegarderReservations(listeReservations);
    sauvegarderFournisseurs(listeFournisseurs);
    sauvegarderCommandes(listeCommandes);

    //liberation de la memoire dynamique allouee pour chaque liste
    libererOuvrages(listeOuvrages);
    libererExemplaires(listeExemplaires);
    libererMembres(listeMembres);
    libererEmprunts(listeEmprunts);
    libererReservations(listeReservations);
    libererFournisseurs(listeFournisseurs);
    libererCommandes(listeCommandes);

    printf("Au revoir !\n");
    return 0;
}

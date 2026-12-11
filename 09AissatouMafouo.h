#ifndef _09AISSATOUMAFOUO_H
#define _09AISSATOUMAFOUO_H


/* ===============================================================
   STRUCTURES (le pointeur "suivant" est directement dans chaque structure)
   =============================================================== */

/* Represente un ouvrage du catalogue (cle d'identification : isbn) */
typedef struct Ouvrage {
    char isbn[20];
    char titre[150];
    char auteur[100];
    char editeur[100];
    int anneePublication;
    int nombrePages;
    char langue[50];
    char categorie[60];
    struct Ouvrage *suivant;
} Ouvrage;

/* Represente un fournisseur de livres pour les commandes */
typedef struct Fournisseur {
    int idFournisseur;
    char nom[80];
    char telephone[20];
    char email[80];
    char adresse[150];
    char pays[50];
    char ville[50];
    struct Fournisseur *suivant;
} Fournisseur;

/* Represente un exemplaire physique rattache a un ouvrage via son ISBN */
typedef struct Exemplaire {
    int idExemplaire;
    char isbn[20];
    char statut[20];            /* "Disponible" ou "Emprunte" */
    char dateAcquisition[15];
    struct Exemplaire *suivant;
} Exemplaire;

/* Represente un membre inscrit a la bibliotheque */
typedef struct Membre {
    int idMembre;
    char nom[50];
    char prenom[50];
    char telephone[20];
    char courriel[100];
    struct Membre *suivant;
} Membre;

/* Represente un emprunt d'exemplaire par un membre */
typedef struct Emprunt {
    int idEmprunt;
    int idMembre;
    int idExemplaire;
    char dateEmprunt[15];
    char dateRetour[15];
    char statut[20];            /* "En_cours" ou "Rendu" */
    struct Emprunt *suivant;
} Emprunt;

/* Represente une reservation d'ouvrage lorsqu'aucun exemplaire n'est disponible */
typedef struct Reservation {
    int idReservation;
    int idMembre;
    char isbn[20];
    char dateReservation[15];
    char dateExpiration[15];
    char statut[20];            /* "En_attente" */
    struct Reservation *suivant;
} Reservation;

/* Represente une commande d'exemplaires passee a un fournisseur */
typedef struct Commande {
    int idCommande;
    int idFournisseur;
    char isbn[20];
    int quantite;
    char dateCommande[15];
    char statut[20];            /* "En_attente" */
    struct Commande *suivant;
} Commande;

/* ===============================================================
   OUVRAGES 
   =============================================================== */
int      ajouterOuvrage(Ouvrage **tete, const Ouvrage *O);
int      ajouterOuvragePositionSpecifique(Ouvrage **tete, const Ouvrage *O, int position);
int      modifierOuvrage(Ouvrage *tete, const char *isbn);
//int      supprimerOuvrage(Ouvrage **tete, const Exemplaire *teteExemplaire, const char *isbn);
int supprimerOuvrage(Ouvrage **tete, const Exemplaire *teteExemplaire, const Ouvrage *O);
Ouvrage *rechercherOuvrage(Ouvrage *tete, const char *isbn);
void     rechercherUnOuvrage(Ouvrage *tete);
void     afficherOuvrage(Ouvrage *maillon);
void     afficherListeOuvrages(Ouvrage *tete);
int      ouvrageEstDisponible(Exemplaire *teteExemplaire, const char *isbn);
void     afficherOuvragesDisponibles(Ouvrage *teteOuvrage, Exemplaire *teteExemplaire);

/* Operations d'un membre sur les ouvrages  */
int emprunterOuvrage(Ouvrage *teteOuvrage, Exemplaire *teteExemplaire, Emprunt **teteEmprunt,
                     const Membre *teteMembre, int idMembre, const char *isbn,
                     const char *dateEmprunt, const char *dateRetour);
int reserverOuvrage(Ouvrage *teteOuvrage, Exemplaire *teteExemplaire, Emprunt **teteEmprunt,
                    Reservation **teteReservation, const Membre *teteMembre, int idMembre,
                    const char *isbn, const char *dateReservation, const char *dateExpiration);

/* ===============================================================
   EXEMPLAIRES ET STOCK 
   =============================================================== */
int  ajouterExemplaire(Exemplaire **teteExemplaire, Ouvrage *teteOuvrage, const Exemplaire *E);
void afficherListeExemplaires(const Exemplaire *teteExemplaire);
int verifierStock(const Ouvrage *O, const Exemplaire *teteExemplaires);                   

/* ===============================================================
   MEMBRES 
   =============================================================== */
Membre *rechercherMembre(Membre *debut, int idMembre);
int     ajouterMembre(Membre **debut);
int     supprimerMembre(Membre **debut, int idMembre, const Emprunt *teteEmprunt,
                        const Reservation *teteReservation);
void    rechercherUnMembre(Membre *debut);
void    afficherMembre(Membre *maillon);
void    afficherListeMembres(Membre *debut);

/* ===============================================================
   EMPRUNTS ET RESERVATIONS 
   =============================================================== */
int  retourEmprunt(Emprunt *teteEmprunts, Exemplaire *teteExemplaires, int idEmprunt);
void afficherListeEmprunts(const Emprunt *teteEmprunt);
void afficherListeReservations(const Reservation *teteReservation);
void afficherHistoriqueEmpruntsMembre(const Emprunt *teteEmprunt, int idMembre);
void afficherHistoriqueReservationsMembre(const Reservation *teteReservation, int idMembre);

/* ===============================================================
   FOURNISSEURS ET COMMANDES 
   =============================================================== */
void afficherListeFournisseur(const Fournisseur *teteFournisseur);
void afficherListeCommandes(const Commande *teteCommande);
int  passerCommande(const Fournisseur *teteFournisseur, Ouvrage *teteOuvrage,
                    Commande **teteCommande, int idFournisseur,
                    const char *isbn, int quantite, const char *dateCommande);
int recevoirCommande(Commande *teteCommande, Exemplaire **teteExemplaire, int idCommande, const char *dateAcquisition);

/* ===============================================================
   CHARGEMENT ET SAUVEGARDE DES FICHIERS (le nom du fichier est dans la fonction)
   =============================================================== */
/* Fonctions de chargement : initialisent la liste chainee depuis le fichier .dat correspondant */
int chargerOuvrages(Ouvrage **tete);          
int chargerExemplaires(Exemplaire **tete);
int chargerMembres(Membre **tete);
int chargerEmprunts(Emprunt **tete);
int chargerReservations(Reservation **tete);
int chargerFournisseurs(Fournisseur **tete);
int chargerCommandes(Commande **tete);

/* Fonctions de sauvegarde : ecrivent la liste chainee courante dans le fichier .dat correspondant */
int sauvegarderOuvrages(Ouvrage *tete);       
int sauvegarderExemplaires(Exemplaire *tete);
int sauvegarderMembres(Membre *tete);
int sauvegarderEmprunts(Emprunt *tete);
int sauvegarderReservations(Reservation *tete);
int sauvegarderFournisseurs(Fournisseur *tete);
int sauvegarderCommandes(Commande *tete);

#endif

#include "gestion.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Etape 1 : 2. Définir les types ou constantes permettant de représenter les différents états et niveaux de risque
const char* type_to_str(TypeEquipement t) {
    switch (t) {
        case TYPE_PC:       return "PC";
        case TYPE_SERVEUR:  return "Serveur";
        case TYPE_ROUTEUR:  return "Routeur";
        case TYPE_SWITCH:   return "Switch";
        default:            return "Inconnu";
    }
}

const char* etat_to_str(EtatEquipement e) {
    return (e == ETAT_ACTIF) ? "Actif" : "Inactif";
}

const char* risque_to_str(NiveauRisque r) {
    switch (r) {
        case RISQUE_FAIBLE:  return "Faible";
        case RISQUE_MOYEN:  return "Moyen";
        case RISQUE_ELEVE:   return "Eleve";
        default:            return "Inconnu";
    }
}

void vider_buffer_entree(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

// Etape 2 : 1. Initialiser les six équipements dans un tableau
Equipement* initialiser_parc_dynamique(int *taille) {
    const Equipement init[NB_EQUIPEMENTS_INIT] = {
        {1, "PC_Admin", "192.168.1.10", TYPE_PC, ETAT_ACTIF, RISQUE_FAIBLE}, 
        {2, "Serveur_Web", "192.168.1.20", TYPE_SERVEUR, ETAT_ACTIF, RISQUE_MOYEN},
        {3, "Routeur_01", "192.168.1.1", TYPE_ROUTEUR, ETAT_ACTIF, RISQUE_FAIBLE}, 
        {4, "PC_Invite", "192.168.1.10", TYPE_PC, ETAT_INACTIF, RISQUE_ELEVE},  
        {5, "Serveur_BDD", "192.168.1.30", TYPE_SERVEUR, ETAT_INACTIF, RISQUE_ELEVE}, 
        {6, "Switch_01", "192.168.1.2", TYPE_SWITCH, ETAT_ACTIF, RISQUE_FAIBLE}
    };

    *taille = NB_EQUIPEMENTS_INIT;
    Equipement *parc = (Equipement*)malloc((size_t)(*taille) * sizeof(Equipement));
    if (parc == NULL) {
        fprintf(stderr, "[ERREUR] Echec malloc initial (Parc Océane).\n");
        *taille = 0;
        return NULL;
    }
    memcpy(parc, init, sizeof(init));
    return parc;
}

// Etape 2 : 3. Afficher les informations d'un équipement donné
void afficher_equipement(const Equipement *eq) {
    if (eq == NULL) {
        printf("Equipement introuvable (NULL).\n");
        return;
    }
    printf("ID=%d | Nom=%-12s | IP=%-15s | Type=%-8s | Etat=%-7s | Risque=%s\n", 
        eq->id, eq->nom, eq->ip, type_to_str(eq->type),
        etat_to_str(eq->etat), risque_to_str(eq->risque));
}

// Etape 2 : 2. Afficher l'ensemble des équipements.
void afficher_tous_equipements(const Equipement *parc, int taille) {
    if (parc == NULL || taille <= 0) {
        printf("Aucun equipement dans le parc.\n");
        return;
    }
    printf("\n Inventaire NetGuard-C (%d equipements) \n", taille);
    for (int i = 0; i < taille; i++) {
        afficher_equipement(parc + i);
    }
}

// Etape 2 : 4. Calculer le nombre d'équipements actifs et inactifs
void compter_etats(const Equipement *parc, int taille, int *actifs, int *inactifs) {
    *actifs = 0;
    *inactifs = 0;
    if (parc == NULL || taille <= 0) {
        return;
    }
    for (int i = 0; i < taille; i++) {
        if ((parc + i)->etat == ETAT_ACTIF) {
            (*actifs)++;
        } else {
            (*inactifs)++;
        }
    }
}

voud liberer_parc(Equipement **parc, int *taille) {
    if (parc != NULL && *parc != NULL) {
        free(*parc);
        *parc = NULL;
    }
    if (taille != NULL) {
        *taille = 0;
    }
}
#ifndef NETGUARD_H
#define NETGUARD_H

#include <stdbool.h>
#include <stddef.h>

// Etape 1 : 3. Déclarer les variables nécessaires à la gestion du parc informatique.
#define MAX_NOM_LEN 32
#define MAX_IP_LEN 16
#define NB_EQUIPEMENTS_INIT 6

typedef enum {
    TYPE_PC = 0,
    TYPE_SERVEUR,
    TYPE_ROUTEUR,
    TYPE_SWITCH
} TypeEquipement;

typedef enum {
    ETAT_INACTIF = 0,
    ETAT_ACTIF = 1
} EtatEquipement;

typedef enum {
    RISQUE_FAIBLE = 0,
    RISQUE_MOYEN = 1,
    RISQUE_ELEVE = 2
} NiveauRisque;

// Etape 1 : 1. Définir une structure Equipement contenant les informations nécessaires à la représentation d'un équipement informatique.

typedef struct {
    int id;
    char nom[MAX_NOM_LEN];
    char ip[MAX_IP_LEN];
    TypeEquipement type;
    EtatEquipement etat;
    NiveauRisque risque;
} Equipement;

const char* type_to_str(TypeEquipement t);
const char* etat_to_str(EtatEquipement e);
const char* risque_to_str(NiveauRisque r);
void vider_buffer_entree(void);

#endif
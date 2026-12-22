#ifndef GESTION_H
#define GESTION_H

#include "netguard.h" 

Equipement* initialiser_parc_dynamique(int *taille);
void afficher_equipement(const Equipement *eq);
void afficher_tous_equipements(const Equipement *parc, int taille);
void compter_etats(const Equipement *parc, int taille, int *actifs, int *inactifs);
void liberer_parc(Equipement **parc, int *taille);

#endif
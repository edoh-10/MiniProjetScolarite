#include "Ecole.h"
#include "Exceptions.h"
#include <iostream>

int main() {
    Ecole ecole("donnees.txt");

    // Chargement automatique si le fichier existe
    try {
        ecole.charger();
        std::cout << "Donnees rechargees depuis donnees.txt\n";
    }
    catch (const FichierIntrouvable&) {
        std::cout << "Aucune donnee existante, demarrage a vide.\n";
    }

    ecole.menu();
    return 0;
}
#include <iostream>
#include "Exceptions.h"
using namespace std;

void ErreurVerifierNote(int n){
    if(n < 0 || n > 20){
        throw AppError("Note Invalide. Veuillez saisi une note comprise entre 0 et 20");
    }
}

void ErreurTrouverEtudiant(const string& nom){
    if(nom == ""){
        throw AppError("Cet Etudiant n'est pas enrégistré");
    }
}

void ErreurTouverMatiere(const string& nomMat){
    if(nomMat == ""){
        throw AppError("Cette matière n'est pas enrégistrée");
    }
}

void ErreurVerifierFichier(const string& nomFic){
    if(nomFic == ""){
        throw AppError("Le fichier est introuvable");
    }
}
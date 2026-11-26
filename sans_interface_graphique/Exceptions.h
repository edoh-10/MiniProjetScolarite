#pragma once
#include <string>
#include <stdexcept>


// class pour gérer les exceptions
class AppError: public std::runtime_error{
    public:
        AppError(const std::string& msg) : std::runtime_error(msg){}
};

// class pour note invalide [0,20]
class NoteInvalide : public AppError{
    public:
        explicit NoteInvalide(double note) : AppError("Note (" + std::to_string(note) + ") invalide: doit etre entre 0 et 20"){}
};

// class pour matricule absent
class EtudiantIntrouvable : public AppError{
    public:
        explicit EtudiantIntrouvable(const std::string& matricule) : AppError("Etudiant introuvable: matricule " + matricule){}
};

// class pour matière non déclarer
class MatiereIntrouvable : public AppError{
    public:
        explicit MatiereIntrouvable(const std::string& nom) : AppError("Matiere introuvable: " + nom){}
};

// class pour fichier impossible à ouvrier/créer
class FichierIntrouvable : public AppError{
    public:
        explicit FichierIntrouvable(const std::string& fichier) : AppError("Fichier introuvable: " + fichier){}
};

// class pour vérifier le coefficient
class CoefficientInvalide : public AppError{
    public:
        explicit CoefficientInvalide(int coefficient) : AppError("Coeficient (" + std::to_string(coefficient) + ") invalide: doit être supérieure à zéro"){}
};
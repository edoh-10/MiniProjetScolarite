#pragma once
#include <string>
#include <stdexcept>

class AppError : public std::runtime_error {
public:
    AppError(const std::string& msg) : std::runtime_error(msg) {}
};

class NoteInvalide : public AppError {
public:
    explicit NoteInvalide(double note)
        : AppError("Note (" + std::to_string(note) + ") invalide : doit etre entre 0 et 20") {}
};

class EtudiantIntrouvable : public AppError {
public:
    explicit EtudiantIntrouvable(const std::string& matricule)
        : AppError("Etudiant introuvable : matricule " + matricule) {}
};

class MatiereIntrouvable : public AppError {
public:
    explicit MatiereIntrouvable(const std::string& nom)
        : AppError("Matiere introuvable : " + nom) {}
};

class FichierIntrouvable : public AppError {
public:
    explicit FichierIntrouvable(const std::string& fichier)
        : AppError("Fichier introuvable : " + fichier) {}
};

class CoefficientInvalide : public AppError {
public:
    explicit CoefficientInvalide(double coefficient)
        : AppError("Coefficient (" + std::to_string(coefficient) +
                   ") invalide : doit etre superieur a zero") {}
};
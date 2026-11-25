#pragma once
#include <string>
#include <stdexcept>

// class pour gérer les exceptions
class AppError: public std::runtime_error{
    public:
        AppError(const std::string& msg) : std::runtime_error(msg){}
};

// fonction pour vérifier les notes entrées dans l'app afin de lancer une exception
void ErreurVerifierNote(int n);

// fonction pour vérifier l'existance d'un étudiant afin de lancer une exception
void ErreurTrouverEtudiant(const std::string& nom);

// fonction pour vérifier l'existance d'une matière afin de lancer une exception
void ErreurTrouverMatiere(const std::string& nomMat);

// fonction pour vérifier l'existance d'un fichier afin de lancer une exception
void ErreurVerifierFichier(const std::string& nomFic);
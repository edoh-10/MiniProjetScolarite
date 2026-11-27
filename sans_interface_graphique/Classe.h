#pragma once
#include <string>
#include <vector>
#include <map>
#include "Etudiant.h"

class Classe{
    private:
        std::string nom;
        std::vector<Etudiant> etudiants;
    public:
        Classe(const std::string& nom);

        // getters
        std::string getNom() const;
        const std::vector<Etudiant>& getEtudiants() const;

        // méthodes
        void ajouterEtudiant(const Etudiant& e);
        bool supprimerEtudiant(const std::string& matricule);
        Etudiant* trouverEtudiant(const std::string& matricule);
        double moyenneClasse(const std::map<std::string, double>& coefs) const;
        std::vector<Etudiant> classement(const std::map<std::string, double>& coefs) const;
};
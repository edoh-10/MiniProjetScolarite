#pragma once
#include <string>
#include <map>
#include <vector>
#include "Matiere.h"
#include "Classe.h"

class Ecole {
private:
    std::string nomFichier;
    std::map<std::string, Matiere> matieres;
    std::map<std::string, Classe> classes;

    std::map<std::string, double> coefficients() const;
    Classe& getOuCreerClasse(const std::string& nom);

public:
    explicit Ecole(const std::string& nomFichier = "donnees.txt");

    // Matières
    void ajouterMatiere(const std::string& nom, double coefficient);
    const std::map<std::string, Matiere>& getMatieres() const;

    // Étudiants
    void ajouterEtudiant(const Etudiant& e);
    void supprimerEtudiant(const std::string& matricule);

    // trouverEtudiant : deux versions (surcharge)
    const Etudiant* trouverEtudiant(const std::string& matricule) const;
    Etudiant* trouverEtudiant(const std::string& matricule);

    // Notes et calculs
    void saisirNote(const std::string& matricule, const std::string& matiere, double note);
    double moyenneEtudiant(const std::string& matricule) const;
    double moyenneClasse(const std::string& nomClasse) const;
    std::vector<Etudiant> classementClasse(const std::string& nomClasse) const;

    // Persistance
    void sauvegarder() const;
    void charger();

    // Menu
    void menu();
};
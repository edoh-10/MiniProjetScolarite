#pragma once
#include <string>
#include <map>
#include <vector>
#include <set>
#include "Matiere.h"
#include "Classe.h"

class Ecole {
private:
    std::string dossierDonnees;
    std::string anneeScolaireActuelle;
    std::map<std::string, Matiere> matieres;
    std::map<std::string, Classe> classes;
    std::set<std::string> anneesDisponibles;

    std::string fichierPourAnnee(const std::string& annee) const;
    std::string fichierIndexAnnees() const;
    void chargerIndexAnnees();
    void sauvegarderIndexAnnees() const;
    Classe& getOuCreerClasse(const std::string& nom);
    std::string incrementerAnnee(const std::string& annee) const;

public:
    explicit Ecole(const std::string& dossierDonnees = "./");

    // Année
    void setAnneeScolaire(const std::string& annee);
    std::string getAnneeScolaire() const;
    std::vector<std::string> getAnneesDisponibles() const;
    void chargerAnnee(const std::string& annee);

    // Matières
    void ajouterMatiere(const std::string& nom); // Ajout simple
    void setCoefficient(const std::string& nomMatiere, const std::string& nomClasse, double coef); // Coef par classe
    const std::map<std::string, Matiere>& getMatieres() const;
    std::map<std::string, double> coefficientsPourClasse(const std::string& nomClasse) const;

    // Classes
    std::vector<std::string> getNomsClasses() const;

    // Étudiants
    void ajouterEtudiant(const Etudiant& e);
    void modifierEtudiant(const std::string& matricule, const std::string& nouveauNom, const std::string& nouveauPrenom, const std::string& nouvelleClasse);
    void supprimerEtudiant(const std::string& matricule);
    const Etudiant* trouverEtudiant(const std::string& matricule) const;
    Etudiant* trouverEtudiant(const std::string& matricule);
    std::vector<Etudiant> rechercherEtudiants(const std::string& terme) const;

    // Notes & calculs
    void saisirNote(const std::string& matricule, const std::string& matiere, double note);
    double moyenneEtudiant(const std::string& matricule) const;
    double moyenneClasse(const std::string& nomClasse) const;
    std::vector<Etudiant> classementClasse(const std::string& nomClasse) const;

    // Année suivante
    void passerAnneeSuivante();

    // Persistance
    void sauvegarder() const;
    void charger();
};
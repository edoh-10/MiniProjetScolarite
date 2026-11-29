#pragma once
#include <string>
#include <map>

class Etudiant {
private:
    std::string matricule, nom, prenom, classe, anneeScolaire;
    std::map<std::string, double> notes;

public:
    Etudiant(const std::string& mat, const std::string& nom, const std::string& prenom,
             const std::string& classe, const std::string& annee);

    // Getters
    std::string getMatricule() const;
    std::string getNom() const;
    std::string getPrenom() const;
    std::string getClasse() const;
    std::string getAnneeScolaire() const;
    const std::map<std::string, double>& getNotes() const;

    // Setters 
    void setNom(const std::string& n) { nom = n; }
    void setPrenom(const std::string& p) { prenom = p; }
    void setClasse(const std::string& c) { classe = c; }
    void setAnneeScolaire(const std::string& a) { anneeScolaire = a; }

    // Notes
    void ajouterNote(const std::string& matiere, double note);

    // Moyenne pondérée par les coefficients passés (map<matiere, coef>)
    double moyenne(const std::map<std::string, double>& coefficientsMatiere) const;
};
#pragma once
#include <string>
#include <map>

class Etudiant{
    private:
        std::string matricule, nom, prenom, classe;
        std::map<std::string, double> notes;

    public:
        // le construteur
        Etudiant(const std::string&, const std::string&, const std::string&, const std::string&);

        // les getters
        std::string getMatricule() const;
        std::string getNom() const;
        std::string getPrenom() const;
        std::string getClasse() const;
        const std::map<std::string, double>& getNotes() const;

        // les setters
        void setClasse(const std::string& classe);

        // les méthodes
        void ajouterNote(const std::string& matiere, double note);
        double moyenne(const std::map<std::string, double>& coefficients) const;
};
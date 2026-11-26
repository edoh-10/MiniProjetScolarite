#pragma once
#include <string>

class Matiere{
    private:
        std::string nom;
        double coefficient;

    public:
        Matiere(const std::string& nom, double coefficient);

        // déclaration des getters
        std::string getNom() const;
        double getCoefficient() const;

        // déclaration des setters
        void setNom(const std::string& nom);
        void setCoefficient(double coefficient);
};
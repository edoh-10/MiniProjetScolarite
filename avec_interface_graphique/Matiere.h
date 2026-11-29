#pragma once
#include <string>
#include <map>

class Matiere {
private:
    std::string nom;
    std::map<std::string, double> coefficientsParClasse; 

public:
    Matiere() = default;
    explicit Matiere(const std::string& nom);

    std::string getNom() const;
    
    // Gestion des coefficients par classe
    void setCoefficient(const std::string& classe, double coef);
    double getCoefficient(const std::string& classe) const;
    const std::map<std::string, double>& getTousCoefficients() const;
};
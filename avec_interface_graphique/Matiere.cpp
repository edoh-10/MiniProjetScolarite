#include "Matiere.h"
#include "Exceptions.h"

Matiere::Matiere(const std::string& nom) : nom(nom) {}

std::string Matiere::getNom() const { return nom; }

void Matiere::setCoefficient(const std::string& classe, double coef) {
    if (coef <= 0.0) throw CoefficientInvalide(coef);
    coefficientsParClasse[classe] = coef;
}

double Matiere::getCoefficient(const std::string& classe) const {
    auto it = coefficientsParClasse.find(classe);
    if (it != coefficientsParClasse.end()) return it->second;
    return 1.0; 
}

const std::map<std::string, double>& Matiere::getTousCoefficients() const {
    return coefficientsParClasse;
}
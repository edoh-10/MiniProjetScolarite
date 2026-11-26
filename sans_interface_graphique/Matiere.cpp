#include "Matiere.h"
#include "Exceptions.h"

Matiere::Matiere(const std::string &nom, double coefficient){
    if (coefficient <= 0)  throw CoefficientInvalide(coefficient);
    this->nom = nom;
    this->coefficient = coefficient;
}

std::string Matiere::getNom() const{
    return nom;
}

double Matiere::getCoefficient() const{
    return coefficient;
}

void Matiere::setNom(const std::string &nom){
    this->nom = nom;
}

void Matiere::setCoefficient(double coefficient){
    if (coefficient <= 0)  throw CoefficientInvalide(coefficient);
    this->coefficient = coefficient;
}
#include "Etudiant.h"
#include "Exceptions.h"
#include <string>

// définition de la classe Etudiant
Etudiant::Etudiant(const std::string& matricule, const std::string& nom, const std::string& prenom, const std::string& classe){
    this->matricule = matricule;
    this->nom = nom;
    this->prenom = prenom;
    this->classe = classe;
}

// les getters
std::string Etudiant::getMatricule() const { return matricule; }
std::string Etudiant::getNom() const { return nom; }
std::string Etudiant::getPrenom() const { return prenom; }
std::string Etudiant::getClasse() const { return classe; }
const std::map<std::string, double>& Etudiant::getNotes() const { return notes; }

// les setters
void Etudiant::setClasse(const std::string& classe){
    this->classe = classe;
}

// les méthodes
void Etudiant::ajouterNote(const std::string& matiere, double note){
    if(note < 0.0 || note > 20.0) throw NoteInvalide(note);
    notes[matiere] = note;
}

double Etudiant::moyenne(const std::map<std::string, double>& coefficients) const{
    double somme = 0.0;
    double totalCoef = 0.0;
    for (const auto& [matiere, note] : notes){
        auto it = coefficients.find(matiere);
        if (it != coefficients.end()){
            somme += note * it->second;
            totalCoef += it->second;
        }
    }
    if (totalCoef == 0.0) return 0.0;
    return somme / totalCoef;
}
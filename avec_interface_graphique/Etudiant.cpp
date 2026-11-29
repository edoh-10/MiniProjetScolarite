#include "Etudiant.h"
#include "Exceptions.h"

Etudiant::Etudiant(const std::string& mat, const std::string& nom, const std::string& prenom,
                   const std::string& classe, const std::string& annee)
    : matricule(mat), nom(nom), prenom(prenom), classe(classe), anneeScolaire(annee) {}

std::string Etudiant::getMatricule() const { return matricule; }
std::string Etudiant::getNom() const { return nom; }
std::string Etudiant::getPrenom() const { return prenom; }
std::string Etudiant::getClasse() const { return classe; }
std::string Etudiant::getAnneeScolaire() const { return anneeScolaire; }
const std::map<std::string, double>& Etudiant::getNotes() const { return notes; }

void Etudiant::ajouterNote(const std::string& matiere, double note) {
    if (note < 0.0 || note > 20.0) throw NoteInvalide(note);
    notes[matiere] = note;
}


double Etudiant::moyenne(const std::map<std::string, double>& coefficientsMatiere) const {
    double somme = 0.0, totalCoef = 0.0;
    for (const auto& [mat, note] : notes) {
        auto it = coefficientsMatiere.find(mat);
        double coef = (it != coefficientsMatiere.end()) ? it->second : 1.0;
        somme += note * coef;
        totalCoef += coef;
    }
    return (totalCoef == 0.0) ? 0.0 : (somme / totalCoef);
}
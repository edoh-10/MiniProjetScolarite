#include "Classe.h"
#include "Exceptions.h"
#include <algorithm>

Classe::Classe(const std::string& nom) : nom(nom) {}

std::string Classe::getNom() const { return nom; }
const std::vector<Etudiant>& Classe::getEtudiants() const { return etudiants; }

// B6 : vérifier la cohérence
void Classe::ajouterEtudiant(const Etudiant& e) {
    if (e.getClasse() != nom)
        throw AppError("Incoherence : etudiant " + e.getMatricule() +
                       " declare en classe " + e.getClasse() +
                       " mais ajoute dans " + nom);
    etudiants.push_back(e);
}

bool Classe::supprimerEtudiant(const std::string& matricule) {
    auto it = std::remove_if(etudiants.begin(), etudiants.end(),
        [&matricule](const Etudiant& e) { return e.getMatricule() == matricule; });
    if (it == etudiants.end()) return false;
    etudiants.erase(it, etudiants.end());
    return true;
}

Etudiant* Classe::trouverEtudiant(const std::string& matricule) {
    for (auto& e : etudiants)
        if (e.getMatricule() == matricule) return &e;
    return nullptr;
}

const Etudiant* Classe::trouverEtudiant(const std::string& matricule) const {
    for (const auto& e : etudiants)
        if (e.getMatricule() == matricule) return &e;
    return nullptr;
}

double Classe::moyenneClasse(const std::map<std::string, double>& coefs) const {
    if (etudiants.empty()) return 0.0;
    double somme = 0.0;
    for (const auto& e : etudiants) somme += e.moyenne(coefs);
    return somme / etudiants.size();
}

std::vector<Etudiant> Classe::classement(const std::map<std::string, double>& coefs) const {
    std::vector<Etudiant> copie = etudiants;
    std::sort(copie.begin(), copie.end(),
        [&coefs](const Etudiant& a, const Etudiant& b) {
            return a.moyenne(coefs) > b.moyenne(coefs);
        });
    return copie;
}
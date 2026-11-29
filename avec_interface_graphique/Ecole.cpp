#include "Ecole.h"
#include "Exceptions.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <tuple>
#include <cstdio>
#include <direct.h>

Ecole::Ecole(const std::string& dossierDonnees)
    : dossierDonnees(dossierDonnees), anneeScolaireActuelle("2025-2026") {
    if (!dossierDonnees.empty() && dossierDonnees.back() != '/' && dossierDonnees.back() != '\\')
        this->dossierDonnees += "/";
#ifdef _WIN32
    _mkdir(this->dossierDonnees.c_str());
#else
    mkdir(this->dossierDonnees.c_str(), 0755);
#endif
    chargerIndexAnnees();
}

std::string Ecole::fichierPourAnnee(const std::string& annee) const {
    return dossierDonnees + "donnees_" + annee + ".txt";
}

std::string Ecole::fichierIndexAnnees() const {
    return dossierDonnees + "annees.txt";
}

void Ecole::chargerIndexAnnees() {
    anneesDisponibles.clear();
    std::ifstream in(fichierIndexAnnees());
    if (!in) {
        anneesDisponibles.insert(anneeScolaireActuelle);
        return;
    }
    std::string a;
    while (std::getline(in, a)) {
        if (!a.empty()) anneesDisponibles.insert(a);
    }
    if (anneesDisponibles.empty()) anneesDisponibles.insert(anneeScolaireActuelle);
}

void Ecole::sauvegarderIndexAnnees() const {
    std::ofstream out(fichierIndexAnnees());
    if (!out) return;
    for (const auto& a : anneesDisponibles) out << a << "\n";
}

void Ecole::setAnneeScolaire(const std::string& annee) { anneeScolaireActuelle = annee; }
std::string Ecole::getAnneeScolaire() const { return anneeScolaireActuelle; }

std::vector<std::string> Ecole::getAnneesDisponibles() const {
    return std::vector<std::string>(anneesDisponibles.begin(), anneesDisponibles.end());
}

std::string Ecole::incrementerAnnee(const std::string& annee) const {
    int debut = 0, fin = 0;
    if (std::sscanf(annee.c_str(), "%d-%d", &debut, &fin) != 2) return annee;
    return std::to_string(debut + 1) + "-" + std::to_string(fin + 1);
}

void Ecole::ajouterMatiere(const std::string& nom) {
    if (matieres.find(nom) != matieres.end())
        throw AppError("Matiere deja existante : " + nom);
    matieres.emplace(nom, Matiere(nom));
}

void Ecole::setCoefficient(const std::string& nomMatiere, const std::string& nomClasse, double coef) {
    auto it = matieres.find(nomMatiere);
    if (it == matieres.end()) throw MatiereIntrouvable(nomMatiere);
    it->second.setCoefficient(nomClasse, coef);
}

const std::map<std::string, Matiere>& Ecole::getMatieres() const { return matieres; }

std::map<std::string, double> Ecole::coefficientsPourClasse(const std::string& nomClasse) const {
    std::map<std::string, double> res;
    for (const auto& [nom, m] : matieres) {
        res[nom] = m.getCoefficient(nomClasse);
    }
    return res;
}

Classe& Ecole::getOuCreerClasse(const std::string& nom) {
    auto [it, inserted] = classes.emplace(nom, Classe(nom));
    return it->second;
}

std::vector<std::string> Ecole::getNomsClasses() const {
    std::vector<std::string> res;
    for (const auto& [nom, c] : classes) res.push_back(nom);
    return res;
}

void Ecole::ajouterEtudiant(const Etudiant& e) {
    if (trouverEtudiant(e.getMatricule()) != nullptr)
        throw AppError("Matricule deja utilise pour cette annee : " + e.getMatricule());
    getOuCreerClasse(e.getClasse()).ajouterEtudiant(e);
}

void Ecole::modifierEtudiant(const std::string& matricule, const std::string& nouveauNom, const std::string& nouveauPrenom, const std::string& nouvelleClasse) {
    Etudiant* e = trouverEtudiant(matricule);
    if (!e) throw EtudiantIntrouvable(matricule);

    std::string ancienneClasse = e->getClasse();
    e->setNom(nouveauNom);
    e->setPrenom(nouveauPrenom);

    if (ancienneClasse != nouvelleClasse) {
        auto itOld = classes.find(ancienneClasse);
        if (itOld != classes.end()) itOld->second.supprimerEtudiant(matricule);

        Etudiant copie = *e;
        copie.setClasse(nouvelleClasse);
        
        auto itNew = classes.find(nouvelleClasse);
        if (itNew != classes.end()) itNew->second.supprimerEtudiant(matricule);
        getOuCreerClasse(nouvelleClasse).ajouterEtudiant(copie);
    }
}

void Ecole::supprimerEtudiant(const std::string& matricule) {
    for (auto& [nomClasse, c] : classes) {
        if (c.supprimerEtudiant(matricule)) return;
    }
    throw EtudiantIntrouvable(matricule);
}

const Etudiant* Ecole::trouverEtudiant(const std::string& matricule) const {
    for (const auto& [nomClasse, c] : classes)
        for (const auto& e : c.getEtudiants())
            if (e.getMatricule() == matricule) return &e;
    return nullptr;
}

Etudiant* Ecole::trouverEtudiant(const std::string& matricule) {
    for (auto& [nomClasse, c] : classes)
        if (Etudiant* e = c.trouverEtudiant(matricule)) return e;
    return nullptr;
}

std::vector<Etudiant> Ecole::rechercherEtudiants(const std::string& terme) const {
    std::vector<Etudiant> res;
    std::string t = terme;
    std::transform(t.begin(), t.end(), t.begin(), ::tolower);
    for (const auto& [nomClasse, c] : classes) {
        for (const auto& e : c.getEtudiants()) {
            std::string mat = e.getMatricule(), nom = e.getNom(), prenom = e.getPrenom();
            std::transform(mat.begin(), mat.end(), mat.begin(), ::tolower);
            std::transform(nom.begin(), nom.end(), nom.begin(), ::tolower);
            std::transform(prenom.begin(), prenom.end(), prenom.begin(), ::tolower);
            if (mat.find(t) != std::string::npos ||
                nom.find(t) != std::string::npos ||
                prenom.find(t) != std::string::npos) {
                res.push_back(e);
            }
        }
    }
    return res;
}

void Ecole::saisirNote(const std::string& matricule, const std::string& matiere, double note) {
    if (matieres.find(matiere) == matieres.end()) throw MatiereIntrouvable(matiere);
    Etudiant* e = trouverEtudiant(matricule);
    if (!e) throw EtudiantIntrouvable(matricule);
    e->ajouterNote(matiere, note);
}

double Ecole::moyenneEtudiant(const std::string& matricule) const {
    const Etudiant* e = trouverEtudiant(matricule);
    if (!e) throw EtudiantIntrouvable(matricule);
    return e->moyenne(coefficientsPourClasse(e->getClasse()));
}

double Ecole::moyenneClasse(const std::string& nomClasse) const {
    auto it = classes.find(nomClasse);
    if (it == classes.end()) throw AppError("Classe introuvable : " + nomClasse);
    return it->second.moyenneClasse(coefficientsPourClasse(nomClasse));
}

std::vector<Etudiant> Ecole::classementClasse(const std::string& nomClasse) const {
    auto it = classes.find(nomClasse);
    if (it == classes.end()) throw AppError("Classe introuvable : " + nomClasse);
    return it->second.classement(coefficientsPourClasse(nomClasse));
}

void Ecole::passerAnneeSuivante() {
    static const std::map<std::string, std::string> tablePassage = {
        {"6eme", "5eme"}, {"5eme", "4eme"}, {"4eme", "3eme"}, {"3eme", "Seconde"},
        {"Seconde", "Premiere"}, {"Premiere", "Terminale"}, {"Terminale", "L1"},
        {"L1", "L2"}, {"L2", "L3"}, {"L3", "M1"}, {"M1", "M2"}, {"M2", "M2"}
    };

    sauvegarder();
    std::string nouvelleAnnee = incrementerAnnee(anneeScolaireActuelle);
    std::map<std::string, Classe> nouvellesClasses;

    for (auto& [nomClasse, c] : classes) {
        for (const auto& e : c.getEtudiants()) {
            double moy = e.moyenne(coefficientsPourClasse(nomClasse));
            std::string nouvClasse = nomClasse;
            auto itp = tablePassage.find(nomClasse);
            if (itp != tablePassage.end() && moy >= 10.0) {
                nouvClasse = itp->second;
            }
            Etudiant nouvEtu(e.getMatricule(), e.getNom(), e.getPrenom(), nouvClasse, nouvelleAnnee);
            auto [it, inserted] = nouvellesClasses.emplace(nouvClasse, Classe(nouvClasse));
            it->second.ajouterEtudiant(nouvEtu);
        }
    }

    classes = std::move(nouvellesClasses);
    anneeScolaireActuelle = nouvelleAnnee;
    anneesDisponibles.insert(nouvelleAnnee);

    sauvegarder();
    sauvegarderIndexAnnees();
}

void Ecole::sauvegarder() const {
    std::string fichier = fichierPourAnnee(anneeScolaireActuelle);
    std::string tmp = fichier + ".tmp";
    std::ofstream out(tmp);
    if (!out) throw FichierIntrouvable(tmp);

    out << std::fixed << std::setprecision(2);
    out << "ANNEE;" << anneeScolaireActuelle << "\n";

    for (const auto& [nom, m] : matieres) {
        out << "MATIERE;" << nom << "\n";
        for (const auto& [classe, coef] : m.getTousCoefficients()) {
            out << "COEF;" << nom << ";" << classe << ";" << coef << "\n";
        }
    }

    for (const auto& [nomClasse, c] : classes) {
        for (const auto& e : c.getEtudiants()) {
            out << "ETUDIANT;" << e.getMatricule() << ";" << e.getNom() << ";"
                << e.getPrenom() << ";" << e.getClasse() << ";" << e.getAnneeScolaire() << "\n";
        }
    }

    for (const auto& [nomClasse, c] : classes) {
        for (const auto& e : c.getEtudiants()) {
            for (const auto& [mat, note] : e.getNotes()) {
                out << "NOTE;" << e.getMatricule() << ";" << mat << ";" << note << "\n";
            }
        }
    }
    out.close();

    if (std::rename(tmp.c_str(), fichier.c_str()) != 0) {
        std::remove(fichier.c_str());
        std::rename(tmp.c_str(), fichier.c_str());
    }
}

void Ecole::charger() {
    chargerAnnee(anneeScolaireActuelle);
}

void Ecole::chargerAnnee(const std::string& annee) {
    std::string fichier = fichierPourAnnee(annee);
    std::ifstream in(fichier);
    if (!in) throw FichierIntrouvable(fichier);

    std::map<std::string, Matiere> tmpMatieres;
    std::map<std::string, Classe> tmpClasses;
    std::string tmpAnnee = annee;

    std::vector<std::tuple<std::string, std::string, double>> notesEnAttente;
    std::vector<std::tuple<std::string, std::string, double>> coefsEnAttente;

    std::string ligne;
    int numLigne = 0;
    while (std::getline(in, ligne)) {
        numLigne++;
        if (ligne.empty()) continue;
        try {
            std::istringstream ss(ligne);
            std::string type;
            std::getline(ss, type, ';');

            if (type == "ANNEE") {
                std::getline(ss, tmpAnnee);
            }
            else if (type == "MATIERE") {
                std::string nom; std::getline(ss, nom, ';');
                if (tmpMatieres.find(nom) == tmpMatieres.end())
                    tmpMatieres.emplace(nom, Matiere(nom));
            }
            else if (type == "COEF") {
                std::string nom, classe; double coef;
                std::getline(ss, nom, ';');
                std::getline(ss, classe, ';');
                ss >> coef;
                coefsEnAttente.emplace_back(nom, classe, coef);
            }
            else if (type == "ETUDIANT") {
                std::string mat, nom, prenom, classe, an;
                std::getline(ss, mat, ';');
                std::getline(ss, nom, ';');
                std::getline(ss, prenom, ';');
                std::getline(ss, classe, ';');
                std::getline(ss, an);
                Etudiant e(mat, nom, prenom, classe, an);
                auto [it, inserted] = tmpClasses.emplace(classe, Classe(classe));
                try {
                    it->second.ajouterEtudiant(e);
                } catch (const AppError& ex) {
                    std::cerr << "[charger] Ligne " << numLigne << " ignoree : " << ex.what() << "\n";
                }
            }
            else if (type == "NOTE") {
                std::string mat, matiere; double note;
                std::getline(ss, mat, ';');
                std::getline(ss, matiere, ';');
                ss >> note;
                notesEnAttente.emplace_back(mat, matiere, note);
            }
        } catch (const std::exception& ex) {
            std::cerr << "[charger] Erreur ligne " << numLigne << " : " << ex.what() << "\n";
        }
    }

    for (const auto& [nom, classe, coef] : coefsEnAttente) {
        auto it = tmpMatieres.find(nom);
        if (it != tmpMatieres.end()) {
            try { it->second.setCoefficient(classe, coef); }
            catch (const AppError& ex) { std::cerr << "[charger] Coef ignore : " << ex.what() << "\n"; }
        }
    }

    for (const auto& [mat, matiere, note] : notesEnAttente) {
        Etudiant* cible = nullptr;
        for (auto& [nomClasse, c] : tmpClasses) {
            if (Etudiant* e = c.trouverEtudiant(mat)) { cible = e; break; }
        }
        if (!cible) { std::cerr << "[charger] Note ignoree : etudiant " << mat << " introuvable\n"; continue; }
        if (tmpMatieres.find(matiere) == tmpMatieres.end()) { std::cerr << "[charger] Note ignoree : matiere " << matiere << " introuvable\n"; continue; }
        try { cible->ajouterNote(matiere, note); }
        catch (const AppError& ex) { std::cerr << "[charger] Note ignoree : " << ex.what() << "\n"; }
    }

    matieres = std::move(tmpMatieres);
    classes = std::move(tmpClasses);
    anneeScolaireActuelle = tmpAnnee;
    anneesDisponibles.insert(annee);
    sauvegarderIndexAnnees();
}
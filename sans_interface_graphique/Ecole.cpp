#include "Ecole.h"
#include "Exceptions.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>

// ---------- Constructeur ----------
Ecole::Ecole(const std::string& nomFichier) : nomFichier(nomFichier) {}

// ---------- Coefficients ----------
std::map<std::string, double> Ecole::coefficients() const {
    std::map<std::string, double> result;
    for (const auto& [nom, m] : matieres) {
        result[nom] = m.getCoefficient();
    }
    return result;
}

// ---------- Classes ----------
Classe& Ecole::getOuCreerClasse(const std::string& nom) {
    auto [it, inserted] = classes.emplace(nom, Classe(nom));
    (void)inserted;
    return it->second;
}

// ---------- Matières ----------
void Ecole::ajouterMatiere(const std::string& nom, double coefficient) {
    if (matieres.find(nom) != matieres.end())
        throw AppError("Matiere deja existante: " + nom);
    matieres.emplace(nom, Matiere(nom, coefficient));
}

const std::map<std::string, Matiere>& Ecole::getMatieres() const {
    return matieres;
}

// ---------- Étudiants ----------
void Ecole::ajouterEtudiant(const Etudiant& e) {
    if (trouverEtudiant(e.getMatricule()) != nullptr)
        throw AppError("Matricule deja utilise: " + e.getMatricule());
    Classe& c = getOuCreerClasse(e.getClasse());
    c.ajouterEtudiant(e);
}

void Ecole::supprimerEtudiant(const std::string& matricule) {
    for (auto& [nomClasse, c] : classes) {
        if (c.supprimerEtudiant(matricule)) return;
    }
    throw EtudiantIntrouvable(matricule);
}

const Etudiant* Ecole::trouverEtudiant(const std::string& matricule) const {
    for (const auto& [nomClasse, c] : classes) {
        for (const auto& e : c.getEtudiants()) {
            if (e.getMatricule() == matricule) return &e;
        }
    }
    return nullptr;
}

Etudiant* Ecole::trouverEtudiant(const std::string& matricule) {
    for (auto& [nomClasse, c] : classes) {
        if (Etudiant* e = c.trouverEtudiant(matricule)) return e;
    }
    return nullptr;
}

// ---------- Notes et calculs ----------
void Ecole::saisirNote(const std::string& matricule,
                       const std::string& matiere,
                       double note) {
    if (matieres.find(matiere) == matieres.end())
        throw MatiereIntrouvable(matiere);
    Etudiant* e = trouverEtudiant(matricule);
    if (!e) throw EtudiantIntrouvable(matricule);
    e->ajouterNote(matiere, note);
}

double Ecole::moyenneEtudiant(const std::string& matricule) const {
    const Etudiant* e = trouverEtudiant(matricule);
    if (!e) throw EtudiantIntrouvable(matricule);
    return e->moyenne(coefficients());
}

double Ecole::moyenneClasse(const std::string& nomClasse) const {
    auto it = classes.find(nomClasse);
    if (it == classes.end())
        throw AppError("Classe introuvable: " + nomClasse);
    return it->second.moyenneClasse(coefficients());
}

std::vector<Etudiant> Ecole::classementClasse(const std::string& nomClasse) const {
    auto it = classes.find(nomClasse);
    if (it == classes.end())
        throw AppError("Classe introuvable: " + nomClasse);
    return it->second.classement(coefficients());
}

// ---------- Persistance ----------
void Ecole::sauvegarder() const {
    std::ofstream out(nomFichier);
    if (!out) throw FichierIntrouvable(nomFichier);

    out << std::fixed << std::setprecision(2);

    // Matières
    for (const auto& [nom, m] : matieres) {
        out << "MATIERE;" << nom << ";" << m.getCoefficient() << "\n";
    }
    // Étudiants
    for (const auto& [nomClasse, c] : classes) {
        for (const auto& e : c.getEtudiants()) {
            out << "ETUDIANT;" << e.getMatricule() << ";"
                << e.getNom() << ";" << e.getPrenom() << ";"
                << e.getClasse() << "\n";
        }
    }
    // Notes
    for (const auto& [nomClasse, c] : classes) {
        for (const auto& e : c.getEtudiants()) {
            for (const auto& [mat, note] : e.getNotes()) {
                out << "NOTE;" << e.getMatricule() << ";"
                    << mat << ";" << note << "\n";
            }
        }
    }
    out.close();
}

void Ecole::charger() {
    std::ifstream in(nomFichier);
    if (!in) throw FichierIntrouvable(nomFichier);

    matieres.clear();
    classes.clear();

    // Pour gérer les notes après les étudiants (ordre du fichier)
    std::vector<std::tuple<std::string, std::string, double>> notesEnAttente;

    std::string ligne;
    while (std::getline(in, ligne)) {
        if (ligne.empty()) continue;
        std::istringstream ss(ligne);
        std::string type;
        std::getline(ss, type, ';');

        if (type == "MATIERE") {
            std::string nom; double coef;
            std::getline(ss, nom, ';');
            ss >> coef;
            matieres.emplace(nom, Matiere(nom, coef));
        }
        else if (type == "ETUDIANT") {
            std::string mat, nom, prenom, classe;
            std::getline(ss, mat, ';');
            std::getline(ss, nom, ';');
            std::getline(ss, prenom, ';');
            std::getline(ss, classe);
            ajouterEtudiant(Etudiant(mat, nom, prenom, classe));
        }
        else if (type == "NOTE") {
            std::string mat, matiere; double note;
            std::getline(ss, mat, ';');
            std::getline(ss, matiere, ';');
            ss >> note;
            notesEnAttente.emplace_back(mat, matiere, note);
        }
    }

    // Appliquer les notes
    for (const auto& [mat, matiere, note] : notesEnAttente) {
        if (Etudiant* e = trouverEtudiant(mat); e && matieres.count(matiere)) {
            e->ajouterNote(matiere, note);
        }
    }
}

// ---------- Menu ----------
void Ecole::menu() {
    int choix = -1;
    while (choix != 0) {
        std::cout << "\n===== GESTION SCOLARITE =====\n"
                  << "1. Ajouter un etudiant\n"
                  << "2. Supprimer un etudiant\n"
                  << "3. Ajouter une matiere\n"
                  << "4. Saisir une note\n"
                  << "5. Moyenne d'un etudiant\n"
                  << "6. Moyenne d'une classe\n"
                  << "7. Classement d'une classe\n"
                  << "8. Sauvegarder\n"
                  << "9. Afficher bulletin (bonus)\n"
                  << "0. Quitter\n"
                  << "Choix : ";
        std::cin >> choix;

        try {
            if (choix == 1) {
                std::string mat, nom, prenom, classe;
                std::cout << "Matricule: "; std::cin >> mat;
                std::cout << "Nom: ";       std::cin >> nom;
                std::cout << "Prenom: ";    std::cin >> prenom;
                std::cout << "Classe: ";    std::cin >> classe;
                ajouterEtudiant(Etudiant(mat, nom, prenom, classe));
                std::cout << "OK.\n";
            }
            else if (choix == 2) {
                std::string mat;
                std::cout << "Matricule: "; std::cin >> mat;
                supprimerEtudiant(mat);
                std::cout << "OK.\n";
            }
            else if (choix == 3) {
                std::string nom; double coef;
                std::cout << "Nom matiere: "; std::cin >> nom;
                std::cout << "Coefficient: "; std::cin >> coef;
                ajouterMatiere(nom, coef);
                std::cout << "OK.\n";
            }
            else if (choix == 4) {
                std::string mat, matiere; double note;
                std::cout << "Matricule: "; std::cin >> mat;
                std::cout << "Matiere: ";   std::cin >> matiere;
                std::cout << "Note [0-20]: "; std::cin >> note;
                saisirNote(mat, matiere, note);
                std::cout << "OK.\n";
            }
            else if (choix == 5) {
                std::string mat;
                std::cout << "Matricule: "; std::cin >> mat;
                std::cout << "Moyenne = "
                          << std::fixed << std::setprecision(2)
                          << moyenneEtudiant(mat) << "\n";
            }
            else if (choix == 6) {
                std::string c;
                std::cout << "Classe: "; std::cin >> c;
                std::cout << "Moyenne classe = "
                          << std::fixed << std::setprecision(2)
                          << moyenneClasse(c) << "\n";
            }
            else if (choix == 7) {
                std::string c;
                std::cout << "Classe: "; std::cin >> c;
                auto vec = classementClasse(c);
                std::cout << "--- Classement " << c << " ---\n";
                int rang = 1;
                for (const auto& e : vec) {
                    std::cout << rang++ << ". " << e.getMatricule()
                              << " " << e.getNom() << " " << e.getPrenom()
                              << " -> " << std::fixed << std::setprecision(2)
                              << e.moyenne(coefficients()) << "\n";
                }
            }
            else if (choix == 8) {
                sauvegarder();
                std::cout << "Sauvegarde OK.\n";
            }
            else if (choix == 9) {
                std::string mat;
                std::cout << "Matricule: "; std::cin >> mat;
                const Etudiant* e = trouverEtudiant(mat);
                if (!e) throw EtudiantIntrouvable(mat);
                std::cout << "--- Bulletin " << e->getNom() << " "
                          << e->getPrenom() << " ---\n";
                for (const auto& [m, n] : e->getNotes())
                    std::cout << "  " << m << " : " << n << "\n";
                std::cout << "  Moyenne : " << std::fixed
                          << std::setprecision(2)
                          << e->moyenne(coefficients()) << "\n";
            }
            else if (choix == 0) {
                std::cout << "Sauvegarder avant de quitter ? (o/n) : ";
                char c; std::cin >> c;
                if (c == 'o' || c == 'O') sauvegarder();
            }
            else {
                std::cout << "Choix invalide.\n";
            }
        }
        catch (const AppError& e) {
            std::cout << "ERREUR : " << e.what() << "\n";
        }
        catch (const std::exception& e) {
            std::cout << "ERREUR inattendue : " << e.what() << "\n";
        }
    }
}
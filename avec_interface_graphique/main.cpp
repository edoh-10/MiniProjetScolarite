#include "Ecole.h"
#include "Exceptions.h"
#include <iostream>
#include <limits>

static void viderCin() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int demanderChoix() {
    int c;
    if (!(std::cin >> c)) { std::cin.clear(); viderCin(); return -1; }
    viderCin();
    return c;
}

int main() {
    Ecole ecole("./");
    try { 
        ecole.charger(); 
        std::cout << "Donnees rechargees depuis le dossier courant.\n"; 
    }
    catch (const FichierIntrouvable&) { 
        std::cout << "Aucune donnee existante, demarrage a vide.\n"; 
    }

    while (true) {
        std::cout << "\n===== MENU PRINCIPAL =====\n"
                  << "1. Ajouter une matiere\n"
                  << "2. Ajouter un etudiant\n"
                  << "3. Saisir une note\n"
                  << "4. Afficher la moyenne d'un etudiant\n"
                  << "5. Afficher le classement d'une classe\n"
                  << "6. Definir le coefficient d'une matiere pour une classe\n"
                  << "7. Passer a l'annee suivante\n"
                  << "8. Sauvegarder\n"
                  << "9. Changer d'annee (consulter l'historique)\n"
                  << "0. Quitter\n"
                  << "Choix : ";
        
        int c = demanderChoix();
        try {
            if (c == 0) {
                break;
            }
            else if (c == 1) {
                std::string nom;
                std::cout << "Nom de la matiere : "; 
                std::getline(std::cin, nom);
                ecole.ajouterMatiere(nom);
                std::cout << "Matiere ajoutee avec succes.\n";
            }
            else if (c == 2) {
                std::string mat, nom, prenom, classe;
                std::cout << "Matricule : "; std::getline(std::cin, mat);
                std::cout << "Nom : "; std::getline(std::cin, nom);
                std::cout << "Prenom : "; std::getline(std::cin, prenom);
                std::cout << "Classe (ex: L1, 6eme) : "; std::getline(std::cin, classe);
                ecole.ajouterEtudiant(Etudiant(mat, nom, prenom, classe, ecole.getAnneeScolaire()));
                std::cout << "Etudiant ajoute.\n";
            }
            else if (c == 3) {
                std::string mat, matiere; double note;
                std::cout << "Matricule : "; std::getline(std::cin, mat);
                std::cout << "Matiere : "; std::getline(std::cin, matiere);
                std::cout << "Note /20 : "; std::cin >> note; viderCin();
                ecole.saisirNote(mat, matiere, note);
                std::cout << "Note enregistree.\n";
            }
            else if (c == 4) {
                std::string mat;
                std::cout << "Matricule : "; std::getline(std::cin, mat);
                std::cout << "Moyenne : " << ecole.moyenneEtudiant(mat) << " / 20\n";
            }
            else if (c == 5) {
                std::string classe;
                std::cout << "Classe : "; std::getline(std::cin, classe);
                auto classement = ecole.classementClasse(classe);
                if (classement.empty()) {
                    std::cout << "Aucun etudiant dans cette classe.\n";
                } else {
                    for (size_t i = 0; i < classement.size(); ++i) {
                        std::cout << i + 1 << ". " << classement[i].getMatricule()
                                  << " - " << classement[i].getNom() << " " << classement[i].getPrenom()
                                  << " (Moyenne: " << ecole.moyenneEtudiant(classement[i].getMatricule()) << ")\n";
                    }
                }
            }
            else if (c == 6) {
                std::string mat, classe; double coef;
                std::cout << "Nom de la matiere : "; std::getline(std::cin, mat);
                std::cout << "Classe : "; std::getline(std::cin, classe);
                std::cout << "Coefficient : "; std::cin >> coef; viderCin();
                ecole.setCoefficient(mat, classe, coef);
                std::cout << "Coefficient mis a jour.\n";
            }
            else if (c == 7) {
                ecole.passerAnneeSuivante();
                std::cout << "Passage a l'annee " << ecole.getAnneeScolaire() << " effectue.\n";
            }
            else if (c == 8) {
                ecole.sauvegarder();
                std::cout << "Donnees sauvegardees.\n";
            }
            else if (c == 9) {
                auto annees = ecole.getAnneesDisponibles();
                std::cout << "Annees disponibles :\n";
                for (const auto& a : annees) std::cout << "- " << a << "\n";
                std::string a;
                std::cout << "Annee a charger : "; std::getline(std::cin, a);
                ecole.chargerAnnee(a);
                std::cout << "Annee " << a << " chargee.\n";
            }
            else {
                std::cout << "Choix invalide.\n";
            }
        } catch (const std::exception& ex) {
            std::cerr << "Erreur : " << ex.what() << "\n";
        }
    }
    
    std::cout << "Au revoir !\n";
    return 0;
}
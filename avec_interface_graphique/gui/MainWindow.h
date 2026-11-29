#pragma once

#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QTabWidget>

#include "Ecole.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void onAjouterEtudiant();
    void onModifierEtudiant();
    void onSupprimerEtudiant();
    void onAjouterMatiere();
    void onSetCoefficient();
    void onSaisirNote();
    void onAfficherBulletin();
    void onSauvegarder();
    void onChangerClasse(int index);
    void onRechercherEtudiant();
    void onPasserAnnee();
    void onChangerAnnee(int index);
    void onRechargerAnnee();

private:
    Ecole ecole;

    // Vue d'ensemble
    QComboBox* comboClasses;
    QTableWidget* tableEtudiants;
    QLabel* labelMoyenneClasse;
    
    // Gestion Étudiant
    QLineEdit* champMatricule;
    QLineEdit* champNom;
    QLineEdit* champPrenom;
    QComboBox* comboClasseEtudiant;

    // Gestion Matières
    QLineEdit* champNouvelleMatiere;
    
    // Gestion Coefficients 
    QComboBox* comboMatieresCoef;
    QComboBox* comboClassesCoef;
    QLineEdit* champCoefMatiere;
    
    // Gestion Notes
    QComboBox* comboMatieresNote;
    QLineEdit* champNoteMatricule;
    QLineEdit* champValeurNote;

    QLineEdit* champRecherche;

    // Gestion Années
    QLabel* labelAnneeActuelle;
    QComboBox* comboAnnees;

    QLabel* labelMessage;

    static constexpr const char* CLASSES_DISPONIBLES[] = {
        "6eme", "5eme", "4eme", "3eme",
        "Seconde", "Premiere", "Terminale",
        "L1", "L2", "L3", "M1", "M2"
    };
    static constexpr int NB_CLASSES = 12;

    void afficherMessage(const QString& msg, bool estErreur = false);
    void rafraichirClasses();
    void rafraichirTableau();
    void rafraichirComboMatieres();
    void rafraichirComboAnnees();
    void viderChampsEtudiant();
    void afficherBulletin(const Etudiant& e);
};
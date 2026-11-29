#include "MainWindow.h"
#include "../Exceptions.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QMessageBox>
#include <QDialog>
#include <QStatusBar>
#include <QCloseEvent>
#include <QDateTime>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle("Gestion Scolaire - Annee " + QString::fromStdString(ecole.getAnneeScolaire()));
    resize(1250, 820);

    setStyleSheet(R"(
        QMainWindow { background-color: #f0f2f5; }
        QTabWidget::pane { border: 1px solid #ccd0d5; background: white; border-radius: 6px; }
        QTabBar::tab { background: #e4e6eb; padding: 10px 20px; font-weight: bold; color: #606770; border-top-left-radius: 6px; border-top-right-radius: 6px; margin-right: 2px; }
        QTabBar::tab:selected { background: white; color: #1877f2; }
        QGroupBox { font-weight: bold; border: 1px solid #ccd0d5; border-radius: 6px; margin-top: 15px; background: white; padding-top: 15px; }
        QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; color: #1c1e21; }
        QLineEdit, QComboBox { padding: 8px; border: 1px solid #ccd0d5; border-radius: 4px; background: #ffffff; font-size: 14px; }
        QLineEdit:focus, QComboBox:focus { border: 2px solid #1877f2; }
        QPushButton { background-color: #1877f2; color: white; border: none; border-radius: 5px; padding: 10px; font-weight: bold; font-size: 14px; }
        QPushButton:hover { background-color: #166fe5; }
        QPushButton:pressed { background-color: #1152b3; }
        QPushButton:disabled { background-color: #b0c4de; }
        QTableWidget { background: white; border: 1px solid #ccd0d5; border-radius: 6px; gridline-color: #e4e6eb; font-size: 14px; }
        QHeaderView::section { background-color: #1877f2; color: white; padding: 8px; border: none; font-weight: bold; }
        QLabel { font-size: 14px; color: #1c1e21; }
    )");

    try { ecole.charger(); } catch (const FichierIntrouvable&) {}

    auto* onglets = new QTabWidget(this);
    setCentralWidget(onglets);

    // ============ ONGLET 1 : CLASSEMENT ============
    auto* ongletVue = new QWidget();
    auto* layoutVue = new QVBoxLayout(ongletVue);
    layoutVue->setContentsMargins(20, 20, 20, 20);
    layoutVue->setSpacing(15);

    auto* topBar = new QHBoxLayout();
    auto* lblClasse = new QLabel("Classe :");
    lblClasse->setStyleSheet("font-weight: bold; font-size: 16px;");
    comboClasses = new QComboBox();
    comboClasses->setMinimumWidth(200);

    labelMoyenneClasse = new QLabel("Moyenne de la classe : --");
    labelMoyenneClasse->setStyleSheet("font-size: 16px; font-weight: bold; color: #00b894;");

    auto* btnSauvegarder = new QPushButton("💾 Sauvegarder");
    btnSauvegarder->setStyleSheet("background-color: #00b894;");

    topBar->addWidget(lblClasse);
    topBar->addWidget(comboClasses);
    topBar->addStretch();
    topBar->addWidget(labelMoyenneClasse);
    topBar->addStretch();
    topBar->addWidget(btnSauvegarder);
    layoutVue->addLayout(topBar);

    tableEtudiants = new QTableWidget();
    tableEtudiants->setColumnCount(5);
    tableEtudiants->setHorizontalHeaderLabels({"Matricule", "Nom", "Prenom", "Moyenne", "Rang"});
    tableEtudiants->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableEtudiants->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableEtudiants->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableEtudiants->verticalHeader()->setVisible(false);
    layoutVue->addWidget(tableEtudiants);

    auto* layoutBtnBulletin = new QHBoxLayout();
    auto* btnBulletin = new QPushButton("📄 Afficher le Bulletin Scolaire");
    btnBulletin->setMinimumHeight(45);
    layoutBtnBulletin->addStretch();
    layoutBtnBulletin->addWidget(btnBulletin);
    layoutBtnBulletin->addStretch();
    layoutVue->addLayout(layoutBtnBulletin);

    onglets->addTab(ongletVue, "🏆 Classement & Moyennes");

    // ============ ONGLET 2 : GESTION ============
    auto* ongletGestion = new QWidget();
    auto* layoutGestion = new QHBoxLayout(ongletGestion);
    layoutGestion->setContentsMargins(20, 20, 20, 20);
    layoutGestion->setSpacing(20);

    // --- Colonne 1 : Étudiants ---
    auto* colEtudiant = new QVBoxLayout();
    auto* groupEtudiant = new QGroupBox("Gérer un étudiant");
    auto* formEtudiant = new QFormLayout(groupEtudiant);
    champMatricule = new QLineEdit(); champMatricule->setPlaceholderText("Ex: E001");
    champNom = new QLineEdit(); champNom->setPlaceholderText("Ex: Dupont");
    champPrenom = new QLineEdit(); champPrenom->setPlaceholderText("Ex: Jean");
    comboClasseEtudiant = new QComboBox();
    for (int i = 0; i < NB_CLASSES; ++i) comboClasseEtudiant->addItem(CLASSES_DISPONIBLES[i]);

    formEtudiant->addRow("Matricule:", champMatricule);
    formEtudiant->addRow("Nom:", champNom);
    formEtudiant->addRow("Prenom:", champPrenom);
    formEtudiant->addRow("Classe:", comboClasseEtudiant);

    auto* layoutBtnsEtudiant = new QHBoxLayout();
    auto* btnAddEtu = new QPushButton("Ajouter");
    auto* btnModEtu = new QPushButton("Modifier");
    auto* btnDelEtu = new QPushButton("Supprimer");
    btnDelEtu->setStyleSheet("background-color: #e74c3c;");
    layoutBtnsEtudiant->addWidget(btnAddEtu);
    layoutBtnsEtudiant->addWidget(btnModEtu);
    layoutBtnsEtudiant->addWidget(btnDelEtu);
    formEtudiant->addRow(layoutBtnsEtudiant);
    colEtudiant->addWidget(groupEtudiant);

    auto* groupRecherche = new QGroupBox("Rechercher (matricule, nom ou prenom)");
    auto* formRecherche = new QHBoxLayout(groupRecherche);
    champRecherche = new QLineEdit();
    auto* btnRecherche = new QPushButton("🔍 Chercher");
    formRecherche->addWidget(champRecherche);
    formRecherche->addWidget(btnRecherche);
    colEtudiant->addWidget(groupRecherche);
    colEtudiant->addStretch();

    // --- Colonne 2 : Matières, Coefficients, Notes ---
    auto* colMatiere = new QVBoxLayout();

    // Formulaire 1 : Ajouter une matière (sans coef)
    auto* groupMatiere = new QGroupBox("Ajouter une matiere");
    auto* formMatiere = new QFormLayout(groupMatiere);
    champNouvelleMatiere = new QLineEdit(); champNouvelleMatiere->setPlaceholderText("Ex: Mathematiques");
    formMatiere->addRow("Nom:", champNouvelleMatiere);
    auto* btnAddMat = new QPushButton("Ajouter la matiere");
    formMatiere->addRow(btnAddMat);
    colMatiere->addWidget(groupMatiere);

    // Formulaire 2 : Définir le coefficient PAR CLASSE
    auto* groupCoef = new QGroupBox("Modifier le coefficient d'une matiere");
    auto* formCoef = new QFormLayout(groupCoef);
    comboMatieresCoef = new QComboBox(); // Matière
    comboClassesCoef = new QComboBox();  // Classe (AJOUTÉ)
    for (int i = 0; i < NB_CLASSES; ++i) comboClassesCoef->addItem(CLASSES_DISPONIBLES[i]);
    
    champCoefMatiere = new QLineEdit(); champCoefMatiere->setPlaceholderText("Ex: 3");
    
    formCoef->addRow("Matiere:", comboMatieresCoef);
    formCoef->addRow("Classe:", comboClassesCoef); // AJOUTÉ
    formCoef->addRow("Nouveau coefficient:", champCoefMatiere);
    auto* btnSetCoef = new QPushButton("Appliquer");
    formCoef->addRow(btnSetCoef);
    colMatiere->addWidget(groupCoef);

    // Formulaire 3 : Notes
    auto* groupNote = new QGroupBox("Saisir une note");
    auto* formNote = new QFormLayout(groupNote);
    champNoteMatricule = new QLineEdit(); champNoteMatricule->setPlaceholderText("Matricule");
    comboMatieresNote = new QComboBox();
    champValeurNote = new QLineEdit(); champValeurNote->setPlaceholderText("Note /20");
    formNote->addRow("Matricule:", champNoteMatricule);
    formNote->addRow("Matiere:", comboMatieresNote);
    formNote->addRow("Note:", champValeurNote);
    auto* btnAddNote = new QPushButton("Enregistrer la note");
    formNote->addRow(btnAddNote);
    colMatiere->addWidget(groupNote);
    colMatiere->addStretch();

    layoutGestion->addLayout(colEtudiant, 1);
    layoutGestion->addLayout(colMatiere, 1);
    onglets->addTab(ongletGestion, "⚙️ Actions & Gestion");

    // ============ ONGLET 3 : ANNÉE SCOLAIRE ============
    auto* ongletAnnee = new QWidget();
    auto* layoutAnnee = new QVBoxLayout(ongletAnnee);
    layoutAnnee->setContentsMargins(50, 50, 50, 50);
    layoutAnnee->setSpacing(20);

    auto* groupAnneeActuelle = new QGroupBox("Annee en cours");
    auto* formAnneeActuelle = new QFormLayout(groupAnneeActuelle);
    labelAnneeActuelle = new QLabel("Annee Actuelle : " + QString::fromStdString(ecole.getAnneeScolaire()));
    labelAnneeActuelle->setStyleSheet("font-size: 18px; font-weight: bold; color: #1877f2;");
    auto* infoPassage = new QLabel("Le passage verifie la moyenne. Si >= 10, passage en classe superieure.");
    infoPassage->setWordWrap(true);
    auto* btnPasserAnnee = new QPushButton("🚀 Cloturer l'annee et passer a la suivante");
    btnPasserAnnee->setMinimumHeight(50);
    btnPasserAnnee->setStyleSheet("background-color: #e67e22; font-size: 16px;");
    formAnneeActuelle->addRow(labelAnneeActuelle);
    formAnneeActuelle->addRow(infoPassage);
    formAnneeActuelle->addRow(btnPasserAnnee);
    layoutAnnee->addWidget(groupAnneeActuelle);

    auto* groupHistorique = new QGroupBox("Historique des annees");
    auto* formHistorique = new QFormLayout(groupHistorique);
    comboAnnees = new QComboBox();
    auto* btnRecharger = new QPushButton("📂 Charger cette annee");
    btnRecharger->setStyleSheet("background-color: #8e44ad;");
    formHistorique->addRow("Annee a consulter:", comboAnnees);
    formHistorique->addRow(btnRecharger);
    layoutAnnee->addWidget(groupHistorique);
    layoutAnnee->addStretch();
    onglets->addTab(ongletAnnee, "📅 Annee Scolaire");

    labelMessage = new QLabel("");
    labelMessage->setAlignment(Qt::AlignCenter);
    labelMessage->setStyleSheet("font-weight: bold; padding: 5px; font-size: 14px;");
    statusBar()->addWidget(labelMessage);

    connect(comboClasses, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onChangerClasse);
    connect(btnSauvegarder, &QPushButton::clicked, this, &MainWindow::onSauvegarder);
    connect(btnBulletin, &QPushButton::clicked, this, &MainWindow::onAfficherBulletin);
    connect(btnAddEtu, &QPushButton::clicked, this, &MainWindow::onAjouterEtudiant);
    connect(btnModEtu, &QPushButton::clicked, this, &MainWindow::onModifierEtudiant);
    connect(btnDelEtu, &QPushButton::clicked, this, &MainWindow::onSupprimerEtudiant);
    connect(btnRecherche, &QPushButton::clicked, this, &MainWindow::onRechercherEtudiant);
    connect(btnAddMat, &QPushButton::clicked, this, &MainWindow::onAjouterMatiere);
    connect(btnSetCoef, &QPushButton::clicked, this, &MainWindow::onSetCoefficient);
    connect(btnAddNote, &QPushButton::clicked, this, &MainWindow::onSaisirNote);
    connect(btnPasserAnnee, &QPushButton::clicked, this, &MainWindow::onPasserAnnee);
    connect(btnRecharger, &QPushButton::clicked, this, &MainWindow::onRechargerAnnee);
    connect(comboAnnees, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onChangerAnnee);

    rafraichirComboMatieres();
    rafraichirClasses();
    rafraichirComboAnnees();
}

void MainWindow::afficherMessage(const QString& msg, bool estErreur) {
    labelMessage->setText(msg);
    labelMessage->setStyleSheet(estErreur ? "color: #e74c3c; font-weight: bold;" : "color: #00b894; font-weight: bold;");
}

void MainWindow::rafraichirComboMatieres() {
    comboMatieresCoef->clear();
    comboMatieresNote->clear();
    for (const auto& [nom, m] : ecole.getMatieres()) {
        comboMatieresCoef->addItem(QString::fromStdString(nom));
        comboMatieresNote->addItem(QString::fromStdString(nom));
    }
}

void MainWindow::rafraichirComboAnnees() {
    comboAnnees->blockSignals(true);
    comboAnnees->clear();
    for (const auto& a : ecole.getAnneesDisponibles()) comboAnnees->addItem(QString::fromStdString(a));
    int idx = comboAnnees->findText(QString::fromStdString(ecole.getAnneeScolaire()));
    if (idx >= 0) comboAnnees->setCurrentIndex(idx);
    comboAnnees->blockSignals(false);
}

void MainWindow::rafraichirClasses() {
    comboClasses->blockSignals(true);
    comboClasses->clear();
    for (const auto& c : ecole.getNomsClasses()) comboClasses->addItem(QString::fromStdString(c));
    comboClasses->blockSignals(false);
    onChangerClasse(comboClasses->currentIndex());
}

void MainWindow::onChangerClasse(int) {
    rafraichirTableau();
}

void MainWindow::rafraichirTableau() {
    tableEtudiants->setRowCount(0);
    std::string nomClasse = comboClasses->currentText().toStdString();
    if (nomClasse.empty()) { labelMoyenneClasse->setText("Moyenne de la classe : --"); return; }
    
    try {
        auto vec = ecole.classementClasse(nomClasse);
        double moyClasse = ecole.moyenneClasse(nomClasse);
        labelMoyenneClasse->setText(QString("Moyenne de la classe : %1 / 20").arg(moyClasse, 0, 'f', 2));

        int rang = 1;
        for (const auto& e : vec) {
            int row = tableEtudiants->rowCount();
            tableEtudiants->insertRow(row);
            tableEtudiants->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(e.getMatricule())));
            tableEtudiants->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(e.getNom())));
            tableEtudiants->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(e.getPrenom())));

            double moy = ecole.moyenneEtudiant(e.getMatricule());
            auto* itemMoy = new QTableWidgetItem(QString::number(moy, 'f', 2));
            itemMoy->setTextAlignment(Qt::AlignCenter);
            itemMoy->setForeground(QBrush(QColor(moy >= 10 ? "#00b894" : "#e74c3c")));
            tableEtudiants->setItem(row, 3, itemMoy);

            QString rangStr = (rang == 1) ? "1er" : QString::number(rang) + "eme";
            auto* itemRang = new QTableWidgetItem(rangStr);
            itemRang->setTextAlignment(Qt::AlignCenter);
            itemRang->setForeground(QBrush(QColor("#1877f2")));
            tableEtudiants->setItem(row, 4, itemRang);
            rang++;
        }
    } catch (...) {
        labelMoyenneClasse->setText("Moyenne de la classe : --");
    }
}

void MainWindow::viderChampsEtudiant() {
    champMatricule->clear(); champNom->clear(); champPrenom->clear(); champRecherche->clear();
}

void MainWindow::onAjouterEtudiant() {
    try {
        if (champMatricule->text().isEmpty() || champNom->text().isEmpty()) throw AppError("Matricule et Nom obligatoires.");
        std::string classe = comboClasseEtudiant->currentText().toStdString();
        Etudiant e(champMatricule->text().toStdString(), champNom->text().toStdString(), champPrenom->text().toStdString(), classe, ecole.getAnneeScolaire());
        ecole.ajouterEtudiant(e);
        ecole.sauvegarder();
        afficherMessage("Etudiant ajoute avec succes.");
        viderChampsEtudiant();
        rafraichirClasses();
    } catch (const std::exception& ex) { afficherMessage(ex.what(), true); }
}

void MainWindow::onModifierEtudiant() {
    try {
        if (champMatricule->text().isEmpty()) throw AppError("Entrez un matricule.");
        ecole.modifierEtudiant(champMatricule->text().toStdString(), champNom->text().toStdString(), champPrenom->text().toStdString(), comboClasseEtudiant->currentText().toStdString());
        ecole.sauvegarder();
        afficherMessage("Etudiant modifie.");
        viderChampsEtudiant();
        rafraichirClasses();
    } catch (const std::exception& ex) { afficherMessage(ex.what(), true); }
}

void MainWindow::onSupprimerEtudiant() {
    try {
        if (champMatricule->text().isEmpty()) throw AppError("Entrez un matricule.");
        std::string mat = champMatricule->text().toStdString();
        auto reply = QMessageBox::question(this, "Confirmation", QString("Supprimer l'etudiant %1 ?").arg(QString::fromStdString(mat)), QMessageBox::Yes | QMessageBox::No);
        if (reply != QMessageBox::Yes) return;
        ecole.supprimerEtudiant(mat);
        ecole.sauvegarder();
        afficherMessage("Etudiant supprime.");
        viderChampsEtudiant();
        rafraichirClasses();
    } catch (const std::exception& ex) { afficherMessage(ex.what(), true); }
}

void MainWindow::onRechercherEtudiant() {
    std::string terme = champRecherche->text().toStdString();
    if (terme.empty()) { afficherMessage("Entrez un terme de recherche.", true); return; }
    auto results = ecole.rechercherEtudiants(terme);
    if (results.empty()) { afficherMessage("Aucun etudiant trouve.", true); return; }
    if (results.size() == 1) {
        const auto& e = results[0];
        champMatricule->setText(QString::fromStdString(e.getMatricule()));
        champNom->setText(QString::fromStdString(e.getNom()));
        champPrenom->setText(QString::fromStdString(e.getPrenom()));
        int idx = comboClasseEtudiant->findText(QString::fromStdString(e.getClasse()));
        if (idx >= 0) comboClasseEtudiant->setCurrentIndex(idx);
        afficherMessage("Etudiant trouve.");
    } else {
        QString liste;
        for (const auto& e : results) liste += QString::fromStdString(e.getMatricule() + " - " + e.getNom() + " " + e.getPrenom() + " (" + e.getClasse() + ")") + "\n";
        QMessageBox::information(this, "Plusieurs resultats", liste);
    }
}

void MainWindow::onAjouterMatiere() {
    try {
        std::string nom = champNouvelleMatiere->text().toStdString();
        if (nom.empty()) throw AppError("Nom de matiere vide.");
        ecole.ajouterMatiere(nom); // Ajout simple
        ecole.sauvegarder();
        afficherMessage("Matiere ajoutee.");
        champNouvelleMatiere->clear();
        rafraichirComboMatieres();
        rafraichirTableau();
    } catch (const std::exception& ex) { afficherMessage(ex.what(), true); }
}

void MainWindow::onSetCoefficient() {
    try {
        std::string mat = comboMatieresCoef->currentText().toStdString();
        std::string classe = comboClassesCoef->currentText().toStdString();
        if (mat.empty()) throw AppError("Selectionnez une matiere.");
        
        bool ok;
        double coef = champCoefMatiere->text().toDouble(&ok);
        if (!ok) throw AppError("Coefficient invalide.");

        ecole.setCoefficient(mat, classe, coef);
        ecole.sauvegarder();
        afficherMessage("Coefficient mis a jour pour la classe " + QString::fromStdString(classe));
        champCoefMatiere->clear();
        rafraichirTableau();
    } catch (const std::exception& ex) { afficherMessage(ex.what(), true); }
}

void MainWindow::onSaisirNote() {
    try {
        std::string mat = champNoteMatricule->text().toStdString();
        std::string matiere = comboMatieresNote->currentText().toStdString();
        bool ok;
        double note = champValeurNote->text().toDouble(&ok);
        if (!ok) throw AppError("Note invalide.");
        ecole.saisirNote(mat, matiere, note);
        ecole.sauvegarder();
        afficherMessage("Note enregistree.");
        champValeurNote->clear();
        rafraichirTableau();
    } catch (const std::exception& ex) { afficherMessage(ex.what(), true); }
}

void MainWindow::onAfficherBulletin() {
    int row = tableEtudiants->currentRow();
    if (row < 0) { afficherMessage("Selectionnez un etudiant.", true); return; }
    std::string mat = tableEtudiants->item(row, 0)->text().toStdString();
    const Etudiant* e = ecole.trouverEtudiant(mat);
    if (e) afficherBulletin(*e);
}

void MainWindow::afficherBulletin(const Etudiant& etu) {
    QDialog dialog(this);
    dialog.setWindowTitle("Bulletin Scolaire");
    dialog.resize(720, 820);
    dialog.setStyleSheet(R"(
        QDialog { background: #ffffff; }
        QLabel#header { color: #1877f2; font-size: 22px; font-weight: bold; }
        QLabel#subheader { color: #606770; font-size: 14px; }
        QGroupBox { font-weight: bold; border: 1px solid #ccd0d5; border-radius: 6px; margin-top: 15px; padding-top: 15px; }
        QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; }
        QPushButton { background: #1877f2; color: white; border: none; border-radius: 5px; padding: 10px; font-weight: bold; }
        QPushButton:hover { background: #166fe5; }
        QTableWidget { border: 1px solid #ccd0d5; border-radius: 4px; font-size: 14px; }
        QHeaderView::section { background: #1877f2; color: white; padding: 6px; border: none; font-weight: bold; }
    )");

    auto* layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(30, 25, 30, 25);

    auto* header = new QLabel("ETABLISSEMENT SCOLAIRE");
    header->setObjectName("header");
    header->setAlignment(Qt::AlignCenter);
    layout->addWidget(header);

    auto* sub = new QLabel("BULLETIN DE NOTES");
    sub->setObjectName("subheader");
    sub->setAlignment(Qt::AlignCenter);
    layout->addWidget(sub);

    auto* idGroup = new QGroupBox("Identite de l'etudiant");
    auto* idForm = new QFormLayout(idGroup);
    idForm->addRow("Matricule :", new QLabel(QString::fromStdString(etu.getMatricule())));
    idForm->addRow("Nom & Prenom :", new QLabel(QString::fromStdString(etu.getNom() + " " + etu.getPrenom())));
    idForm->addRow("Classe :", new QLabel(QString::fromStdString(etu.getClasse())));
    idForm->addRow("Annee scolaire :", new QLabel(QString::fromStdString(etu.getAnneeScolaire())));
    layout->addWidget(idGroup);

    auto* table = new QTableWidget();
    table->setColumnCount(3);
    table->setHorizontalHeaderLabels({"Matiere", "Note / 20", "Coefficient"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->verticalHeader()->setVisible(false);
    table->setAlternatingRowColors(true);

    auto coefs = ecole.coefficientsPourClasse(etu.getClasse());
    for (const auto& [matiere, note] : etu.getNotes()) {
        int r = table->rowCount();
        table->insertRow(r);
        table->setItem(r, 0, new QTableWidgetItem(QString::fromStdString(matiere)));
        
        auto* itemNote = new QTableWidgetItem(QString::number(note, 'f', 2));
        itemNote->setTextAlignment(Qt::AlignCenter);
        itemNote->setForeground(QBrush(QColor(note >= 10 ? "#00b894" : "#e74c3c")));
        table->setItem(r, 1, itemNote);
        
        double c = 1.0;
        auto it = coefs.find(matiere);
        if (it != coefs.end()) c = it->second;
        auto* itemC = new QTableWidgetItem(QString::number(c, 'f', 1));
        itemC->setTextAlignment(Qt::AlignCenter);
        table->setItem(r, 2, itemC);
    }
    layout->addWidget(table);

    double moyenne = etu.moyenne(coefs);
    auto* moyLabel = new QLabel(QString("Moyenne generale : %1 / 20").arg(moyenne, 0, 'f', 2));
    moyLabel->setAlignment(Qt::AlignRight);
    moyLabel->setStyleSheet(moyenne >= 10 ? "color: #00b894; font-size: 20px; font-weight: bold;" : "color: #e74c3c; font-size: 20px; font-weight: bold;");
    layout->addWidget(moyLabel);

    auto* btnFermer = new QPushButton("Fermer le bulletin");
    connect(btnFermer, &QPushButton::clicked, &dialog, &QDialog::accept);
    layout->addWidget(btnFermer);

    dialog.exec();
}

void MainWindow::onSauvegarder() {
    try { ecole.sauvegarder(); afficherMessage("Donnees sauvegardees."); }
    catch (const std::exception& ex) { afficherMessage(ex.what(), true); }
}

void MainWindow::onPasserAnnee() {
    auto reply = QMessageBox::question(this, "Confirmation", "Passer a l'annee suivante ?\nCela archive l'annee en cours.", QMessageBox::Yes | QMessageBox::No);
    if (reply != QMessageBox::Yes) return;
    try {
        ecole.passerAnneeSuivante();
        labelAnneeActuelle->setText("Annee Actuelle : " + QString::fromStdString(ecole.getAnneeScolaire()));
        setWindowTitle("Gestion Scolaire - Annee " + QString::fromStdString(ecole.getAnneeScolaire()));
        afficherMessage("Passage a l'annee " + QString::fromStdString(ecole.getAnneeScolaire()) + " effectue.");
        rafraichirComboAnnees();
        rafraichirClasses();
    } catch (const std::exception& ex) { afficherMessage("Erreur : " + QString(ex.what()), true); }
}

void MainWindow::onChangerAnnee(int) {}

void MainWindow::onRechargerAnnee() {
    QString annee = comboAnnees->currentText();
    if (annee.isEmpty()) return;
    try {
        ecole.chargerAnnee(annee.toStdString());
        labelAnneeActuelle->setText("Annee Actuelle : " + QString::fromStdString(ecole.getAnneeScolaire()));
        setWindowTitle("Gestion Scolaire - Annee " + QString::fromStdString(ecole.getAnneeScolaire()));
        rafraichirComboMatieres();
        rafraichirClasses();
        afficherMessage("Annee " + annee + " chargee.");
    } catch (const std::exception& ex) { afficherMessage(ex.what(), true); }
}

void MainWindow::closeEvent(QCloseEvent* event) {
    auto reply = QMessageBox::question(this, "Quitter", "Sauvegarder les donnees avant de quitter ?", QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
    if (reply == QMessageBox::Cancel) { event->ignore(); return; }
    if (reply == QMessageBox::Yes) {
        try { ecole.sauvegarder(); }
        catch (const std::exception& ex) { afficherMessage(ex.what(), true); event->ignore(); return; }
    }
    event->accept();
}
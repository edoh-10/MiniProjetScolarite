# 🎓 Projet de Gestion de Scolarité (C++)

| | |
|---|---|
| **Auteurs** | ADJALLA Ary, EDOH Jérémie, SAGBO Eunice, SINZOGAN Eulorie, ZIN-OUSSOU Wilfrid |
| **Filière** | Licence 2 Informatique (SIL) |
| **Module** | Programmation C++ |
| **Enseignant** | M. MONTCHO Pierre Claver |

---

## 📖 Présentation du projet

Ce projet est une application complète de gestion de scolarité d'un établissement, développée en **C++17** dans le cadre du mini-projet de fin de module de programmation orientée objet.

Conformément au cahier des charges, l'application permet de gérer des étudiants, des matières et des notes, de calculer des moyennes pondérées et de générer des classements. Nous avons également poussé le projet un peu plus loin en proposant **deux versions de l'application** :

1. Une version **Console** (conforme aux exigences de base).
2. Une version avec **Interface Graphique** (développée en Qt6) pour une expérience utilisateur plus moderne.

Les données sont persistantes : elles sont sauvegardées dans des fichiers texte et rechargées automatiquement au démarrage.

---

## 🗂️ Architecture du projet

Le projet est organisé de manière modulaire afin de séparer la logique métier de l'interface. Voici l'arborescence du dossier principal `gestion_etablissement` :

```text
gestion_etablissement/
├── avec_interface_graphique/
│   ├── Ecole, Etudiant, Classe, Matiere, Exceptions   (cœur métier)
│   ├── main.cpp                                       (version console)
│   └── gui/
│       ├── MainWindow, main_gui.cpp                   (interface Qt)
│       └── CMakeLists.txt
├── sans_interface_graphique/
│   └── ...                                            (version 100 % console, sans Qt)
└── executables/
    └── build/
        ├── avec_interface/    →  scolarite-gui.exe
        └── sans_interfaces/   →  scolarite.exe
```

- **`avec_interface_graphique/`** : code source de la version graphique (Qt), incluant le cœur métier, le dossier `gui/` (`MainWindow`, `main_gui.cpp`, `CMakeLists.txt`) et le `main.cpp` de la version console.
- **`sans_interface_graphique/`** : version 100 % console. Le code est identique pour le cœur métier, mais sans aucune dépendance à Qt.
- **`executables/build`** : binaires générés (`scolarite-gui.exe` pour la version Qt, `scolarite.exe` pour la version console).

---

## 🧩 Conception et choix techniques

Le projet repose sur **5 classes principales**, respectant les principes de l'encapsulation (attributs privés, getters/setters) :

### 1. `Matiere`
Représente une matière.

> **Choix de conception :** le cahier des charges demandait un coefficient fixe. Nous avons choisi d'aller plus loin en permettant à une matière d'avoir un **coefficient différent selon la classe** (ex : les maths ont un coefficient 4 en L1, mais 2 en L2). C'est plus réaliste.

### 2. `Etudiant`
Contient le matricule, le nom, le prénom, la classe et une `std::map` pour stocker les notes. La méthode `moyenne()` calcule la moyenne pondérée en fonction des coefficients de la classe de l'étudiant.

### 3. `Classe`
Conteneur (`std::vector`) d'étudiants. Elle gère le calcul de la moyenne du groupe et propose une méthode `classement()` qui trie les étudiants du meilleur au moins bon.

### 4. `Ecole`
Le « chef d'orchestre ». Elle gère les `std::map` de matières et de classes, et centralise la logique (ajout d'étudiants, saisie de notes, persistance). Dans la version graphique, cette classe gère également l'historique des années scolaires.

### 5. `Exceptions`
Hiérarchie d'exceptions héritant de `std::runtime_error` pour gérer proprement les erreurs :

- `NoteInvalide`
- `EtudiantIntrouvable`
- `MatiereIntrouvable`
- `FichierIntrouvable`
- `CoefficientInvalide`

### Structures de données utilisées

| Structure | Usage |
|---|---|
| `std::vector` | Stocker les étudiants dans une classe |
| `std::map` | Associer les notes aux matières, et les classes aux objets de type `Classe` |

---

## 💾 Format du fichier de sauvegarde

Nous avons opté pour un format texte simple, avec un séparateur point-virgule (`;`). Chaque ligne commence par un mot-clé indiquant le type d'enregistrement.

Dans la version graphique, le programme génère un fichier par année scolaire (ex : `donnees_2025-2026.txt`), ce qui permet de conserver un historique.

**Exemple de fichier `donnees.txt` (version console) :**

```text
MATIERE;Mathematiques;4
MATIERE;Francais;3
ETUDIANT;E001;Dupont;Jean;3eme
ETUDIANT;E002;Martin;Claire;3eme
NOTE;E001;Mathematiques;14.5
NOTE;E001;Francais;12
NOTE;E002;Mathematiques;17
```

---

## ⚙️ Compilation et exécution

### Prérequis

- Un compilateur supportant le **C++17** (GCC/MinGW)
- **CMake** (version 3.16 ou supérieure) — version graphique uniquement
- **Qt6** — version graphique uniquement

### 1. Version Console (sans interface)

Cette version est la plus simple à compiler. Elle ne demande aucune bibliothèque externe.

Placez-vous dans le dossier source de la version console :

```bash
cd sans_interface_graphique
```

Compilez :

```bash
g++ -std=c++17 -Wall -Wextra -o ../executables/sans_interfaces/scolarite.exe main.cpp Ecole.cpp Classe.cpp Etudiant.cpp Matiere.cpp
```

Lancez le programme :

```bash
cd ../executables/sans_interfaces
.\scolarite.exe
```

### 2. Version avec Interface Graphique (Qt)

Cette version utilise CMake avec MinGW Makefiles.

Placez-vous dans le dossier `gui` et créez un dossier de build :

```bash
cd avec_interface_graphique/gui
mkdir build && cd build
```

**Étape 1 : configurer le projet avec CMake**

> Adaptez le chemin `C:/Qt/...` à votre propre installation de Qt6.

```bash
cmake -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:/Qt/6.12.0/mingw_64" ..
```

**Étape 2 : compiler le projet**

```bash
cmake --build .
```

**Étape 3 : lancer l'application**

```bash
.\scolarite-gui.exe
```

> ⚠️ **Note :** si vous rencontrez une erreur de DLL « Point d'entrée introuvable », déployez les bibliothèques avec la commande suivante dans le dossier `build` :
>
> ```bash
> windeployqt .\scolarite-gui.exe
> ```

---

## 🖥️ Guide d'utilisation

### Version Console

Le programme affiche un menu interactif numéroté de **0 à 9**. Il suffit de saisir le chiffre correspondant à l'action souhaitée (ex : `1` pour ajouter un étudiant) et de suivre les instructions à l'écran.

### Version Interface Graphique (Qt)

L'interface est divisée en **3 onglets** :

| Onglet | Fonctionnalités |
|---|---|
| **Classement & Moyennes** | Choisir une classe et afficher le tableau des étudiants triés par mérite. Un bouton permet de générer et d'afficher un **Bulletin Scolaire** stylisé. |
| **Actions & Gestion** | Le cœur de l'application : ajout des étudiants, création des matières, définition des coefficients par classe et saisie des notes. |
| **Année Scolaire** | Permet de « clôturer » l'année en cours : calcul des moyennes, passage des étudiants dans la classe supérieure (ou redoublement si moyenne < 10) et archivage des données. Un menu déroulant permet de recharger et consulter les années précédentes. |

---

## 🛠️ Difficultés rencontrées et solutions

- **Gestion des coefficients par classe :** au début, le coefficient était stocké directement dans la classe `Matiere`. Pour disposer de coefficients variables selon la classe, nous avons modifié `Matiere` afin d'utiliser une `std::map<std::string, double>` dont la clé est le nom de la classe.

- **Ordre de chargement du fichier :** lors du rechargement des données (`charger()`), les notes pouvaient être lues avant que les étudiants ne soient créés. Nous avons résolu ce problème en stockant les notes dans un `std::vector` temporaire (mises en attente) pour ne les appliquer qu'à la toute fin de la lecture du fichier.

- **Passage à l'année suivante (interface) :** il fallait s'assurer que les étudiants passent dans la bonne classe tout en gardant leur matricule. Nous avons utilisé une `std::map` de correspondance (ex : `"L1" -> "L2"`) et recréé les objets étudiants pour la nouvelle année.

- **Erreur « Point d'entrée introuvable » sous Windows :** lors du lancement de la version graphique, un conflit de DLL (`libstdc++-6.dll`) est apparu. Nous l'avons résolu en utilisant le MinGW fourni avec Qt (ou en déployant les DLL avec `windeployqt`).

---

## 📝 Remarques

- Tout le programme a été développé sous **Windows** et fonctionne sous **Windows**.
- Le dossier `executables/` contient déjà les fichiers `.exe` pour effectuer les tests.

---

## ✅ Conclusion

Ce projet nous a permis de mettre en pratique de manière concrète la programmation orientée objet, la gestion des conteneurs STL, la persistance des données via les flux de fichiers (`std::ifstream` / `std::ofstream`), ainsi que la création d'interfaces graphiques événementielles. Nous avons particulièrement pris soin de séparer le code métier de l'interface, ce qui rend l'application robuste et facilement maintenable.
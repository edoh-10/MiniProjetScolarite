# Projet de Gestion de Scolarité (C++)

**Auteurs :** [ADJALLA Ary; EDOH Jérémie; SAGBO Eunice; SINZOGAN Eulorie; ZIN-OUSSOU Wilfrid ]
**Filière :** Licence 2 Informatique (SIL)
**Module :** Programmation C++
**Enseignant :** M. MONTCHO Pierre Claver

---

## Présentation du projet

Ce projet est une application complète de gestion de scolarité d'un établissement, développée en **C++17** dans le cadre du mini-projet de fin de module de programmation orientée objet. 

Conformément au cahier des charges, l'application permet de gérer des étudiants, des matières, des notes, de calculer des moyennes pondérées et de générer des classements. Nous avons également poussé le projet un peu plus loin en proposant **deux versions de l'application** :
1. Une version **Console** (conforme aux exigences de base).
2. Une version avec **Interface Graphique** (développée en Qt6) pour une expérience utilisateur plus moderne.

Les données sont persistantes : elles sont sauvegardées dans des fichiers textes et rechargées automatiquement au démarrage.

---

## Architecture de mon projet

Nous avons organisé mon projet de manière modulaire pour séparer la logique métier de l'interface. Voici l'arborescence de notre dossier principal `gestion_etablissement` :

*   **`avec_interface_graphique/`** : Contient tout le code source de la version graphique (Qt).
    *   Les fichiers du cœur métier (`Ecole`, `Etudiant`, `Classe`, `Matiere`, `Exceptions`).
    *   Le dossier `gui/` contenant l'interface (`MainWindow`, `main_gui.cpp`) et le `CMakeLists.txt`.
    *   Le fichier `main.cpp` pour la version console.
*   **`sans_interface_graphique/`** : Contient une version 100% console du projet. Le code est le même que le cœur métier, mais sans aucune dépendance à Qt.
*   **`executables/build`** : Dossier contenant les binaires générés.
    *   `avec_interface/` : L'exécutable (scolarite-gui.exe) `.exe` de la version Qt.
    *   `sans_interfaces/` : L'exécutable `.exe` de la version console.

---

##  Conception et choix techniques

Notre projet repose sur 5 classes principales, respectant les principes de l'encapsulation (attributs privés, getters/setters) :

1.  **`Matiere`** : Représente une matière. 
    *   *Choix de conception* : Le cahier des charges demandait un coefficient fixe. J'ai fait le choix d'aller plus loin en permettant à une matière d'avoir un **coefficient différent selon la classe** (ex: les maths ont un coefficient 4 en L1, mais 2 en L2). C'est plus réaliste.
2.  **`Etudiant`** : Contient le matricule, nom, prénom, classe et une `std::map` pour stocker les notes. 
    *   La méthode `moyenne()` calcule la moyenne pondérée en fonction des coefficients de la classe de l'étudiant.
3.  **`Classe`** : Conteneur (`std::vector`) d'étudiants. Elle gère le calcul de la moyenne du groupe et propose une méthode `classement()` qui trie les étudiants du meilleur au moins bon.
4.  **`Ecole`** : C'est le "chef d'orchestre". Elle gère les `std::map` de matières et de classes, et centralise la logique (ajout d'étudiants, saisie de notes, persistance). Dans la version graphique, cette classe gère également l'historique des années scolaires.
5.  **`Exceptions`** : J'ai créé une hiérarchie d'exceptions héritant de `std::runtime_error` pour gérer proprement les erreurs (`NoteInvalide`, `EtudiantIntrouvable`, `MatiereIntrouvable`, `FichierIntrouvable`, `CoefficientInvalide`).

**Structures de données utilisées :**
*   `std::vector` pour stocker les étudiants dans une classe.
*   `std::map` pour associer les notes aux matières, et les classes aux objets de type `Classe`.

---

## Format du fichier de sauvegarde

Nous avons opté pour un format texte simple, avec un séparateur point-virgule (`;`). Chaque ligne commence par un mot-clé indiquant le type d'enregistrement.

Dans la version graphique, le programme génère des fichiers par année scolaire (ex: `donnees_2025-2026.txt`), ce qui permet de conserver un historique.

**Exemple de fichier `donnees.txt` (Version Console) :**
```text
MATIERE;Mathematiques;4
MATIERE;Francais;3
ETUDIANT;E001;Dupont;Jean;3eme
ETUDIANT;E002;Martin;Claire;3eme
NOTE;E001;Mathematiques;14.5
NOTE;E001;Francais;12
NOTE;E002;Mathematiques;17


## Compilation et Exécution

**Prérequis**

Un compilateur supportant le C++17 (GCC/MinGW).

CMake (version 3.16 ou supérieure) pour la version graphique.

Qt6 (uniquement pour la version graphique).

1. Version Console (sans interface)
Cette version est la plus simple à compiler. Elle ne demande aucune bibliothèque externe.

Ouvrez un terminal et placez-vous dans le dossier source de la version console : 
cd sans_interface_graphique

Tapez la commande de compilation :
g++ -std=c++17 -Wall -Wextra -o ../executables/sans_interfaces/scolarite.exe main.cpp Ecole.cpp Classe.cpp Etudiant.cpp Matiere.cpp

Ensuite, lancez le programme :
cd ../executables/sans_interfaces
.\scolarite.exe


2. Version avec Interface Graphique (Qt)
Pour cette version, j'utilise CMake avec MinGW Makefiles.

Ouvrez un terminal et placez-vous dans le dossier build de la GUI :
cd avec_interface_graphique/gui
mkdir build && cd build

Étape 1 : Configurer le projet avec CMake
(Adaptez le chemin C:/Qt/... à votre propre installation de Qt6)
cmake -G "MinGW Makefiles" -DCMAKE_PREFIX_PATH="C:/Qt/6.12.0/mingw_64" ..

Étape 2 : Compiler le projet
cmake --build .


Étape 3 : Lancer l'application
.\scolarite-gui.exe

(Note : Si vous rencontrez une erreur de DLL "Point d'entrée introuvable", n'oubliez pas de déployer les bibliothèques avec windeployqt .\scolarite-gui.exe dans le dossier build).


## Guide d'utilisation

Version Console
Le programme affiche un menu interactif numéroté de 0 à 9. Il suffit de saisir le chiffre correspondant à l'action souhaitée (ex: 1 pour ajouter un étudiant) et de suivre les instructions à l'écran.


Version Interface Graphique (Qt)
L'interface est divisée en 3 onglets :

 Classement & Moyennes : Permet de choisir une classe et d'afficher le tableau des étudiants triés par mérite. Un bouton permet de générer et d'afficher un Bulletin Scolaire stylisé.

Actions & Gestion : Le cœur de l'application. On y ajoute les étudiants, on crée les matières, on définit les coefficients par classe, et on saisit les notes.

Année Scolaire : Permet de "clôturer" l'année en cours. Le programme calcule les moyennes, fait passer les étudiants dans la classe supérieure (ou redoubler si < 10), et archive les données. Un menu déroulant permet de recharger et consulter les données des années précédentes.



## Difficultés rencontrées et solutions

La gestion des coefficients par classe : Au début, nous stockions le coefficient directement dans la classe Matiere. Pour répondre à notre envie d'avoir des coefficients variables selon la classe, nous avons dû modifier la classe Matiere pour utiliser une std::map<std::string, double> où la clé est le nom de la classe.

L'ordre de chargement du fichier : Lors du rechargement des données (charger()), les notes pouvaient être lues avant que les étudiants ne soient créés. Nous avions résolu ce problème en stockant les notes dans un std::vector temporaire (mises en attente) pour ne les appliquer qu'à la toute fin de la lecture du fichier.

Le passage à l'année suivante (Interface) : Il fallait s'assurer que les étudiants passent dans la bonne classe tout en gardant leur matricule. Nous avons utilisé une std::map de correspondance (ex: "L1" -> "L2") et j'ai recréé les objets étudiants pour la nouvelle année.

Erreur "Point d'entrée introuvable" sous Windows : Lors du lancement de la version graphique, Nous avons rencontré un conflit de DLL (libstdc++-6.dll). Nous avions résolu le problème en nous assurant d'utiliser le MinGW fourni avec Qt (ou en déployant les DLL avec windeployqt).

Tous le programme est fait sous windows et fonctionne sous windows

Le dossier 'executables/' contient déjà les fichiers .exe pour effectuer les tests.


## Conclusion
Ce projet nous a permis de mettre en pratique de manière concrète la programmation orientée objet, la gestion des conteneurs STL, la persistance des données via les flux de fichiers (std::ifstream / std::ofstream), ainsi que la création d'interfaces graphiques événementielles. Nous avons particulièrement pris soin de séparer le code métier de l'interface, ce qui rend notre application robuste et facilement maintenable.
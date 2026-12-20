# ChronoProjet — Time Tracker

[Français](#français) · [English](#english) · [UML (PDF)](docs/ChronoProjet-UML.pdf) · [PlantUML](docs/ChronoProjet.puml)

## Français

L’interface est en anglais. Les en-têtes CSV restent en français pour préserver la compatibilité.

ChronoProjet est une application de bureau qui mesure le temps travaillé par projet, hors pauses. Elle conserve les sessions dans un fichier JSON local et permet d’exporter un rapport journalier en CSV.

### Démarrage rapide sous Windows 64 bits

1. Décompressez toute l’archive `ChronoProjet-Windows-x64.zip` dans un dossier accessible en écriture.
2. Conservez les DLL, les sous-dossiers et `portable.flag` à côté de `ChronoProjet.exe`.
3. Lancez `ChronoProjet.exe`. La version portable inclut Qt.

### Enregistrer une session

1. Dans **Projects**, saisissez un nom unique et cliquez sur **Add**. Un projet d’exemple existe au premier lancement.
2. Dans **Home**, sélectionnez le projet et cliquez sur **START**. La sélection reste verrouillée pendant la session.
3. Utilisez **PAUSE** puis **RESUME** pour interrompre le travail sans créer une deuxième session.
4. Cliquez sur **STOP** pour enregistrer la durée et remettre le chronomètre à zéro. Une fermeture normale enregistre aussi la session, même en pause.

Supprimer un projet conserve son historique. Si vous réutilisez le même nom, les anciennes et les nouvelles sessions sont regroupées dans les totaux.

### Consulter et exporter une journée

Dans **History**, choisissez **Today**, **Yesterday** ou **Specific date** avec le calendrier, puis un projet ou **All projects**. Une session qui traverse minuit est rattachée au jour où elle a commencé, en heure locale.

| Commande | Fichier proposé | Contenu |
| --- | --- | --- |
| History → Export CSV | `sessions.csv` | Date et heure de début, projet et durée de chaque session affichée |
| History → Time by project → Export CSV | `time_by_project.csv` | Durée par projet et dernière ligne **Total général** |

Les deux exports suivent les filtres actifs et utilisent UTF-8 avec un point-virgule comme séparateur. Les durées s’affichent au format `HH:MM:SS`, même au-delà de 24 heures. Le calcul additionne les millisecondes avant de retirer les fractions de seconde de l’affichage.

### Sauvegarde et récupération

ChronoProjet sauvegarde la session au démarrage du chronomètre, à la pause, à la reprise et toutes les 5 secondes pendant le décompte. La barre d’état indique l’heure de la dernière sauvegarde réussie depuis le lancement. Survolez-la pour voir la date. En cas d’échec, l’heure reste inchangée et l’application réessaie.

Après une fermeture inattendue, le travail effectué depuis la dernière sauvegarde réussie peut être perdu. Au redémarrage, choisissez une action.

| Choix | Résultat |
| --- | --- |
| **Resume** | Continue à partir de la durée récupérée, sans compter le temps de fermeture |
| **Save** | Ajoute la durée récupérée à l’historique |
| **Discard** | Supprime la session interrompue |
| Fermer la boîte de dialogue | Quitte l’application et conserve la session pour le prochain démarrage |

### Données et mises à jour

| Version | Emplacement habituel |
| --- | --- |
| Linux | `~/.local/share/ChronoProjet/data.json` |
| Windows standard | `%LOCALAPPDATA%\ChronoProjet\data.json` |
| Windows portable avec `portable.flag` | `data/data.json` dans le dossier de l’exécutable |

**Pour mettre à jour la version portable**, fermez l’application et sauvegardez le dossier `data`. Extrayez la nouvelle version dans un dossier séparé et copiez-y `data` à côté de l’exécutable avant le premier lancement. Pour passer de Linux à Windows portable, copiez le fichier JSON Linux dans ce même dossier `data`. Sauvegardez tout fichier existant avant de le remplacer.

**Réinitialisation définitive.** Arrêtez le chronomètre. Dans **Projects → Reset all data…**, saisissez exactement `DELETE ALL DATA` puis cliquez sur **Delete all**. Tous les projets et toutes les sessions sont supprimés, quels que soient les filtres. Les CSV déjà exportés restent sur le disque.

### Architecture MVC

Diagrammes en anglais · [Vue d’ensemble](docs/uml-1.png) · [Chronomètre et sauvegarde](docs/uml-2.png) · [Historique et CSV](docs/uml-3.png)

`main.cpp` charge le fichier JSON. `Application` assemble la fenêtre, le chronomètre et les trois contrôleurs autour du même `StorageManager`.

| Dossier | Rôle |
| --- | --- |
| [models](models/) | Validation des noms, sessions, chronomètre, historique et filtres |
| [views](views/) | Fenêtre principale, trois onglets et dialogues Qt Widgets |
| [controllers](controllers/) | Actions utilisateur, gestion des sessions et des projets, récupération et rapports |
| [services](services/) | Verrouillage, écriture atomique du JSON, sauvegarde périodique et export CSV |
| [resources](resources/) et [image](image/) | Feuille de style et icône intégrées à l’application |

`HistoryModel` fournit les sessions à `HistoryFilter`, qui applique la date et le projet choisis. La `QTableView`, les totaux et les deux exports utilisent la même sélection.

### Compiler et tester

Exécutez les commandes depuis la racine du projet. Le code utilise C++17, Qt 6 Widgets et CMake. La cible `HistoryTest` vérifie les filtres, les cumuls et le CSV avec des données fictives.

#### Linux avec GCC sur Debian ou Ubuntu

```bash
sudo apt update
sudo apt install build-essential cmake qt6-base-dev
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=g++
cmake --build build --parallel
(cd build && ctest --output-on-failure)
./build/ChronoProjet
```

#### Windows avec Visual Studio 2022

Installez les outils de développement Desktop en C++, CMake et Qt 6 MSVC 2022 x64. Dans PowerShell, adaptez `$qt` à votre installation.

```powershell
$qt = 'C:\Qt\6.8.3\msvc2022_64'
$env:Path = "$qt\bin;$env:Path"
cmake -S . -B build-win -G "Visual Studio 17 2022" -A x64 "-DCMAKE_PREFIX_PATH=$qt"
cmake --build build-win --config Release --parallel
ctest --test-dir build-win -C Release --output-on-failure
& .\build-win\Release\ChronoProjet.exe
```

[Passer à la version anglaise](#english)

---

## English

ChronoProjet is a desktop time tracker for individual projects. It excludes breaks, stores sessions in a local JSON file and exports daily CSV reports. The interface is in English. CSV headers remain in French for compatibility.

### Quick start on 64-bit Windows

1. Extract the entire `ChronoProjet-Windows-x64.zip` archive to a folder you can write to.
2. Keep the DLLs, subfolders and `portable.flag` alongside `ChronoProjet.exe`.
3. Run `ChronoProjet.exe`. The portable package includes Qt.

### Track a session

1. In **Projects**, enter a unique name and click **Add**. ChronoProjet creates a sample project on first launch.
2. In **Home**, select a project and click **START**. The project selection stays locked throughout the session.
3. Click **PAUSE** and then **RESUME** to take a break within the same session.
4. Click **STOP** to save the session and reset the timer. Closing the application normally also saves the session, even while paused.

Deleting a project preserves its history. If you reuse a project name, reports group the old and new sessions together.

### Review and export a day

In **History**, select **Today**, **Yesterday** or **Specific date** using the calendar. Choose an individual project or **All projects**. Sessions that cross midnight count toward the local date on which they started.

| Command | Default file | Contents |
| --- | --- | --- |
| History → Export CSV | `sessions.csv` | Local start date and time, project and duration for each visible session |
| History → Time by project → Export CSV | `time_by_project.csv` | Time per project and a final **Total général** (Grand total) row |

Both exports use the active filters and produce UTF-8 files with semicolon delimiters. Durations use `HH:MM:SS`, including totals over 24 hours. ChronoProjet sums milliseconds before dropping fractional seconds for display.

### Autosave and recovery

ChronoProjet saves when you start, pause or resume a session and every 5 seconds while the timer runs. The status bar shows the last successful session save since launch. Hover over the time to see the date. If a save fails, the timestamp stays unchanged and the application retries.

After an unexpected shutdown, you may lose time recorded since the last successful save. On restart, choose how to handle the interrupted session.

| Option | Result |
| --- | --- |
| **Resume** | Continues from the saved duration, excluding time while the application was closed |
| **Save** | Adds the recovered duration to your history |
| **Discard** | Deletes the interrupted session |
| Close the dialog | Exits and keeps the saved session for the next launch |

### Data and updates

| Version | Typical location |
| --- | --- |
| Linux | `~/.local/share/ChronoProjet/data.json` |
| Standard Windows | `%LOCALAPPDATA%\ChronoProjet\data.json` |
| Portable Windows with `portable.flag` | `data/data.json` inside the executable folder |

**To update the portable edition**, close the application and back up the `data` folder. Extract the new version into a separate folder and copy `data` next to the executable before the first launch. To move from Linux to portable Windows, copy the Linux JSON file into that same `data` folder. Back up any existing file before replacing it.

**Permanent reset.** Stop the timer. Open **Projects → Reset all data…**, type `DELETE ALL DATA` exactly and click **Delete all**. This deletes every project and session regardless of the current filters. Previously exported CSV files remain on disk.

### MVC architecture

The diagrams are in English. [Overview](docs/uml-1.png) · [Timer and autosave](docs/uml-2.png) · [History and CSV](docs/uml-3.png)

`main.cpp` loads the JSON file. `Application` connects the window, stopwatch and three controllers to a shared `StorageManager`.

| Directory | Responsibility |
| --- | --- |
| [models](models/) | Project name validation, sessions, stopwatch, history and filters |
| [views](views/) | Main window, three tabs and Qt Widgets dialogs |
| [controllers](controllers/) | User actions, session and project management, recovery and reports |
| [services](services/) | File locking, atomic JSON writes, autosave and CSV export |
| [resources](resources/) and [image](image/) | Embedded stylesheet and application icon |

`HistoryModel` provides sessions to `HistoryFilter`, which applies the selected date and project. The `QTableView`, totals and both exports use the same filtered selection.

### Build and test

Run these commands from the project root. The project uses C++17, Qt 6 Widgets and CMake. The `HistoryTest` target checks filters, totals and CSV output with sample data.

#### Linux with GCC on Debian or Ubuntu

```bash
sudo apt update
sudo apt install build-essential cmake qt6-base-dev
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=g++
cmake --build build --parallel
(cd build && ctest --output-on-failure)
./build/ChronoProjet
```

#### Windows with Visual Studio 2022

Install the Desktop development with C++ workload, CMake and Qt 6 for MSVC 2022 x64. In PowerShell, adjust `$qt` to match your installation.

```powershell
$qt = 'C:\Qt\6.8.3\msvc2022_64'
$env:Path = "$qt\bin;$env:Path"
cmake -S . -B build-win -G "Visual Studio 17 2022" -A x64 "-DCMAKE_PREFIX_PATH=$qt"
cmake --build build-win --config Release --parallel
ctest --test-dir build-win -C Release --output-on-failure
& .\build-win\Release\ChronoProjet.exe
```

[Retour au français](#français)

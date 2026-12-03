#include "Game.h"
#include "Utils.h"
#include "ConsoleUtils.h"
#include "Sound.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <conio.h> // Pour _kbhit() et _getch()
#include <ctime>   // Pour gérer le temps 


std::string cleanString(std::string str) {
    // 1. Enlever les espaces avant/après
    size_t first = str.find_first_not_of(" \t\r\n");
    if (std::string::npos == first) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    str = str.substr(first, (last - first + 1));

    // 2. Enlever les guillemets (") s'ils sont autour du mot
    if (str.size() >= 2 && str.front() == '"' && str.back() == '"') {
        str = str.substr(1, str.size() - 2);
    }

    // Sécurité supplémentaire : on enlève tout guillemet restant
    str.erase(std::remove(str.begin(), str.end(), '"'), str.end());

    return str;
}

void drawAsciiFromFile(std::string filename, int startX, int startY) {
    std::ifstream file("ascii/" + filename + ".txt");

    // Si le fichier n'existe pas, on abandonne pour éviter un crash
    if (!file.is_open()) {
        return;
    }

    std::string line;
    int currentY = startY;
    while (std::getline(file, line)) {
        Console::gotoXY(startX, currentY);
        std::cout << line;
        currentY++;
    }
    file.close();
}

void drawMonsterArt(std::string monsterName, int x, int y) {
    Console::setColor(WHITE);

    // On vérifie si le fichier spécifique au monstre existe
    std::ifstream testFile("ascii/" + monsterName + ".txt");
    if (testFile.is_open()) {
        testFile.close();
        drawAsciiFromFile(monsterName, x, y);
    }
    else {
        // Sinon, on charge un monstre générique par défaut
        drawAsciiFromFile("default_monster", x, y);
    }
}

void drawLocationArt(std::string locationName, int startX, int startY) {
    Console::setColor(GRAY); // Couleur de base pour le décor

    std::ifstream testFile("ascii/" + locationName + ".txt");
    if (testFile.is_open()) {
        testFile.close();
        drawAsciiFromFile(locationName, startX, startY);
    }
    else {
        // Sinon, on charge le décor inconnu par défaut
        drawAsciiFromFile("default_location", startX, startY);
    }

    Console::setColor(WHITE); // Reset de la couleur
}

void Game::drawWorldMap(std::string currentLoc) {
    Console::clear();
    Console::setColor(BRIGHT_YELLOW);
    std::cout << "=== CARTE DU MONDE ===" << std::endl << std::endl;
    Console::setColor(WHITE);

    // Fonction pour afficher les lieux (en vert si on y est)
    auto printNode = [&](std::string name) {
        if (currentLoc == name) Console::setColor(GREEN);
        else Console::setColor(GRAY);
        std::cout << "[" << name << "]";
        Console::setColor(WHITE);
        };

    // --- LIGNE 1 : Tour ---
    std::cout << "                                   ";
    printNode("Tour du Donjon");
    std::cout << std::endl;

    // --- LIGNE 2 : Liaison Tour ---
    std::cout << "                                          |" << std::endl;

    // --- LIGNE 3 : Branche Donjon ---
    std::cout << "                  ";
    printNode("Bois");
    std::cout << " ------------- ";
    printNode("Donjon");
    std::cout << " -------- ";
    printNode("Cour du Donjon");
    std::cout << " --- ";
    printNode("Coffre Enterre");
    std::cout << std::endl;

    // --- LIGNE 4 : Sens Unique Cour ---
    std::cout << "                     |                                       " << std::endl;

    // --- LIGNE 5 : Passage Secret ---
    std::cout << "                     |                               ";
    std::cout << std::endl;

    // --- LIGNE 6 : Sens Unique Passage ---
    std::cout << "                     |                                "; 
    printNode("Passage Secret");
    std::cout << std::endl;

    // --- LIGNE 7 : Centre (Remise & Cabane) ---
    printNode("La Remise");
    std::cout << " - ";
    printNode("Notre Cabane");
    std::cout << "                                 ^" << std::endl;

    // --- LIGNE 8 : Liaison Prairie & Grotte ---
    std::cout << "                     |                                       |" << std::endl;

    // --- LIGNE 9 : Grotte & Corridor ---
    std::cout << "                 ";
    printNode("Prairie");
    std::cout << "                               ";
    printNode("Grotte");
    std::cout << " ------- ";
    printNode("Sombre corridor");
    std::cout << " --- ";
    printNode("Salle du Trone");
    std::cout << std::endl;

    // --- LIGNE 10 : Liaison Montagne & Renfoncement ---
    std::cout << "                     |                                       |                    |" << std::endl;

    // --- LIGNE 11 : Montagnes & Renfoncement ---
    std::cout << "                ";
    printNode("Montagnes");
    std::cout << " ---------------------------------'          ";
    printNode("Petit renfoncement");
    std::cout << std::endl;

    // --- LIGNE 12 : Liaison Lac ---
    std::cout << "                     |" << std::endl;

    // --- LIGNE 13 : Lac ---
    std::cout << "                   ";
    printNode("Lac");
    std::cout << std::endl;

    // --- LIGNE 14 : Liaison Rocher ---
    std::cout << "                     |" << std::endl;

    // --- LIGNE 15 : Rocher ---
    std::cout << "         ";
    printNode("Rocher au centre du lac");
    std::cout << std::endl;

    std::cout << "\n(Vous etes en Vert)" << std::endl;
}

void printWrappedText(int x, int y, int width, std::string text) {
    int currentX = 0;
    int currentY = 0;

    // On efface d'abord la zone de texte (3 lignes) pour éviter les superpositions
    for (int i = 0; i < 3; i++) {
        Console::gotoXY(x, y + i);
        for (int j = 0; j < width; j++) std::cout << " ";
    }

    Console::gotoXY(x, y);
    std::string currentWord = "";

    for (char c : text) {
        if (c == ' ') {
            if (currentX + currentWord.length() > width) {
                currentY++;
                currentX = 0;
                Console::gotoXY(x, y + currentY);
            }
            std::cout << currentWord << " ";
            currentX += currentWord.length() + 1;
            currentWord = "";
        }
        else {
            currentWord += c;
        }
    }
    // Afficher le dernier mot restant
    if (currentX + currentWord.length() > width) {
        currentY++;
        Console::gotoXY(x, y + currentY);
    }
    std::cout << currentWord;
}

Game::Game() : _gameOver(false), _peaceMode(false) {
    _player = nullptr; 
}

Game::~Game() {
    if (_player) delete _player;

    // On nettoie la base de données
    for (auto m : _monsterDatabase) {
        delete m;
    }

    // On nettoie le bestiaire
    for (auto m : _bestiary) {
        delete m;
    }
}

void Game::loadCatalogs() {
    // --- ZONE DE DEPART : TUTORIEL ---
    _actCatalogue["PARLER"] = { "Vous dites bonjour. Le mannequin ne repond pas, mais il a l'air sympa.", 30 };
    _actCatalogue["REGARDER"] = { "Vous fixez le mannequin. Il ne cligne pas des yeux.", 10 };

    // --- ZONE 1 : FORET ---
    _actCatalogue["RASSURER"] = { "Vous chuchotez que vous preferez le chauffage electrique. Brindille sourit.", 20 };
    _actCatalogue["ARROSER"] = { "Vous retirez une brindille morte. Une fleur pousse sur sa tete !", 34 };

    _actCatalogue["NEGOCIER"] = { "Vous offrez 0 piece d'or. Il compte sur ses doigts et accepte l'offre.", 100 };
    _actCatalogue["COMPLIMENTER"] = { "Vous dites que son bandana fait tres peur. Il rougit.", 50 };

    // --- ZONE 2 : PRAIRIE ---
    _actCatalogue["FROTTER"] = { "Vous frottez vos pieds au sol. L'electricite statique le fait ronronner.", 34 };
    _actCatalogue["VENTILER"] = { "Vous agitez les bras. La brise le rend tout mou et detendu.", 20 };

    // --- ZONE 3 : LAC ---
    _actCatalogue["APPLAUDIR"] = { "Vous applaudissez la performance desastreuse. Il fait une reverence.", 30 };
    _actCatalogue["CHANTONNER"] = { "Vous tentez une harmonie horrible. Il pleure de joie artistique.", 10 };

    // --- ZONE 4 : MONTAGNE ---
    _actCatalogue["JOUER_PEUR"] = { "Vous hurlez de terreur feinte. Le Yeti bombe le torse, fier de lui.", 5 };
    _actCatalogue["RECHAUFFER"] = { "Vous lui dites qu'il va prendre froid. Il realise qu'il grelotte.", 40 };

    _actCatalogue["DEBATTRE"] = { "Vous parlez du sens de la vie. Le rocher entre en meditation profonde.", 20 };
    _actCatalogue["FIXER_YEUX"] = { "Concours de regard. Vous perdez. Le rocher n'est pas impressionne.", 0 };

    // --- ZONE 5 : DONJON ---
    _actCatalogue["ORIENTER"] = { "Vous lui montrez une serrure. La cle sautille de joie vers la porte.", 40 };
    _actCatalogue["CHATOUILLES"] = { "Vous chatouillez la cle, pas de reaction, c'est une cle.", 0 };

    _actCatalogue["SURPRENDRE"] = { "BOUH ! Il tombe a la renverse et rit nerveusement.", 20 };
    _actCatalogue["CRITIQUER"] = { "Vous lui dites qu'on voit ses baskets. Il prend mal la critique.", -15 };

    // --- MINI BOSS : GROTTE ---
    _actCatalogue["OBSERVER_GOLEM"] = { "Il semble aveugle par la boue sur son visage.", 0 };
    _actCatalogue["POLIR"] = { "Vous frottez la pierre qui devient plus polie.", 8 };
    _actCatalogue["NETTOYER_YEUX"] = { "Vous retirez la boue de la pierre. Il parait moins sale.", 5 };

    // --- BOSS : SALLE DU TRONE ---
    _actCatalogue["ANALYSER_ROI"] = { "Il n'attaque pas de son plein gre. Des fils le controlent.", 0 };
    _actCatalogue["PARLER_FILS"] = { "Vous demandez aux fils de le lacher. Ils se resserrent...", -10 };
    _actCatalogue["DEMELER"] = { "Vous tentez de defaire les noeuds. Le roi retrouve un peu de mou.", 6 };
    _actCatalogue["COUPER_FILS"] = { "Vous tranchez un fil de controle ! Le roi reprend espoir.", 8 };
}

void Game::loadFiles() {
    // ==========================================
    // 1. CHARGEMENT DE ITEMS.CSV
    // ==========================================
    std::ifstream itemFile("data/items.csv");

    // Erreur 1 : Fichier introuvable
    if (!itemFile.is_open()) {
        std::cerr << "Le fichier 'items.csv' est introuvable." << std::endl;
        system("pause");
        exit(EXIT_FAILURE); // Arrêt propre
    }

    std::string line;
    int lineCount = 0;
    while (std::getline(itemFile, line)) {
        lineCount++;
        // On nettoie la ligne (au cas où il y aurait des guillemets inutiles)
        line = cleanString(line);
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string part;
        std::vector<std::string> row;

        while (std::getline(ss, part, ';')) {
            row.push_back(part);
        }

        // Erreur 2 : Ligne mal formée (pas assez ou trop de colonnes)
        if (row.size() != 4) {
            std::cerr << "ATTENTION : Ligne " << lineCount << " mal formee dans items.csv. Ligne ignoree." << std::endl;
            continue;
        }

        try {
            // On vérifie que les valeurs numériques sont bien des nombres
            ItemData data;
            data.type = row[1];
            data.value = std::stoi(row[2]);
            int quantity = std::stoi(row[3]);

            _itemLibrary[row[0]] = data;

            // On donne l'item au joueur si la quantité > 0
            if (quantity > 0) {
                _player->addItem(row[0], quantity);
            }
        }
        catch (const std::exception& e) {
            std::cerr << "ATTENTION : Valeur non numerique a la ligne " << lineCount << " dans items.csv. Ligne ignoree." << std::endl;
            continue;
        }
    }
    itemFile.close();

    // ==========================================
    // 2. CHARGEMENT DE MONSTERS.CSV
    // ==========================================
    std::ifstream monsterFile("data/monsters.csv");

    // Erreur 1 : Fichier introuvable
    if (!monsterFile.is_open()) {
        std::cerr << "Le fichier 'monsters.csv' est introuvable." << std::endl;
        system("pause");
        exit(EXIT_FAILURE); // Arrêt propre
    }

    lineCount = 0;
    while (std::getline(monsterFile, line)) {
        lineCount++;
        line = cleanString(line);
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string part;
        std::vector<std::string> row;

        while (std::getline(ss, part, ';')) {
            row.push_back(part);
        }

        // Erreur 2 : Ligne mal formée (il faut 11 colonnes : Cat, Nom, HP, Atk, Def, Mercy, 4 Actions, Lore)
        if (row.size() < 10) {
            std::cerr << "ATTENTION : Ligne " << lineCount << " mal formee dans monsters.csv. Ligne ignoree." << std::endl;
            continue;
        }

        try {
            Monster* m = nullptr;
            std::string typeStr = row[0];
            std::string name = row[1];
            int hp = std::stoi(row[2]);
            int atk = std::stoi(row[3]);
            int def = std::stoi(row[4]);
            int mercyGoal = std::stoi(row[5]);

            // Gestion du lore (la dernière colonne)
            std::string lore = (row.size() >= 11) ? row[10] : "Un monstre mysterieux...";

            // Instanciation polymorphique
            if (typeStr.find("MINIBOSS") != std::string::npos) {
                m = new Miniboss(name, hp, atk, def, mercyGoal, lore);
            }
            else if (typeStr.find("BOSS") != std::string::npos) {
                m = new Boss(name, hp, atk, def, mercyGoal, lore);
            }
            else {
                m = new NormalMonster(name, hp, atk, def, mercyGoal, lore);
            }

            // Ajout des actions (index 6, 7, 8, 9)
            for (size_t i = 6; i <= 9 && i < row.size(); i++) {
                if (row[i] != "-" && row[i] != "") {
                    m->addAction(row[i]);
                }
            }

            _monsterDatabase.push_back(m);
        }
        catch (const std::exception& e) {
            std::cerr << "ATTENTION : Statistique non numerique a la ligne " << lineCount << " dans monsters.csv. Ligne ignoree." << std::endl;
            continue;
        }
    }
    monsterFile.close();
}

void Game::initWorld() {
    // 1. NOTRE CABANE (Tutoriel)
    Location cabane;
    cabane.name = "Notre Cabane";
    cabane.description = "Le point de depart. Un mannequin d'entrainement vous observe.";
    cabane.connectedLocations = { "La Remise", "Bois", "Prairie" };
    cabane.monstersHere = { "Mannequin" };
    cabane.itemsHere = {};
    _world["Notre Cabane"] = cabane;

    // 2. LA REMISE (Starter Items)
    Location remise;
    remise.name = "La Remise";
    remise.description = "Une petite cabane poussiereuse remplie de vieilleries.";
    remise.connectedLocations = { "Notre Cabane" };
    remise.monstersHere = {};
    remise.itemsHere = { "Monster Candy", "Baton" };
    _world["La Remise"] = remise;

    // --- BRANCHE FORET / DONJON ---

    // 3. LES BOIS (Zone Foret)
    Location bois;
    bois.name = "Bois";
    bois.description = "Les arbres sont hauts et menacants. On entend des craquements.";
    bois.connectedLocations = { "Notre Cabane", "Donjon" };
    bois.monstersHere = { "Brindille", "VoleurNoisette" };
    bois.itemsHere = { "Spider Donut" };
    _world["Bois"] = bois;

    // 4. DONJON (Hub secondaire)
    Location donjon;
    donjon.name = "Donjon";
    donjon.description = "L'entree principale d'une forteresse en ruine.";
    donjon.connectedLocations = { "Bois", "Tour du Donjon", "Cour du Donjon" };
    donjon.monstersHere = { "FantomeDrap" };
    donjon.itemsHere = {};
    _world["Donjon"] = donjon;

    // 5. TOUR DU DONJON (PNJ / Quête)
    Location tour;
    tour.name = "Tour du Donjon";
    tour.description = "Une haute tour isolée. L'air y est mystique.";
    tour.connectedLocations = { "Donjon" };
    tour.monstersHere = {}; // Zone sûre
    tour.itemsHere = {};
    _world["Tour du Donjon"] = tour;

    // 6. COUR DU DONJON (Item Caillou)
    Location cour;
    cour.name = "Cour du Donjon";
    cour.description = "Une cour interieure a ciel ouvert.";
    cour.connectedLocations = { "Donjon", "Coffre Enterre" };
    cour.monstersHere = { "ClePatte" }; // Logique : La clé cherche une serrure ici
    cour.itemsHere = { "Caillou" };
    _world["Cour du Donjon"] = cour;

    // 7. COFFRE ENTERRÉ (La Clef)
    Location coffre;
    coffre.name = "Coffre Enterre";
    coffre.description = "Un trou creuse dans le sol revelant un vieux coffre.";
    coffre.connectedLocations = { "Cour du Donjon" };
    coffre.monstersHere = {};
    coffre.itemsHere = { "Clef Royale" };
    _world["Coffre Enterre"] = coffre;

    // --- BRANCHE PRAIRIE / MONTAGNE ---

    // 8. PRAIRIE (Zone Vent)
    Location prairie;
    prairie.name = "Prairie";
    prairie.description = "De l'herbe a perte de vue. Le vent souffle fort.";
    prairie.connectedLocations = { "Notre Cabane", "Montagnes" };
    prairie.monstersHere = { "NuageDoux" };
    prairie.itemsHere = { "Pomme Doree" };
    _world["Prairie"] = prairie;

    // 9. MONTAGNES (Zone Froid/Pierre)
    Location montagne;
    montagne.name = "Montagnes";
    montagne.description = "L'air se raréfie. Attention aux chutes et au froid.";
    montagne.connectedLocations = { "Prairie", "Lac", "Grotte" };
    montagne.monstersHere = { "YetiMini", "RocRoc" };
    montagne.itemsHere = { "Gant Robuste" };
    _world["Montagnes"] = montagne;

    // 10. LAC (Zone Eau)
    Location lac;
    lac.name = "Lac";
    lac.description = "Une eau calme et sombre. On entend chanter faux.";
    lac.connectedLocations = { "Montagnes", "Rocher au centre du lac" };
    lac.monstersHere = { "SireneThon" };
    lac.itemsHere = {};
    _world["Lac"] = lac;

    // 11. ROCHER AU CENTRE DU LAC (Arme Ultime)
    Location rocher;
    rocher.name = "Rocher au centre du lac";
    rocher.description = "Une ile minuscule avec une epee plantee dans la pierre.";
    rocher.connectedLocations = { "Lac" };
    rocher.monstersHere = {};
    rocher.itemsHere = { "Excalibure" };
    _world["Rocher au centre du lac"] = rocher;

    // 12. GROTTE (Zone MiniBoss)
    Location grotte;
    grotte.name = "Grotte";
    grotte.description = "Humide et sombre. Des cristaux brillent faiblement.";
    grotte.connectedLocations = { "Montagnes", "Sombre corridor", "Passage Secret" };
    grotte.monstersHere = {}; // Le MiniBoss Golem
    grotte.itemsHere = { "The Ancien" };
    _world["Grotte"] = grotte;

    Location passage;
    passage.name = "Passage Secret";
    passage.description = "Un tunnel etroit qui remonte vers la surface.";
    passage.connectedLocations = { "Cour du Donjon" };
    passage.monstersHere = {};
    passage.itemsHere = {};
    _world["Passage Secret"] = passage;

    // 13. SOMBRE CORRIDOR (Zone Finale avant Boss)
    Location corridor;
    corridor.name = "Sombre corridor";
    corridor.description = "La derniere ligne droite. L'atmosphere est lourde.";
    corridor.connectedLocations = { "Grotte", "Petit renfoncement", "Salle du Trone" };

    // Verrouillage du Boss
    corridor.lockedPaths["Salle du Trone"] = "Clef Royale";

    // On met des monstres "difficiles" des zones précédentes ici
    corridor.monstersHere = {};
    _world["Sombre corridor"] = corridor;

    // 14. PETIT RENFONCEMENT (Item Colombe)
    Location renfoncement;
    renfoncement.name = "Petit renfoncement";
    renfoncement.description = "Une zone calme, loin du danger.";
    renfoncement.connectedLocations = { "Sombre corridor" };
    renfoncement.monstersHere = {};
    renfoncement.itemsHere = { "Colombe" };
    _world["Petit renfoncement"] = renfoncement;

    // 15. SALLE DU TRONE (Boss)
    Location trone;
    trone.name = "Salle du Trone";
    trone.description = "La fin du voyage. Un trone immense se dresse devant vous.";
    trone.connectedLocations = { "Sombre corridor" };
    trone.monstersHere = { "FilDeFer" }; // Le Boss Final
    trone.itemsHere = { "L'Artefact" };
    _world["Salle du Trone"] = trone;

    _currentLocationName = "Notre Cabane";
}

void Game::showGuide() {
    bool reading = true;
    int currentPage = 0;
    int totalPages = 3;

    while (reading) {
        Console::clear();

        // 1. Le titre
        Console::setColor(BRIGHT_YELLOW);
        Console::gotoXY(22, 2); // Légèrement décalé pour centrer
        std::cout << "=== GUIDE DE L'AVENTURIER ===";
        Console::setColor(WHITE);

        // 2. Le Nouveau Livre (Basé sur ton image)
        Console::gotoXY(0, 5);
        std::cout << "          ________________________   _________________________" << std::endl;
        std::cout << "      .-/|                        \\ /                        |\\-.      " << std::endl;
        std::cout << "      ||||                         |                         ||||      " << std::endl;
        std::cout << "      ||||                         |                         ||||      " << std::endl;
        std::cout << "      ||||                         |                         ||||      " << std::endl;
        std::cout << "      ||||                         |                         ||||      " << std::endl;
        std::cout << "      ||||                         |                         ||||      " << std::endl;
        std::cout << "      ||||                         |                         ||||      " << std::endl;
        std::cout << "      ||||                         |                         ||||      " << std::endl;
        std::cout << "      ||||                         |                         ||||      " << std::endl;
        std::cout << "      ||||                         |                         ||||      " << std::endl;
        std::cout << "      ||||                         |                         ||||      " << std::endl;
        std::cout << "      ||||                         |                         ||||      " << std::endl;
        std::cout << "      ||||                         |                         ||||      " << std::endl;
        std::cout << "      ||||                         |                         ||||      " << std::endl;
        std::cout << "      ||/=========================\\|/=========================\\||      " << std::endl;
        std::cout << "      `--------------------------~___~--------------------------'      " << std::endl;


        Console::setColor(CYAN); // Texte en bleu ciel pour la lisibilité

        if (currentPage == 0) {
            // PAGE 1 : Introduction & Contrôles
            Console::gotoXY(11, 7); std::cout << "Bienvenue, humain.";
            Console::gotoXY(11, 9); std::cout << "Vous etes tombe";
            Console::gotoXY(11, 10);std::cout << "dans l'Underground.";
            Console::gotoXY(11, 12);std::cout << "Votre but est de";
            Console::gotoXY(11, 13);std::cout << "remonter a la";
            Console::gotoXY(11, 14);std::cout << "surface.";
            Console::gotoXY(11, 16);std::cout << "Restez determine !";

            Console::gotoXY(37, 7); std::cout << "COMMANDES :";
            Console::gotoXY(37, 9); std::cout << "- Pav num pour";
            Console::gotoXY(37, 10);std::cout << "  les choix.";
            Console::gotoXY(37, 12);std::cout << "Appuyez sur Entree";
            Console::gotoXY(37, 13);std::cout << "  pour valider";
            Console::gotoXY(37, 15);std::cout << "- 0 pour Retour";
        }
        else if (currentPage == 1) {
            // PAGE 2 : Combat & Mercy
            Console::gotoXY(11, 7); std::cout << "--- COMBAT ---";
            Console::gotoXY(11, 9); std::cout << "Attaquez pour tuer.";
            Console::gotoXY(11, 10);std::cout << "Gagnez de l'EXP";
            Console::gotoXY(11, 11);std::cout << "et du LV.";
            Console::gotoXY(11, 13);std::cout << "Plus de LV =";
            Console::gotoXY(11, 14);std::cout << "Plus de degats";
            Console::gotoXY(11, 15);std::cout << "et plus de PV.";

            Console::gotoXY(37, 7); std::cout << "--- MERCY ---";
            Console::gotoXY(37, 9); std::cout << "Utilisez ACT pour";
            Console::gotoXY(37, 10);std::cout << "parler aux monstres.";
            Console::gotoXY(37, 12);std::cout << "Le monstre a une jauge";
            Console::gotoXY(37, 13);std::cout << "de MERCY. Plus la jauge";
            Console::gotoXY(37, 14);std::cout << "est remplie, plus il est";
            Console::gotoXY(37, 15);std::cout << "facile de l'epargner.";
        }
        else if (currentPage == 2) {
            // PAGE 3 : Stats & Items
            Console::gotoXY(11, 7); std::cout << "--- STATS ---";
            Console::gotoXY(11, 9); std::cout << "ATK : Votre force.";
            Console::gotoXY(11, 10);std::cout << "Arme : Bonus d'ATK";
            Console::gotoXY(11, 12);std::cout << "HP : Votre vie.";
            Console::gotoXY(11, 13);std::cout << "Si HP = 0, c'est";
            Console::gotoXY(11, 14);std::cout << "Game Over.";
            Console::gotoXY(11, 16);std::cout << "Dormez pour soigner.";

            Console::gotoXY(37, 7); std::cout << "--- ASTUCES ---";
            Console::gotoXY(37, 9); std::cout << "Une tour se dresse";
            Console::gotoXY(37, 10); std::cout << "derriere les arbres!";
            Console::gotoXY(37, 11);std::cout << "Peut-etre devriez-vous";
            Console::gotoXY(37, 12);std::cout << "y faire un tour...";
            Console::gotoXY(37, 14);std::cout << "Si les monstres ne vous ";
            Console::gotoXY(37, 15);std::cout << "ont pas fait du mal, ";
            Console::gotoXY(37, 16);std::cout << "envisagez de les ";
            Console::gotoXY(37, 17);std::cout << "epargner ou de fuire";
            Console::gotoXY(37, 18);std::cout << "le combat. ";
        }

        Console::setColor(WHITE);


        // 3. Instructions de navigation
        Console::gotoXY(15, 25);
        if (currentPage > 0) std::cout << "[1] Precedent   ";
        else                 std::cout << "                ";
        std::cout << "[0] FERMER      ";
        if (currentPage < totalPages - 1) std::cout << "[2] Suivant";
        else                              std::cout << "           ";

        // 4. Gestion des touches
        Console::gotoXY(35, 27);
        std::string input;
        std::cin >> input;

        if (input == "0") {
            reading = false;
        }
        else if (input == "1") {
            if (currentPage > 0) currentPage--;
        }
        else if (input == "2") {
            if (currentPage < totalPages - 1) currentPage++;
        }
    }
}

void Game::interactNPC() {
    Console::clear();

    // Vérification : Sommes-nous au bon endroit ?
    if (_currentLocationName != "Tour du Donjon") {
        std::cout << "Il n'y a personne a qui parler ici." << std::endl;
        Sleep(1000);
        return;
    }

    // DESSIN DU PNJ (Un petit fantôme mystérieux)
    Console::setColor(CYAN);
    Console::drawBox(10, 5, 60, 5);
    Console::gotoXY(15, 7);
    std::cout << "Un petit fantome flotte ici...";
    Console::setColor(WHITE);

    Console::gotoXY(2, 12);

    // CAS 1 : VICTOIRE (Joueur a l'Artefact + 0 Meurtres)
    if (_player->hasItem("L'Artefact")) {
        if (_player->getKilled() == 0) {
            Console::setColor(BRIGHT_YELLOW);
            std::cout << "- Fantome : Oh ! Tu as l'Artefact !" << std::endl;
            std::cout << "- Fantome : Et... je ne sens aucune poussiere sur tes mains." << std::endl;
            std::cout << "- Fantome : Tu as traverse l'enfer sans blesser personne." << std::endl;
            std::cout << "- Fantome : Tu es digne de connaitre la Verite." << std::endl;
            Sleep(3000);

            Console::clear();
            Console::drawBox(10, 10, 60, 5);
            Console::gotoXY(15, 12);
            std::cout << "*** FIN SECRETE : GARDIEN DE LA PAIX ***";
            _gameOver = true; // Fin du jeu
            system("pause");
            return;
        }
        else {
            // CAS 2 : ECHEC (Joueur a l'Artefact MAIS a tué des gens)
            Console::setColor(RED);
            std::cout << "- Fantome : Tu as l'Artefact..." << std::endl;
            std::cout << "- Fantome : Mais tes mains sont sales." << std::endl;
            std::cout << "- Fantome : Tu as tue " << _player->getKilled() << " monstres pour l'avoir." << std::endl;
            std::cout << "- Fantome : Va-t-en. Je n'ai rien pour toi." << std::endl;
            Console::setColor(WHITE);
        }
    }
    else {
        // CAS 3 : DÉBUT DE QUÊTE (Pas d'Artefact)
        if (!_player->hasItem("Carte")) {
            std::cout << "- Fantome : Psst... Tu cherches la sortie ?" << std::endl;
            std::cout << "- Fantome : Le Roi Papyrus garde un 'Artefact' dans sa salle." << std::endl;
            std::cout << "- Fantome : Rapporte-le moi sans verser une seule goutte de sang." << std::endl;
            std::cout << "- Fantome : Tiens, prends ca, ca pourrait aider." << std::endl;

            _player->addItem("Carte", 1);
            Console::setColor(GREEN);
            std::cout << "\n> Vous recevez : Carte !" << std::endl;
            Console::setColor(WHITE);
        }
        else {
            // CAS 4 : RAPPEL
            std::cout << "- Fantome : N'oublie pas : L'Artefact. Zero combat." << std::endl;
            std::cout << "- Fantome : Je compte sur toi." << std::endl;
        }
    }

    std::cout << "\n(Appuyez pour continuer...)" << std::endl;
    system("pause > nul");
}

Monster* Game::findMonsterInDB(std::string name) {
    for (auto m : _monsterDatabase) {
        if (m->getName() == name) {
            return m; // m est déjà un pointeur, on le retourne directement
        }
    }
    return nullptr;
}

void Game::displayStats() {
    std::cout << "\n=== STATISTIQUES ===" << std::endl;
    std::cout << "Nom: " << _player->getName() << std::endl;
    std::cout << "LV: " << _player->getKilled() << std::endl;
    std::cout << "HP: " << _player->getCurrentHp() << " / " << _player->getMaxHp() << std::endl;
    std::cout << "ATK: " << _player->getAtk() << std::endl;
    std::cout << "Victoires: " << _player->getVictories() << "/10" << std::endl;
    std::cout << "Monstres tues: " << _player->getKilled() << std::endl;
    std::cout << "Monstres epargnes: " << _player->getSpared() << std::endl;
    std::cout << "====================" << std::endl;
}

void Game::displayLocation() {
    Console::clear();
    Location& loc = _world[_currentLocationName];

    // --- 1. EN-TÊTE ---
    Console::setColor(BRIGHT_YELLOW);
    Console::drawBox(2, 1, 96, 3); // Grande boîte qui prend toute la largeur
    Console::gotoXY(40, 2);
    std::cout << "LIEU : " << loc.name;
    Console::setColor(WHITE);

    // --- 2. DESSIN ASCII (Gauche) ---
    // On appelle la fonction que tu as collée précédemment
    drawLocationArt(loc.name, 4, 6);

    // Séparateur vertical stylisé au milieu de l'écran
    Console::setColor(GRAY);
    for (int i = 5; i <= 20; i++) {
        Console::gotoXY(42, i);
        std::cout << "|";
    }
    Console::setColor(WHITE);

    // --- 3. INFORMATIONS (Droite) ---
    int rightX = 45; // Coordonnée X pour la colonne de droite

    Console::setColor(CYAN);
    Console::gotoXY(rightX, 6); std::cout << "[ INFORMATIONS ]";
    Console::setColor(WHITE);
    // On coupe le texte pour qu'il ne dépasse pas la boîte (50 de large max)
    printWrappedText(rightX, 7, 50, loc.description);

    // DANGERS
    Console::setColor(RED);
    Console::gotoXY(rightX, 10); std::cout << "[ DANGERS ]";
    Console::setColor(WHITE);
    if (loc.monstersHere.empty()) {
        Console::gotoXY(rightX + 2, 11); std::cout << "(Aucun)";
    }
    else {
        for (size_t i = 0; i < loc.monstersHere.size(); i++) {
            Console::gotoXY(rightX + 2, 11 + i); std::cout << "- " << loc.monstersHere[i];
        }
    }

    // ITEMS
    Console::setColor(BRIGHT_YELLOW);
    Console::gotoXY(rightX, 14); std::cout << "[ OBJETS DETECTES ]";
    Console::setColor(WHITE);
    if (loc.itemsHere.empty()) {
        Console::gotoXY(rightX + 2, 15); std::cout << "(Aucun)";
    }
    else {
        for (size_t i = 0; i < loc.itemsHere.size(); i++) {
            Console::gotoXY(rightX + 2, 15 + i); std::cout << "- " << loc.itemsHere[i];
        }
    }

    // CHEMINS
    Console::setColor(GREEN);
    Console::gotoXY(rightX, 18); std::cout << "[ CHEMINS DISPONIBLES ]";
    Console::setColor(WHITE);
    for (size_t i = 0; i < loc.connectedLocations.size(); i++) {
        Console::gotoXY(rightX + 2, 19 + i);
        std::cout << "- " << loc.connectedLocations[i];

        // Affichage du verrou si le chemin est bloqué
        if (loc.lockedPaths.count(loc.connectedLocations[i])) {
            Console::setColor(RED);
            std::cout << " [VERROUILLE]";
            Console::setColor(WHITE);
        }
    }

    // --- 4. MENU ACTIONS (Bas) ---
    Console::drawBox(2, 22, 96, 5); // Boîte horizontale en bas
    Console::gotoXY(4, 23);
    Console::setColor(GRAY);
    std::cout << "[ ACTIONS ]";
    Console::setColor(WHITE);

    // Affichage en colonnes
    Console::gotoXY(4, 24);  std::cout << "1. COMBATTRE !";
    Console::gotoXY(4, 25);  std::cout << "2. Ramasser objets";

    Console::gotoXY(25, 24); std::cout << "3. Voyager";
    Console::gotoXY(25, 25); std::cout << "4. Inventaire";

    Console::gotoXY(45, 24); std::cout << "5. Statistiques";
    Console::gotoXY(45, 25); std::cout << "6. Bestiaire";

    Console::gotoXY(65, 24); std::cout << "7. Guide de l'aventurier";

    if (_currentLocationName == "Tour du Donjon") {
        Console::setColor(CYAN);
        Console::gotoXY(65, 25); std::cout << "8. PARLER";
        Console::setColor(WHITE);
    }
    if (_currentLocationName == "Notre Cabane") {
        Console::setColor(CYAN);
        Console::gotoXY(65, 25); std::cout << "8. DORMIR";
        Console::setColor(WHITE);
    }
}

bool Game::displayInventory(Monster* target) {
    Console::clear();
    std::cout << "\n=== INVENTAIRE ===" << std::endl;
    const auto& inv = _player->getInventory();

    if (inv.empty()) {
        std::cout << "Votre poche est vide." << std::endl;
        return false;
    }

    // Affichage avec description dynamique
    int index = 1;
    std::vector<std::string> itemNames;

    for (const auto& [name, qty] : inv) {
        if (qty > 0) {
            std::cout << index << ". " << name << " (x" << qty << ") ";

            if (_itemLibrary.count(name)) {
                ItemData data = _itemLibrary[name];
                Console::setColor(GRAY);
                if (data.type == "HEAL") std::cout << "[Soigne " << data.value << " HP]";
                if (data.type == "ATK") std::cout << "[ATK +" << data.value << " permanent]";
                if (data.type == "HPMAX") std::cout << "[HP Max +" << data.value << "]";
                if (data.type == "MERCY") std::cout << "[Mercy +" << data.value << "%]";
                Console::setColor(WHITE);
            }
            std::cout << std::endl;

            itemNames.push_back(name); // On ajoute seulement ceux qu'on voit à la liste de choix
            index++;
        }
    }

    std::cout << "0. Retour" << std::endl;

    std::cout << "Choix : ";
    int choice;
    if (!(std::cin >> choice)) {
        std::cin.clear(); std::cin.ignore(1000, '\n'); return false;
    }

    if (choice > 0 && choice <= itemNames.size()) {
        std::string itemName = itemNames[choice - 1];
        ItemData data = _itemLibrary[itemName]; // Récupère les infos

        // --- LOGIQUE DES EFFETS ---
        bool itemConsumed = false;

        if (itemName == "Carte") {
            // On appelle la fonction de dessin
            drawWorldMap(_currentLocationName);
            return false; // FALSE = On ne consomme pas l'objet, on le garde !
        }
        else if (data.type == "HEAL") {
            _player->heal(data.value);
            std::cout << "> Vous mangez " << itemName << ". PV restaures." << std::endl;
            itemConsumed = true;
        }
        else if (data.type == "ATK") {
            _player->boostAtk(data.value);
            std::cout << "> Vous equipant de " << itemName << ", vous vous sentez plus fort." << std::endl;
            itemConsumed = true;
        }
        else if (data.type == "HPMAX") {
            _player->boostMaxHp(data.value);
            std::cout << "> Vous consommez " << itemName << ". Votre ame grandit !" << std::endl;
            itemConsumed = true;
        }
        else if (data.type == "MERCY") {
            // Cas spécial : Ne marche qu'en combat !
            if (target != nullptr) {
                target->modifyMercy(data.value);
                std::cout << "> Vous utilisez " << itemName << " sur le monstre." << std::endl;
                std::cout << "> Mercy augmente de " << data.value << "% !" << std::endl;
                itemConsumed = true;
            }
            else {
                std::cout << "> Impossible d'utiliser ca hors combat (pas de cible) !" << std::endl;
                system("pause");
                return false; // Pas consommé
            }
        }
        else if (data.type == "PEACE") {
            _peaceMode = true; // ACTIVATION PERMANENTE
            Console::setColor(CYAN);
            std::cout << "> Une aura de paix eternelle vous enveloppe." << std::endl;
            std::cout << "> Les monstres ne voudront plus se battre." << std::endl;
            Console::setColor(WHITE);
            itemConsumed = true;
        }

        // Si l'item a été utilisé avec succès, on le retire
        if (itemConsumed) {
            _player->useItem(itemName, 0); // Le 0 ne sert plus car on a géré l'effet avant
            return true;
        }
    }
    return false;
}

void Game::hunt() {
    Location& loc = _world[_currentLocationName];

    // 1. Vérifier s'il reste des monstres
    if (loc.monstersHere.empty()) {
        Console::clear();
        Console::drawBox(10, 10, 40, 5);
        Console::gotoXY(15, 12);
        std::cout << "Mais personne n'est venu...";
        Sleep(2000);
        return;
    }

    // 2. Choisir un monstre au hasard
    int randIndex = Utils::randomInt(0, loc.monstersHere.size() - 1);
    std::string monsterName = loc.monstersHere[randIndex];

    Monster* mModel = findMonsterInDB(monsterName);

    if (mModel) {
        // --- MODIFICATION POLYMORPHISME ---
        // On clone le monstre depuis la base de données (ça peut être un Boss, Miniboss ou Normal)
        Monster* combatInstance = mModel->clone();

        // 3. ON LANCE LE COMBAT (on déréférence le pointeur avec *)
        bool won = combatLoop(*combatInstance);

        if (won) {
            // 4. Si gagné, on supprime ce monstre spécifique de la liste du lieu
            loc.monstersHere.erase(loc.monstersHere.begin() + randIndex);
        }
        else if (!_gameOver) {
            // Si on fuit ou qu'on ne l'ajoute pas au bestiaire, on libère la mémoire
            delete combatInstance;
        }
    }
    else {
        std::cout << "\nErreur : Monstre " << monsterName << " introuvable." << std::endl;
        system("pause");
    }
}

void Game::searchItem() {
    Location& loc = _world[_currentLocationName];
    Console::clear();

    if (loc.itemsHere.empty()) {
        std::cout << "\nIl n'y a plus rien ici." << std::endl;
    }
    else {
        std::cout << "\nVous trouvez : " << std::endl;
        // On ramasse tout
        for (const auto& item : loc.itemsHere) {
            std::cout << "- " << item << std::endl;
            _player->addItem(item, 1);
        }
        loc.itemsHere.clear(); // On vide le sol
        std::cout << "\nTout a ete ajoute a l'inventaire !" << std::endl;
    }
    std::cout << "\n(Appuyez pour continuer...)" << std::endl;
    system("pause > nul");
}

bool Game::isMonsterDefeated(std::string name) {
    for (const auto& m : _bestiary) {
        if (m->getName() == name) { // On met une flèche ici
            return true;
        }
    }
    return false;
}

void Game::travel() {
    Location& loc = _world[_currentLocationName];
    Console::clear();

    std::cout << "\n--- VOYAGE ---" << std::endl;
    std::cout << "Ou voulez-vous aller ?" << std::endl;

    for (size_t i = 0; i < loc.connectedLocations.size(); i++) {
        std::string dest = loc.connectedLocations[i];
        std::cout << i + 1 << ". " << dest;
        if (loc.lockedPaths.count(dest)) {
            Console::setColor(RED); std::cout << " [VERROUILLE]"; Console::setColor(WHITE);
        }
        std::cout << std::endl;
    }
    std::cout << "0. Annuler" << std::endl;

    int choice;
    if (!(std::cin >> choice)) {
        std::cin.clear(); std::cin.ignore(1000, '\n'); choice = 0;
    }

    if (choice > 0 && choice <= loc.connectedLocations.size()) {
        std::string dest = loc.connectedLocations[choice - 1];

        // --- EVENEMENT MINIBOSS (GROTTE -> SOMBRE CORRIDOR) ---
        if (_currentLocationName == "Grotte" && dest == "Sombre corridor") {
            // Si le Golem n'a PAS encore été vaincu
            if (!isMonsterDefeated("Golem")) {
                Console::clear();
                Console::setColor(RED);
                Console::drawBox(10, 5, 60, 5);
                Console::gotoXY(15, 7);
                std::cout << "UN GOLEM DE PIERRE BLOQUE LE PASSAGE !";
                Console::setColor(WHITE);
                Sleep(2000);

                // On charge le monstre depuis la DB
                Monster* bossModel = findMonsterInDB("Golem");
                if (bossModel) {
                    Monster* bossInstance = bossModel->clone(); // On utilise clone() !
                    // ON LANCE LE COMBAT FORCE
                    combatLoop(*bossInstance);

                    // VERIFICATION APRES COMBAT
                    // Si le joueur est mort, le Game Over est géré dans run()
                    // Si le joueur est vivant, on regarde si le boss est dans le bestiaire
                    if (isMonsterDefeated("Golem")) {
                        std::cout << "\nLe chemin est libre..." << std::endl;
                        Sleep(1000);
                        // On laisse le code continuer vers le déplacement ci-dessous
                    }
                    else {
                        // Le joueur a fui ou perdu (si on gère la fuite un jour)
                        return;
                    }
                }
                else {
                    std::cout << "Erreur : Golem introuvable dans la DB." << std::endl;
                    return;
                }
            }
        }
        // ------------------------------------------------------

        // --- VERIFICATION DU VERROU (CLEFS) ---
        if (loc.lockedPaths.count(dest)) {
            std::string keyNeeded = loc.lockedPaths[dest];
            if (_player->hasItem(keyNeeded)) {
                Console::setColor(GREEN);
                std::cout << "\n> Vous utilisez " << keyNeeded << " pour deverrouiller le passage !" << std::endl;
                Console::setColor(WHITE);
                _player->useItem(keyNeeded, 0);
                loc.lockedPaths.erase(dest);
                Sleep(1500);
            }
            else {
                Console::setColor(RED);
                std::cout << "\n> C'est verouille ! Il faut : " << keyNeeded << std::endl;
                Console::setColor(WHITE);
                std::cout << "\n(Appuyez pour continuer...)" << std::endl;
                system("pause > nul");
                return;
            }
        }

        // DEPLACEMENT
        std::cout << "\nVous marchez vers " << dest << "..." << std::endl;
        Sleep(1000);
        _currentLocationName = dest;
    }
}

void Game::displayBestiary() {
    std::cout << "\n=== BESTIAIRE ===" << std::endl;
    if (_bestiary.empty()) {
        std::cout << "(Vide... allez combattre !)" << std::endl;
    }
    else {
        for (const auto& m : _bestiary) {
            // On met des flèches à la place des points
            std::cout << "- " << m->getName() << " (" << m->getMaxHp() << " HP) ";
            if (m->isAlive()) std::cout << "[EPARGNE]";
            else std::cout << "[TUE]";
            std::cout << std::endl;
        }
    }
}

void Game::startCombat() {
    if (_monsterDatabase.empty()) return;

    // Tirer un monstre au hasard
    int randIndex = Utils::randomInt(0, _monsterDatabase.size() - 1);

    // --- MODIFICATION POLYMORPHISME ---
    // On clone le monstre de la base de données
    Monster* currentMonster = _monsterDatabase[randIndex]->clone();

    // On lance le combat
    bool won = combatLoop(*currentMonster);

    // Si on a fui le combat (non ajouté au bestiaire), on nettoie la mémoire
    if (!won && !_gameOver) {
        delete currentMonster;
    }
}

bool Game::combatLoop(Monster& currentMonster) {
    bool combatActive = true;
    MonsterCategory cat = currentMonster.getCategory();


    if (cat == MonsterCategory::BOSS) {
        Sound::play("boss.mp3");       // Musique boss
    }
    else if (cat == MonsterCategory::MINIBOSS) {
        Sound::play("miniboss.mp3");   // Musique miniboss
    }
    else {
        Sound::play("fight.mp3");     // Musique Normale
    }

    // 2. MESSAGE D'INTRODUCTION (LORE)
    std::string lastMessage;
    std::string loreText = currentMonster.getLore();

    // Si le lore est vide ou n'existe pas, on met un message par défaut
    if (loreText.empty() || loreText == "-") {
        lastMessage = "Un " + currentMonster.getName() + " apparait !";
    }
    else {
        lastMessage = loreText;
    }

    while (combatActive && !_gameOver) {
        Console::clear();
        if (_peaceMode) {
            currentMonster.modifyMercy(100);
        }

        // --- 1. DESSIN DE LA SCENE ---

        drawMonsterArt(currentMonster.getName(), 65, 3);

        Console::gotoXY(24, 6);
        Console::setColor(BRIGHT_RED);
        std::cout << currentMonster.getName();
        Console::setColor(WHITE);

        Console::gotoXY(24, 7);
        Console::drawHealthBar(currentMonster.getCurrentHp(), currentMonster.getMaxHp(), 15);

        Console::gotoXY(42, 7);
        std::cout << "Mercy: ";
        if (currentMonster.getMercy() >= 100) {
            Console::setColor(BRIGHT_YELLOW);
        } 
        std::cout << currentMonster.getMercy() << "%";
        Console::setColor(WHITE);


        // --- 2. BOITE DE DIALOGUE ---
        Console::drawBox(2, 10, 60, 8);
        printWrappedText(4, 12, 55, "* " + lastMessage);


        // --- 3. HUD JOUEUR ---
        Console::gotoXY(2, 20);
        Console::setColor(BRIGHT_YELLOW);
        std::cout << _player->getName();
        Console::setColor(WHITE);

        std::cout << "   LV 1   HP ";
        Console::drawHealthBar(_player->getCurrentHp(), _player->getMaxHp(), 10);
        std::cout << " " << _player->getCurrentHp() << " / " << _player->getMaxHp();


        // --- 4. MENU ACTIONS ---
        Console::gotoXY(2, 23);
        std::cout << "[1] COMBAT   [2] ACTION   [3] OBJET   [4] CLEMENCE";

        Console::gotoXY(2, 25);
        std::cout << "CHOIX : ";

        std::string input;
        std::cin >> input;

        if (input == "k") {
            lastMessage = "[DEBUG] INSTANT KILL ! Le monstre meurt subitement.";

            // On affiche le message de victoire forcé
            Console::clear();
            Console::gotoXY(10, 10);
            Console::setColor(RED);
            std::cout << "*** DEBUG KILL ***" << std::endl;
            Console::setColor(WHITE);

            currentMonster.takeDamage(9999);
            _player->incrementKilled();
            _bestiary.push_back(&currentMonster);

            Sound::stop();
            Sleep(1000);
            return true;
        }

        // TOUCHE M : MERCY INSTANTANÉ
        if (input == "m") {
            lastMessage = "[DEBUG] INSTANT MERCY ! Le monstre devient pacifiste.";

            // On affiche le message de victoire forcé
            Console::clear();
            Console::gotoXY(10, 10);
            Console::setColor(BRIGHT_YELLOW);
            std::cout << "*** DEBUG MERCY ***" << std::endl;
            Console::setColor(WHITE);

            _player->incrementSpared();
            _bestiary.push_back(&currentMonster);

            Sound::stop();
            Sleep(1000);
            return true;
        }

        // 2. on essaie de convertir en nombre (sauf les codes debug)
        int choice = 0;
        try {
            choice = std::stoi(input); // Convertit string en int
        }
        catch (...) {
            choice = 0;
        }

        bool turnEnded = false;

        switch (choice) {
        case 1: // FIGHT
        {
            // Animation
            Console::gotoXY(26, 4); 
            Console::setColor(RED);
            std::cout << " /  " << std::endl;
            Console::gotoXY(25, 5);
            std::cout << "/__ " << std::endl;
            Sleep(200);
            Console::setColor(WHITE); // Reset couleur immédiat

            // On positionne le curseur en bas pour que le texte de l'attaque ne casse pas le dessin
            Console::gotoXY(2, 27);
            _player->attack(currentMonster);

            // CORRECTION : PAUSE POUR LIRE LES DÉGÂTS
            //std::cout << "\n(Appuyez pour continuer...)" << std::endl;
            system("pause > nul"); // Pause sans afficher "Appuyez sur une touche..." par défaut

            if (!currentMonster.isAlive()) {
                _player->incrementKilled();
                lastMessage = "VICTOIRE ! " + currentMonster.getName() + " est reduit en poussiere.\n   \n                         *** LV UP ! ***\n                     Vous passez au niveau " + std::to_string(_player->getKilled());
                
                if (_player->getKilled() % 3 == 0) {
                    _player->boostMaxHp(10);
                    _player->boostAtk(3);
                    lastMessage = "VICTOIRE ! " + currentMonster.getName() + " est reduit en poussiere.\n   \n                         *** LV UP ! ***\n                     Vous passez au niveau " + std::to_string(_player->getKilled()) + "\n\n                      Votre puissance déborde ! \n                          PV Max + 10\n                          ATK + 3";

                }
                Console::setColor(BRIGHT_YELLOW);
                
                Console::clear();
                Console::gotoXY(10, 10);
                std::cout << lastMessage << std::endl;
                
                _bestiary.push_back(&currentMonster);

                Sound::stop();
                system("pause > nul");
                return true;
            }
            else {
                lastMessage = "Le monstre a encaisse le coup.";
            }
            turnEnded = true;
            break;
        }

        case 2: // ACT
        {
            Console::clear();
            Console::drawBox(2, 2, 40, 10);
            std::vector<std::string> actions = currentMonster.getAvailableActions();

            Console::gotoXY(4, 3); std::cout << "--- ACTION ---";
            for (size_t i = 0; i < actions.size(); i++) {
                Console::gotoXY(4, 5 + i);
                std::cout << i + 1 << ". " << actions[i];
            }
            Console::gotoXY(4, 5 + actions.size() + 1);
            std::cout << "Choix: ";
            int actChoice;
            std::cin >> actChoice;

            if (actChoice > 0 && actChoice <= actions.size()) {
                std::string chosenActID = actions[actChoice - 1];
                if (_actCatalogue.find(chosenActID) != _actCatalogue.end()) {
                    ActionEffect effect = _actCatalogue[chosenActID];
                    lastMessage = effect.text;
                    currentMonster.modifyMercy(effect.mercyImpact);
                    turnEnded = true;
                }
            }
            else {
                lastMessage = "Vous hesitez...";
            }
            break;
        }

        case 3: // ITEM
        {
            Console::clear(); // On nettoie l'écran pour l'inventaire
            if (displayInventory(&currentMonster)) {
                //lastMessage = "Vous mangez un item. HP recuperes.";
                turnEnded = true;
                // Pause pour voir le résultat de l'item
                std::cout << "\n(Appuyez pour continuer...)" << std::endl;
                system("pause > nul");
            }
            else {
                lastMessage = "L'inventaire est referme.";
            }
            break;
        }

        case 4: // MERCY
        {
            if (currentMonster.canBeSpared()) {
                lastMessage = "EPARGNE ! Vous etes un vrai pacifiste.";
                Console::clear();
                Console::gotoXY(10, 10);
                Console::setColor(BRIGHT_YELLOW);
                std::cout << "*** " << lastMessage << " ***" << std::endl;
                Console::setColor(WHITE);
                _player->incrementSpared();
                _bestiary.push_back(&currentMonster);

                Sound::stop();
                system("pause > nul");
                return true;
            }
            else {
                lastMessage = "Le monstre refuse d'etre epargne.";
                turnEnded = true;
            }
            break;
        }
        default: lastMessage = "Mauvaise touche..."; break;
        }

        // --- TOUR DU MONSTRE ---
        if (combatActive && turnEnded) {

            // 1. PETITE ANIMATION DANS LA BOITE
            Console::gotoXY(4, 30);
            std::cout << "Préparez vous à defendre !";
            Sleep(500);

            Console::gotoXY(2, 27);
            std::cout << "                                                           "; 
            Console::gotoXY(2, 28);
            std::cout << "                                                           ";

            // 3. AFFICHAGE DE L'ATTAQUE DU MONSTRE
            //Console::gotoXY(2, 27);
            //currentMonster.attack(*_player);

            // --- DANS LA BOUCLE DE COMBAT (Tour du monstre) ---

        // 1. CHOIX DE L'ATTAQUE (1=Haut, 2=Bas, 3=Gauche, 4=Droite, 5=Frontal)
            int atkType = Utils::randomInt(1, 5);
            char requiredKey = ' ';
            std::string directionText = "";

            Console::clear();
            Console::drawBox(10, 4, 60, 10); // Un cadre pour l'action

            // 2. DEFINITION DE LA CONTRE-ATTAQUE
            // Le joueur doit faire l'OPPOSE de l'attaque
            switch (atkType) {
            case 1: // Attaque vient du HAUT (On doit aller en BAS)
                directionText = "HAUT ( v )";
                requiredKey = '2'; // Touche Bas
                Console::gotoXY(35, 6); std::cout << "  |  ";
                Console::gotoXY(35, 7); std::cout << "  v  ";
                Console::gotoXY(35, 8); std::cout << "     ";
                break;
            case 2: // Attaque vient du BAS (On doit aller en HAUT)
                directionText = "BAS ( ^ )";
                requiredKey = '8'; // Touche Haut
                Console::gotoXY(35, 6); std::cout << "     ";
                Console::gotoXY(35, 7); std::cout << "  ^  ";
                Console::gotoXY(35, 8); std::cout << "  |  ";
                break;
            case 3: // Attaque vient de GAUCHE (On doit aller a DROITE)
                directionText = "GAUCHE ( -> )";
                requiredKey = '6'; // Touche Droite
                Console::gotoXY(30, 7); std::cout << "--->     ";
                break;
            case 4: // Attaque vient de DROITE (On doit aller a GAUCHE)
                directionText = "DROITE ( <- )";
                requiredKey = '4'; // Touche Gauche
                Console::gotoXY(30, 7); std::cout << "     <---";
                break;
            case 5: // Attaque FRONTALE (On doit BLOQUER)
                directionText = "FRONTAL ( ! )";
                requiredKey = '5'; // Touche Centre (Bloquer)
                Console::gotoXY(35, 6); std::cout << " .!. ";
                Console::gotoXY(35, 7); std::cout << "( O )";
                Console::gotoXY(35, 8); std::cout << " `!' ";
                break;
            }

            Console::gotoXY(12, 5);
            Console::setColor(BRIGHT_RED);
            std::cout << "ATTAQUE : " << directionText;
            Console::setColor(WHITE);

            Console::gotoXY(20, 12);
            if (atkType == 5) std::cout << "[5] BLOQUER !";
            else              std::cout << "ESQUIVEZ A L'OPPOSE !";


            // 3. BARRE DE TEMPS (QTE)
            bool hasReacted = false;
            char input = ' ';
            int timeLimit = 25; // Normal : ~1.0 seconde
            MonsterCategory cat = currentMonster.getCategory();

            if (cat == MonsterCategory::MINIBOSS) {
                timeLimit = 19; // MiniBoss : ~0.75 seconde
            }
            else if (cat == MonsterCategory::BOSS) {
                timeLimit = 13; // Boss : ~0.5 seconde (Très rapide !)
            }

            Console::gotoXY(20, 10);
            std::cout << "[";
            for (int i = 0; i < timeLimit; i++) std::cout << " "; // Espaces vides
            std::cout << "]";

            // Boucle de temps
            for (int t = 0; t < timeLimit; t++) {
                // Remplissage progressif (ou effacement, comme tu préfères)
                // Ici je fais une barre qui se remplit de gauche à droite
                Console::gotoXY(21 + t, 10);
                std::cout << ">";

                if (_kbhit()) {
                    input = _getch(); // Récupère la touche sans attendre Entrée
                    hasReacted = true;
                    break;
                }
                Sleep(40); // Vitesse du timer
            }

            // 4. RESOLUTION
            bool success = false;

            // On vérifie si la touche est la bonne
            if (hasReacted && input == requiredKey or hasReacted && input == 'e') {
                success = true;
            }

            if (success) {
                Console::setColor(GREEN);
                Console::gotoXY(25, 15);
                if (atkType == 5) std::cout << ">>> PARADE REUSSIE ! <<<";
                else              std::cout << ">>> ESQUIVE REUSSIE ! <<<";

                Console::setColor(WHITE);
                Sleep(800);
                // Le monstre ne fait pas de dégâts ce tour-ci
            }
            else {
                Console::setColor(RED);
                Console::gotoXY(20, 13);
                if (!hasReacted) std::cout << ">>> TROP LENT ! <<<";
                else             std::cout << ">>> MAUVAISE DIRECTION ! <<<";

                Console::setColor(WHITE);
                Sleep(800);

                // Le monstre frappe
                currentMonster.attack(*_player);
            }

            // Pause pour lire les dégâts reçus
            std::cout << "\n(Appuyez pour continuer...)" << std::endl;
            system("pause > nul");

            if (!_player->isAlive()) {
                Sound::stop();
                Sound::play("dead.mp3");
                Console::clear();
                Console::setColor(RED);
                Console::drawBox(10, 8, 40, 7);
                Console::gotoXY(15, 10);
                std::cout << "GAME OVER";
                Console::gotoXY(15, 12);
                std::cout << "Restez determine...";
                Console::setColor(WHITE);
                _gameOver = true;
                system("pause > nul");
                return false;
            }
        }
    }
    Console::setColor(WHITE);
    Sound::stop();
    return false;
}

void Game::run() {
    system("mode con cols=100 lines=30");

    Console::clear();
    Console::gotoXY(10, 10);
    std::cout << "Entrez le nom du joueur : ";
    std::string name;
    std::cin >> name;
    _player = new Player(name);

    loadCatalogs();
    loadFiles();
    initWorld();

    bool running = true;
    while (running && !_gameOver) {
        // Condition de victoire globale
        if (_player->getVictories() >= 10) {
            Console::clear();
            Console::setColor(BRIGHT_YELLOW);
            Console::drawBox(10, 8, 60, 7);
            Console::gotoXY(20, 11);
            std::cout << "*** FIN DE LA PARTIE ***";

            // Logique des fins
            Console::gotoXY(15, 13);
            if (_player->getKilled() == 0) {
                std::cout << "Fin PACIFISTE : Vous etes l'espoir du sous-sol.";
            }
            else if (_player->getSpared() == 0) {
                Console::setColor(RED);
                std::cout << "Fin GENOCIDAIRE : Mais personne n'est venu...";
            }
            else {
                std::cout << "Fin NEUTRE : Vous avez survecu.";
            }
            Console::setColor(WHITE);

            Console::gotoXY(0, 20);
            system("pause");
            running = false;
            break;
        }

        // Affichage du menu principal via la nouvelle fonction
        displayLocation();

        Sound::play("exploration.mp3");

        Console::gotoXY(2, 28);
        std::cout << "Votre choix :       ";
        Console::gotoXY(16, 28);            

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear(); std::cin.ignore(1000, '\n'); choice = 0;
        }

        switch (choice) {
        case 1: hunt(); break;        // Combat local
        case 2: searchItem(); break;  // Ramasser
        case 3: travel(); break;      // Voyager

        case 4: // Inventaire
            Console::clear();
            displayInventory();
            std::cout << "\n(Appuyez pour continuer...)" << std::endl;
            system("pause > nul");
            break;
        case 5: // Stats
            Console::clear();
            displayStats();
            std::cout << "\n(Appuyez pour continuer...)" << std::endl;
            system("pause > nul");
            break;
        case 6: // Bestiaire
            Console::clear();
            displayBestiary();
            std::cout << "\n(Appuyez pour continuer...)" << std::endl;
            system("pause > nul");
            break;
        case 7:
            showGuide();
            break;

        case 8:
            
            if (_currentLocationName == "Tour du Donjon") {
                interactNPC();
            }

            if (_currentLocationName == "Notre Cabane") {
                Console::clear();

                // Petite animation ASCII de sommeil
                Console::gotoXY(15, 10); std::cout << "      z";
                Sleep(500);
                std::cout << "Z";
                Sleep(500);
                std::cout << "z";
                Sleep(500);
                std::cout << "Z ...";
                Sleep(1000);

                // On soigne le joueur
                _player->healFull();

                Console::clear();
                Console::gotoXY(10, 10);
                Console::setColor(BRIGHT_YELLOW);
                std::cout << "*** PV RESTAURES ! ***";
                Console::gotoXY(10, 12);
                std::cout << "Vous vous reveillez en pleine forme.";
                std::cout << " (HP: " << _player->getMaxHp() << "/" << _player->getMaxHp() << ")";
                Console::setColor(WHITE);

                Console::gotoXY(10, 15);
                system("pause");
                continue;
            }
            break;

        default: break;
        }
    }
}

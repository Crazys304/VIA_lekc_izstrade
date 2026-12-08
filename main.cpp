#include <iostream>
#include "functions.h"
#include <fstream>
#include "database.h"
using namespace std;

// Galvenā funkcija - ievade/izvade un salīdzina pilotu datus
int main() {
    int maxDrivers = 0; // Tagad braucēju skaitu iegūst no config faila
    string dbPath = "";

    ifstream cfg("../config.txt"); // atver failu
    cfg >> maxDrivers >> dbPath;     // nolasa skaitli un faila nosaukumu

    // Validācija: ja fails nav atrasts vai skaitlis <= 0
    if (maxDrivers <= 0 || dbPath == "") {
        cout << "Kluda: nepareizs config.txt!" << endl;
        return 1;
    }

    // Atver datubāzi un izpilda automātiskās migrācijas
    sqlite3* db = openDb("../" + dbPath);
    if (db == nullptr || runMigrations(db) < 0) {
        cout << "Kluda: neizdevas sagatavot datubazi!" << endl;
        return 1;
    }

    string* names = new string[maxDrivers]; // Braucēju vārdu arrays
    int* points = new int[maxDrivers]; // Punktu arrays

    cout << "=== F1 Rezultati ===" << endl;

    // Ievada vārdu un punktus katram braucējam
    for (int i = 0; i < maxDrivers; i++) {
        cout << "Ievadi pilota vardu: " << "\n";
        cin >> names[i];

        // Pārbauda, vai vārds nesatur ciparus vai citas rakstzīmes
        while (!isValidName(names[i])) {
            cout << "Varda nedrikst but cipari, megini velreiz: " << "\n";
            cin >> names[i];
        }

        // Pārbauda, vai vārds nav jau izmantots
        while (isNameTaken(names, i, names[i])) {
            cout << "Sis vards jau ir izmantots, megini citu" << "\n";
            cin >> names[i];
        }

        cout << "Ievadi punktus: " << "\n";
        cin >> points[i];
        // Ja punkti nav derīgs skaitlis, liks ievadīt vēlreiz
        while (!cin.good()) {
            cin.clear();
            cin.ignore(256, '\n');
            cout << "Nederiga ievade, megini velreiz: " << "\n";
            cin >> points[i];
        }
    }

    // Izvade
    cout << "\n";
    cout << "========================" << "\n";
    printAll(names, points, maxDrivers);
    cout << names[findMaxIndex(points, maxDrivers)] << " ir lideris" << "\n";
    cout << names[findMinIndex(points, maxDrivers)] << " ir pedejais" << "\n";
    cout << "Videjie punkti: " << average(points, maxDrivers) << endl;
    cout << "========================" << "\n";

    // Saglabā braucējus datubāzē
    for (int i = 0; i < maxDrivers; i++) {
        saveDriver(db, names[i], points[i]);
    }
    closeDb(db);
    cout << "Dati saglabati datubaze (" << dbPath << ")!" << endl;

    delete[] names;
    delete[] points;
    return 0;
}
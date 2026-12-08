#include <cassert>
#include <iostream>
#include "functions.h"
#include "database.h"
using namespace std;

int main() {
    int p[3] = {10, 30, 20};

    assert(findMaxIndex(p, 3) == 1);
    assert(findMinIndex(p, 3) == 0);
    assert(average(p, 3) == 20.0);

    assert(isValidName("Max"));
    assert(!isValidName("Max1"));

    string names[2] = {"Max", "Lando"};
    assert(isNameTaken(names, 2, "Max"));
    assert(!isNameTaken(names, 2, "Oscar"));

    // Datubāzes migrāciju tests (":memory:" ir īslaicīga DB operatīvajā atmiņā)
    sqlite3* db = openDb(":memory:");
    assert(db != nullptr);
    assert(getSchemaVersion(db) == 0);
    assert(runMigrations(db) == 2); // tukšai DB izpildās abas migrācijas
    assert(getSchemaVersion(db) == 2);
    assert(runMigrations(db) == 0); // otrreiz nedara neko
    closeDb(db);

    cout << "Visi testi OK" << endl;
    return 0;
}

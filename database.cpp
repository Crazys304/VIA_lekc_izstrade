#include <iostream>
#include "database.h"
using namespace std;

// Migrāciju saraksts. Vecās migrācijas nelabo, jo citās DB tās jau ir izpildītas
static const char* MIGRATIONS[] = {
    // 1. migrācija: izveido pilotu tabulu
    "CREATE TABLE drivers ("
    "id INTEGER PRIMARY KEY AUTOINCREMENT, "
    "name TEXT NOT NULL, "
    "points INTEGER NOT NULL);",

    // 2. migrācija: pievieno komandas kolonnu
    "ALTER TABLE drivers ADD COLUMN team TEXT;"
};
static const int MIGRATION_COUNT = 2;

sqlite3* openDb(const string& path) {
    sqlite3* db = nullptr;
    if (sqlite3_open(path.c_str(), &db) != SQLITE_OK) {
        cerr << "Neizdevas atvert DB: " << sqlite3_errmsg(db) << "\n";
        sqlite3_close(db);
        return nullptr;
    }
    return db;
}

void closeDb(sqlite3* db) {
    sqlite3_close(db);
}

int getSchemaVersion(sqlite3* db) {
    sqlite3_exec(db,
        "CREATE TABLE IF NOT EXISTS schema_migrations (version INTEGER);",
        nullptr, nullptr, nullptr);

    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db,
        "SELECT COALESCE(MAX(version), 0) FROM schema_migrations;",
        -1, &stmt, nullptr);

    int version = 0;
    if (sqlite3_step(stmt) == SQLITE_ROW) {
        version = sqlite3_column_int(stmt, 0);
    }
    sqlite3_finalize(stmt);
    return version;
}

int runMigrations(sqlite3* db) {
    int current = getSchemaVersion(db);
    int applied = 0;

    for (int i = current; i < MIGRATION_COUNT; i++) {
        char* err = nullptr;
        if (sqlite3_exec(db, MIGRATIONS[i], nullptr, nullptr, &err) != SQLITE_OK) {
            cerr << "Migracija " << (i + 1) << " neizdevas: " << err << "\n";
            sqlite3_free(err);
            return -1;
        }
        string sql = "INSERT INTO schema_migrations (version) VALUES (" + to_string(i + 1) + ");";
        sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
        applied++;
    }
    return applied;
}

void saveDriver(sqlite3* db, const string& name, int points) {
    string sql = "INSERT INTO drivers (name, points) VALUES ('" + name + "', " + to_string(points) + ");";
    sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
}
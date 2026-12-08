#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include "sqlite3.h"
using namespace std;

sqlite3* openDb(const string& path);
void closeDb(sqlite3* db);
int getSchemaVersion(sqlite3* db);
int runMigrations(sqlite3* db);
void saveDriver(sqlite3* db, const string& name, int points);

#endif
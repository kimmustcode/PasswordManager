#ifndef DATABASE_H
#define DATABASE_H 

#include "sqlite3.h"

// Entry Commands
int addEntry(const char username[], const char password[], sqlite3* DB);
char* retrieveEntry(const char username[], sqlite3* DB);
char* retrieveAllEntry(sqlite3* DB);
int deleteEntry(const char id[], sqlite3* DB);
int deleteAllEntry(sqlite3* DB);

// Users Commands
char* retrieveUsers(sqlite3* DB);
int addUser(const char username[], const char password[], sqlite3* DB);
int verifyUser(const char username[], const char password[], sqlite3* DB);

// DB commands
sqlite3* initializeDB();

#endif 
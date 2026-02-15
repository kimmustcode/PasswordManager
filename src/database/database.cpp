#include "database.h"
#include <string>
#include <iostream> 
#include "sqlite3.h"
#include <cstring>
#include "../src/core/encryption.h"

//TODO:  CLEAN UP make readable

// Adds an entry to the vault given a username and password
int addEntry(const char username[], const char password[], sqlite3* DB){
    sqlite3_stmt* statement; 
    const char* sql = "INSERT INTO PASSWORDS (USERNAME, PASSWORD)   VALUES   (? , ?);";

    sqlite3_prepare_v2(DB, sql, -1, &statement, NULL); 

    // bind the two values to the statement 
    sqlite3_bind_text(statement, 1, username, -1, SQLITE_STATIC); 
    sqlite3_bind_text(statement, 2, password, -1, SQLITE_STATIC); 

    int check = sqlite3_step(statement);
    
    // finalize to not leak memory 
    sqlite3_finalize(statement);

    return check; 
}

// returns all stored entries
char* retrieveAllEntry(sqlite3* DB){
    sqlite3_stmt* statement; 
    char* temp; 
    const char* sql = "SELECT * FROM PASSWORDS";
    
    // Prepares statement and then bind the inputted username to the ? 
    sqlite3_prepare_v2(DB, sql, -1, &statement, NULL); 

    
    while(sqlite3_step(statement) == SQLITE_ROW){
        const unsigned char* userText = sqlite3_column_text(statement, 1);
        const unsigned char* passText = sqlite3_column_text(statement, 2);
        const unsigned char* idNum = sqlite3_column_text(statement, 0);

        printf("id: %s\n", idNum); 
        printf("user: %s\n", userText); 
        printf("pass: %s\n\n------------------------------------\n", passText); 

    } 
    // finalize to not leak memory 
    sqlite3_finalize(statement);
    return temp; 
}

// retrieve all vault entries that match username (need to add name of website)
char* retrieveEntry(const char username[], sqlite3* DB){
    sqlite3_stmt* statement; 
    char* temp; 
    const char* sql = "SELECT PASSWORD FROM PASSWORDS WHERE USERNAME= ? ";
    
    // Prepares statement and then bind the inputted username to the ? 
    int rc = sqlite3_prepare_v2(DB, sql, -1, &statement, NULL); 
    sqlite3_bind_text(statement, 1, username, -1, SQLITE_STATIC); 

    
    while(sqlite3_step(statement) == SQLITE_ROW){
        const unsigned char* passText = sqlite3_column_text(statement, 0);

        printf("user: %s\n", username); 
        printf("pass: %s\n\n------------------------------------\n", passText); 

    } 
    // finalize to not leak memory 
    sqlite3_finalize(statement);
    return temp; 
}

// delete entry given id 
int deleteEntry(const char id[], sqlite3* DB){ 
    sqlite3_stmt* statement; 
    const char* sql = "DELETE FROM PASSWORDS WHERE ID= ? ";
    sqlite3_prepare_v2(DB, sql, -1, &statement, NULL); 
    sqlite3_bind_text(statement, 1, id, -1, SQLITE_STATIC); 

    int check = sqlite3_step(statement);

    sqlite3_finalize(statement);
    return check;
}

// Finds the user in the users database and checks to see if password matches. 
int verifyUser(const char username[], const char password[], sqlite3* DB){
    sqlite3_stmt* statement; 
    int verify = 0; 

    // returns the hashed password that matches the username
    const char* sql = "SELECT PASSWORD FROM USERS WHERE USERNAME= ? ";
    sqlite3_prepare_v2(DB, sql, -1, &statement, NULL); 
    sqlite3_bind_text(statement, 1, username, -1, SQLITE_STATIC); 

    // catches returned hash statement and then tests given password to returned hash
    if(sqlite3_step(statement) == SQLITE_ROW){
        const unsigned char* passwordHash = sqlite3_column_text(statement, 0);
        if (passwordHash != NULL){
            // make sure the types are char * so that they can be ran through verification
            char* deconstpass = strdup(password); 
            char* deconsthash = strdup(reinterpret_cast<const char*>(passwordHash));

            //std::cout << deconstpass << std::endl;
            //std::cout << deconsthash << std::endl;

            verify =  verification(deconstpass, deconsthash); 

            free(deconstpass);
            free(deconsthash);
        }
    }

    sqlite3_finalize(statement);

    return verify;
}

// adds a user to the logins 
int addUser(const char username[], const char password[], sqlite3* DB){
    sqlite3_stmt* statement; 
    const char* sql = "INSERT INTO USERS (USERNAME, PASSWORD)   VALUES   (? , ?);";

    sqlite3_prepare_v2(DB, sql, -1, &statement, NULL); 

    char* tempPassword = strdup(password); 

    // bind the two values to the statement 
    std::string secureHash = encryption(tempPassword);
    sqlite3_bind_text(statement, 1, username, -1, SQLITE_STATIC); 
    sqlite3_bind_text(statement, 2, secureHash.c_str(), -1, SQLITE_STATIC); 

    int check = sqlite3_step(statement);
    
    // finalize to not leak memory 
    sqlite3_finalize(statement);

    return check; 
    

    return 0;
}

// retrieves password manager users 
char* retrieveUsers(sqlite3* DB){
    sqlite3_stmt* statement; 
    char* temp; 
    const char* sql = "SELECT * FROM USERS";
    
    // Prepares statement and then bind the inputted username to the ? 
    sqlite3_prepare_v2(DB, sql, -1, &statement, NULL); 

    std::cout << "USERS\n";
    while(sqlite3_step(statement) == SQLITE_ROW){
        const unsigned char* userText = sqlite3_column_text(statement, 1);
        const unsigned char* passText = sqlite3_column_text(statement, 2);
        const unsigned char* idNum = sqlite3_column_text(statement, 0);

        
        printf("------------------------------------\nid: %s\n", idNum); 
        printf("user: %s\n", userText); 
        printf("pass: %s\n", passText); 
    } 
    std::cout << "------------------------------------\n";
    // finalize to not leak memory 
    sqlite3_finalize(statement);
    return temp; 


    return 0;
}

// Deletes All entries and resets the id counter
int deleteAllEntry(sqlite3* DB){
    sqlite3_exec(DB, "DELETE FROM PASSWORDS", NULL, 0, NULL); 

    // resets ID autoincrement 
    sqlite3_exec(DB, "DELETE FROM sqlite_sequence WHERE name = 'PASSWORDS';", NULL, 0, NULL); 

    return 0;
}


sqlite3* initializeDB(){
    sqlite3* DB; 
    std::cout << "Initializing Database..." << std::endl;
    
    // opens database and checks to see if failed or not
    int check = sqlite3_open("../data/vault.db", &DB);

    if(check != SQLITE_OK){
        std::cout << "DB Failed.\n";
    }

    // if the tables don't exist in the database create tables for passwords and users 
    std::string vaultSQL = "CREATE TABLE IF NOT EXISTS PASSWORDS("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
        "USERNAME       TEXT NOT NULL, "
        "PASSWORD       TEXT NOT NULL );";
    
    std::string userSQL = "CREATE TABLE IF NOT EXISTS USERS("
        "ID INTEGER PRIMARY KEY AUTOINCREMENT, "
        "USERNAME       TEXT UNIQUE NOT NULL , "
        "PASSWORD       VARCHAR(255) NOT NULL,"
        "ADMIN          BOOL);";


    // executes the sql commands 
    char* errmessage; 
    check = sqlite3_exec(DB, vaultSQL.c_str(), NULL, 0, &errmessage);

    char* userserrmessage; 
    int check2 = sqlite3_exec(DB, userSQL.c_str(), NULL, 0, &userserrmessage);

    // if any errors print the errors otherwise print that it was successful 
    if(check != SQLITE_OK){
        printf(errmessage);
    }
    else if(check2 != SQLITE_OK){
        printf(userserrmessage);
    }else{
        std::cout << "Tables created successfully.\n";
    }

    return DB;
}


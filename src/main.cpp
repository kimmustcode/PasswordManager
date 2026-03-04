#include <iostream>
#include <QApplication>
#include "sqlite3.h"
#include "../src/core/encryption.h"
#include "../src/core/generator.h"
#include "../src/database/database.h"
#include "../src/ui/mainwindow.h"

int main(int argc, char *argv[]){
   // sqlite3* DB = initializeDB();
    
    //const char* username = "kimbo";
    //const char* pass = passwordGenerator(); 

    //std::cout << verifyUser(username, pass, DB) << std::endl;
    //addEntry(username, pass, DB);
    //retrieveAllEntry(DB);
    
   
    //sqlite3_close(DB);

    QApplication app(argc, argv);

    MainWindow w; 

    w.show();


    return app.exec();
}

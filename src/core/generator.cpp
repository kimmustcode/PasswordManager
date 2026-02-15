#include "generator.h"
#include <iostream>
#include <sodium.h>

char* passwordGenerator(){
    // Valid password character set 
    const char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*";
    char* password = new char[25];
    
    // Generate a set of random character using random bytes (This generates an entropy score of ~150 bits)
    for (int i = 0; i < 24; i++){
        password[i] = charset[randombytes_uniform(sizeof(charset) - 1)];
    }

    // Add terminus to set 
    password[24] = '\0'; 

    // DEBUG: print generated password and then send to encryption function 
    //printf("Random Password: %s\n", password);
    return password;
}
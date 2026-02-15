#include "encryption.h"
#include <iostream>
#include <sodium.h>
#include <cstring>

#define PW_STR_MAX crypto_pwhash_STRBYTES

char* encryption(char password[]){
    // Output char set buffer
    char* encrypted = new char[PW_STR_MAX];

    // pwhash the password (Generates a entropy score of ~250 bits)
    int wash = crypto_pwhash_str(
        encrypted, 
        password,
        strlen(password),
        crypto_pwhash_OPSLIMIT_INTERACTIVE,
        crypto_pwhash_MEMLIMIT_INTERACTIVE
    );
    
    // Find last $ in the phwash output (contains the encrypted password)
    char* hash_only = strrchr(encrypted, '$');

    // DEBUG: print to console 
    //printf("Encrypted Password: %s\n", hash_only + 1);
    return encrypted; 
}

int verification(char password[], char hashedPassword[]){
    return crypto_pwhash_str_verify(hashedPassword, password, strlen(password));
}
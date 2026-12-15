#include <iostream>
#include <unistd.h> 
#include "aauth.h"

int main () {
    auto auth = new AAuth();

    auth->authenticate();


    sleep (10);
    delete auth;

    return 0;
}
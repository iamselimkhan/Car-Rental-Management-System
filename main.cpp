// Car Rental Management System
// Veloce Rentals
// C++ OOP Project

#include "auth.h"
#include "rentalsystem.h"
#include <iostream>
#include <string>
using namespace std;

// windows needs this to show colors and unicode box drawing
#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
void enableWindowsConsole() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
}
#endif

// creates the data folder if it doesnt exist
void ensureDataDir() {
#ifdef _WIN32
    system("mkdir data 2>nul");
#else
    system("mkdir -p data");
#endif
}

int main() {

#ifdef _WIN32
    enableWindowsConsole();
#endif

    ensureDataDir();

    // # AUTH SYSTEM
    // first show login screen
    // run() returns the username if login was successful
    // or empty string if user chose to exit
    AuthSystem auth;
    string user = auth.run();

    if (user.empty()) {
        return 0;
    }

    // # MAIN SYSTEM
    // create the rental system and start it
    // RentalSystem loads saved data from files automatically
    RentalSystem rs;
    rs.setUser(user);
    rs.run();

    return 0;
}

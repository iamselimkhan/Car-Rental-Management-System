#ifndef AUTH_H
#define AUTH_H

#include "colors.h"
#include <fstream>
#include <string>
using namespace std;

// # STRUCTURES
// using a struct to store username and password together
// struct is like a simple class but everything is public by default
struct User {
    string username;
    string password;

    User() {
        username = "";
        password = "";
    }
    User(string u, string p) {
        username = u;
        password = p;
    }
};

// # CLASS AND OBJECT
// AuthSystem handles login and account creation
// also saves user accounts to a file so they are not lost

class AuthSystem {

private:
    User users[50];
    int userCount;
    const string FILE_PATH = "data/users.dat";

    // saves all users to file
    void saveUsers() {
        ofstream f(FILE_PATH);
        if (!f) return;
        for (int i = 0; i < userCount; i++) {
            f << users[i].username << "|" << users[i].password << "\n";
        }
        f.close();
    }

    // loads users from file when program starts
    void loadUsers() {
        ifstream f(FILE_PATH);
        if (!f) {
            // file doesn't exist yet, create default admin account
            users[userCount++] = User("admin", "admin123");
            saveUsers();
            return;
        }
        string line;
        while (getline(f, line) && userCount < 50) {
            size_t pos = line.find('|');
            if (pos == string::npos) continue;
            users[userCount++] = User(line.substr(0, pos), line.substr(pos + 1));
        }
        f.close();
        // if file was empty add default admin
        if (userCount == 0) {
            users[userCount++] = User("admin", "admin123");
            saveUsers();
        }
    }

    bool userExists(const string& uname) {
        for (int i = 0; i < userCount; i++) {
            if (users[i].username == uname) return true;
        }
        return false;
    }

    // # REFERENCE parameter - getInput takes label by value
    // hidden=true masks password with asterisks
    string getInput(const string& label, bool hidden = false) {
        prompt(label);
        string val;
        if (hidden) {
            char c;
            while ((c = cin.get()) != '\n') {
                if (c == 127 || c == 8) {
                    if (!val.empty()) {
                        val.pop_back();
                        cout << "\b \b";
                    }
                } else {
                    val += c;
                    cout << '*';
                }
            }
            cout << "\n";
        } else {
            getline(cin, val);
        }
        return val;
    }

public:

    AuthSystem() {
        userCount = 0;
        loadUsers();
    }

    // shows the login screen, returns true if login is successful
    bool loginScreen(string& loggedUser) {
        clr();
        drawTop();
        drawBlank();
        drawC("V E L O C E   R E N T A L S", GOLD);
        drawC("Car Rental Management System", MUTED);
        drawBlank();
        drawMid();
        drawBlank();
        drawC("A D M I N   L O G I N", CYAN);
        drawBlank();
        drawMid();
        drawBlank();

        string uname = getInput("Username     ");
        drawBlank();
        string pwd = getInput("Password     ", true);
        drawBlank();

        for (int i = 0; i < userCount; i++) {
            if (users[i].username == uname && users[i].password == pwd) {
                loggedUser = uname;
                showSuccess("Login successful! Welcome, " + uname);
                drawBlank();
                drawBot();
                cout << RST;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return true;
            }
        }
        showError("Invalid username or password.");
        drawBlank();
        drawBot();
        cout << RST;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }

    // creates a new user account
    bool createAccount() {
        if (userCount >= 50) {
            showError("User limit reached.");
            return false;
        }
        clr();
        drawTop();
        drawBlank();
        drawC("CREATE NEW ACCOUNT", GOLD);
        drawBlank();
        drawMid();
        drawBlank();

        string uname = getInput("New Username ");
        if (uname.empty()) { showError("Username cannot be empty."); drawBot(); return false; }
        if (userExists(uname)) { showError("Username already taken."); drawBot(); return false; }

        drawBlank();
        string pwd = getInput("Password     ", true);
        if (pwd.empty()) { showError("Password cannot be empty."); drawBot(); return false; }

        drawBlank();
        string pwd2 = getInput("Confirm Pwd  ", true);
        if (pwd != pwd2) { showError("Passwords do not match."); drawBot(); return false; }

        users[userCount++] = User(uname, pwd);
        saveUsers();
        showSuccess("Account created successfully!");
        drawBlank();
        drawBot();
        cout << RST;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return true;
    }

    // main entry point - shows options and returns username or empty string if user exits
    string run() {
        while (true) {
            clr();
            drawTop();
            drawBlank();
            drawC("V E L O C E   R E N T A L S", GOLD);
            drawC("Car Rental Management System", MUTED);
            drawBlank();
            drawMid();
            drawBlank();
            drawOpt("1", "Login");
            drawOpt("2", "Create Account");
            drawOpt("0", "Exit");
            drawBlank();
            drawBot();
            cout << RST;

            cout << "\n" << CYAN << "  Choice: " << SOFT;
            string ch;
            getline(cin, ch);

            if (ch == "1") {
                string loggedUser;
                if (loginScreen(loggedUser)) return loggedUser;
            } else if (ch == "2") {
                createAccount();
            } else if (ch == "0") {
                return "";
            }
        }
    }
};

#endif

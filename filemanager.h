#ifndef FILEMANAGER_H
#define FILEMANAGER_H

#include "car.h"
#include "bike.h"
#include "truck.h"
#include "customer.h"
#include "rental.h"
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

// # FILE I/O + POINTERS
// FileManager saves and loads all data to text files
// so that data is not lost when the program closes
// uses pointers to Vehicle because we need to store
// Car, Bike and Truck objects through a base class pointer

class FileManager {

private:
    const string V_FILE = "data/vehicles.dat";
    const string C_FILE = "data/customers.dat";
    const string R_FILE = "data/rentals.dat";

    // splits a line by a delimiter character
    // stores parts in an array and updates count
    void split(const string& line, char delim, string parts[], int& count) {
        count = 0;
        stringstream ss(line);
        string token;
        while (getline(ss, token, delim) && count < 20) {
            parts[count] = token;
            count++;
        }
    }

    float toFloat(const string& s) {
        try { return stof(s); }
        catch (...) { return 0.0f; }
    }

    int toInt(const string& s) {
        try { return stoi(s); }
        catch (...) { return 0; }
    }

    bool toBool(const string& s) {
        return s == "1";
    }

public:

    // saves all vehicles to file
    // format: TYPE|ID|brand|model|year|rate|available|...extra fields
    void saveVehicles(Vehicle* vehicles[], int count) {
        ofstream f(V_FILE);
        if (!f) return;

        for (int i = 0; i < count; i++) {
            Vehicle* v = vehicles[i];
            if (!v) continue;

            string type = v->getType();
            f << type << "|"
              << v->getVehicleID() << "|"
              << v->getBrand() << "|"
              << v->getModel() << "|"
              << v->getYear() << "|"
              << v->getDailyRate() << "|"
              << (v->getAvailable() ? "1" : "0") << "|";

            // # POINTERS + POLYMORPHISM
            // use dynamic_cast to get the specific type
            // so we can save the extra fields for each type
            if (type == "Car") {
                Car* c = dynamic_cast<Car*>(v);
                f << c->getNumDoors() << "|" << c->getFuelType();
            } else if (type == "Bike") {
                Bike* b = dynamic_cast<Bike*>(v);
                f << b->getEngineCC() << "|" << (b->getHasSidecar() ? "1" : "0");
            } else if (type == "Truck") {
                Truck* t = dynamic_cast<Truck*>(v);
                f << t->getLoadCapacity() << "|" << t->getNumAxles();
            }
            f << "\n";
        }
        f.close();
    }

    // loads vehicles from file and returns how many were loaded
    // allocates each vehicle on the heap with new
    // caller is responsible for deleting them later
    int loadVehicles(Vehicle* vehicles[], int maxCount) {
        ifstream f(V_FILE);
        if (!f) return 0;

        int count = 0;
        string line;
        while (getline(f, line) && count < maxCount) {
            if (line.empty()) continue;

            string parts[20];
            int n = 0;
            split(line, '|', parts, n);
            if (n < 7) continue;

            string type  = parts[0];
            string id    = parts[1];
            string brand = parts[2];
            string model = parts[3];
            int    year  = toInt(parts[4]);
            float  rate  = toFloat(parts[5]);
            bool   avail = toBool(parts[6]);

            // # POINTERS - allocating derived class objects on heap
            Vehicle* v = nullptr;
            if (type == "Car" && n >= 9) {
                v = new Car(id, brand, model, year, rate, toInt(parts[7]), parts[8]);
            } else if (type == "Bike" && n >= 9) {
                v = new Bike(id, brand, model, year, rate, toInt(parts[7]), toBool(parts[8]));
            } else if (type == "Truck" && n >= 9) {
                v = new Truck(id, brand, model, year, rate, toFloat(parts[7]), toInt(parts[8]));
            }

            if (v) {
                v->setAvailable(avail);
                vehicles[count] = v;
                count++;
            }
        }
        f.close();
        return count;
    }

    // saves customers to file
    // format: ID|name|phone|email|activeRentals
    void saveCustomers(Customer customers[], int count) {
        ofstream f(C_FILE);
        if (!f) return;
        for (int i = 0; i < count; i++) {
            f << customers[i].getCustomerID() << "|"
              << customers[i].getName() << "|"
              << customers[i].getPhone() << "|"
              << customers[i].getEmail() << "|"
              << customers[i].getActiveRentals() << "\n";
        }
        f.close();
    }

    int loadCustomers(Customer customers[], int maxCount) {
        ifstream f(C_FILE);
        if (!f) return 0;
        int count = 0;
        string line;
        while (getline(f, line) && count < maxCount) {
            if (line.empty()) continue;
            string parts[20];
            int n = 0;
            split(line, '|', parts, n);
            if (n < 4) continue;
            customers[count] = Customer(parts[0], parts[1], parts[2], parts[3]);
            if (n >= 5) customers[count].setActiveRentals(toInt(parts[4]));
            count++;
        }
        f.close();
        return count;
    }

    // saves rentals to file
    // format: rID|cID|vID|cName|vName|vType|days|cost|status
    void saveRentals(Rental rentals[], int count) {
        ofstream f(R_FILE);
        if (!f) return;
        for (int i = 0; i < count; i++) {
            f << rentals[i].getRentalID()     << "|"
              << rentals[i].getCustomerID()   << "|"
              << rentals[i].getVehicleID()    << "|"
              << rentals[i].getCustomerName() << "|"
              << rentals[i].getVehicleName()  << "|"
              << rentals[i].getVehicleType()  << "|"
              << rentals[i].getDays()         << "|"
              << rentals[i].getTotalCost()    << "|"
              << rentals[i].getStatus()       << "\n";
        }
        f.close();
    }

    int loadRentals(Rental rentals[], int maxCount) {
        ifstream f(R_FILE);
        if (!f) return 0;
        int count = 0;
        string line;
        while (getline(f, line) && count < maxCount) {
            if (line.empty()) continue;
            string parts[20];
            int n = 0;
            split(line, '|', parts, n);
            if (n < 9) continue;
            rentals[count] = Rental(parts[0], parts[1], parts[2],
                                    parts[3], parts[4], parts[5],
                                    toInt(parts[6]), toFloat(parts[7]));
            rentals[count].setStatus(parts[8]);
            count++;
        }
        f.close();
        return count;
    }
};

#endif

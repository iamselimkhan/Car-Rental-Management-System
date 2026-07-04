#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <iostream>
#include <string>
using namespace std;

// need to forward declare Rental here
// because printRentalSummary uses both Customer and Rental
// but rental.h is not included yet at this point
class Rental;

// # CLASS AND OBJECT + ENCAPSULATION
// Customer class stores all customer info
// private members can only be accessed through getters and setters

class Customer {

private:
    string customerID;
    string name;
    string phone;
    string email;
    int activeRentals;

public:

    // default constructor - needed when making arrays of Customer
    Customer() {
        customerID = "";
        name = "";
        phone = "";
        email = "";
        activeRentals = 0;
    }

    // parameterized constructor
    Customer(string id, string n, string p, string e) {
        customerID = id;
        name = n;
        phone = p;
        email = e;
        activeRentals = 0;
    }

    // getters
    string getCustomerID()    const { return customerID; }
    string getName()          const { return name; }
    string getPhone()         const { return phone; }
    string getEmail()         const { return email; }
    int    getActiveRentals() const { return activeRentals; }

    // # REFERENCE - setters use reference parameters
    // passing by reference is more efficient than passing by value
    void setName(string& n)  { name = n; }
    void setPhone(string& p) { phone = p; }
    void setEmail(string& e) { email = e; }

    void setActiveRentals(int r) { activeRentals = r; }
    void incRentals() { activeRentals++; }
    void decRentals() { if (activeRentals > 0) activeRentals--; }

    // # OPERATOR OVERLOADING
    // == checks if two customers are the same person using ID
    bool operator==(const Customer& other) const {
        return customerID == other.customerID;
    }

    // << lets us print customer info directly with cout
    friend ostream& operator<<(ostream& out, const Customer& c) {
        out << "[" << c.customerID << "] "
            << c.name
            << " | Phone: " << c.phone
            << " | Active Rentals: " << c.activeRentals;
        return out;
    }

    // # FRIEND FUNCTION
    // printRentalSummary is a friend of Customer AND Rental
    // this means it can access private members of both classes directly
    // without needing to use getters
    friend void printRentalSummary(const Customer& c, const Rental& r);
};

#endif

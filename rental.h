#ifndef RENTAL_H
#define RENTAL_H

#include <iostream>
#include <string>
#include "customer.h"
using namespace std;

// # CLASS AND OBJECT + STRUCTURES concept
// Rental links a customer to a vehicle for a number of days
// stores a snapshot of names so even if vehicle info changes later
// the rental record still shows the original names

class Rental {

private:
    string rentalID;
    string customerID;
    string vehicleID;
    string customerName;   // storing name directly so records stay accurate
    string vehicleName;
    string vehicleType;    // Car, Bike or Truck
    int days;
    float totalCost;
    string status;         // "Active" or "Returned"

public:

    // default constructor - needed for array declaration
    Rental() {
        rentalID = "";
        customerID = "";
        vehicleID = "";
        customerName = "";
        vehicleName = "";
        vehicleType = "";
        days = 0;
        totalCost = 0.0;
        status = "";
    }

    // parameterized constructor
    Rental(string rid, string cid, string vid,
           string cname, string vname, string vtype,
           int d, float cost) {
        rentalID = rid;
        customerID = cid;
        vehicleID = vid;
        customerName = cname;
        vehicleName = vname;
        vehicleType = vtype;
        days = d;
        totalCost = cost;
        status = "Active";
    }

    // getters
    string getRentalID()     const { return rentalID; }
    string getCustomerID()   const { return customerID; }
    string getVehicleID()    const { return vehicleID; }
    string getCustomerName() const { return customerName; }
    string getVehicleName()  const { return vehicleName; }
    string getVehicleType()  const { return vehicleType; }
    int    getDays()         const { return days; }
    float  getTotalCost()    const { return totalCost; }
    string getStatus()       const { return status; }

    void setStatus(string s) { status = s; }

    // # OPERATOR OVERLOADING
    // == compares two rentals by rental ID
    bool operator==(const Rental& other) const {
        return rentalID == other.rentalID;
    }

    // < and > compare by cost, useful for sorting rentals
    bool operator<(const Rental& other) const {
        return totalCost < other.totalCost;
    }

    bool operator>(const Rental& other) const {
        return totalCost > other.totalCost;
    }

    // << lets us print a rental with cout directly
    friend ostream& operator<<(ostream& out, const Rental& r) {
        out << "[" << r.rentalID << "] "
            << r.vehicleName << " -> " << r.customerName
            << " | " << r.days << " day(s)"
            << " | $" << r.totalCost
            << " | " << r.status;
        return out;
    }

    // # FRIEND FUNCTION
    // also declared as friend here (same function declared in customer.h)
    // because it needs to access private data of this class too
    friend void printRentalSummary(const Customer& c, const Rental& r);
};

// # FRIEND FUNCTION DEFINITION
// This is where we actually write what the function does.
// It is a friend of BOTH Customer and Rental classes.
// So it can directly read private members like c.name or r.totalCost
// without using getters. This is what makes it a friend function.
inline void printRentalSummary(const Customer& c, const Rental& r) {
    cout << "  Customer  : " << c.name
         << " (ID: " << c.customerID << ")"
         << "  Phone: " << c.phone << "\n"
         << "  Rental    : " << r.rentalID
         << "  Vehicle: " << r.vehicleName
         << "  Days: " << r.days
         << "  Cost: $" << r.totalCost
         << "  Status: " << r.status << "\n";
}

#endif

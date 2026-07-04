#ifndef VEHICLE_H
#define VEHICLE_H

#include <iostream>
#include <string>
using namespace std;

// # ABSTRACT CLASS + INHERITANCE BASE
// This is the base class for all vehicle types.
// I made it abstract because you cant just create a "vehicle"
// without knowing if its a car, bike or truck.
// The pure virtual functions force every child class to define them.

class Vehicle {

protected:
    // protected so child classes (Car, Bike, Truck) can access these
    string vehicleID;
    string brand;
    string model;
    int year;
    float dailyRate;
    bool isAvailable;

public:

    // default constructor
    Vehicle() {
        vehicleID = "";
        brand = "";
        model = "";
        year = 0;
        dailyRate = 0;
        isAvailable = true;
    }

    // parameterized constructor
    Vehicle(string id, string br, string mo, int yr, float rate) {
        vehicleID = id;
        brand = br;
        model = mo;
        year = yr;
        dailyRate = rate;
        isAvailable = true;
    }

    // virtual destructor - needed when deleting through base pointer
    virtual ~Vehicle() {}

    // # PURE VIRTUAL FUNCTIONS (polymorphism)
    // these make Vehicle an abstract class
    // every derived class must override these otherwise it wont compile
    virtual float calculateRent(int days) = 0;
    virtual string getType() = 0;

    // getters
    string getVehicleID()  const { return vehicleID; }
    string getBrand()      const { return brand; }
    string getModel()      const { return model; }
    int    getYear()       const { return year; }
    float  getDailyRate()  const { return dailyRate; }
    bool   getAvailable()  const { return isAvailable; }
    string getFullName()   const { return brand + " " + model; }

    // setters
    void setAvailable(bool s) { isAvailable = s; }
    void setDailyRate(float r) { dailyRate = r; }
    void setBrand(string b) { brand = b; }
    void setModel(string m) { model = m; }
    void setYear(int y) { year = y; }

    // # OPERATOR OVERLOADING
    // overloading == to compare vehicles by their ID
    bool operator==(const Vehicle& other) const {
        return vehicleID == other.vehicleID;
    }

    // overloading != 
    bool operator!=(const Vehicle& other) const {
        return vehicleID != other.vehicleID;
    }

    // overloading < to compare by daily rate (used for sorting)
    bool operator<(const Vehicle& other) const {
        return dailyRate < other.dailyRate;
    }

    // overloading > 
    bool operator>(const Vehicle& other) const {
        return dailyRate > other.dailyRate;
    }

    // # OPERATOR OVERLOADING - << operator
    // overloading << so we can do: cout << vehicle
    // declared as friend so it can access private members
    friend ostream& operator<<(ostream& out, const Vehicle& v) {
        out << "[" << v.vehicleID << "] "
            << v.year << " " << v.brand << " " << v.model
            << " | $" << v.dailyRate << "/day"
            << " | " << (v.isAvailable ? "Available" : "Rented");
        return out;
    }
};

#endif

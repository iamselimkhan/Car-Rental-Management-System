#ifndef CAR_H
#define CAR_H

#include "vehicle.h"

// # INHERITANCE
// Car inherits from Vehicle using public inheritance
// it gets all the protected members from Vehicle (brand, model etc)
// and adds its own specific stuff like doors and fuel type

class Car : public Vehicle {

private:
    int numDoors;
    string fuelType;   // Petrol, Diesel or Electric

public:

    // default constructor
    Car() : Vehicle() {
        numDoors = 4;
        fuelType = "Petrol";
    }

    // parameterized constructor
    // using initializer list to call parent constructor first
    Car(string id, string br, string mo, int yr,
        float rate, int doors, string fuel)
        : Vehicle(id, br, mo, yr, rate) {
        numDoors = doors;
        fuelType = fuel;
    }

    // # POLYMORPHISM - overriding virtual functions
    // getType() and calculateRent() are overridden from Vehicle

    string getType() override {
        return "Car";
    }

    float calculateRent(int days) override {
        float total = dailyRate * days;
        // electric cars get 10% discount
        if (fuelType == "Electric") {
            total = total * 0.90;
        }
        return total;
    }

    // getters
    int    getNumDoors() const { return numDoors; }
    string getFuelType() const { return fuelType; }

    // setters
    void setNumDoors(int d)    { numDoors = d; }
    void setFuelType(string f) { fuelType = f; }
};

#endif

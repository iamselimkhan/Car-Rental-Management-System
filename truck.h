#ifndef TRUCK_H
#define TRUCK_H

#include "vehicle.h"

// # INHERITANCE
// Truck is the third vehicle type that inherits from Vehicle
// trucks have load capacity and number of axles

class Truck : public Vehicle {

private:
    float loadCapacity;   // in tons
    int numAxles;

public:

    Truck() : Vehicle() {
        loadCapacity = 1.0;
        numAxles = 2;
    }

    Truck(string id, string br, string mo, int yr,
          float rate, float cap, int axles)
        : Vehicle(id, br, mo, yr, rate) {
        loadCapacity = cap;
        numAxles = axles;
    }

    // # POLYMORPHISM - overriding virtual functions from Vehicle

    string getType() override {
        return "Truck";
    }

    float calculateRent(int days) override {
        // trucks cost more depending on how much they can carry
        // base rate + $10 per ton per day
        float total = (dailyRate + loadCapacity * 10.0) * days;
        return total;
    }

    // getters
    float getLoadCapacity() const { return loadCapacity; }
    int   getNumAxles()     const { return numAxles; }

    // setters
    void setLoadCapacity(float c) { loadCapacity = c; }
    void setNumAxles(int a)       { numAxles = a; }
};

#endif

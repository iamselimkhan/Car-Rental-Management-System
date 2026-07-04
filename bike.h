#ifndef BIKE_H
#define BIKE_H

#include "vehicle.h"

// # INHERITANCE
// Bike also inherits from Vehicle
// has its own properties: engine size and whether it has a sidecar

class Bike : public Vehicle {

private:
    int engineCC;
    bool hasSidecar;

public:

    Bike() : Vehicle() {
        engineCC = 150;
        hasSidecar = false;
    }

    Bike(string id, string br, string mo, int yr,
         float rate, int cc, bool sc)
        : Vehicle(id, br, mo, yr, rate) {
        engineCC = cc;
        hasSidecar = sc;
    }

    // # POLYMORPHISM - overriding virtual functions from Vehicle

    string getType() override {
        return "Bike";
    }

    float calculateRent(int days) override {
        float total = dailyRate * days;
        // sidecar adds 20% extra charge
        if (hasSidecar) {
            total = total * 1.20;
        }
        return total;
    }

    // getters
    int  getEngineCC()    const { return engineCC; }
    bool getHasSidecar()  const { return hasSidecar; }

    // setters
    void setEngineCC(int cc)   { engineCC = cc; }
    void setHasSidecar(bool s) { hasSidecar = s; }
};

#endif

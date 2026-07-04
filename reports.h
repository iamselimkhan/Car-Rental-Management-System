#ifndef REPORTS_H
#define REPORTS_H

#include "colors.h"
#include "vehicle.h"
#include "customer.h"
#include "rental.h"
#include <string>
using namespace std;

// # CLASSES AND STATIC FUNCTIONS
// Reports class handles all the analytics stuff
// using static functions so we dont need to create a Reports object
// just call Reports::functionName() directly

class Reports {

public:

    // shows revenue breakdown - total, by type, active vs returned
    static void revenueReport(Rental rentals[], int rCount,
                              Vehicle* vehicles[], int vCount) {
        float totalRev = 0;
        float activeRev = 0;
        float returnedRev = 0;
        int activeCount = 0;
        int returnedCount = 0;
        float carRev = 0;
        float bikeRev = 0;
        float truckRev = 0;

        for (int i = 0; i < rCount; i++) {
            float cost = rentals[i].getTotalCost();
            totalRev += cost;
            if (rentals[i].getStatus() == "Active") {
                activeRev += cost;
                activeCount++;
            } else {
                returnedRev += cost;
                returnedCount++;
            }
            if      (rentals[i].getVehicleType() == "Car")   carRev += cost;
            else if (rentals[i].getVehicleType() == "Bike")  bikeRev += cost;
            else if (rentals[i].getVehicleType() == "Truck") truckRev += cost;
        }

        // fleet utilization calculation
        int available = 0;
        int rented = 0;
        for (int i = 0; i < vCount; i++) {
            if (vehicles[i]->getAvailable()) available++;
            else rented++;
        }
        int util = 0;
        if (vCount > 0) util = (rented * 100) / vCount;

        drawSec("REVENUE REPORT");
        drawKV("Total Revenue",   "$ " + ftos(totalRev),     SUCCESS);
        drawBlank();
        drawKV("Active Rentals",  itos(activeCount) + " rentals   $" + ftos(activeRev),   WARN);
        drawKV("Completed",       itos(returnedCount) + " rentals   $" + ftos(returnedRev), MUTED);
        drawBlank();
        drawKV("Cars Revenue",    "$ " + ftos(carRev),   LGREEN);
        drawKV("Bikes Revenue",   "$ " + ftos(bikeRev),  PINK);
        drawKV("Trucks Revenue",  "$ " + ftos(truckRev), LBLUE);
        drawBlank();
        drawKV("Fleet Size",      itos(vCount) + " vehicles", SOFT);
        drawKV("Utilization",     itos(util) + "%  (" + itos(rented) + " rented)", CYAN);
    }

    // shows top 5 most rented vehicles
    static void topVehicles(Rental rentals[], int rCount,
                             Vehicle* vehicles[], int vCount) {
        // count how many times each vehicle was rented
        int counts[100] = {};
        for (int i = 0; i < rCount; i++) {
            for (int j = 0; j < vCount; j++) {
                if (rentals[i].getVehicleID() == vehicles[j]->getVehicleID()) {
                    counts[j]++;
                    break;
                }
            }
        }

        // sort by count using bubble sort (descending)
        for (int i = 0; i < vCount - 1; i++) {
            for (int j = 0; j < vCount - 1 - i; j++) {
                if (counts[j] < counts[j+1]) {
                    int tmp = counts[j];
                    counts[j] = counts[j+1];
                    counts[j+1] = tmp;
                    Vehicle* tv = vehicles[j];
                    vehicles[j] = vehicles[j+1];
                    vehicles[j+1] = tv;
                }
            }
        }

        drawSec("TOP RENTED VEHICLES");
        int show = vCount < 5 ? vCount : 5;
        for (int i = 0; i < show; i++) {
            if (counts[i] == 0) break;
            string info = "#" + itos(i+1) + "  "
                        + vehicles[i]->getFullName()
                        + " [" + vehicles[i]->getVehicleID() + "]"
                        + "  --  " + itos(counts[i]) + " rental(s)";
            drawL(info, i == 0 ? GOLD : SOFT);
        }
        if (rCount == 0) drawC("No rental data yet.", MUTED);
    }

    // # FRIEND FUNCTION + OPERATOR OVERLOADING
    // shows full rental history for one customer
    // uses printRentalSummary (friend function) and operator<< for display
    static void customerHistory(const string& custID,
                                Customer customers[], int cCount,
                                Rental rentals[], int rCount) {
        // find the customer first
        int cidx = -1;
        for (int i = 0; i < cCount; i++) {
            if (customers[i].getCustomerID() == custID) {
                cidx = i;
                break;
            }
        }
        if (cidx == -1) { showError("Customer not found."); return; }

        drawSec("RENTAL HISTORY — " + customers[cidx].getName());

        // using operator<< to print customer object directly to cout
        cout << GOLD << "\u2551 " << RST << CYAN;
        cout << customers[cidx];
        cout << RST << "\n";

        drawMid();

        float total = 0;
        int count = 0;
        for (int i = 0; i < rCount; i++) {
            if (rentals[i].getCustomerID() != custID) continue;
            count++;
            total += rentals[i].getTotalCost();

            drawMid();
            // # FRIEND FUNCTION being called here
            // printRentalSummary accesses private members of Customer
            // and Rental directly without using getters
            printRentalSummary(customers[cidx], rentals[i]);

            // using operator<< to print rental object to cout
            cout << GOLD << "\u2551 " << RST << MUTED;
            cout << rentals[i];
            cout << RST << "\n";
        }

        if (count == 0) drawC("No rentals found.", MUTED);
        drawMid();
        drawKV("Total Spent", "$ " + ftos(total), SUCCESS);
    }

    // system summary - overall stats
    static void summary(Vehicle* vehicles[], int vCount,
                        Customer customers[], int cCount,
                        Rental rentals[], int rCount) {
        int cars = 0, bikes = 0, trucks = 0, avail = 0;
        float rev = 0;

        for (int i = 0; i < vCount; i++) {
            if (vehicles[i]->getType() == "Car")   cars++;
            if (vehicles[i]->getType() == "Bike")  bikes++;
            if (vehicles[i]->getType() == "Truck") trucks++;
            if (vehicles[i]->getAvailable())        avail++;
        }

        int activeR = 0;
        for (int i = 0; i < rCount; i++) {
            rev += rentals[i].getTotalCost();
            if (rentals[i].getStatus() == "Active") activeR++;
        }

        drawSec("SYSTEM SUMMARY");
        drawKV("Total Vehicles",  itos(vCount),  SOFT);
        drawKV("  Cars",          itos(cars),    LGREEN);
        drawKV("  Bikes",         itos(bikes),   PINK);
        drawKV("  Trucks",        itos(trucks),  LBLUE);
        drawKV("Available Now",   itos(avail),   SUCCESS);
        drawBlank();
        drawKV("Total Customers", itos(cCount),  SOFT);
        drawKV("Total Rentals",   itos(rCount),  SOFT);
        drawKV("Active Rentals",  itos(activeR), WARN);
        drawBlank();
        drawKV("Total Revenue",   "$ " + ftos(rev), GOLD);
    }

    // # OPERATOR OVERLOADING demonstration
    // sorts vehicles by daily rate using the overloaded < operator
    // then prints them using the overloaded << operator
    static void fleetByRate(Vehicle* vehicles[], int vCount) {
        if (vCount == 0) { drawC("No vehicles in fleet.", MUTED); return; }

        // copy pointers into local array so we dont mess up the original order
        Vehicle* sorted[100];
        for (int i = 0; i < vCount; i++) sorted[i] = vehicles[i];

        // bubble sort using overloaded operator< on Vehicle objects
        for (int i = 0; i < vCount - 1; i++) {
            for (int j = 0; j < vCount - 1 - i; j++) {
                if (*sorted[j+1] < *sorted[j]) {   // operator< used here
                    Vehicle* tmp = sorted[j];
                    sorted[j] = sorted[j+1];
                    sorted[j+1] = tmp;
                }
            }
        }

        drawSec("FLEET SORTED BY DAILY RATE  (cheapest to priciest)");
        drawL("sorted using overloaded operator< on Vehicle", MUTED);
        drawMid();

        for (int i = 0; i < vCount; i++) {
            string tc;
            if      (sorted[i]->getType() == "Car")   tc = LGREEN;
            else if (sorted[i]->getType() == "Bike")  tc = PINK;
            else                                       tc = LBLUE;

            // operator<< used here to print each vehicle
            cout << GOLD << "\u2551 " << RST << tc;
            cout << *sorted[i];
            cout << RST << "\n";
        }
    }
};

#endif

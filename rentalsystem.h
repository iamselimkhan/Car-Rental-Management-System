#ifndef RENTALSYSTEM_H
#define RENTALSYSTEM_H

#include "colors.h"
#include "car.h"
#include "bike.h"
#include "truck.h"
#include "customer.h"
#include "rental.h"
#include "filemanager.h"
#include "reports.h"
#include <iostream>
#include <string>
#include <limits>
using namespace std;

// ════════════════════════════════════════════════════
//  CLASS — RentalSystem  (the brain of the project)
// ════════════════════════════════════════════════════
class RentalSystem {
private:
    Vehicle*  vehicles[100];
    Customer  customers[100];
    Rental    rentals[500];

    int vCount, cCount, rCount;
    int nextVID, nextCID, nextRID;

    FileManager fm;
    string loggedUser;

    // ── ID generators ────────────────────────────────
    string genVID() { return "V" + itos(nextVID++); }
    string genCID() { return "C" + itos(nextCID++); }
    string genRID() { return "R" + itos(nextRID++); }

    // ── Finders — return index or -1 ─────────────────
    int findVehicle(const string& id) {
        for (int i = 0; i < vCount; i++)
            if (vehicles[i] && vehicles[i]->getVehicleID() == id) return i;
        return -1;
    }
    int findCustomer(const string& id) {
        for (int i = 0; i < cCount; i++)
            if (customers[i].getCustomerID() == id) return i;
        return -1;
    }
    int findActiveRentalByVehicle(const string& vid) {
        for (int i = 0; i < rCount; i++)
            if (rentals[i].getVehicleID() == vid &&
                rentals[i].getStatus() == "Active") return i;
        return -1;
    }

    // ── Update ID counters after loading ─────────────
    void syncCounters() {
        for (int i = 0; i < vCount; i++) {
            string id = vehicles[i]->getVehicleID();
            if (id.length() > 1) {
                try {
                    int n = stoi(id.substr(1)) + 1;
                    if (n >= nextVID) nextVID = n;
                } catch (...) {}
            }
        }
        for (int i = 0; i < cCount; i++) {
            string id = customers[i].getCustomerID();
            if (id.length() > 1) {
                try {
                    int n = stoi(id.substr(1)) + 1;
                    if (n >= nextCID) nextCID = n;
                } catch (...) {}
            }
        }
        for (int i = 0; i < rCount; i++) {
            string id = rentals[i].getRentalID();
            if (id.length() > 1) {
                try {
                    int n = stoi(id.substr(1)) + 1;
                    if (n >= nextRID) nextRID = n;
                } catch (...) {}
            }
        }
    }

    // ── Input helpers ─────────────────────────────────
    string strInput(const string& label) {
        prompt(label);
        string val; getline(cin, val);
        return val;
    }

    int intInput(const string& label, int minV = 0, int maxV = 9999) {
        while (true) {
            prompt(label);
            string s; getline(cin, s);
            try {
                int v = stoi(s);
                if (v >= minV && v <= maxV) return v;
                drawL("  Enter a number between " + itos(minV)
                      + " and " + itos(maxV), DANGER);
            } catch (...) {
                drawL("  Invalid input. Numbers only.", DANGER);
            }
        }
    }

    float floatInput(const string& label, float minV = 0.0f) {
        while (true) {
            prompt(label);
            string s; getline(cin, s);
            try {
                float v = stof(s);
                if (v >= minV) return v;
                drawL("  Enter a value >= " + ftos(minV), DANGER);
            } catch (...) {
                drawL("  Invalid input. Enter a number.", DANGER);
            }
        }
    }

    // ── Type badge for display ────────────────────────
    string typeBadge(const string& t) {
        if (t == "Car")   return " CAR ";
        if (t == "Bike")  return " BIKE";
        return " TRCK";
    }
    string typeColor(const string& t) {
        if (t == "Car")   return LGREEN;
        if (t == "Bike")  return PINK;
        return LBLUE;
    }

    // ── Display a single vehicle row ──────────────────
    void showVehicleRow(Vehicle* v, int idx = -1) {
        string tc    = typeColor(v->getType());
        string avail = v->getAvailable() ? "Available" : "Rented";
        string ac    = v->getAvailable() ? SUCCESS : WARN;
        string badge = "[" + v->getType() + "]";

        string line1 = v->getVehicleID() + "  " + badge + "  "
                     + itos(v->getYear()) + " " + v->getFullName();
        string line2 = "     Rate: $" + ftos(v->getDailyRate()) + "/day"
                     + "   Status: " + avail;

        // Type-specific detail
        string detail = "";
        if (v->getType() == "Car") {
            Car* c = dynamic_cast<Car*>(v);
            detail = "     Doors: " + itos(c->getNumDoors())
                   + "   Fuel: " + c->getFuelType();
        } else if (v->getType() == "Bike") {
            Bike* b = dynamic_cast<Bike*>(v);
            detail = "     Engine: " + itos(b->getEngineCC()) + "cc"
                   + "   Sidecar: " + (b->getHasSidecar() ? "Yes" : "No");
        } else if (v->getType() == "Truck") {
            Truck* t = dynamic_cast<Truck*>(v);
            detail = "     Load: " + ftos(t->getLoadCapacity()) + "t"
                   + "   Axles: " + itos(t->getNumAxles());
        }

        drawL(line1, tc);
        string line2full = "     Rate: $" + ftos(v->getDailyRate())
                         + "/day    ";
        drawBlank();  // space then two sub-rows
        cout << GOLD << VL << " " << RST
             << MUTED << "     Rate: $" << RST << CYAN << ftos(v->getDailyRate()) << "/day" << RST
             << MUTED << "   Status: " << RST << ac << avail
             << string(BW - 2 - 22 - (int)avail.length(), ' ')
             << RST << " " << GOLD << VL << RST << "\n";

        if (!detail.empty()) drawL(detail, MUTED);
        drawMid();
    }

    // ── Display a single rental ───────────────────────
    void showRental(const Rental& r) {
        string sc = r.getStatus() == "Active" ? WARN : MUTED;
        string tc = typeColor(r.getVehicleType());

        drawKV("Rental ID",     r.getRentalID(), GOLD);
        drawKV("Customer",      r.getCustomerName()+" ("+r.getCustomerID()+")", CYAN);
        drawKV("Vehicle",       "["+r.getVehicleType()+"] "+r.getVehicleName()
                               +" ("+r.getVehicleID()+")", tc);
        drawKV("Duration",      itos(r.getDays()) + " day(s)", SOFT);
        drawKV("Total Cost",    "$ " + ftos(r.getTotalCost()), SUCCESS);
        drawKV("Status",        r.getStatus(), sc);
    }

    // ── Auto-save everything ──────────────────────────
    void save() {
        fm.saveVehicles(vehicles, vCount);
        fm.saveCustomers(customers, cCount);
        fm.saveRentals(rentals, rCount);
    }

    // ============================================================
    //  VEHICLE MANAGEMENT
    // ============================================================

    void addCar() {
        clr(); drawTop();
        drawC("ADD NEW CAR", GOLD); drawMid();
        drawBlank();

        string brand = strInput("Brand          ");
        if (brand.empty()) { showError("Brand cannot be empty."); waitKey(); return; }
        string model = strInput("Model          ");
        if (model.empty()) { showError("Model cannot be empty."); waitKey(); return; }
        int    year  = intInput("Year           ", 1990, 2030);
        float  rate  = floatInput("Daily Rate ($) ", 1.0f);
        int    doors = intInput("No. of Doors   ", 1, 8);

        drawBlank();
        drawL("Fuel Type:  [1] Petrol  [2] Diesel  [3] Electric", MUTED);
        int fc = intInput("Choice         ", 1, 3);
        string fuel = (fc == 2) ? "Diesel" : (fc == 3) ? "Electric" : "Petrol";
        if (fuel == "Electric") drawL("  Electric vehicles get a 10% rental discount!", LGREEN);

        string id = genVID();
        vehicles[vCount++] = new Car(id, brand, model, year, rate, doors, fuel);
        save();

        showSuccess("Car added successfully! ID: " + id);
        drawBlank(); waitKey();
    }

    void addBike() {
        clr(); drawTop();
        drawC("ADD NEW BIKE", GOLD); drawMid();
        drawBlank();

        string brand = strInput("Brand          ");
        if (brand.empty()) { showError("Brand cannot be empty."); waitKey(); return; }
        string model = strInput("Model          ");
        if (model.empty()) { showError("Model cannot be empty."); waitKey(); return; }
        int    year  = intInput("Year           ", 1990, 2030);
        float  rate  = floatInput("Daily Rate ($) ", 1.0f);
        int    cc    = intInput("Engine CC      ", 50, 2000);

        drawBlank();
        drawL("Has sidecar?  [1] Yes   [2] No", MUTED);
        int sc = intInput("Choice         ", 1, 2);
        bool sidecar = (sc == 1);
        if (sidecar) drawL("  Sidecar adds 20% to the rental cost.", WARN);

        string id = genVID();
        vehicles[vCount++] = new Bike(id, brand, model, year, rate, cc, sidecar);
        save();

        showSuccess("Bike added successfully! ID: " + id);
        drawBlank(); waitKey();
    }

    void addTruck() {
        clr(); drawTop();
        drawC("ADD NEW TRUCK", GOLD); drawMid();
        drawBlank();

        string brand = strInput("Brand          ");
        if (brand.empty()) { showError("Brand cannot be empty."); waitKey(); return; }
        string model = strInput("Model          ");
        if (model.empty()) { showError("Model cannot be empty."); waitKey(); return; }
        int    year  = intInput("Year           ", 1990, 2030);
        float  rate  = floatInput("Daily Rate ($) ", 1.0f);
        float  cap   = floatInput("Load Cap (tons)", 0.5f);
        int    axles = intInput("No. of Axles   ", 2, 8);

        drawL("  Surcharge: $10 per ton per day applied automatically.", MUTED);

        string id = genVID();
        vehicles[vCount++] = new Truck(id, brand, model, year, rate, cap, axles);
        save();

        showSuccess("Truck added successfully! ID: " + id);
        drawBlank(); waitKey();
    }

    void listVehicles(bool availOnly = false) {
        clr(); drawTop();
        string title = availOnly ? "AVAILABLE VEHICLES" : "ALL VEHICLES";
        drawC(title, GOLD); drawMid();

        int shown = 0;
        for (int i = 0; i < vCount; i++) {
            if (!vehicles[i]) continue;
            if (availOnly && !vehicles[i]->getAvailable()) continue;
            showVehicleRow(vehicles[i]);
            shown++;
        }
        if (shown == 0) {
            drawBlank();
            drawC(availOnly ? "No vehicles available right now." : "No vehicles in fleet.", MUTED);
            drawBlank();
            drawBot();
        }
        cout << RST;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void searchVehicle() {
        clr(); drawTop();
        drawC("SEARCH VEHICLE", GOLD); drawMid(); drawBlank();

        string id = strInput("Vehicle ID     ");
        drawBlank();
        int idx = findVehicle(id);
        if (idx == -1) { showError("No vehicle found with ID: " + id); drawBlank(); waitKey(); return; }

        drawMid();
        showVehicleRow(vehicles[idx]);
        cout << RST;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void editVehicle() {
        clr(); drawTop();
        drawC("EDIT VEHICLE", GOLD); drawMid(); drawBlank();

        string id = strInput("Vehicle ID     ");
        int idx = findVehicle(id);
        if (idx == -1) { showError("Vehicle not found."); drawBlank(); waitKey(); return; }

        Vehicle* v = vehicles[idx];
        drawBlank();
        drawL("Leave blank to keep current value.", MUTED);
        drawMid(); drawBlank();

        drawKV("Current Brand",  v->getBrand(), CYAN);
        string nb = strInput("New Brand      ");
        if (!nb.empty()) v->setBrand(nb);

        drawKV("Current Model",  v->getModel(), CYAN);
        string nm = strInput("New Model      ");
        if (!nm.empty()) v->setModel(nm);

        drawKV("Current Rate",   "$ " + ftos(v->getDailyRate()), CYAN);
        string nr = strInput("New Rate ($)   ");
        if (!nr.empty()) {
            try { float r = stof(nr); if (r > 0) v->setDailyRate(r); }
            catch (...) { showError("Invalid rate. Keeping original."); }
        }

        save();
        showSuccess("Vehicle updated successfully!");
        drawBlank(); waitKey();
    }

    void deleteVehicle() {
        clr(); drawTop();
        drawC("DELETE VEHICLE", GOLD); drawMid(); drawBlank();

        string id = strInput("Vehicle ID     ");
        int idx = findVehicle(id);
        if (idx == -1) { showError("Vehicle not found."); drawBlank(); waitKey(); return; }

        if (!vehicles[idx]->getAvailable()) {
            showError("Cannot delete a currently rented vehicle.");
            drawBlank(); waitKey(); return;
        }

        drawBlank();
        drawKV("Deleting", vehicles[idx]->getFullName() + " [" + id + "]", DANGER);
        drawBlank();
        drawL("Are you sure? [1] Yes  [2] No", WARN);
        int confirm = intInput("Choice         ", 1, 2);
        if (confirm != 1) { showWarn("Deletion cancelled."); drawBlank(); waitKey(); return; }

        delete vehicles[idx];
        vehicles[idx] = nullptr;
        // Shift array left
        for (int i = idx; i < vCount - 1; i++) vehicles[i] = vehicles[i+1];
        vehicles[--vCount] = nullptr;
        save();

        showSuccess("Vehicle deleted.");
        drawBlank(); waitKey();
    }

    // ── Vehicle Management Menu ──────────────────────
    void vehicleMenu() {
        while (true) {
            clr(); drawTop();
            drawC("V E H I C L E   M A N A G E M E N T", GOLD);
            drawC("Fleet: " + itos(vCount) + " vehicles", MUTED);
            drawMid(); drawBlank();
            drawOpt("1", "Add Car");
            drawOpt("2", "Add Bike");
            drawOpt("3", "Add Truck");
            drawBlank();
            drawOpt("4", "View All Vehicles");
            drawOpt("5", "View Available Vehicles");
            drawOpt("6", "Search Vehicle by ID");
            drawBlank();
            drawOpt("7", "Edit Vehicle");
            drawOpt("8", "Delete Vehicle");
            drawBlank();
            drawOpt("0", "Back");
            drawBlank(); drawBot();
            cout << RST;

            cout << "\n" << CYAN << "  Choice: " << SOFT;
            string ch; getline(cin, ch);

            if      (ch == "1") addCar();
            else if (ch == "2") addBike();
            else if (ch == "3") addTruck();
            else if (ch == "4") listVehicles(false);
            else if (ch == "5") listVehicles(true);
            else if (ch == "6") searchVehicle();
            else if (ch == "7") editVehicle();
            else if (ch == "8") deleteVehicle();
            else if (ch == "0") break;
        }
    }

    // ============================================================
    //  CUSTOMER MANAGEMENT
    // ============================================================

    void addCustomer() {
        clr(); drawTop();
        drawC("REGISTER NEW CUSTOMER", GOLD); drawMid(); drawBlank();

        string name  = strInput("Full Name      ");
        if (name.empty()) { showError("Name cannot be empty."); waitKey(); return; }
        string phone = strInput("Phone Number   ");
        if (phone.empty()) { showError("Phone cannot be empty."); waitKey(); return; }
        string email = strInput("Email Address  ");

        string id = genCID();
        customers[cCount++] = Customer(id, name, phone, email);
        save();

        showSuccess("Customer registered! ID: " + id);
        drawBlank(); waitKey();
    }

    void showCustomerRow(const Customer& c) {
        drawKV("ID",     c.getCustomerID(), GOLD);
        drawKV("Name",   c.getName(),       CYAN);
        drawKV("Phone",  c.getPhone(),      SOFT);
        drawKV("Email",  c.getEmail(),      SOFT);
        drawKV("Active Rentals", itos(c.getActiveRentals()),
               c.getActiveRentals() > 0 ? WARN : MUTED);
        drawMid();
    }

    void listCustomers() {
        clr(); drawTop();
        drawC("ALL CUSTOMERS", GOLD);
        drawC("Total: " + itos(cCount), MUTED);
        drawMid();

        if (cCount == 0) {
            drawBlank(); drawC("No customers registered.", MUTED);
            drawBlank(); drawBot();
        } else {
            for (int i = 0; i < cCount; i++) showCustomerRow(customers[i]);
        }
        cout << RST;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void searchCustomer() {
        clr(); drawTop();
        drawC("SEARCH CUSTOMER", GOLD); drawMid(); drawBlank();

        string id = strInput("Customer ID    ");
        drawBlank();
        int idx = findCustomer(id);
        if (idx == -1) { showError("No customer found with ID: " + id); drawBlank(); waitKey(); return; }

        drawMid();
        showCustomerRow(customers[idx]);
        cout << RST;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void editCustomer() {
        clr(); drawTop();
        drawC("EDIT CUSTOMER", GOLD); drawMid(); drawBlank();

        string id = strInput("Customer ID    ");
        int idx = findCustomer(id);
        if (idx == -1) { showError("Customer not found."); drawBlank(); waitKey(); return; }

        drawBlank(); drawL("Leave blank to keep current value.", MUTED); drawMid(); drawBlank();

        drawKV("Current Name",  customers[idx].getName(), CYAN);
        string nn = strInput("New Name       ");
        if (!nn.empty()) customers[idx].setName(nn);

        drawKV("Current Phone", customers[idx].getPhone(), CYAN);
        string np = strInput("New Phone      ");
        if (!np.empty()) customers[idx].setPhone(np);

        drawKV("Current Email", customers[idx].getEmail(), CYAN);
        string ne = strInput("New Email      ");
        if (!ne.empty()) customers[idx].setEmail(ne);

        save();
        showSuccess("Customer updated successfully!");
        drawBlank(); waitKey();
    }

    void deleteCustomer() {
        clr(); drawTop();
        drawC("DELETE CUSTOMER", GOLD); drawMid(); drawBlank();

        string id = strInput("Customer ID    ");
        int idx = findCustomer(id);
        if (idx == -1) { showError("Customer not found."); drawBlank(); waitKey(); return; }
        if (customers[idx].getActiveRentals() > 0) {
            showError("Cannot delete customer with active rentals.");
            drawBlank(); waitKey(); return;
        }

        drawBlank();
        drawKV("Deleting", customers[idx].getName() + " [" + id + "]", DANGER);
        drawBlank();
        drawL("Are you sure? [1] Yes  [2] No", WARN);
        int confirm = intInput("Choice         ", 1, 2);
        if (confirm != 1) { showWarn("Deletion cancelled."); drawBlank(); waitKey(); return; }

        for (int i = idx; i < cCount - 1; i++) customers[i] = customers[i+1];
        cCount--;
        save();

        showSuccess("Customer deleted.");
        drawBlank(); waitKey();
    }

    // ── Customer Management Menu ─────────────────────
    void customerMenu() {
        while (true) {
            clr(); drawTop();
            drawC("C U S T O M E R   M A N A G E M E N T", GOLD);
            drawC("Total: " + itos(cCount) + " customers", MUTED);
            drawMid(); drawBlank();
            drawOpt("1", "Register New Customer");
            drawOpt("2", "View All Customers");
            drawOpt("3", "Search Customer by ID");
            drawBlank();
            drawOpt("4", "Edit Customer");
            drawOpt("5", "Delete Customer");
            drawBlank();
            drawOpt("0", "Back");
            drawBlank(); drawBot();
            cout << RST;

            cout << "\n" << CYAN << "  Choice: " << SOFT;
            string ch; getline(cin, ch);

            if      (ch == "1") addCustomer();
            else if (ch == "2") listCustomers();
            else if (ch == "3") searchCustomer();
            else if (ch == "4") editCustomer();
            else if (ch == "5") deleteCustomer();
            else if (ch == "0") break;
        }
    }

    // ============================================================
    //  RENTAL MANAGEMENT
    // ============================================================

    void rentVehicle() {
        clr(); drawTop();
        drawC("RENT A VEHICLE", GOLD); drawMid(); drawBlank();

        // Show available vehicles first
        drawL("Available Vehicles:", MUTED); drawBlank();
        int avail = 0;
        for (int i = 0; i < vCount; i++) {
            if (vehicles[i] && vehicles[i]->getAvailable()) {
                string tc = typeColor(vehicles[i]->getType());
                string info = vehicles[i]->getVehicleID() + "  "
                            + "[" + vehicles[i]->getType() + "]  "
                            + vehicles[i]->getFullName()
                            + "  $" + ftos(vehicles[i]->getDailyRate()) + "/day";
                drawL(info, tc);
                avail++;
            }
        }
        if (avail == 0) {
            showWarn("No vehicles available to rent."); drawBlank(); waitKey(); return;
        }

        drawMid(); drawBlank();
        string vid = strInput("Vehicle ID     ");
        int vIdx = findVehicle(vid);
        if (vIdx == -1)                            { showError("Vehicle not found."); drawBlank(); waitKey(); return; }
        if (!vehicles[vIdx]->getAvailable())       { showError("This vehicle is already rented."); drawBlank(); waitKey(); return; }

        string cid = strInput("Customer ID    ");
        int cIdx = findCustomer(cid);
        if (cIdx == -1) { showError("Customer not found."); drawBlank(); waitKey(); return; }

        int days = intInput("Number of Days ", 1, 365);

        float cost = vehicles[vIdx]->calculateRent(days);  // polymorphism!

        drawBlank();
        drawMid();
        drawKV("Vehicle",     "["+vehicles[vIdx]->getType()+"] "+vehicles[vIdx]->getFullName(), typeColor(vehicles[vIdx]->getType()));
        drawKV("Customer",    customers[cIdx].getName(), CYAN);
        drawKV("Days",        itos(days), SOFT);
        drawKV("Total Cost",  "$ " + ftos(cost), GOLD);
        drawMid(); drawBlank();
        drawL("Confirm rental? [1] Yes  [2] No", WARN);
        int confirm = intInput("Choice         ", 1, 2);
        if (confirm != 1) { showWarn("Rental cancelled."); drawBlank(); waitKey(); return; }

        string rid = genRID();
        rentals[rCount++] = Rental(rid, cid, vid,
                                   customers[cIdx].getName(),
                                   vehicles[vIdx]->getFullName(),
                                   vehicles[vIdx]->getType(),
                                   days, cost);
        vehicles[vIdx]->setAvailable(false);
        customers[cIdx].incRentals();
        save();

        showSuccess("Rental confirmed! Rental ID: " + rid);
        drawBlank(); waitKey();
    }

    void returnVehicle() {
        clr(); drawTop();
        drawC("RETURN A VEHICLE", GOLD); drawMid(); drawBlank();

        string vid = strInput("Vehicle ID     ");
        int vIdx = findVehicle(vid);
        if (vIdx == -1) { showError("Vehicle not found."); drawBlank(); waitKey(); return; }
        if (vehicles[vIdx]->getAvailable()) { showError("This vehicle is not currently rented."); drawBlank(); waitKey(); return; }

        int rIdx = findActiveRentalByVehicle(vid);
        if (rIdx == -1) { showError("No active rental found for this vehicle."); drawBlank(); waitKey(); return; }

        drawBlank();
        drawMid();
        showRental(rentals[rIdx]);
        drawBlank();
        drawL("Confirm return? [1] Yes  [2] No", WARN);
        int confirm = intInput("Choice         ", 1, 2);
        if (confirm != 1) { showWarn("Return cancelled."); drawBlank(); waitKey(); return; }

        rentals[rIdx].setStatus("Returned");
        vehicles[vIdx]->setAvailable(true);

        int cIdx = findCustomer(rentals[rIdx].getCustomerID());
        if (cIdx != -1) customers[cIdx].decRentals();
        save();

        showSuccess("Vehicle returned! Final bill: $" + ftos(rentals[rIdx].getTotalCost()));
        drawBlank(); waitKey();
    }

    void viewRentals(bool activeOnly = false) {
        clr(); drawTop();
        string title = activeOnly ? "ACTIVE RENTALS" : "ALL RENTALS";
        drawC(title, GOLD); drawMid();

        int shown = 0;
        for (int i = 0; i < rCount; i++) {
            if (activeOnly && rentals[i].getStatus() != "Active") continue;
            showRental(rentals[i]);
            shown++;
        }
        if (shown == 0) {
            drawBlank();
            drawC(activeOnly ? "No active rentals." : "No rental history.", MUTED);
            drawBlank(); drawBot();
        }
        cout << RST;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    void searchRentalByCustomer() {
        clr(); drawTop();
        drawC("RENTAL HISTORY BY CUSTOMER", GOLD); drawMid(); drawBlank();
        string cid = strInput("Customer ID    ");
        int cIdx = findCustomer(cid);
        if (cIdx == -1) { showError("Customer not found."); drawBlank(); waitKey(); return; }
        drawBlank();
        drawMid();
        Reports::customerHistory(cid, customers, cCount, rentals, rCount);
        drawBlank(); drawBot();
        cout << RST;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // ── Rental Management Menu ───────────────────────
    void rentalMenu() {
        while (true) {
            clr(); drawTop();
            drawC("R E N T A L   M A N A G E M E N T", GOLD);
            int ar = 0;
            for (int i = 0; i < rCount; i++) if (rentals[i].getStatus() == "Active") ar++;
            drawC("Active Rentals: " + itos(ar), ar > 0 ? WARN : MUTED);
            drawMid(); drawBlank();
            drawOpt("1", "Rent a Vehicle");
            drawOpt("2", "Return a Vehicle");
            drawBlank();
            drawOpt("3", "View All Rentals");
            drawOpt("4", "View Active Rentals");
            drawOpt("5", "Customer Rental History");
            drawBlank();
            drawOpt("0", "Back");
            drawBlank(); drawBot();
            cout << RST;

            cout << "\n" << CYAN << "  Choice: " << SOFT;
            string ch; getline(cin, ch);

            if      (ch == "1") rentVehicle();
            else if (ch == "2") returnVehicle();
            else if (ch == "3") viewRentals(false);
            else if (ch == "4") viewRentals(true);
            else if (ch == "5") searchRentalByCustomer();
            else if (ch == "0") break;
        }
    }

    // ============================================================
    //  REPORTS MENU
    // ============================================================

    void reportsMenu() {
        while (true) {
            clr(); drawTop();
            drawC("R E P O R T S   &   A N A L Y T I C S", GOLD); drawMid(); drawBlank();
            drawOpt("1", "System Summary");
            drawOpt("2", "Revenue Report");
            drawOpt("3", "Top Rented Vehicles");
            drawOpt("4", "Customer Rental History");
            drawOpt("5", "Fleet Sorted by Daily Rate");
            drawBlank();
            drawOpt("0", "Back");
            drawBlank(); drawBot();
            cout << RST;

            cout << "\n" << CYAN << "  Choice: " << SOFT;
            string ch; getline(cin, ch);

            if (ch == "0") break;

            clr(); drawTop();
            if (ch == "1") {
                Reports::summary(vehicles, vCount, customers, cCount, rentals, rCount);
            } else if (ch == "2") {
                Reports::revenueReport(rentals, rCount, vehicles, vCount);
            } else if (ch == "3") {
                // Note: topVehicles sorts the array in-place, only call when needed
                Vehicle* vcopy[100];
                for (int i = 0; i < vCount; i++) vcopy[i] = vehicles[i];
                Reports::topVehicles(rentals, rCount, vcopy, vCount);
            } else if (ch == "4") {
                searchRentalByCustomer();
                continue;
            } else if (ch == "5") {
                clr(); drawTop();
                Reports::fleetByRate(vehicles, vCount);
                drawBlank(); drawBot();
                cout << RST;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            } else {
                continue;
            }
            drawBlank(); drawBot();
            cout << RST;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

public:
    // ── Constructor ──────────────────────────────────
    RentalSystem()
        : vCount(0), cCount(0), rCount(0),
          nextVID(1), nextCID(1), nextRID(1) {
        for (int i = 0; i < 100; i++) vehicles[i] = nullptr;

        // Load saved data
        vCount = fm.loadVehicles(vehicles, 100);
        cCount = fm.loadCustomers(customers, 100);
        rCount = fm.loadRentals(rentals, 500);
        syncCounters();
    }

    // ── Destructor — free heap memory ────────────────
    ~RentalSystem() {
        for (int i = 0; i < vCount; i++) {
            delete vehicles[i];
            vehicles[i] = nullptr;
        }
    }

    void setUser(const string& u) { loggedUser = u; }

    // ── Main dashboard ───────────────────────────────
    void run() {
        while (true) {
            // Count active rentals for dashboard badge
            int avail = 0, activeR = 0;
            for (int i = 0; i < vCount; i++)
                if (vehicles[i] && vehicles[i]->getAvailable()) avail++;
            for (int i = 0; i < rCount; i++)
                if (rentals[i].getStatus() == "Active") activeR++;

            clr(); drawTop();
            drawBlank();
            drawC("V E L O C E   R E N T A L S", GOLD);
            drawC("Car Rental Management System", MUTED);
            drawBlank();
            drawMid();
            // Dashboard stats bar
            string stats = "Vehicles: " + itos(vCount)
                         + "   Available: " + itos(avail)
                         + "   Customers: " + itos(cCount)
                         + "   Active Rentals: " + itos(activeR);
            drawC(stats, MUTED);
            drawC("Logged in as: " + loggedUser, DIM);
            drawMid();
            drawBlank();
            drawOpt("1", "Vehicle Management");
            drawOpt("2", "Customer Management");
            drawOpt("3", "Rental Management");
            drawOpt("4", "Reports & Analytics");
            drawBlank();
            drawOpt("0", "Logout");
            drawBlank();
            drawBot();
            cout << RST;

            cout << "\n" << CYAN << "  Choice: " << SOFT;
            string ch; getline(cin, ch);

            if      (ch == "1") vehicleMenu();
            else if (ch == "2") customerMenu();
            else if (ch == "3") rentalMenu();
            else if (ch == "4") reportsMenu();
            else if (ch == "0") {
                clr(); drawTop(); drawBlank();
                drawC("Thank you for using Veloce Rentals.", GOLD);
                drawBlank(); drawBot();
                cout << RST;
                break;
            }
        }
    }
};

#endif

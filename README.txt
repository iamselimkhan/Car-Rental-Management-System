╔══════════════════════════════════════════════════════════╗
║          VELOCE RENTALS — Car Rental System              ║
║          C++ OOP Semester Project                        ║
╚══════════════════════════════════════════════════════════╝

HOW TO COMPILE:
  g++ -o VeloceRental main.cpp -std=c++11

HOW TO RUN:
  ./VeloceRental        (Linux/Mac)
  VeloceRental.exe      (Windows)

DEFAULT LOGIN:
  Username : admin
  Password : admin123

FILE STRUCTURE:
  main.cpp          → Entry point
  colors.h          → ANSI UI, box drawing helpers
  vehicle.h         → Abstract Vehicle base class
  car.h             → Car (inherits Vehicle)
  bike.h            → Bike (inherits Vehicle)
  truck.h           → Truck (inherits Vehicle)
  customer.h        → Customer class
  rental.h          → Rental class
  auth.h            → Login / Signup system
  filemanager.h     → File save/load (persistence)
  reports.h         → Analytics & reports
  rentalsystem.h    → Main system (all menus)
  data/             → Auto-created data folder

OOP CONCEPTS USED:
  ✔ Abstract class (Vehicle + pure virtual functions)
  ✔ Inheritance (Car, Bike, Truck : Vehicle)
  ✔ Polymorphism (calculateRent() called on base pointer)
  ✔ Encapsulation (private members, getters/setters)
  ✔ References (setters use references)
  ✔ Pointers (Vehicle* array, dynamic_cast)
  ✔ Arrays (vehicles[], customers[], rentals[])
  ✔ Structs (User struct in auth.h)
  ✔ File I/O (FileManager saves all data to disk)
  ✔ Constructors / Destructors (with heap cleanup)

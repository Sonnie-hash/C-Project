#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

class Vehicle {
protected:
    int vehicleID;
    string brand;
    string model;
    double basePrice;
    bool rented;
public:
    Vehicle(int id, string b, string m, double price)
        : vehicleID(id), brand(b), model(m), basePrice(price), rented(false) {}

    virtual ~Vehicle() {}

    int getID() { return vehicleID; }
    string getBrand() { return brand; }
    string getModel() { return model; }
    double getPrice() { return basePrice; }
    bool isRented() { return rented; }

    void setRented(bool status) { rented = status; }
    void rentVehicle() {
        if (rented)
            cout << "Vehicle already rented.\n";
        else {
            rented = true;
            cout << "Vehicle rented successfully.\n";
        }
    }

    void returnVehicle() {
        if (!rented)
            cout << "Vehicle was not rented.\n";
        else {
            rented = false;
            cout << "Vehicle returned successfully.\n";
        }
    }

    virtual double calculateRentalCost(int days) = 0;
    virtual void displayDetails() {
        cout << "ID: " << vehicleID << endl;
        cout << "Brand: " << brand << endl;
        cout << "Model: " << model << endl;
        cout << "Base Price: " << basePrice << endl;
        cout << "Status: " << (rented ? "Rented" : "Available") << endl;
    }

    virtual string getType() = 0;
    virtual string getExtraAttribute() = 0;
};

class Car : public Vehicle {
private:
    int seats;
public:
    Car(int id, string b, string m, double price, int s)
        : Vehicle(id, b, m, price), seats(s) {}
    double calculateRentalCost(int days) override {
        return basePrice * days;
    }

    void displayDetails() override {
        cout << "\n--- Car ---\n";
        Vehicle::displayDetails();
        cout << "Seats: " << seats << endl;
    }

    string getType() override { return "Car"; }
    string getExtraAttribute() override {
        return to_string(seats);
    }
};

class Bike : public Vehicle {
private:
    int engineCC;
public:
    Bike(int id, string b, string m, double price, int cc)
        : Vehicle(id, b, m, price), engineCC(cc) {}

    double calculateRentalCost(int days) override {
        return basePrice * days * 0.8;
    }

    void displayDetails() override {
        cout << "\n--- Bike ---\n";
        Vehicle::displayDetails();
        cout << "Engine Capacity: " << engineCC << " CC\n";
    }

    string getType() override { return "Bike"; }
    string getExtraAttribute() override {
        return to_string(engineCC);
    }
};

class Truck : public Vehicle {
private:
    double loadCapacity;
public:
    Truck(int id, string b, string m, double price, double capacity)
        : Vehicle(id, b, m, price), loadCapacity(capacity) {}
    double calculateRentalCost(int days) override {
        return basePrice * days * 1.5;
    }

    void displayDetails() override {
        cout << "\n--- Truck ---\n";
        Vehicle::displayDetails();
        cout << "Load Capacity: " << loadCapacity << " tons\n";
    }

    string getType() override { return "Truck"; }
    string getExtraAttribute() override {
        return to_string(loadCapacity);
    }
};

vector<Vehicle*> vehicles;

Vehicle* searchVehicle(int id) {
    for (auto v : vehicles) {
        if (v->getID() == id)
            return v;
    }
    return nullptr;
}

void addVehicle() {
    int type, id;
    string brand, model;
    double price;
    cout << "\n1. Car\n2. Bike\n3. Truck\n";
    cout << "Select vehicle type: ";
    cin >> type;
    cout << "Enter ID: ";
    cin >> id;
    if (searchVehicle(id)) {
        cout << "Vehicle ID already exists.\n";
        return;
    }
    cout << "Enter brand: ";
    cin >> brand;
    cout << "Enter model: ";
    cin >> model;
    cout << "Enter base rental price: ";
    cin >> price;

    if (type == 1) {
        int seats;
        cout << "Enter number of seats: ";
        cin >> seats;
        vehicles.push_back(new Car(id, brand, model, price, seats));
    }
    else if (type == 2) {
        int cc;
        cout << "Enter engine capacity: ";
        cin >> cc;
        vehicles.push_back(new Bike(id, brand, model, price, cc));
    }
    else if (type == 3) {
        double capacity;
        cout << "Enter load capacity: ";
        cin >> capacity;
        vehicles.push_back(new Truck(id, brand, model, price, capacity));
    }
    else {
        cout << "Invalid vehicle type.\n";
        return;
    }
    cout << "Vehicle added successfully.\n";
}

void viewVehicles() {
    if (vehicles.empty()) {
        cout << "No vehicles available.\n";
        return;
    }

    for (auto v : vehicles) {
        v->displayDetails();
    }
}

void rentVehicle() {
    int id, days;
    cout << "Enter vehicle ID: ";
    cin >> id;
    Vehicle* v = searchVehicle(id);
    if (!v) {
        cout << "Vehicle not found.\n";
        return;
    }
    if (v->isRented()) {
        cout << "Vehicle already rented.\n";
        return;
    }
    cout << "Enter rental days: ";
    cin >> days;
    cout << "Total rental cost: "
         << v->calculateRentalCost(days) << endl;
    v->rentVehicle();
}

void returnVehicle() {
    int id;
    cout << "Enter vehicle ID: ";
    cin >> id;
    Vehicle* v = searchVehicle(id);
    if (!v) {
        cout << "Vehicle not found.\n";
        return;
    }
    v->returnVehicle();
}

void saveToFile() {
    ofstream file("vehicles.txt");
    for (auto v : vehicles) {
        file << v->getType() << " "
             << v->getID() << " "
             << v->getBrand() << " "
             << v->getModel() << " "
             << v->getPrice() << " "
             << v->isRented() << " "
             << v->getExtraAttribute()
             << endl;
    }
    file.close();
    cout << "Data saved successfully.\n";
}
void loadFromFile() {
    ifstream file("vehicles.txt");
    if (!file)
        return;
    string type, brand, model;
    int id, rented;
    double price, extra;
    while (file >> type >> id >> brand >> model >> price >> rented >> extra) {
        Vehicle* v = nullptr;
        if (type == "Car") {
            v = new Car(id, brand, model, price, (int)extra);
        }
        else if (type == "Bike") {
            v = new Bike(id, brand, model, price, (int)extra);
        }
        else if (type == "Truck") {
            v = new Truck(id, brand, model, price, extra);
        }
        if (v) {
            if (rented)
                v->setRented(true);
            vehicles.push_back(v);
        }
    }
    file.close();
}
int main() {
    // Load saved data
    loadFromFile();
    if (vehicles.empty()) {
        vehicles.push_back(
            new Car(101, "Toyota", "Corolla", 15000, 5)
        );
        vehicles.push_back(
            new Car(102, "Honda", "Civic", 17000, 5)
        );
        vehicles.push_back(
            new Bike(201, "Yamaha", "R15", 19000, 155)
        );
        vehicles.push_back(
            new Bike(202, "Kawasaki", "Ninja", 10000, 400)
        );
        vehicles.push_back(
            new Truck(301, "Volvo", "FH16", 30000, 18)
        );
    }
    int choice;
    do {
        cout << "\n====== VEHICLE RENTAL SYSTEM ======\n";
        cout << "1. Add Vehicle\n";
        cout << "2. View Vehicles\n";
        cout << "3. Rent Vehicle\n";
        cout << "4. Return Vehicle\n";
        cout << "5. Search Vehicle\n";
        cout << "6. Save Data\n";
        cout << "7. Exit\n";

        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addVehicle();
            break;
        case 2:
            viewVehicles();
            break;
        case 3:
            rentVehicle();
            break;
        case 4:
            returnVehicle();
            break;
        case 5: {
            int id;
            cout << "Enter ID: ";
            cin >> id;
            Vehicle* v = searchVehicle(id);
            if (v)
                v->displayDetails();
            else
                cout << "Vehicle not found.\n";
            break;
        }
        case 6:
            saveToFile();
            break;
        case 7:
            cout << "Saving and exiting...\n";
            saveToFile();
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 7);
    for (auto v : vehicles) {
        delete v;
    }
    return 0;
}

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;
string companyName = "AutoWorld Inc.";


class Vehicle {
protected:
    string brand;
    string model;
    static int count;  // Static variable to track number of vehicles
public:
    // Constructor
    Vehicle(string b, string m) : brand(b), model(m) {
        count++;
    }
 virtual ~Vehicle() {}
    virtual void displayInfo() const {
        cout << "Brand: " << brand << ", Model: " << model;
    }


   void updateModel(const string& newModel) {
        string tempModel = newModel; 
        model = tempModel; 
    }
    static int getCount() {
        return count;
    }
    virtual void writeToFile(ofstream& file) const = 0;
    virtual void readFromFile(ifstream& file) = 0;
};
int Vehicle::count = 0;
class Car : public Vehicle {
private:
    int seats;
public:
    Car(string b, string m, int s) : Vehicle(b, m), seats(s) {
        // Task 6: Exception handling for invalid seats
        if (seats <= 0) {
            throw invalid_argument("Invalid number of seats: " + to_string(seats));
        }
    }
    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << ", Type: Car, Seats: " << seats << ", Company: " << companyName << endl;
    }
 void writeToFile(ofstream& file) const override {
        file << "Car " << brand << " " << model << " " << seats << endl;
    }
 void readFromFile(ifstream& file) override {
        file >> brand >> model >> seats;
    }
};
class Motorbike : public Vehicle {
private:
    int engineCapacity;
public:
    Motorbike(string b, string m, int ec) : Vehicle(b, m), engineCapacity(ec) {
        // Task 6: Exception handling for invalid engine capacity
        if (engineCapacity <= 0) {
            throw invalid_argument("Invalid engine capacity: " + to_string(engineCapacity));
        }
    }
    void displayInfo() const override {
        Vehicle::displayInfo();
        cout << ", Type: Motorbike, Engine Capacity: " << engineCapacity 
             << "cc, Company: " << companyName << endl;
    }
 void writeToFile(ofstream& file) const override {
        file << "Motorbike " << brand << " " << model << " " << engineCapacity << endl;
    }
 void readFromFile(ifstream& file) override {
        file >> brand >> model >> engineCapacity;
    }
};
void demonstrateExceptionHandling();
void demonstrateFileHandling(vector<Vehicle*>& vehicles);
int main() {
    cout << "=== VEHICLE MANAGEMENT SYSTEM ===" << endl;
    cout << "Company: " << companyName << endl << endl;
 vector<Vehicle*> vehicles;  // Using vector instead of array for flexibility
 try {
        // Task 3: Create objects and demonstrate polymorphism
        cout << "=== CREATING VEHICLES ===" << endl;
        Car* car1 = new Car("Toyota", "Camry", 5);
        Car* car2 = new Car("Honda", "Civic", 4);
        Motorbike* bike1 = new Motorbike("Yamaha", "MT-07", 689);
        Motorbike* bike2 = new Motorbike("Kawasaki", "Ninja", 649);
        vehicles.push_back(car1);
        vehicles.push_back(car2);
        vehicles.push_back(bike1);
        vehicles.push_back(bike2);
        cout << "Total vehicles created: " << Vehicle::getCount() << endl << endl;


   cout << "=== DISPLAYING VEHICLE INFORMATION (POLYMORPHISM) ===" << endl;
        for (size_t i = 0; i < vehicles.size(); i++) {
            vehicles[i]->displayInfo();
        }
  cout << endl;

       
      
  cout << "=== UPDATING VEHICLE MODELS ===" << endl;
        cout << "Before update: ";
        car1->displayInfo();
        car1->updateModel("Corolla");
        cout << "After update: ";
        car1->displayInfo();
        cout << endl;


        
   demonstrateFileHandling(vehicles);



      
   demonstrateExceptionHandling();
 }
    catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }
    for (Vehicle* vehicle : vehicles) {
        delete vehicle;
    }
    vehicles.clear();
return 0;
}
void demonstrateExceptionHandling() {
    cout << "=== EXCEPTION HANDLING DEMONSTRATION ===" << endl;
    try {
        cout << "Testing invalid seats..." << endl;
        Car invalidCar("Test", "Model", -2);
    }
    catch (const invalid_argument& e) {
        cout << "Caught exception: " << e.what() << endl;
    }
    try {
        cout << "Testing invalid engine capacity..." << endl;
        Motorbike invalidBike("Test", "Model", -100);
    }
    catch (const invalid_argument& e) {
        cout << "Caught exception: " << e.what() << endl;
    }
    cout << endl;
}

void demonstrateFileHandling(vector<Vehicle*>& vehicles) {
    cout << "=== FILE HANDLING DEMONSTRATION ===" << endl;
    string filename = "vehicles.txt";
    cout << "Writing vehicle details to file..." << endl;
    ofstream outFile(filename);
    if (!outFile) {
        cerr << "Error: Could not open file for writing!" << endl;
        return;
    }
     for (Vehicle* vehicle : vehicles) {
        vehicle->writeToFile(outFile);
    }
    outFile.close();
    cout << "Successfully wrote " << vehicles.size() << " vehicles to " << filename << endl;
    cout << "\nReading vehicle details from file..." << endl;
    ifstream inFile(filename);
    if (!inFile) {
        cerr << "Error: Could not open file for reading!" << endl;
        return;
    }
string vehicleType;
    while (inFile >> vehicleType) {
        if (vehicleType == "Car") {
            string brand, model;
            int seats;
            inFile >> brand >> model >> seats;
            cout << "Car - Brand: " << brand << ", Model: " << model 
                 << ", Seats: " << seats << endl;
        }
        else if (vehicleType == "Motorbike") {
            string brand, model;
            int engineCapacity;
            inFile >> brand >> model >> engineCapacity;
            cout << "Motorbike - Brand: " << brand << ", Model: " << model 
                 << ", Engine Capacity: " << engineCapacity << "cc" << endl;
        }
    }
    inFile.close();
    cout << endl;
}
#include<iostream>
using namespace std;

// TRAFFIC LIGHT CLASS
class TrafficLight {
private:
    string color;        // Encapsulation
    static int count;    // Static member to count total updates
public:
    void setColor(string newColor) {
        color = newColor;
        count++;
    }
    string getColor() {
        return color;
    }
    void show() {
        cout << "Current Light: " << color << endl;
    }
};

int TrafficLight::count = 0;

// TIMER CLASS

class Timer {
private:
    int duration = 6;
public:
    void decrease() {
        try{ 
            duration--;
            if(duration < 0 )
            throw runtime_error("\tTime cannot be negative.");
        }
    catch(runtime_error &e){
        cout<<"Exception Occured."<<e.what();
    }
    }
    void getTime() {
       cout << endl << duration << "  seconds left.";
    }
};


// VEHICLE (BASE CLASS)

class Vehicle {
public:
    int vehicleID;
    int speed;

    Vehicle(int id = 0, int sp = 0) {
        vehicleID = id;
        speed = sp;
    }

    virtual void report() { }  // Polymorphism

    // Operator overloading
    bool operator==(const Vehicle &other) {
        return vehicleID == other.vehicleID;
    }
};

// CAR CLASS

class Car : public Vehicle {
public:
    Car(int id, int sp) : Vehicle(id, sp) {}

    void report() override {
        cout << "Car (ID: " << vehicleID << ", Speed: " << speed << ")\n";
    }
};

// BIKE CLASS

class Bike : public Vehicle {
public:
    Bike(int id, int sp) : Vehicle(id, sp) {}

    void report() override {
        cout << "Bike (ID: " << vehicleID << ", Speed: " << speed << ")\n";
    }
};

// VIOLATION CLASS (CHALLAN)

class Violation {
public:
    int vehicleID;
    string type;
    int fine;

    Violation(int id = -1, string t = "", int f = 0) {
        vehicleID = id;
        type = t;
        fine = f;
    }

    void display() {
        cout << "\n--- Violation (Challan) ---\n";
        cout << "Vehicle ID : " << vehicleID << endl;
        cout << "Type       : " << type << endl;
        cout << "Fine       : Rs. " << fine << "\n";
    }
};

// VIOLATION MANAGER

class ViolationManager {
private:
    Violation list[50];
    int count;
public:
    ViolationManager() { count = 0; }

    void addViolation(int id, string type, int fine) {
        if (count >= 50) {
            cout << "Violation list full!\n";
            return;
        }
        list[count] = Violation(id, type, fine);
        cout << "\nViolation Recorded Successfully!\n";
        count++;
    }

    void printViolations() {
        if (count == 0) {
            cout << "\nNo Violations Recorded.\n";
            return;
        }
        cout << "\n===== LIST OF ALL VIOLATIONS =====\n";
        for (int i = 0; i < count; i++) {
            list[i].display();
        }
    }
};

// ROAD JUNCTION – MAIN MANAGEMENT CLASS

class RoadJunction {
private:
    TrafficLight northSouth;
    TrafficLight eastWest;

    Vehicle* vehicles[20];
    int vehicleCount;

public:
    ViolationManager vm;  

    RoadJunction() {
        northSouth.setColor("GREEN");
        eastWest.setColor("RED");
        vehicleCount=0;
    }

    // Add Light
    void addLight(string color) {
        northSouth.setColor(color);
        cout << "Light added with color: " << color << endl;
    }

    // Add Vehicle
    void addVehicle(Vehicle* v) {
        if (vehicleCount >= 20) {
            cout << "Cannot add more vehicles!\n";
            return;
        }
        vehicles[vehicleCount] = v;
        cout << "Vehicle added with ID: " << v->vehicleID << endl;
        vehicleCount++;
    }

    // Show Lights
    void showLights() {
        cout<<"\n--- Signals ---\n";
        cout<<"North-South: "; northSouth.show(); cout<<"\n";
        cout<<"East-West: "; eastWest.show(); cout<<"\n";
    }

    // Show Vehicles
    void showVehicles() {
        cout << "\n--- Vehicles in Junction ---\n";
        for (int i = 0; i < vehicleCount; i++) {
            vehicles[i]->report();
        }
    }

    // Step Simulation
    void simulateStep() {
          if(northSouth.getColor() == "GREEN") {
            northSouth.setColor("YELLOW");
            eastWest.setColor("RED");
            showLights();

            northSouth.setColor("RED");
            eastWest.setColor("GREEN");
        } else if(eastWest.getColor() == "GREEN") {
            eastWest.setColor("YELLOW");
            northSouth.setColor("RED");
            showLights();

            eastWest.setColor("RED");
            northSouth.setColor("GREEN");
        }
        checkViolations();
    }

    void checkViolations() {
        for(int i=0;i<vehicleCount;i++) {
            // Red light overspeed check
            if(northSouth.getColor()=="RED" && vehicles[i]->speed>40) {
                vm.addViolation(vehicles[i]->vehicleID,"Red Signal / Overspeed",1000);
            }
            if(eastWest.getColor()=="RED" && vehicles[i]->speed>40) {
                vm.addViolation(vehicles[i]->vehicleID,"Red Signal / Overspeed",1000);
            }
        }
    }
};

// ADMIN MENU
void adminMenu(RoadJunction &r) {
    int choice;

    while (true) {
        cout << "\n===== ADMIN MENU =====\n";
        cout << "1. Add Traffic Light\n";
        cout << "2. Add Vehicle\n";
        cout << "3. View Lights\n";
        cout << "4. View Vehicles\n";
        cout << "5. Simulate Step\n";
        cout << "6. View Violations\n";
        cout << "7. Add Manual Violation\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 8) break;

        switch (choice) {
        case 1: {
            string c;
            cout << "Enter Light Color: ";
            cin >> c;
            r.addLight(c);
            break;
        }
        case 2: {
            int t;
            cout << "1. Car  2. Bike\nChoose: ";
            cin >> t;

            int id, sp;
            cout << "Enter Vehicle ID: ";
            cin >> id;
            cout << "Enter Speed: ";
            cin >> sp;

            if (t == 1) r.addVehicle(new Car(id, sp));
            else r.addVehicle(new Bike(id, sp));
            break;
        }
        case 3: r.showLights(); break;
        case 4: r.showVehicles(); break;
        case 5: {
            Timer time;
            for( int i = 0 ; i < 5 ; i++){
            time.decrease();
            time.getTime();
            }
            r.simulateStep(); break;
        }
        case 6: r.vm.printViolations(); break;
        case 7: {
            int id, fine;
            string type;
            cout << "Vehicle ID: ";
            cin >> id;
            cout << "Violation Type: ";
            cin >> type;
            cout << "Fine: ";
            cin >> fine;
            r.vm.addViolation(id, type, fine);
            break;
        }
        default:
            cout << "Invalid choice!\n";
        }
    }
}

// MAIN PROGRAM

int main() {
    RoadJunction r;

    // Pre-Added lights
    r.addLight("RED");
    r.addLight("GREEN");

    // Pre-Added vehicles
    r.addVehicle(new Car(101, 35));
    r.addVehicle(new Car(102, 60));  // likely violation
    r.addVehicle(new Bike(201, 45));

    // Base class polymorphism demo
    Car c1( 103 , 30);
    Bike b1(202 , 40 );
    Vehicle* ptr;
    ptr = &c1 ;
    ptr->report();
    ptr = &b1 ;
    ptr->report();
    // operator overloading concept
    if(c1==b1)
    cout<<"\nVehicle with ID "<< c1.vehicleID <<" and " << b1.vehicleID <<" are same.";
    else
    cout<<"\nVehicle with ID "<< c1.vehicleID <<" and " << b1.vehicleID <<" are different.";

    adminMenu(r);

    return 0;
}
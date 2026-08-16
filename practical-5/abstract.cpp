//Vedika Choudhary
// UID : 24006062
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <iomanip>   
using namespace std;

// Base Class
class Appliance {
protected:
    float voltage, current;

public:
    Appliance(float v, float c) : voltage(v), current(c) {}

    virtual float calculatePower() = 0;
    virtual void display() = 0;

    // Getters
    float getVoltage() { return voltage; }
    float getCurrent() { return current; }

    virtual ~Appliance() {}
};

// 1st derived class
class Fan : public Appliance {
    int blades;
    string brand;

public:
    Fan(float v, float c, int b, string br)
        : Appliance(v, c), blades(b), brand(br) {}

    float calculatePower() override {
        return voltage * current;
    }

    void display() override {} // not used now

    int getBlades() { return blades; }
    string getBrand() { return brand; }
};

// 2nd derived class
class AirConditioner : public Appliance {
    int ton;
    string mode;

public:
    AirConditioner(float v, float c, int t, string m)
        : Appliance(v, c), ton(t), mode(m) {}

    float calculatePower() override {
        return voltage * current;
    }

    void display() override {} // not used now

    int getTon() { return ton; }
    string getMode() { return mode; }
};

int main() {
    vector<Appliance*> appliances;

    string userType;
    cout << "Enter appliance type (Fan/AC): ";
    cin >> userType;

    ifstream file("appliances.csv");

    if (!file) {
        cout << "File not found!\n";
        return 1;
    }

    string line;
    getline(file, line); // skip header

    while (getline(file, line)) {
        stringstream ss(line);

        string type, v_str, c_str, extra1, extra2;

        getline(ss, type, ',');
        getline(ss, v_str, ',');
        getline(ss, c_str, ',');
        getline(ss, extra1, ',');
        getline(ss, extra2, ',');

        float v = stof(v_str);
        float c = stof(c_str);

        if (type == userType) {

            if (type == "Fan") {
                int blades = stoi(extra1);
                string brand = extra2;

                appliances.push_back(new Fan(v, c, blades, brand));
            }
            else if (type == "AC") {
                int ton = stoi(extra1);
                string mode = extra2;

                appliances.push_back(new AirConditioner(v, c, ton, mode));
            }
        }
    }

    file.close();

    if (appliances.empty()) {
        cout << "No matching data found!\n";
    } else {
        cout << "\n================ TABULAR OUTPUT ================\n\n";

        cout << left << setw(10) << "Type"
             << setw(10) << "Voltage"
             << setw(10) << "Current"
             << setw(10) << "Extra1"
             << setw(15) << "Extra2"
             << setw(10) << "Power" << endl;

        cout << "---------------------------------------------------------------\n";

        for (auto app : appliances) {

            if (Fan* f = dynamic_cast<Fan*>(app)) {
                cout << left << setw(10) << "Fan"
                     << setw(10) << f->getVoltage()
                     << setw(10) << f->getCurrent()
                     << setw(10) << f->getBlades()
                     << setw(15) << f->getBrand()
                     << setw(10) << f->calculatePower()
                     << endl;
            }

            else if (AirConditioner* ac = dynamic_cast<AirConditioner*>(app)) {
                cout << left << setw(10) << "AC"
                     << setw(10) << ac->getVoltage()
                     << setw(10) << ac->getCurrent()
                     << setw(10) << ac->getTon()
                     << setw(15) << ac->getMode()
                     << setw(10) << ac->calculatePower()
                     << endl;
            }
        }
    }

    // Free memory
    for (auto app : appliances) {
        delete app;
    }

    return 0;
}
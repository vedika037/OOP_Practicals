#include <iostream>
#include <vector>
#include <fstream>
#include <cmath>
using namespace std;

// Base Class
class Scaler {
public:
    Scaler() {
        cout << "\nScaler Constructor Called";
    }
    virtual void scaleData(vector<float>& data) = 0;

     virtual ~Scaler() {
        cout << "\nScaler Destructor Called";
    }
};

class MinMaxScaler : public Scaler {
public:
    MinMaxScaler() {
        cout << "\nMinMaxScaler Constructor Called";
    }

    void scaleData(vector<float>& data) override {
        float minVal = data[0], maxVal = data[0];

        for (float val : data) {
            if (val < minVal) minVal = val;
            if (val > maxVal) maxVal = val;
        }
        cout << "\nMin-Max Scaled Data:\n";
        for (float val : data) {
            cout << (val - minVal) / (maxVal - minVal) << " ";
        }
        cout << endl;
    }
        ~MinMaxScaler() {
        cout << "\nMinMaxScaler Destructor Called";
    }
};

class StandardScaler : public Scaler {
public:
    StandardScaler() {
        cout << "\nStandardScaler Constructor Called";
    }
    void scaleData(vector<float>& data) override {
        float sum = 0, mean, stdDev = 0;

        for (float val : data)
            sum += val;

        mean = sum / data.size();

        for (float val : data)
            stdDev += pow(val - mean, 2);

        stdDev = sqrt(stdDev / data.size());

        cout << "\nStandard Scaled Data:\n";
        for (float val : data) {
            cout << (val - mean) / stdDev << " ";
        }
        cout << endl;
    }
        ~StandardScaler() {
        cout << "\nStandardScaler Destructor Called";
    }
};

int main() {
    ifstream file("file.csv");

    if (!file) {
        cout << "Error opening file!\n";
        return 1;
    }

    vector<float> screenTime, sleepHours;
    float s, sl;

    string header;
    getline(file, header);

    while (file >> s >> sl) {
        screenTime.push_back(s);
        sleepHours.push_back(sl);
    }

    file.close();

    cout << "Data Loaded Successfully!\n";

    Scaler* scaler;

    MinMaxScaler minMax;
    StandardScaler standard;

    // Min-Max Scaling
    scaler = &minMax;
    cout << "\n--- Screen Time ---";
    scaler->scaleData(screenTime);

    cout << "\n--- Sleep Hours ---";
    scaler->scaleData(sleepHours);

    // Standard Scaling
    scaler = &standard;
    cout << "\n--- Screen Time ---";
    scaler->scaleData(screenTime);

    cout << "\n--- Sleep Hours ---";
    scaler->scaleData(sleepHours);

    return 0;
}
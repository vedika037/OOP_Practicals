//Name : VEDIKA CHOUDHARY
// UID : 24006062
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

class StudentModel {
private:
    string modelName;
    int datasetSize;
    int trainingEpochs;

public:
    // Constructor
    StudentModel() {
        modelName = "Student Pass Prediction Model";
        datasetSize = 0;
        trainingEpochs = 50;

        cout << "Model Name: " << modelName << endl;
        cout << "Training Epochs: " << trainingEpochs << endl;
    }

    void loadDataset(string filename) {
        ifstream file(filename);
        string line;

        if (!file.is_open()) {
            cout << "Dataset not found!\n";
            return;
        }

        getline(file, line); 

        while (getline(file, line)) {
            datasetSize++;
        }

        file.close();

        cout << "Dataset Loaded Successfully\n";
        cout << "Dataset Size: " << datasetSize << " records\n\n";
    }

    void predict() {
        double study_hours, attendance, assignment;

        cout << "Enter Study Hours: ";
        cin >> study_hours;

        cout << "Enter Attendance Percentage: ";
        cin >> attendance;

        cout << "Enter Assignment Score: ";
        cin >> assignment;

        // Simple scoring logic
        double score = study_hours + (attendance / 20) + (assignment / 20);

        cout << "\nModel Prediction:\n";

        if (score >= 8)
            cout << "Result: PASS\n";
        else
            cout << "Result: FAIL\n";
    }

    // Destructor
    ~StudentModel() {
        cout << "\nModel session ended and resources released.\n";
    }
};

int main() {
    StudentModel model;                 
    model.loadDataset("student_data.csv");
    model.predict();
    return 0;                        
}
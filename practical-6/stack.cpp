//Vedika Choudhary
// UID : 24006062
#include <iostream>
#include <vector>
#include <stack>
#include <fstream>
#include <sstream>
using namespace std;

// BASE CLASS
class Operation {
public:
    virtual void apply(vector<float>& data) = 0;
    virtual ~Operation() {}
};

// NORMALIZE
class Normalize : public Operation {
public:
    void apply(vector<float>& data) override {
        if (data.empty()) {
            cout << "No data to normalize!\n";
            return;
        }

        float maxVal = data[0];
        for (float val : data)
            if (val > maxVal)
                maxVal = val;

        if (maxVal == 0) {
            cout << "Cannot normalize (max = 0)\n";
            return;
        }

        for (float &val : data)
            val /= maxVal;

        cout << "Data normalized.\n";
    }
};

// SCALE
class Scale : public Operation {
private:
    float factor;

public:
    Scale(float f) : factor(f) {}

    void apply(vector<float>& data) override {
        if (data.empty()) {
            cout << "No data to scale!\n";
            return;
        }

        for (float &val : data)
            val *= factor;

        cout << "Data scaled by " << factor << ".\n";
    }
};

// DATA PREPROCESSOR
class DataPreprocessor {
private:
    vector<float> data;
    stack<vector<float>> undoStack;
    stack<vector<float>> redoStack;

public:
    void loadFromFile() {
        ifstream file("dataa.csv");

        if (!file) {
            cout << "Error opening data.csv!\n";
            return;
        }

        data.clear();
        while (!undoStack.empty()) undoStack.pop();
        while (!redoStack.empty()) redoStack.pop();

        string line;

        // Skip header
        getline(file, line);

        while (getline(file, line)) {
            stringstream ss(line);
            string temp;

            while (getline(ss, temp, ',')) {
                try {
                    data.push_back(stof(temp));
                } catch (...) {
                    cout << "Invalid data skipped: " << temp << endl;
                }
            }
        }

        file.close();

        if (data.empty())
            cout << "No data loaded!\n";
        else
            cout << "Data loaded successfully!\n";
    }

    void saveToFile() {
        ofstream file("output.csv");

        file << "data\n";
        for (float val : data)
            file << val << "\n";

        file.close();
        cout << "Saved to output.csv\n";
    }

    void display() {
        if (data.empty()) {
            cout << "No data available!\n";
            return;
        }

        cout << "Data: ";
        for (float val : data)
            cout << val << " ";
        cout << endl;
    }

    void saveState() {
        undoStack.push(data);
        while (!redoStack.empty()) redoStack.pop();
    }

    void applyOperation(Operation& op) {
        if (data.empty()) {
            cout << "No data loaded!\n";
            return;
        }

        saveState();
        op.apply(data);
    }

    void undo() {
        if (!undoStack.empty()) {
            redoStack.push(data);
            data = undoStack.top();
            undoStack.pop();
            cout << "Undo successful.\n";
        } else {
            cout << "Nothing to undo.\n";
        }
    }

    void redo() {
        if (!redoStack.empty()) {
            undoStack.push(data);
            data = redoStack.top();
            redoStack.pop();
            cout << "Redo successful.\n";
        } else {
            cout << "Nothing to redo.\n";
        }
    }
};

int main() {
    DataPreprocessor dp;
    int choice;
    float factor;

    do {
        cout << "\n====== MENU ======\n";
        cout << "1. Load Data\n";
        cout << "2. Display\n";
        cout << "3. Normalize\n";
        cout << "4. Scale\n";
        cout << "5. Undo\n";
        cout << "6. Redo\n";
        cout << "7. Save\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            dp.loadFromFile();
            break;

        case 2:
            dp.display();
            break;

        case 3: {
            Normalize op;
            dp.applyOperation(op);
            break;
        }

        case 4: {
            cout << "Enter factor: ";
            cin >> factor;
            Scale op(factor);
            dp.applyOperation(op);
            break;
        }

        case 5:
            dp.undo();
            break;

        case 6:
            dp.redo();
            break;

        case 7:
            dp.saveToFile();
            break;

        case 0:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
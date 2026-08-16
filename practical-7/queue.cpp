//Vedika Choudhary
// UID : 24006062
#include <iostream>
#include <fstream>
using namespace std;

class CircularQueue {
private:
    int front, rear, capacity;
    int *arr;

public:
    // Constructor
    CircularQueue(int size) {
        capacity = size;
        front = rear = -1;
        arr = new int[capacity];
    }

    // Destructor
    ~CircularQueue() {
        delete[] arr;
    }

    // Check if empty
    bool isEmpty() {
        return (front == -1);
    }

    // Check if full
    bool isFull() {
        return (front == (rear + 1) % capacity);
    }

    // Enqueue
    void enqueue(int value) {
        if (isFull()) {
            cout << "Queue Overflow!\n";
            return;
        }

        if (isEmpty()) {
            front = rear = 0;
        } else {
            rear = (rear + 1) % capacity;
        }

        arr[rear] = value;
        cout << value << " enqueued\n";
    }

    // Dequeue
    void dequeue() {
        if (isEmpty()) {
            cout << "Queue Underflow!\n";
            return;
        }

        cout << arr[front] << " dequeued\n";

        if (front == rear) {
            // Last element removed
            front = rear = -1;
        } else {
            front = (front + 1) % capacity;
        }
    }

    // Display
    void display() {
        if (isEmpty()) {
            cout << "Queue is empty\n";
            return;
        }

        cout << "Queue: ";
        int i = front;

        while (true) {
            cout << arr[i] << " ";
            if (i == rear)
                break;
            i = (i + 1) % capacity;
        }
        cout << endl;
    }

    // Load from file
void loadFromFile(string filename) {
    ifstream file(filename);

    if (!file) {
        cout << "Error opening file!\n";
        return;
    }

    string line;
    
    // Skip header
    getline(file, line);

    while (getline(file, line)) {
        int value = stoi(line); // convert string to int
        enqueue(value);
    }

    file.close();
    cout << "CSV data loaded successfully!\n";
}
};

int main() {
    int capacity, choice, value;

    cout << "Enter queue capacity: ";
    cin >> capacity;

    CircularQueue q(capacity);

    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Enqueue\n";
        cout << "2. Dequeue\n";
        cout << "3. Display\n";
        cout << "4. Load from File\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value: ";
            cin >> value;
            q.enqueue(value);
            break;

        case 2:
            q.dequeue();
            break;

        case 3:
            q.display();
            break;

        case 4:
            q.loadFromFile("data.csv");
            break;

        case 5:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}
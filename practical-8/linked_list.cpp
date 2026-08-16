// Vedika Choudhary
// UID : 24006062
#include <iostream>
#include <fstream>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int value) {
        data = value;
        next = NULL;
    }
};

class LinkedList {
private:
    Node* head;

public:
    LinkedList() {
        head = NULL;
    }

    void insertAtEnd(int value) {
        Node* newNode = new Node(value);

        if (head == NULL) {
            head = newNode;
            return;
        }

        Node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }

    void insertAtPosition(int value, int pos) {
        Node* newNode = new Node(value);

        if (pos == 1) {
            newNode->next = head;
            head = newNode;
            return;
        }

        Node* temp = head;
        for (int i = 1; i < pos - 1 && temp != NULL; i++) {
            temp = temp->next;
        }

        if (temp == NULL) {
            cout << "Invalid position\n";
            return;
        }

        newNode->next = temp->next;
        temp->next = newNode;
    }

    
    void deleteAtPosition(int pos) {
        if (head == NULL) {
            cout << "List empty\n";
            return;
        }

        Node* temp = head;

        if (pos == 1) {
            head = head->next;
            delete temp;
            return;
        }

        Node* prev = NULL;
        for (int i = 1; i < pos && temp != NULL; i++) {
            prev = temp;
            temp = temp->next;
        }

        if (temp == NULL) {
            cout << "Invalid position\n";
            return;
        }

        prev->next = temp->next;
        delete temp;
    }

    void display() {
        Node* temp = head;
        while (temp != NULL) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }

    void loadFromCSV(string filename) {
        ifstream file(filename);

        if (!file) {
            cout << "Error opening file\n";
            return;
        }

        string line;
        getline(file, line); 

        int value;
        while (file >> value) {
            insertAtEnd(value);
        }

        file.close();
        cout << "Data loaded from CSV\n";
    }

    void saveToCSV(string filename) {
        ofstream file(filename);

        file << "data\n";

        Node* temp = head;
        while (temp != NULL) {
            file << temp->data << "\n";
            temp = temp->next;
        }

        file.close();
        cout << "CSV updated successfully\n";
    }
};

int main() {
    LinkedList list;
    int choice, value, pos;

    list.loadFromCSV("data.csv");

    do {
        cout << "\n===== MENU =====\n";
        cout << "1. Insert at End\n";
        cout << "2. Insert at Position\n";
        cout << "3. Delete at Position\n";
        cout << "4. Display\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value: ";
            cin >> value;
            list.insertAtEnd(value);
            list.saveToCSV("data.csv");
            break;

        case 2:
            cout << "Enter value and position: ";
            cin >> value >> pos;
            list.insertAtPosition(value, pos);
            list.saveToCSV("data.csv");
            break;

        case 3:
            cout << "Enter position: ";
            cin >> pos;
            list.deleteAtPosition(pos);
            list.saveToCSV("data.csv");
            break;

        case 4:
            list.display();
            break;

        case 5:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid choice\n";
        }

    } while (choice != 5);

    return 0;
}

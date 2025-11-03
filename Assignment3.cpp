#include <iostream>
#include <string>
using namespace std;

struct Patient {
    int id;
    string name;
    int age;
    string disease;
    Patient* next;
};


void addPatient(Patient*& head);
void displayPatients(Patient* head);
void freeList(Patient* head);

int main() {
    Patient* head = nullptr;
    int choice;

    do {
        cout << "\n--- Hospital Management System ---\n";
        cout << "1. Add Patient\n";
        cout << "2. Display Patients\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                addPatient(head);
                break;
            case 2:
                displayPatients(head);
                break;
            case 3:
                cout << "Exiting program.\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 3);

   
    freeList(head);

    return 0;
}

void addPatient(Patient*& head) {
    Patient* newPatient = new Patient;

    cout << "Enter Patient ID: ";
    cin >> newPatient->id;
    cin.ignore();

    cout << "Enter Patient Name: ";
    getline(cin, newPatient->name);

    cout << "Enter Patient Age: ";
    cin >> newPatient->age;
    cin.ignore();

    cout << "Enter Disease: ";
    getline(cin, newPatient->disease);

    newPatient->next = nullptr;


    if (head == nullptr) {
        head = newPatient;
    } else {
        Patient* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newPatient;
    }

    cout << "Patient added successfully.\n";
}

void displayPatients(Patient* head) {
    if (head == nullptr) {
        cout << "No patients to display.\n";
        return;
    }

    cout << "\nList of Patients:\n";
    Patient* temp = head;
    while (temp != nullptr) {
        cout << "ID: " << temp->id << "\n";
        cout << "Name: " << temp->name << "\n";
        cout << "Age: " << temp->age << "\n";
        cout << "Disease: " << temp->disease << "\n";
        cout << "------------------------\n";
        temp = temp->next;
    }
}

void freeList(Patient* head) {
    while (head != nullptr) {
        Patient* temp = head;
        head = head->next;
        delete temp;
    }
}
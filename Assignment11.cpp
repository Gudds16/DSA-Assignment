#include <iostream>
#include <string>
#include <vector>
using namespace std;

const int TABLE_SIZE = 10; // hash table size

struct Student {
    int id;
    string name;
    int age;
    string course;
    Student* next; // for handling collisions (chaining)

    Student(int id, string name, int age, string course)
        : id(id), name(name), age(age), course(course), next(nullptr) {}
};


class HashTable {
private:
    vector<Student*> table;

 
    int hashFunction(int key) {
        return key % TABLE_SIZE;
    }

public:
    HashTable() {
        table.resize(TABLE_SIZE, nullptr);
    }

 
    void addStudent(int id, string name, int age, string course) {
        int index = hashFunction(id);
        Student* newStudent = new Student(id, name, age, course);

        if (table[index] == nullptr) {
            table[index] = newStudent;
        } else {
            
            Student* temp = table[index];
            while (temp->next != nullptr) {
                if (temp->id == id) {
                    cout << "Student ID already exists!\n";
                    delete newStudent;
                    return;
                }
                temp = temp->next;
            }
            temp->next = newStudent;
        }
        cout << "Student added successfully.\n";
    }

    // Retrieve a student by ID
    void getStudent(int id) {
        int index = hashFunction(id);
        Student* temp = table[index];

        while (temp != nullptr) {
            if (temp->id == id) {
                cout << "ID: " << temp->id
                     << ", Name: " << temp->name
                     << ", Age: " << temp->age
                     << ", Course: " << temp->course << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Student not found!\n";
    }

    // Delete a student by ID
    void deleteStudent(int id) {
        int index = hashFunction(id);
        Student* temp = table[index];
        Student* prev = nullptr;

        while (temp != nullptr) {
            if (temp->id == id) {
                if (prev == nullptr)
                    table[index] = temp->next;
                else
                    prev->next = temp->next;

                delete temp;
                cout << "Student deleted successfully.\n";
                return;
            }
            prev = temp;
            temp = temp->next;
        }
        cout << "Student not found!\n";
    }

    // Display all records
    void displayAll() {
        cout << "\n--- All Student Records ---\n";
        for (int i = 0; i < TABLE_SIZE; i++) {
            Student* temp = table[i];
            if (temp == nullptr)
                continue;

            cout << "Bucket " << i << ": ";
            while (temp != nullptr) {
                cout << "[" << temp->id << ", " << temp->name << ", "
                     << temp->age << ", " << temp->course << "] -> ";
                temp = temp->next;
            }
            cout << "NULL\n";
        }
    }
};

int main() {
    HashTable ht;
    int choice;

    do {
        cout << "\n=== Student Information System ===\n";
        cout << "1. Add New Student\n";
        cout << "2. Retrieve Student Info\n";
        cout << "3. Delete Student Record\n";
        cout << "4. Display All Students\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            int id, age;
            string name, course;
            cout << "Enter Student ID: ";
            cin >> id;
            cout << "Enter Name: ";
            cin.ignore();
            getline(cin, name);
            cout << "Enter Age: ";
            cin >> age;
            cout << "Enter Course: ";
            cin.ignore();
            getline(cin, course);
            ht.addStudent(id, name, age, course);
        }
        else if (choice == 2) {
            int id;
            cout << "Enter Student ID to search: ";
            cin >> id;
            ht.getStudent(id);
        }
        else if (choice == 3) {
            int id;
            cout << "Enter Student ID to delete: ";
            cin >> id;
            ht.deleteStudent(id);
        }
        else if (choice == 4) {
            ht.displayAll();
        }
        else if (choice == 5) {
            cout << "Exiting... Goodbye!\n";
        }
        else {
            cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 5);

    return 0;
}
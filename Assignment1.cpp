#include <iostream>
#include <string>
using namespace std;

struct Entry {
    string personName;
    string phoneNum;
    string emailAddr;
};

void inputData(Entry book[], int count) {
    for (int i = 0; i < count; i++) {
        cout << "\nEntry " << i + 1 << ":\n";
        cout << "Name: ";
        getline(cin, book[i].personName);
        cout << "Phone: ";
        getline(cin, book[i].phoneNum);
        cout << "Email: ";
        getline(cin, book[i].emailAddr);
    }
}

void searchContact(Entry book[], int count, string target) {
    for (int i = 0; i < count; i++) {
        if (book[i].personName == target) {
            cout << "\n--- Found ---\n";
            cout << "Name: " << book[i].personName << endl;
            cout << "Phone: " << book[i].phoneNum << endl;
            cout << "Email: " << book[i].emailAddr << endl;
            return;
        }
    }
    cout << "\nNot found in directory\n";
}

int main() {
    int total;
    cout << "Total entries: ";
    cin >> total;
    cin.ignore();
    
    Entry book[total];
    
    inputData(book, total);
    
    string target;
    cout << "\nSearch for: ";
    getline(cin, target);
    
    searchContact(book, total, target);
    
    return 0;
}

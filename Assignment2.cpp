#include <iostream>
#include <fstream>
using namespace std;

int main() {
    ifstream inFile("temperatures.txt");
    float temps[100];
    int count = 0;
    
    while (inFile >> temps[count]) {
        count++;
    }
    inFile.close();
    
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (temps[j] > temps[j + 1]) {
                float temp = temps[j];
                temps[j] = temps[j + 1];
                temps[j + 1] = temp;
            }
        }
    }
    
    cout << "Sorted Temperatures:\n";
    for (int i = 0; i < count; i++) {
        cout << temps[i] << endl;
    }
    
    ofstream outFile("sorted_temperatures.txt");
    for (int i = 0; i < count; i++) {
        outFile << temps[i] << endl;
    }
    outFile.close();
    
    cout << "\nSaved to sorted_temperatures.txt" << endl;
    
    return 0;
}
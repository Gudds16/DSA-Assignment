#include <iostream>
#include <string>
using namespace std;

struct Product {
    int id;
    string name;
    int quantity;
    double price;
    Product* next;
    Product* related;
};

class WarehouseInventory {
private:
    Product* head;
    int size;

public:
    WarehouseInventory() : head(nullptr), size(0) {}

    void addProduct(int id, string name, int quantity, double price) {
        Product* newProduct = new Product;
        newProduct->id = id;
        newProduct->name = name;
        newProduct->quantity = quantity;
        newProduct->price = price;
        newProduct->next = nullptr;
        newProduct->related = nullptr;

        if (head == nullptr) {
            head = newProduct;
        } else {
            Product* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newProduct;
        }
        size++;
        cout << "Product added: " << name << endl;
    }

    void updateQuantity(int id, int newQuantity) {
        Product* temp = head;
        while (temp != nullptr) {
            if (temp->id == id) {
                temp->quantity = newQuantity;
                cout << "Updated quantity for " << temp->name << " to " << newQuantity << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "Product not found" << endl;
    }

    double calculateTotalValue() {
        double total = 0;
        Product* temp = head;
        while (temp != nullptr) {
            total += temp->quantity * temp->price;
            temp = temp->next;
        }
        return total;
    }

    void linkRelatedProducts(int id1, int id2) {
        Product* prod1 = findProduct(id1);
        Product* prod2 = findProduct(id2);
        if (prod1 != nullptr && prod2 != nullptr) {
            prod1->related = prod2;
            cout << "Linked " << prod1->name << " with " << prod2->name << endl;
        }
    }

    Product* findProduct(int id) {
        Product* temp = head;
        while (temp != nullptr) {
            if (temp->id == id) {
                return temp;
            }
            temp = temp->next;
        }
        return nullptr;
    }

    void displayInventory() {
        Product* temp = head;
        cout << "\n=== Warehouse Inventory ===" << endl;
        while (temp != nullptr) {
            cout << "ID: " << temp->id << " | Name: " << temp->name 
                 << " | Qty: " << temp->quantity << " | Price: $" << temp->price;
            if (temp->related != nullptr) {
                cout << " | Related: " << temp->related->name;
            }
            cout << endl;
            temp = temp->next;
        }
    }

    void moveProduct(int id, int quantityToMove, int targetRack) {
        Product* temp = findProduct(id);
        if (temp != nullptr && temp->quantity >= quantityToMove) {
            temp->quantity -= quantityToMove;
            cout << "Moved " << quantityToMove << " units of " << temp->name 
                 << " to rack " << targetRack << endl;
        } else {
            cout << "Insufficient quantity or product not found" << endl;
        }
    }

    ~WarehouseInventory() {
        Product* current = head;
        while (current != nullptr) {
            Product* next = current->next;
            delete current;
            current = next;
        }
    }
};

int main() {
    WarehouseInventory warehouse;

    warehouse.addProduct(101, "Laptop", 50, 800);
    warehouse.addProduct(102, "Smartphone", 100, 500);
    warehouse.addProduct(103, "Tablet", 30, 400);

    warehouse.displayInventory();

    warehouse.updateQuantity(102, 120);

    cout << "\nTotal Inventory Value: $" << warehouse.calculateTotalValue() << endl;

    warehouse.linkRelatedProducts(102, 103);

    warehouse.moveProduct(101, 10, 5);

    warehouse.displayInventory();

    cout << "\nFinal Total Inventory Value: $" << warehouse.calculateTotalValue() << endl;

    return 0;
}
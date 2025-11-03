#include <iostream>
#include <string>
using namespace std;

struct Contact {
    int id;
    string name;
    string phone;
    string email;
};

struct Node {
    Contact contact;
    Node* left;
    Node* right;
    int height;
};

int height(Node* n) {
    return n ? n->height : 0;
}

int getBalance(Node* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

Node* newNode(Contact contact) {
    Node* node = new Node();
    node->contact = contact;
    node->left = node->right = nullptr;
    node->height = 1;
    return node;
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;
    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;
    return y;
}

Node* insert(Node* node, Contact contact) {
    if (!node)
        return newNode(contact);

    if (contact.name < node->contact.name)
        node->left = insert(node->left, contact);
    else if (contact.name > node->contact.name)
        node->right = insert(node->right, contact);
    else
        return node; // duplicate name not allowed

    node->height = 1 + max(height(node->left), height(node->right));

    int balance = getBalance(node);

    // Balancing cases
    if (balance > 1 && contact.name < node->left->contact.name)
        return rightRotate(node);

    if (balance < -1 && contact.name > node->right->contact.name)
        return leftRotate(node);

    if (balance > 1 && contact.name > node->left->contact.name) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && contact.name < node->right->contact.name) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

void searchByName(Node* root, string name) {
    if (!root)
        return;
    if (root->contact.name == name) {
        cout << "Found: " << root->contact.name << " | " << root->contact.phone << " | " << root->contact.email << endl;
        return;
    } else if (name < root->contact.name)
        searchByName(root->left, name);
    else
        searchByName(root->right, name);
}

void searchByPhone(Node* root, string phone) {
    if (!root)
        return;
    if (root->contact.phone == phone) {
        cout << "Found: " << root->contact.name << " | " << root->contact.phone << " | " << root->contact.email << endl;
    }
    searchByPhone(root->left, phone);
    searchByPhone(root->right, phone);
}

void searchByEmail(Node* root, string email) {
    if (!root)
        return;
    if (root->contact.email == email) {
        cout << "Found: " << root->contact.name << " | " << root->contact.phone << " | " << root->contact.email << endl;
    }
    searchByEmail(root->left, email);
    searchByEmail(root->right, email);
}

void updateContact(Node* root, string name, string newPhone, string newEmail) {
    if (!root)
        return;
    if (root->contact.name == name) {
        root->contact.phone = newPhone;
        root->contact.email = newEmail;
        cout << "Contact updated successfully!" << endl;
        return;
    } else if (name < root->contact.name)
        updateContact(root->left, name, newPhone, newEmail);
    else
        updateContact(root->right, name, newPhone, newEmail);
}

void inorder(Node* root) {
    if (!root)
        return;
    inorder(root->left);
    cout << root->contact.id << " | " << root->contact.name << " | "
         << root->contact.phone << " | " << root->contact.email << endl;
    inorder(root->right);
}

int main() {
    Node* root = nullptr;

    // Initial contacts
    Contact c1 = {101, "Rahul Sharma", "9876543210", "rahul@example.com"};
    Contact c2 = {102, "Priya Patel", "1234567890", "priya@example.com"};
    Contact c3 = {103, "Aarav Gupta", "8765432109", "aarav@example.com"};

    root = insert(root, c1);
    root = insert(root, c2);
    root = insert(root, c3);

    cout << "\n=== Contact List (Inorder Traversal) ===\n";
    inorder(root);

    cout << "\n=== Search Contact by Name ===\n";
    searchByName(root, "Priya Patel");

    cout << "\n=== Search Contact by Phone ===\n";
    searchByPhone(root, "8765432109");

    cout << "\n=== Update Contact Info ===\n";
    updateContact(root, "Rahul Sharma", "9999999999", "rahul_new@example.com");

    cout << "\n=== Updated Contact List ===\n";
    inorder(root);

    return 0;
}
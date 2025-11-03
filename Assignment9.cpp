#include <iostream>
#include <queue>
using namespace std;

struct Node {
  int data;
  Node* left;
  Node* right;
  int count;
};

class BST {
private:
  Node* root;

  Node* createNode(int value) {
    Node* newNode = new Node;
    newNode->data = value;
    newNode->left = nullptr;
    newNode->right = nullptr;
    newNode->count = 1;
    return newNode;
  }

  Node* insertNode(Node* node, int value) {
    if (node == nullptr) {
      return createNode(value);
    }
    if (value < node->data) {
      node->left = insertNode(node->left, value);
    } else if (value > node->data) {
      node->right = insertNode(node->right, value);
    } else {
      node->count++;
      cout << "Duplicate entry. Count increased to " << node->count << endl;
    }
    return node;
  }

  Node* findMin(Node* node) {
    while (node->left != nullptr) {
      node = node->left;
    }
    return node;
  }

  Node* deleteNode(Node* node, int value) {
    if (node == nullptr) {
      return nullptr;
    }
    if (value < node->data) {
      node->left = deleteNode(node->left, value);
    } else if (value > node->data) {
      node->right = deleteNode(node->right, value);
    } else {
      if (node->count > 1) {
        node->count--;
        cout << "Duplicate count decreased to " << node->count << endl;
        return node;
      }
      if (node->left == nullptr && node->right == nullptr) {
        delete node;
        return nullptr;
      } else if (node->left == nullptr) {
        Node* temp = node->right;
        delete node;
        return temp;
      } else if (node->right == nullptr) {
        Node* temp = node->left;
        delete node;
        return temp;
      } else {
        Node* temp = findMin(node->right);
        node->data = temp->data;
        node->count = temp->count;
        temp->count = 1;
        node->right = deleteNode(node->right, temp->data);
      }
    }
    return node;
  }

  bool searchNode(Node* node, int value) {
    if (node == nullptr) {
      return false;
    }
    if (value == node->data) {
      return true;
    } else if (value < node->data) {
      return searchNode(node->left, value);
    } else {
      return searchNode(node->right, value);
    }
  }

  void inorder(Node* node) {
    if (node != nullptr) {
      inorder(node->left);
      cout << node->data;
      if (node->count > 1) {
        cout << "(" << node->count << ")";
      }
      cout << " ";
      inorder(node->right);
    }
  }

  void preorder(Node* node) {
    if (node != nullptr) {
      cout << node->data;
      if (node->count > 1) {
        cout << "(" << node->count << ")";
      }
      cout << " ";
      preorder(node->left);
      preorder(node->right);
    }
  }

  void postorder(Node* node) {
    if (node != nullptr) {
      postorder(node->left);
      postorder(node->right);
      cout << node->data;
      if (node->count > 1) {
        cout << "(" << node->count << ")";
      }
      cout << " ";
    }
  }

  int depth(Node* node) {
    if (node == nullptr) {
      return 0;
    }
    int leftDepth = depth(node->left);
    int rightDepth = depth(node->right);
    return (leftDepth > rightDepth ? leftDepth : rightDepth) + 1;
  }

  void mirror(Node* node) {
    if (node == nullptr) {
      return;
    }
    Node* temp = node->left;
    node->left = node->right;
    node->right = temp;
    mirror(node->left);
    mirror(node->right);
  }

  Node* copyTree(Node* node) {
    if (node == nullptr) {
      return nullptr;
    }
    Node* newNode = createNode(node->data);
    newNode->count = node->count;
    newNode->left = copyTree(node->left);
    newNode->right = copyTree(node->right);
    return newNode;
  }

  void displayParentNodes(Node* node) {
    if (node == nullptr || (node->left == nullptr && node->right == nullptr)) {
      return;
    }
    cout << "Parent: " << node->data << " -> Children: ";
    if (node->left != nullptr) {
      cout << "Left=" << node->left->data << " ";
    }
    if (node->right != nullptr) {
      cout << "Right=" << node->right->data;
    }
    cout << endl;
    displayParentNodes(node->left);
    displayParentNodes(node->right);
  }

  void displayLeafNodes(Node* node) {
    if (node == nullptr) {
      return;
    }
    if (node->left == nullptr && node->right == nullptr) {
      cout << node->data << " ";
      return;
    }
    displayLeafNodes(node->left);
    displayLeafNodes(node->right);
  }

  void levelOrder(Node* node) {
    if (node == nullptr) {
      return;
    }
    queue<Node*> q;
    q.push(node);
    while (!q.empty()) {
      int levelSize = q.size();
      for (int i = 0; i < levelSize; i++) {
        Node* current = q.front();
        q.pop();
        cout << current->data;
        if (current->count > 1) {
          cout << "(" << current->count << ")";
        }
        cout << " ";
        if (current->left != nullptr) {
          q.push(current->left);
        }
        if (current->right != nullptr) {
          q.push(current->right);
        }
      }
      cout << endl;
    }
  }

public:
  BST() : root(nullptr) {}

  void insert(int value) {
    root = insertNode(root, value);
  }

  void remove(int value) {
    root = deleteNode(root, value);
  }

  bool search(int value) {
    return searchNode(root, value);
  }

  void displayInorder() {
    cout << "Inorder: ";
    inorder(root);
    cout << endl;
  }

  void displayPreorder() {
    cout << "Preorder: ";
    preorder(root);
    cout << endl;
  }

  void displayPostorder() {
    cout << "Postorder: ";
    postorder(root);
    cout << endl;
  }

  int getDepth() {
    return depth(root);
  }

  void createMirror() {
    mirror(root);
  }

  BST* createCopy() {
    BST* newTree = new BST();
    newTree->root = copyTree(root);
    return newTree;
  }

  void showParentNodes() {
    cout << "Parent nodes with children:" << endl;
    displayParentNodes(root);
  }

  void showLeafNodes() {
    cout << "Leaf nodes: ";
    displayLeafNodes(root);
    cout << endl;
  }

  void showLevelWise() {
    cout << "Level-wise display:" << endl;
    levelOrder(root);
  }
};

int main() {
  BST tree;

  tree.insert(50);
  tree.insert(30);
  tree.insert(70);
  tree.insert(20);
  tree.insert(40);
  tree.insert(60);
  tree.insert(80);
  tree.insert(30);
  tree.insert(70);

  cout << "\nTraversals:" << endl;
  tree.displayInorder();
  tree.displayPreorder();
  tree.displayPostorder();

  cout << "\nDepth of tree: " << tree.getDepth() << endl;

  cout << "\nSearching for 40: " << (tree.search(40) ? "Found" : "Not Found") << endl;
  cout << "Searching for 100: " << (tree.search(100) ? "Found" : "Not Found") << endl;

  cout << endl;
  tree.showParentNodes();

  cout << endl;
  tree.showLeafNodes();

  cout << "\nLevel-wise display:" << endl;
  tree.showLevelWise();

  cout << "\nCreating copy of tree..." << endl;
  BST* copiedTree = tree.createCopy();
  cout << "Copied tree Inorder: ";
  copiedTree->displayInorder();

  cout << "\nCreating mirror image..." << endl;
  tree.createMirror();
  cout << "Mirror tree Inorder: ";
  tree.displayInorder();

  cout << "\nDeleting node 30..." << endl;
  tree.remove(30);
  tree.displayInorder();

  cout << "\nDeleting node 50..." << endl;
  tree.remove(50);
  tree.displayInorder();

  delete copiedTree;
  return 0;
}

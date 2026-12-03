
#include <iostream>
#include <queue>
#include <string>
using namespace std;

struct Product {
    int id, quantity, priority;
    string name;
};

struct Node {
    Product data;
    Node *left, *right;

    Node(Product p) {
        data = p;
        left = right = NULL;
    }
};

Node* insert(Node* root, Product p) {
    if (!root) return new Node(p);

    if (p.id < root->data.id)
        root->left = insert(root->left, p);
    else if (p.id > root->data.id)
        root->right = insert(root->right, p);

    return root;
}

Node* search(Node* root, int id) {
    if (!root || root->data.id == id)
        return root;

    if (id < root->data.id)
        return search(root->left, id);

    return search(root->right, id);
}

Node* minNode(Node* root) {
    while (root && root->left)
        root = root->left;
    return root;
}

Node* deleteNode(Node* root, int id) {
    if (!root) return root;

    if (id < root->data.id)
        root->left = deleteNode(root->left, id);
    else if (id > root->data.id)
        root->right = deleteNode(root->right, id);
    else {
        if (!root->left) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        if (!root->right) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = minNode(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data.id);
    }
    return root;
}

void preorder(Node* root) {
    if (!root) return;
    cout << root->data.id << " " << root->data.name << endl;
    preorder(root->left);
    preorder(root->right);
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->data.id << " " << root->data.name << endl;
    inorder(root->right);
}

void postorder(Node* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->data.id << " " << root->data.name << endl;
}

void levelOrder(Node* root) {
    if (!root) return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* temp = q.front();
        q.pop();

        cout << temp->data.id << " " << temp->data.name
             << " Quantity: " << temp->data.quantity << endl;

        if (temp->left) q.push(temp->left);
        if (temp->right) q.push(temp->right);
    }
}

struct Compare {
    bool operator()(Product a, Product b) {
        return a.priority < b.priority;
    }
};

priority_queue<Product, vector<Product>, Compare> restockHeap;

void showRestockingRequests() {
    if (restockHeap.empty()) {
        cout << "No restocking requests!\n";
        return;
    }

    auto temp = restockHeap;

    cout << "\nUrgent Restocking Requests:\n";

    while (!temp.empty()) {
        Product p = temp.top();
        temp.pop();

        cout << p.name
             << " | Quantity: " << p.quantity
             << " | Priority: " << p.priority << endl;
    }
}

int main() {
    Node* root = NULL;
    Product p;
    int choice, id;

    do {
        cout << "\n--- WAREHOUSE INVENTORY SYSTEM ---\n";
        cout << "1. Add Product\n";
        cout << "2. Update Product\n";
        cout << "3. Delete Product\n";
        cout << "4. Search Product\n";
        cout << "5. Preorder\n";
        cout << "6. Inorder\n";
        cout << "7. Postorder\n";
        cout << "8. Level Order\n";
        cout << "9. Add Restocking Request\n";
        cout << "10. Show Urgent Requests\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter ID, Name, Quantity, Priority: ";
            cin >> p.id >> p.name >> p.quantity >> p.priority;

            if (search(root, p.id)) {
                cout << "Product ID already exists!\n";
                break;
            }

            root = insert(root, p);
            cout << "Product Added!\n";
            break;

        case 2:
            cout << "Enter Product ID: ";
            cin >> id;

            if (search(root, id)) {
                root = deleteNode(root, id);

                cout << "Enter New Name, Quantity, Priority: ";
                cin >> p.name >> p.quantity >> p.priority;
                p.id = id;

                root = insert(root, p);
                cout << "Product Updated!\n";
            } else {
                cout << "Product Not Found!\n";
            }
            break;

        case 3:
            cout << "Enter Product ID: ";
            cin >> id;

            if (search(root, id)) {
                root = deleteNode(root, id);
                cout << "Product Deleted!\n";
            } else {
                cout << "Product Not Found!\n";
            }
            break;

        case 4:
            cout << "Enter Product ID: ";
            cin >> id;

            {
                Node* result = search(root, id);

                if (result)
                    cout << "Found: " << result->data.name
                         << " Quantity: " << result->data.quantity << endl;
                else
                    cout << "Product Not Found!\n";
            }
            break;

        case 5:
            preorder(root);
            break;

        case 6:
            inorder(root);
            break;

        case 7:
            postorder(root);
            break;

        case 8:
            levelOrder(root);
            break;

        case 9:
            cout << "Enter Product ID: ";
            cin >> id;

            {
                Node* result = search(root, id);

                if (result) {
                    restockHeap.push(result->data);
                    cout << "Restocking Request Added!\n";
                } else {
                    cout << "Product Not Found!\n";
                }
            }
            break;

        case 10:
            showRestockingRequests();
            break;

        case 0:
            cout << "Exiting...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }
    } while (choice != 0);

    return 0;
}

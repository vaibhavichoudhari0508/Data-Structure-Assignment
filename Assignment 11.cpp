
#include <iostream>
#include <queue>
#include <string>
using namespace std;

struct Candidate {
    int id, skill, interview;
    string name;
};

struct Node {
    Candidate data;
    Node *left, *right;

    Node(Candidate c) {
        data = c;
        left = right = NULL;
    }
};

Node* insert(Node* root, Candidate c) {
    if (root == NULL)
        return new Node(c);

    if (c.id < root->data.id)
        root->left = insert(root->left, c);
    else if (c.id > root->data.id)
        root->right = insert(root->right, c);

    return root;
}

Node* search(Node* root, int id) {
    if (root == NULL || root->data.id == id)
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
    if (root == NULL) return root;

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
        cout << temp->data.id << " " << temp->data.name << endl;

        if (temp->left) q.push(temp->left);
        if (temp->right) q.push(temp->right);
    }
}

struct Compare {
    bool operator()(Candidate a, Candidate b) {
        return (a.skill + a.interview) <
               (b.skill + b.interview);
    }
};

priority_queue<Candidate, vector<Candidate>, Compare> heap;

void addToHeap(Candidate c) {
    heap.push(c);
}

void rankCandidates() {
    if (heap.empty()) {
        cout << "No candidates available.\n";
        return;
    }

    auto temp = heap;

    cout << "\nCandidates Ranked by Performance:\n";

    while (!temp.empty()) {
        Candidate c = temp.top();
        temp.pop();

        cout << c.name
             << " | Total Score: "
             << c.skill + c.interview << endl;
    }
}

int main() {
    Node* root = NULL;
    int choice, id;
    Candidate c;

    do {
        cout << "\n--- JOB RECRUITMENT SYSTEM ---\n";
        cout << "1. Add Candidate\n";
        cout << "2. Update Candidate\n";
        cout << "3. Remove Candidate\n";
        cout << "4. Search Candidate\n";
        cout << "5. Preorder Traversal\n";
        cout << "6. Inorder Traversal\n";
        cout << "7. Postorder Traversal\n";
        cout << "8. Level Order Traversal\n";
        cout << "9. Rank Candidates\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter ID, Name, Skill Score, Interview Score: ";
            cin >> c.id >> c.name >> c.skill >> c.interview;

            if (search(root, c.id)) {
                cout << "Candidate ID already exists!\n";
                break;
            }

            root = insert(root, c);
            addToHeap(c);
            cout << "Candidate Added Successfully!\n";
            break;

        case 2:
            cout << "Enter Candidate ID: ";
            cin >> id;

            if (search(root, id)) {
                root = deleteNode(root, id);

                cout << "Enter New Name, Skill Score, Interview Score: ";
                cin >> c.name >> c.skill >> c.interview;
                c.id = id;

                root = insert(root, c);
                cout << "Candidate Updated!\n";
            } else {
                cout << "Candidate Not Found!\n";
            }
            break;

        case 3:
            cout << "Enter Candidate ID: ";
            cin >> id;

            if (search(root, id)) {
                root = deleteNode(root, id);
                cout << "Candidate Removed!\n";
            } else {
                cout << "Candidate Not Found!\n";
            }
            break;

        case 4:
            cout << "Enter Candidate ID: ";
            cin >> id;

            {
                Node* result = search(root, id);
                if (result)
                    cout << "Found: " << result->data.name << endl;
                else
                    cout << "Candidate Not Found!\n";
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
            rankCandidates();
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

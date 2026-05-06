#include <iostream>
#include <string>
#include <fstream>
#include <vector>

using namespace std;

// --- 1. DATA STRUCTURE (Binary Search Tree) ---
struct HelpEntry {
    string term;
    vector<string> definitions;
};

// Вузол бінарного дерева
struct TreeNode {
    HelpEntry data;
    TreeNode* left;
    TreeNode* right;
};

// --- 2. INPUT CONTROL (Set phase) ---

// Функція для валідації цілих чисел (контроль помилок користувача)
int getValidatedInt(string message) {
    int value;
    while (true) {
        cout << message;
        if (cin >> value) {
            cin.ignore(1000, '\n');
            return value;
        }
        cout << "Error: Please enter a numeric value." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

//  функція для зчитування рядків з клавіатури
string getLineFromKeyboard(string message) {
    string temp;
    cout << message;
    getline(cin, temp);
    return temp;
}

// --- 3. BINARY TREE OPERATIONS (Standard Actions) ---

// [Action: Create element]
HelpEntry createEntryFromKeyboard() {
    HelpEntry entry;
    entry.term = getLineFromKeyboard("Enter term: ");

    int lines = getValidatedInt("Enter number of lines (1-5): ");
    if (lines < 1) lines = 1;
    if (lines > 5) lines = 5;

    for (int i = 0; i < lines; ++i) {
        entry.definitions.push_back(getLineFromKeyboard("Line " + to_string(i + 1) + ": "));
    }
    return entry;
}

// [Action: Add element] - Додавання елемента у дерево
TreeNode* insertNode(TreeNode* root, HelpEntry entry) {
    if (root == nullptr) {
        return new TreeNode{ entry, nullptr, nullptr };
    }
    if (entry.term < root->data.term) {
        root->left = insertNode(root->left, entry);
    }
    else if (entry.term > root->data.term) {
        root->right = insertNode(root->right, entry);
    }
    return root;
}

// [Action: Search] - Виведення пояснюючого тексту для заданого терміну
TreeNode* findNode(TreeNode* root, string term) {
    if (root == nullptr || root->data.term == term) {
        return root;
    }
    if (term < root->data.term) return findNode(root->left, term);
    return findNode(root->right, term);
}

// [Action: Delete] - Вилучення елементу з дерева
TreeNode* findMin(TreeNode* node) {
    while (node && node->left != nullptr) node = node->left;
    return node;
}

TreeNode* deleteNode(TreeNode* root, string term) {
    if (root == nullptr) return root;

    if (term < root->data.term) {
        root->left = deleteNode(root->left, term);
    }
    else if (term > root->data.term) {
        root->right = deleteNode(root->right, term);
    }
    else {
        // Вузол з одним нащадком або без них
        if (root->left == nullptr) {
            TreeNode* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == nullptr) {
            TreeNode* temp = root->left;
            delete root;
            return temp;
        }
        // Вузол з двома нащадками: беру найменшого з правого піддерева
        TreeNode* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data.term);
    }
    return root;
}

// [Action: Balancing] - Балансування дерева (через проміжний вектор)
void storeInVector(TreeNode* root, vector<HelpEntry>& nodes) {
    if (root == nullptr) return;
    storeInVector(root->left, nodes);
    nodes.push_back(root->data);
    storeInVector(root->right, nodes);
}

TreeNode* buildBalancedTree(vector<HelpEntry>& nodes, int start, int end) {
    if (start > end) return nullptr;
    int mid = (start + end) / 2;
    TreeNode* root = new TreeNode{ nodes[mid], nullptr, nullptr };
    root->left = buildBalancedTree(nodes, start, mid - 1);
    root->right = buildBalancedTree(nodes, mid + 1, end);
    return root;
}

// --- 4. VIEW & FILE OPERATIONS (Init/Files phase) ---

// [Action: View] - Виведення всього тексту допомоги (In-order traversal)
void displayTree(TreeNode* root) {
    if (root == nullptr) return;
    displayTree(root->left);
    cout << "\nTerm: " << root->data.term << endl;
    for (const string& s : root->data.definitions) {
        cout << "  - " << s << endl;
    }
    displayTree(root->right);
}

// [Action: Save/Load] - Робота з файлами
void saveToFileRecursive(TreeNode* root, ofstream& out) {
    if (root == nullptr) return;
    out << root->data.term << "\n" << root->data.definitions.size() << "\n";
    for (const string& s : root->data.definitions) out << s << "\n";
    saveToFileRecursive(root->left, out);
    saveToFileRecursive(root->right, out);
}
void printTreeVisual(TreeNode* root, int indent = 0) {
    if (root != nullptr) {
        if (root->right) printTreeVisual(root->right, indent + 4);
        if (indent) cout << string(indent, ' ');
        cout << root->data.term << "\n";
        if (root->left) printTreeVisual(root->left, indent + 4);
    }
}
// --- 5. MAIN MENU ---

int main() {
    TreeNode* root = nullptr;
    int choice;

    do {
        cout << "\n--- HELP SYSTEM (BINARY TREE) ---" << endl;
        cout << "1. Add Term | 2. View All | 3. Search | 4. Delete | 5. Balance | 6. Save | 7. Load | 0. Exit" << endl;
        choice = getValidatedInt("Your choice: ");

        switch (choice) {
        case 1:
            root = insertNode(root, createEntryFromKeyboard());
            break;
        case 2:
            if (!root) cout << "Tree is empty." << endl;
            else displayTree(root);
            break;
        case 3: {
            string key = getLineFromKeyboard("Enter term to find: ");
            TreeNode* found = findNode(root, key);
            if (found) {
                cout << "Result: " << endl;
                for (const string& s : found->data.definitions) cout << "  " << s << endl;
            }
            else cout << "Term not found." << endl;
            break;
        }
        case 4: {
            string key = getLineFromKeyboard("Enter term to delete: ");
            root = deleteNode(root, key);
            cout << "Done." << endl;
            break;
        }
        case 5: {
            vector<HelpEntry> nodes;
            storeInVector(root, nodes);
            root = buildBalancedTree(nodes, 0, nodes.size() - 1);
            cout << "Tree balanced successfully." << endl;
            break;
        }
        case 6: {
            string filename = getLineFromKeyboard("Enter filename: ");
            ofstream out(filename);
            if (out) {
                saveToFileRecursive(root, out);
                out.close();
            }
            break;
        }
        case 7: {
            string filename = getLineFromKeyboard("Enter filename: ");
            ifstream in(filename);
            if (in) {
                root = nullptr; 
                string t;
                while (getline(in, t)) {
                    HelpEntry e; e.term = t;
                    int n; in >> n; in.ignore();
                    for (int i = 0; i < n; i++) { string s; getline(in, s); e.definitions.push_back(s); }
                    root = insertNode(root, e);
                }
            }
            break;
        }
        }
    } while (choice != 0);

    return 0;
}
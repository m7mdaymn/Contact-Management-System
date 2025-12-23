/************************************************************
 * CONTACT MANAGEMENT SYSTEM (PHONEBOOK)
 * Complete implementation in one file
 * Data Structures & Algorithms: Linked List, Sorting, Searching
 * C++ Console Application
 ************************************************************/

#include <iostream>
#include <string>
#include <fstream>
#include <cstring>
#include <limits>
#include <vector>
#include <stack>

using namespace std;

// ============================================
// CLASS: Contact
// ============================================
class Contact {
private:
    string name;
    string phone;
    string email;

public:
    // Constructors
    Contact() : name(""), phone(""), email("") {}
    Contact(string n, string p, string e) : name(n), phone(p), email(e) {}

    // Getters
    string getName() const { return name; }
    string getPhone() const { return phone; }
    string getEmail() const { return email; }

    // Setters
    void setName(string n) { name = n; }
    void setPhone(string p) { phone = p; }
    void setEmail(string e) { email = e; }

    // Display contact
    void display() const {
        cout << "----------------------------------------\n";
        cout << "| Name : " << name;
        for (size_t i = name.length(); i < 18; i++) cout << " ";
        cout << "|\n";
        cout << "| Phone: " << phone;
        for (size_t i = phone.length(); i < 18; i++) cout << " ";
        cout << "|\n";
        cout << "| Email: " << email;
        for (size_t i = email.length(); i < 18; i++) cout << " ";
        cout << "|\n";
        cout << "----------------------------------------\n";
    }

    // Check if contact matches search query
    bool matches(const string& query) const {
        return (name.find(query) != string::npos) ||
            (phone.find(query) != string::npos) ||
            (email.find(query) != string::npos);
    }
};

// ============================================
// CLASS: Node (for Linked List)
// ============================================
class Node {
public:
    Contact data;
    Node* next;

    Node(const Contact& contact) : data(contact), next(nullptr) {}
    ~Node() {}
};

// ============================================
// CLASS: Phonebook (Linked List Manager)
// ============================================
class Phonebook {
private:
    Node* head;
    int size;
    stack<Contact> undoStack; // For undo delete functionality

    // ========== SORTING ALGORITHMS ==========

    // Bubble Sort
    void bubbleSort(Contact* arr[], int n) {
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - i - 1; j++) {
                if (arr[j]->getName() > arr[j + 1]->getName()) {
                    Contact* temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }
    }

    // Merge Sort Helper Functions
    void merge(Contact* arr[], int left, int mid, int right) {
        int n1 = mid - left + 1;
        int n2 = right - mid;

        Contact** leftArr = new Contact * [n1];
        Contact** rightArr = new Contact * [n2];

        for (int i = 0; i < n1; i++)
            leftArr[i] = arr[left + i];
        for (int j = 0; j < n2; j++)
            rightArr[j] = arr[mid + 1 + j];

        int i = 0, j = 0, k = left;

        while (i < n1 && j < n2) {
            if (leftArr[i]->getName() <= rightArr[j]->getName()) {
                arr[k] = leftArr[i];
                i++;
            }
            else {
                arr[k] = rightArr[j];
                j++;
            }
            k++;
        }

        while (i < n1) {
            arr[k] = leftArr[i];
            i++;
            k++;
        }

        while (j < n2) {
            arr[k] = rightArr[j];
            j++;
            k++;
        }

        delete[] leftArr;
        delete[] rightArr;
    }

    void mergeSort(Contact* arr[], int left, int right) {
        if (left < right) {
            int mid = left + (right - left) / 2;

            mergeSort(arr, left, mid);
            mergeSort(arr, mid + 1, right);
            merge(arr, left, mid, right);
        }
    }

    // Helper function to find node
    Node* findNode(const string& query) {
        Node* current = head;
        while (current != nullptr) {
            if (current->data.matches(query)) {
                return current;
            }
            current = current->next;
        }
        return nullptr;
    }

public:
    // Constructor
    Phonebook() : head(nullptr), size(0) {}

    // Destructor
    ~Phonebook() {
        clear();
    }

    // Clear all contacts
    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        size = 0;
    }

    // ========== CORE OPERATIONS ==========

    // Add contact to linked list (O(1) operation)
    void addContact(const Contact& contact) {
        Node* newNode = new Node(contact);

        if (head == nullptr) {
            head = newNode;
        }
        else {
            Node* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
        size++;
        cout << "\n Contact added successfully!\n";
    }

    // Delete contact (O(n) operation)
    bool deleteContact(const string& query) {
        if (head == nullptr) return false;

        // Special case: deleting head
        if (head->data.matches(query)) {
            undoStack.push(head->data); // Save for undo
            Node* temp = head;
            head = head->next;
            delete temp;
            size--;
            cout << "\n Contact deleted successfully!\n";
            return true;
        }

        // General case
        Node* current = head;
        while (current->next != nullptr) {
            if (current->next->data.matches(query)) {
                undoStack.push(current->next->data); // Save for undo
                Node* temp = current->next;
                current->next = current->next->next;
                delete temp;
                size--;
                cout << "\n Contact deleted successfully!\n";
                return true;
            }
            current = current->next;
        }

        cout << "\n Contact not found!\n";
        return false;
    }

    // Update contact
    bool updateContact(const string& query, const Contact& newData) {
        Node* node = findNode(query);
        if (node != nullptr) {
            node->data = newData;
            cout << "\n Contact updated successfully!\n";
            return true;
        }
        cout << "\n Contact not found!\n";
        return false;
    }

    // ========== SEARCHING ALGORITHMS ==========

    // Linear Search (O(n))
    Contact* linearSearch(const string& query) {
        Node* current = head;
        while (current != nullptr) {
            if (current->data.matches(query)) {
                return &(current->data);
            }
            current = current->next;
        }
        return nullptr;
    }

    // Binary Search (O(log n) after sorting)
    Contact* binarySearch(const string& query) {
        if (head == nullptr) return nullptr;

        // Convert linked list to array for binary search
        Contact** arr = new Contact * [size];
        Node* current = head;
        for (int i = 0; i < size; i++) {
            arr[i] = &(current->data);
            current = current->next;
        }

        // Sort the array first (required for binary search)
        mergeSort(arr, 0, size - 1);

        // Binary search implementation
        int left = 0, right = size - 1;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            string currentName = arr[mid]->getName();

            if (currentName == query) {
                Contact* result = arr[mid];
                delete[] arr;
                return result;
            }

            if (currentName < query) {
                left = mid + 1;
            }
            else {
                right = mid - 1;
            }
        }

        delete[] arr;
        return nullptr;
    }

    // ========== DISPLAY FUNCTIONS ==========

    // Display all contacts
    void displayAll() const {
        if (head == nullptr) {
            cout << "\n Phonebook is empty!\n";
            return;
        }

        cout << "\n ALL CONTACTS (" << size << " contacts):\n";
        cout << "========================================\n";

        Node* current = head;
        int count = 1;
        while (current != nullptr) {
            cout << "\nContact #" << count++ << ":\n";
            current->data.display();
            current = current->next;
        }
    }

    // Display sorted contacts
    void displaySortedByName() {
        if (head == nullptr) {
            cout << "\n Phonebook is empty!\n";
            return;
        }

        cout << "\n CONTACTS SORTED BY NAME:\n";
        cout << "========================================\n";

        // Convert to array
        Contact** arr = new Contact * [size];
        Node* current = head;
        for (int i = 0; i < size; i++) {
            arr[i] = &(current->data);
            current = current->next;
        }

        // Choose sorting algorithm
        cout << "\nChoose sorting algorithm:\n";
        cout << "1. Bubble Sort (O(n²))\n";
        cout << "2. Merge Sort (O(n log n))\n";
        cout << "Enter choice: ";
        int choice;
        cin >> choice;

        if (choice == 1) {
            bubbleSort(arr, size);
            cout << "\nUsing Bubble Sort...\n";
        }
        else {
            mergeSort(arr, 0, size - 1);
            cout << "\nUsing Merge Sort...\n";
        }

        // Display sorted contacts
        for (int i = 0; i < size; i++) {
            cout << "\nContact #" << i + 1 << ":\n";
            arr[i]->display();
        }

        delete[] arr;
    }

    // ========== UTILITY FUNCTIONS ==========

    // Get size
    int getSize() const { return size; }

    // Check if empty
    bool isEmpty() const { return head == nullptr; }

    // Undo last delete
    bool undoDelete() {
        if (undoStack.empty()) {
            cout << "\n Nothing to undo!\n";
            return false;
        }

        Contact lastDeleted = undoStack.top();
        undoStack.pop();
        addContact(lastDeleted);
        cout << "\n Last delete undone!\n";
        return true;
    }

    // Convert linked list to array
    vector<Contact> toVector() const {
        vector<Contact> contacts;
        Node* current = head;
        while (current != nullptr) {
            contacts.push_back(current->data);
            current = current->next;
        }
        return contacts;
    }
};

// ============================================
// CLASS: FileManager
// ============================================
class FileManager {
private:
    string filename;

public:
    FileManager(string fname = "contacts.txt") : filename(fname) {}

    // Save contacts to file
    bool saveToFile(const Phonebook& phonebook) {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "\n Error opening file for writing!\n";
            return false;
        }

        vector<Contact> contacts = phonebook.toVector();
        for (const auto& contact : contacts) {
            file << contact.getName() << ","
                << contact.getPhone() << ","
                << contact.getEmail() << "\n";
        }

        file.close();
        cout << "\n " << contacts.size() << " contacts saved to '" << filename << "'\n";
        return true;
    }

    // Load contacts from file
    bool loadFromFile(Phonebook& phonebook) {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "\n Creating new phonebook file...\n";
            return false;
        }

        phonebook.clear();
        string line;
        int count = 0;

        while (getline(file, line)) {
            // Parse CSV line: name,phone,email
            size_t pos1 = line.find(',');
            size_t pos2 = line.find(',', pos1 + 1);

            if (pos1 != string::npos && pos2 != string::npos) {
                string name = line.substr(0, pos1);
                string phone = line.substr(pos1 + 1, pos2 - pos1 - 1);
                string email = line.substr(pos2 + 1);

                Contact newContact(name, phone, email);
                phonebook.addContact(newContact);
                count++;
            }
        }

        file.close();
        if (count > 0) {
            cout << "\n Loaded " << count << " contacts from '" << filename << "'\n";
        }
        return true;
    }

    void setFilename(string fname) { filename = fname; }
    string getFilename() const { return filename; }
};

// ============================================
// USER INTERFACE FUNCTIONS
// ============================================

void displayMenu() {
    cout << "\n";
    cout << "----------------------------------------\n";
    cout << "    CONTACT MANAGEMENT SYSTEM          \n";
    cout << "----------------------------------------\n";
    cout << "  1.  Add New Contact                \n";
    cout << "  2.  Search Contact                 \n";
    cout << "  3. ️ Update Contact                \n";
    cout << "  4. ️ Delete Contact                \n";
    cout << "  5.  Display All Contacts           \n";
    cout << "  6.  Display Sorted Contacts        \n";
    cout << "  7. ️ Undo Last Delete              \n";
    cout << "  8.  Save to File                  \n";
    cout << "  9.  Load from File                \n";
    cout << "  0.  Exit                          \n";
    cout << "----------------------------------------\n";
    cout << "\nEnter your choice: ";
}

Contact getContactFromUser() {
    string name, phone, email;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nEnter Name: ";
    getline(cin, name);

    cout << "Enter Phone: ";
    getline(cin, phone);

    cout << "Enter Email: ";
    getline(cin, email);

    return Contact(name, phone, email);
}

void searchMenu(Phonebook& phonebook) {
    cout << "\n SEARCH OPTIONS:\n";
    cout << "1. Linear Search\n";
    cout << "2. Binary Search (Sorted by name)\n";
    cout << "Enter choice: ";

    int choice;
    cin >> choice;

    string query;
    cout << "Enter name or phone to search: ";
    cin.ignore();
    getline(cin, query);

    Contact* found = nullptr;

    if (choice == 1) {
        cout << "\nUsing Linear Search...\n";
        found = phonebook.linearSearch(query);
    }
    else if (choice == 2) {
        cout << "\nUsing Binary Search...\n";
        found = phonebook.binarySearch(query);
    }
    else {
        cout << "\n Invalid choice!\n";
        return;
    }

    if (found) {
        cout << "\n Contact found:\n";
        found->display();
    }
    else {
        cout << "\n Contact not found!\n";
    }
}

// ============================================
// MAIN FUNCTION
// ============================================
int main() {
    Phonebook phonebook;
    FileManager fileManager;

    cout << "----------------------------------------\n";
    cout << "     CONTACT MANAGEMENT SYSTEM            \n";
    cout << "         (Phonebook Application)          \n";
    cout << "                                          \n";
    cout << "  Data Structures & Algorithms Project    \n";
    cout << "  Linked List                           \n";
    cout << "  Bubble Sort & Merge Sort              \n";
    cout << "  Linear & Binary Search                \n";
    cout << "  File Handling                         \n";
    cout << "----------------------------------------\n";

    // Try to load contacts at startup
    if (fileManager.loadFromFile(phonebook)) {
        cout << "\n System ready with " << phonebook.getSize() << " contacts\n";
    }

    int choice;
    bool running = true;

    while (running) {
        displayMenu();
        cin >> choice;

        switch (choice) {
        case 1: { // Add Contact
            Contact newContact = getContactFromUser();
            phonebook.addContact(newContact);
            break;
        }

        case 2: { // Search Contact
            if (phonebook.isEmpty()) {
                cout << "\n Phonebook is empty!\n";
            }
            else {
                searchMenu(phonebook);
            }
            break;
        }

        case 3: { // Update Contact
            if (phonebook.isEmpty()) {
                cout << "\n Phonebook is empty!\n";
                break;
            }

            string query;
            cout << "\nEnter name or phone of contact to update: ";
            cin.ignore();
            getline(cin, query);

            cout << "Enter new details:\n";
            Contact newData = getContactFromUser();

            phonebook.updateContact(query, newData);
            break;
        }

        case 4: { // Delete Contact
            if (phonebook.isEmpty()) {
                cout << "\n Phonebook is empty!\n";
                break;
            }

            string query;
            cout << "\nEnter name or phone to delete: ";
            cin.ignore();
            getline(cin, query);

            phonebook.deleteContact(query);
            break;
        }

        case 5: // Display All Contacts
            phonebook.displayAll();
            break;

        case 6: // Display Sorted Contacts
            if (phonebook.isEmpty()) {
                cout << "\n Phonebook is empty!\n";
            }
            else {
                phonebook.displaySortedByName();
            }
            break;

        case 7: // Undo Last Delete
            phonebook.undoDelete();
            break;

        case 8: // Save to File
            if (fileManager.saveToFile(phonebook)) {
                cout << "\n Data saved successfully!\n";
            }
            break;

        case 9: // Load from File
            if (fileManager.loadFromFile(phonebook)) {
                cout << "\n Data loaded successfully!\n";
            }
            break;

        case 0: // Exit
            cout << "\n Saving data before exit...\n";
            fileManager.saveToFile(phonebook);
            cout << "\n Thank you for using Contact Management System!\n";
            cout << "   Data saved to: " << fileManager.getFilename() << "\n";
            running = false;
            break;

        default:
            cout << "\n Invalid choice! Please try again.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    return 0;
}
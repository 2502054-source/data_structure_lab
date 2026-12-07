
#include <iostream>
#include <string>
using namespace std;

class Employee {
public:
    int id;
    string name;
    double salary;
    Employee* next;

    Employee(int i, string n, double s) {
        id = i;
        name = n;
        salary = s;
        next = NULL;
    }
};

class HashTable {
private:
    static const int SIZE = 10;
    Employee* table[SIZE];

    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }

    void insert(int id, string name, double salary) {
        if (search(id) != NULL) {
            cout << "Employee already exists!\n";
            return;
        }

        int index = hashFunction(id);
        Employee* newEmployee =
            new Employee(id, name, salary);

        newEmployee->next = table[index];
        table[index] = newEmployee;

        cout << "Employee inserted successfully.\n";
    }

    Employee* search(int id) {
        int index = hashFunction(id);
        Employee* temp = table[index];

        while (temp != NULL) {
            if (temp->id == id)
                return temp;

            temp = temp->next;
        }

        return NULL;
    }

    void deleteEmployee(int id) {
        int index = hashFunction(id);
        Employee* temp = table[index];
        Employee* prev = NULL;

        while (temp != NULL) {
            if (temp->id == id) {
                if (prev == NULL)
                    table[index] = temp->next;
                else
                    prev->next = temp->next;

                delete temp;
                cout << "Employee deleted successfully.\n";
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Employee not found!\n";
    }

    void update(int id, string name, double salary) {
        Employee* temp = search(id);

        if (temp == NULL) {
            cout << "Employee not found!\n";
            return;
        }

        temp->name = name;
        temp->salary = salary;

        cout << "Employee updated successfully.\n";
    }

    void display() {
        cout << "\n===== EMPLOYEE HASH TABLE =====\n";

        for (int i = 0; i < SIZE; i++) {
            Employee* temp = table[i];

            cout << "Index " << i << ": ";

            while (temp != NULL) {
                cout << "[ID: " << temp->id
                     << ", Name: " << temp->name
                     << ", Salary: " << temp->salary << "] -> ";

                temp = temp->next;
            }

            cout << "NULL\n";
        }
    }

    ~HashTable() {
        for (int i = 0; i < SIZE; i++) {
            Employee* temp = table[i];

            while (temp != NULL) {
                Employee* del = temp;
                temp = temp->next;
                delete del;
            }
        }
    }
};

int main() {
    HashTable ht;

    ht.insert(301, "Ali", 50000);
    ht.insert(311, "Ahmed", 60000);
    ht.insert(321, "Sara", 70000);
    ht.insert(302, "Usman", 55000);
    ht.insert(312, "Ayesha", 65000);
    ht.insert(322, "Hassan", 75000);

    ht.display();

    cout << "\nSearching Employee ID 311:\n";
    Employee* e = ht.search(311);

    if (e != NULL)
        cout << "Found: " << e->name << endl;
    else
        cout << "Employee not found.\n";

    cout << "\nUpdating Employee ID 321:\n";
    ht.update(321, "Sara Khan", 85000);
    ht.display();

    cout << "\nDeleting Employee ID 302:\n";
    ht.deleteEmployee(302);
    ht.display();

    cout << "\nInserting New Employee:\n";
    ht.insert(331, "Zain", 80000);
    ht.display();

    return 0;
}


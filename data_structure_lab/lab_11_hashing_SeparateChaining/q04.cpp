
#include <iostream>
#include <string>
using namespace std;

class Patient {
public:
    int id;
    string name;
    int age;
    string doctor;
    Patient* next;

    Patient(int i, string n, int a, string d) {
        id = i;
        name = n;
        age = a;
        doctor = d;
        next = NULL;
    }
};

class HashTable {
private:
    static const int SIZE = 10;
    Patient* table[SIZE];

    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }

    void insert(int id, string name, int age, string doctor) {
        if (search(id) != NULL) {
            cout << "Patient already exists!\n";
            return;
        }

        int index = hashFunction(id);
        Patient* newPatient =
            new Patient(id, name, age, doctor);

        newPatient->next = table[index];
        table[index] = newPatient;

        cout << "Patient inserted successfully.\n";
    }

    Patient* search(int id) {
        int index = hashFunction(id);
        Patient* temp = table[index];

        while (temp != NULL) {
            if (temp->id == id)
                return temp;

            temp = temp->next;
        }

        return NULL;
    }

    void deletePatient(int id) {
        int index = hashFunction(id);
        Patient* temp = table[index];
        Patient* prev = NULL;

        while (temp != NULL) {
            if (temp->id == id) {
                if (prev == NULL)
                    table[index] = temp->next;
                else
                    prev->next = temp->next;

                delete temp;
                cout << "Patient deleted successfully.\n";
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Patient not found!\n";
    }

    void update(int id, string name, int age, string doctor) {
        Patient* temp = search(id);

        if (temp == NULL) {
            cout << "Patient not found!\n";
            return;
        }

        temp->name = name;
        temp->age = age;
        temp->doctor = doctor;

        cout << "Patient updated successfully.\n";
    }

    void display() {
        cout << "\n===== HOSPITAL HASH TABLE =====\n";

        for (int i = 0; i < SIZE; i++) {
            Patient* temp = table[i];

            cout << "Index " << i << ": ";

            while (temp != NULL) {
                cout << "[ID: " << temp->id
                     << ", Name: " << temp->name
                     << ", Age: " << temp->age
                     << ", Doctor: " << temp->doctor << "] -> ";

                temp = temp->next;
            }

            cout << "NULL\n";
        }
    }

    ~HashTable() {
        for (int i = 0; i < SIZE; i++) {
            Patient* temp = table[i];

            while (temp != NULL) {
                Patient* del = temp;
                temp = temp->next;
                delete del;
            }
        }
    }
};

int main() {
    HashTable ht;

    ht.insert(401, "Ali", 25, "Dr. Ahmed");
    ht.insert(411, "Sara", 30, "Dr. Khan");
    ht.insert(421, "Usman", 40, "Dr. Ali");
    ht.insert(402, "Ayesha", 22, "Dr. Fatima");
    ht.insert(412, "Hassan", 35, "Dr. Ahmed");
    ht.insert(422, "Zain", 28, "Dr. Khan");
    ht.insert(403, "Fatima", 32, "Dr. Ali");

    ht.display();

    cout << "\nSearching Patient ID 411:\n";
    Patient* p = ht.search(411);

    if (p != NULL)
        cout << "Found: " << p->name << endl;
    else
        cout << "Patient not found.\n";

    cout << "\nUpdating Patient ID 421:\n";
    ht.update(421, "Usman Khan", 41, "Dr. Hassan");
    ht.display();

    cout << "\nDeleting Patient ID 402:\n";
    ht.deletePatient(402);
    ht.display();

    cout << "\nInserting New Patient:\n";
    ht.insert(431, "Bilal", 29, "Dr. Sara");
    ht.display();

    return 0;
}


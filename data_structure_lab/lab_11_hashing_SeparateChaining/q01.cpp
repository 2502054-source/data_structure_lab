
#include <iostream>
#include <string>
using namespace std;

class Student {
public:
    int id;
    string name;
    string department;
    Student* next;

    Student(int i, string n, string d) {
        id = i;
        name = n;
        department = d;
        next = NULL;
    }
};

class HashTable {
private:
    static const int SIZE = 10;
    Student* table[SIZE];

    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }

    void insert(int id, string name, string dept) {
        if (search(id) != NULL) {
            cout << "Student already exists!\n";
            return;
        }

        int index = hashFunction(id);
        Student* newStudent = new Student(id, name, dept);

        newStudent->next = table[index];
        table[index] = newStudent;

        cout << "Student inserted successfully.\n";
    }

    Student* search(int id) {
        int index = hashFunction(id);
        Student* temp = table[index];

        while (temp != NULL) {
            if (temp->id == id)
                return temp;

            temp = temp->next;
        }

        return NULL;
    }

    void deleteStudent(int id) {
        int index = hashFunction(id);
        Student* temp = table[index];
        Student* prev = NULL;

        while (temp != NULL) {
            if (temp->id == id) {
                if (prev == NULL)
                    table[index] = temp->next;
                else
                    prev->next = temp->next;

                delete temp;
                cout << "Student deleted successfully.\n";
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Student not found!\n";
    }

    void update(int id, string name, string dept) {
        Student* temp = search(id);

        if (temp == NULL) {
            cout << "Student not found!\n";
            return;
        }

        temp->name = name;
        temp->department = dept;

        cout << "Student updated successfully.\n";
    }

    void display() {
        cout << "\n===== STUDENT HASH TABLE =====\n";

        for (int i = 0; i < SIZE; i++) {
            Student* temp = table[i];
            int count = 0;

            cout << "Index " << i << ": ";

            while (temp != NULL) {
                cout << "[ID: " << temp->id
                     << ", Name: " << temp->name
                     << ", Dept: " << temp->department << "] -> ";

                count++;
                temp = temp->next;
            }

            cout << "NULL";
            cout << " | Total Students: " << count << endl;
        }
    }

    ~HashTable() {
        for (int i = 0; i < SIZE; i++) {
            Student* temp = table[i];

            while (temp != NULL) {
                Student* del = temp;
                temp = temp->next;
                delete del;
            }
        }
    }
};

int main() {
    HashTable ht;

    ht.insert(105, "Ali", "CS");
    ht.insert(115, "Ahmed", "IT");
    ht.insert(125, "Sara", "SE");
    ht.insert(135, "Ayesha", "CS");
    ht.insert(106, "Usman", "IT");
    ht.insert(116, "Hassan", "SE");
    ht.insert(126, "Fatima", "CS");

    ht.display();

    cout << "\nSearching Student ID 115:\n";
    Student* s = ht.search(115);

    if (s != NULL)
        cout << "Found: " << s->name << endl;
    else
        cout << "Student not found.\n";

    cout << "\nUpdating Student ID 125:\n";
    ht.update(125, "Sara Khan", "AI");
    ht.display();

    cout << "\nDeleting Student ID 135:\n";
    ht.deleteStudent(135);
    ht.display();

    cout << "\nInserting New Student:\n";
    ht.insert(145, "Zain", "Cyber Security");
    ht.display();

    return 0;
}


#include <iostream>
#include <string>
using namespace std;

class Book {
public:
    int id;
    string title;
    string author;
    Book* next;

    Book(int i, string t, string a) {
        id = i;
        title = t;
        author = a;
        next = NULL;
    }
};

class HashTable {
private:
    static const int SIZE = 10;
    Book* table[SIZE];

    int hashFunction(int id) {
        return id % SIZE;
    }

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }

    void insert(int id, string title, string author) {
        if (search(id) != NULL) {
            cout << "Book already exists!\n";
            return;
        }

        int index = hashFunction(id);
        Book* newBook = new Book(id, title, author);

        newBook->next = table[index];
        table[index] = newBook;

        cout << "Book inserted successfully.\n";
    }

    Book* search(int id) {
        int index = hashFunction(id);
        Book* temp = table[index];

        while (temp != NULL) {
            if (temp->id == id)
                return temp;

            temp = temp->next;
        }

        return NULL;
    }

    void deleteBook(int id) {
        int index = hashFunction(id);
        Book* temp = table[index];
        Book* prev = NULL;

        while (temp != NULL) {
            if (temp->id == id) {
                if (prev == NULL)
                    table[index] = temp->next;
                else
                    prev->next = temp->next;

                delete temp;
                cout << "Book deleted successfully.\n";
                return;
            }

            prev = temp;
            temp = temp->next;
        }

        cout << "Book not found!\n";
    }

    void update(int id, string title, string author) {
        Book* temp = search(id);

        if (temp == NULL) {
            cout << "Book not found!\n";
            return;
        }

        temp->title = title;
        temp->author = author;

        cout << "Book updated successfully.\n";
    }

    void display() {
        cout << "\n===== LIBRARY HASH TABLE =====\n";

        for (int i = 0; i < SIZE; i++) {
            Book* temp = table[i];

            cout << "Index " << i << ": ";

            while (temp != NULL) {
                cout << "[ID: " << temp->id
                     << ", Title: " << temp->title
                     << ", Author: " << temp->author << "] -> ";

                temp = temp->next;
            }

            cout << "NULL\n";
        }
    }

    ~HashTable() {
        for (int i = 0; i < SIZE; i++) {
            Book* temp = table[i];

            while (temp != NULL) {
                Book* del = temp;
                temp = temp->next;
                delete del;
            }
        }
    }
};

int main() {
    HashTable ht;

    ht.insert(201, "C++ Basics", "Bjarne");
    ht.insert(211, "Data Structures", "Mark");
    ht.insert(221, "Algorithms", "Thomas");
    ht.insert(202, "Database", "Elmasri");
    ht.insert(212, "Operating System", "Galvin");
    ht.insert(222, "Computer Networks", "Tanenbaum");
    ht.insert(203, "Programming", "Dennis");

    ht.display();

    cout << "\nSearching Book ID 211:\n";
    Book* b = ht.search(211);

    if (b != NULL)
        cout << "Found: " << b->title << endl;
    else
        cout << "Book not found.\n";

    cout << "\nUpdating Book ID 221:\n";
    ht.update(221, "Advanced Algorithms", "Thomas Cormen");
    ht.display();

    cout << "\nDeleting Book ID 202:\n";
    ht.deleteBook(202);
    ht.display();

    cout << "\nInserting New Book:\n";
    ht.insert(213, "OOP Concepts", "Robert");
    ht.display();

    return 0;
}


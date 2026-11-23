#include <iostream>
#include <queue>
#include <algorithm>
using namespace std;

class Student {
public:
    string name;
    int roll, marks;
    Student *left, *right;

    Student(string n, int r, int m) {
        name=n; roll=r; marks=m;
        left=right=NULL;
    }
};

class MaxHeap {
    Student* root;

    void heapifyUp(Student* child) {
        while (child != root) {
            Student* p = parent(child);
            if (child->marks <= p->marks) break;
            swap(child->name,p->name);
            swap(child->roll,p->roll);
            swap(child->marks,p->marks);
            child=p;
        }
    }

    Student* parent(Student* node) {
        queue<Student*> q;
        q.push(root);
        while (!q.empty()) {
            Student* t=q.front(); q.pop();
            if(t->left==node || t->right==node) return t;
            if(t->left) q.push(t->left);
            if(t->right) q.push(t->right);
        }
        return NULL;
    }

    void heapifyDown(Student* n) {
        Student* largest=n;
        if(n->left && n->left->marks>largest->marks)
            largest=n->left;
        if(n->right && n->right->marks>largest->marks)
            largest=n->right;

        if(largest!=n) {
            swap(n->name,largest->name);
            swap(n->roll,largest->roll);
            swap(n->marks,largest->marks);
            heapifyDown(largest);
        }
    }

public:
    MaxHeap() { root=NULL; }

    void insert(string name,int roll,int marks) {
        Student* n=new Student(name,roll,marks);
        if(!root) { root=n; return; }

        queue<Student*> q;
        q.push(root);
        while(!q.empty()) {
            Student* t=q.front(); q.pop();
            if(!t->left) { t->left=n; break; }
            if(!t->right) { t->right=n; break; }
            q.push(t->left);
            q.push(t->right);
        }
        heapifyUp(n);
    }

    void display() {
        queue<Student*> q;
        if(!root) return;
        q.push(root);
        while(!q.empty()) {
            Student* t=q.front(); q.pop();
            cout<<t->name<<" "<<t->roll<<" "<<t->marks<<endl;
            if(t->left) q.push(t->left);
            if(t->right) q.push(t->right);
        }
    }

    void deleteMax() {
        if(!root) return;
        cout<<"Deleted: "<<root->name<<" "<<root->marks<<endl;

        if(!root->left && !root->right) {
            delete root; root=NULL; return;
        }

        queue<Student*> q;
        q.push(root);
        Student *last, *p=NULL;

        while(!q.empty()) {
            last=q.front(); q.pop();
            if(last->left) { p=last; q.push(last->left); }
            if(last->right) { p=last; q.push(last->right); }
        }

        root->name=last->name;
        root->roll=last->roll;
        root->marks=last->marks;

        if(p->right==last) p->right=NULL;
        else p->left=NULL;
        delete last;

        heapifyDown(root);
    }
};

int main() {
    MaxHeap h;
    h.insert("Ali",1,90);
    h.insert("Ahmed",2,85);
    h.insert("Sara",3,95);
    h.insert("Ayesha",4,80);
    h.insert("Usman",5,88);
    h.insert("Zara",6,92);

    cout<<"Student Heap:\n";
    h.display();

    h.deleteMax();

    cout<<"\nUpdated Heap:\n";
    h.display();
}

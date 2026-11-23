#include <iostream>
#include <queue>
#include <algorithm>
using namespace std;

class Patient {
public:
    string name;
    int id, priority;
    Patient *left,*right;

    Patient(string n,int i,int p) {
        name=n; id=i; priority=p;
        left=right=NULL;
    }
};

class MaxHeap {
    Patient* root;

    Patient* parent(Patient* n) {
        queue<Patient*> q;
        q.push(root);
        while(!q.empty()) {
            Patient* t=q.front(); q.pop();
            if(t->left==n || t->right==n) return t;
            if(t->left) q.push(t->left);
            if(t->right) q.push(t->right);
        }
        return NULL;
    }

    void heapifyUp(Patient* n) {
        while(n!=root) {
            Patient* p=parent(n);
            if(n->priority<=p->priority) break;
            swap(n->name,p->name);
            swap(n->id,p->id);
            swap(n->priority,p->priority);
            n=p;
        }
    }

    void heapifyDown(Patient* n) {
        Patient* largest=n;
        if(n->left && n->left->priority>largest->priority)
            largest=n->left;
        if(n->right && n->right->priority>largest->priority)
            largest=n->right;

        if(largest!=n) {
            swap(n->name,largest->name);
            swap(n->id,largest->id);
            swap(n->priority,largest->priority);
            heapifyDown(largest);
        }
    }

public:
    MaxHeap() { root=NULL; }

    void insert(string name,int id,int priority) {
        Patient* n=new Patient(name,id,priority);
        if(!root) { root=n; return; }

        queue<Patient*> q;
        q.push(root);
        while(!q.empty()) {
            Patient* t=q.front(); q.pop();
            if(!t->left) { t->left=n; break; }
            if(!t->right) { t->right=n; break; }
            q.push(t->left);
            q.push(t->right);
        }
        heapifyUp(n);
    }

    void display() {
        if(!root) return;
        queue<Patient*> q;
        q.push(root);
        while(!q.empty()) {
            Patient* t=q.front(); q.pop();
            cout<<t->name<<" ID:"<<t->id
                <<" Priority:"<<t->priority<<endl;
            if(t->left) q.push(t->left);
            if(t->right) q.push(t->right);
        }
    }

    void deleteMax() {
        if(!root) return;
        cout<<"Treated Patient: "<<root->name<<endl;

        if(!root->left && !root->right) {
            delete root; root=NULL; return;
        }

        queue<Patient*> q;
        q.push(root);
        Patient *last,*p=NULL;

        while(!q.empty()) {
            last=q.front(); q.pop();
            if(last->left) { p=last; q.push(last->left); }
            if(last->right) { p=last; q.push(last->right);. }
        }
        

        root->name=last->name;
        root->id=last->id;
        root->priority=last->priority;

        if(p->right==last) p->right=NULL;
        else p->left=NULL;
        delete last;

        heapifyDown(root);
    }

    void highest() {
        if(root)
            cout<<"Next Patient: "<<root->name
                <<" Priority: "<<root->priority<<endl;
    }
};

int main() {
    MaxHeap h;
    h.insert("Ali",101,5);
    h.insert("Ahmed",102,8);
    h.insert("Sara",103,9);
    h.insert("Usman",104,6);
    h.insert("Zara",105,7);
    h.insert("Ayesha",106,4);

    cout<<"Patient List:\n";
    h.display();

    h.highest();
    h.deleteMax();

    cout<<"\nUpdated Patient List:\n";
    h.display();
    h.highest();
}

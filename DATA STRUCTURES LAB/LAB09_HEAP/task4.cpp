#include <iostream>
#include <queue>
#include <algorithm>
using namespace std;

class Medicine {
public:
    string name;
    int id, expiry;
    Medicine *left,*right;

    Medicine(string n,int i,int e) {
        name=n; id=i; expiry=e;
        left=right=NULL;
    }
};

class MinHeap {
    Medicine* root;

    Medicine* parent(Medicine* n) {
        queue<Medicine*> q;
        q.push(root);
        while(!q.empty()) {
            Medicine* t=q.front(); q.pop();
            if(t->left==n || t->right==n) return t;
            if(t->left) q.push(t->left);
            if(t->right) q.push(t->right);
        }
        return NULL;
    }

    void heapifyUp(Medicine* n) {
        while(n!=root) {
            Medicine* p=parent(n);
            if(n->expiry>=p->expiry) break;
            swap(n->name,p->name);
            swap(n->id,p->id);
            swap(n->expiry,p->expiry);
            n=p;
        }
    }

    void heapifyDown(Medicine* n) {
        Medicine* smallest=n;
        if(n->left && n->left->expiry<smallest->expiry)
            smallest=n->left;
        if(n->right && n->right->expiry<smallest->expiry)
            smallest=n->right;

        if(smallest!=n) {
            swap(n->name,smallest->name);
            swap(n->id,smallest->id);
            swap(n->expiry,smallest->expiry);
            heapifyDown(smallest);
        }
    }

public:
    MinHeap() { root=NULL; }

    void insert(string name,int id,int expiry) {
        Medicine* n=new Medicine(name,id,expiry);
        if(!root) { root=n; return; }

        queue<Medicine*> q;
        q.push(root);
        while(!q.empty()) {
            Medicine* t=q.front(); q.pop();
            if(!t->left) { t->left=n; break; }
            if(!t->right) { t->right=n; break; }
            q.push(t->left);
            q.push(t->right);
        }
        heapifyUp(n);
    }

    void display() {
        if(!root) return;
        queue<Medicine*> q;
        q.push(root);
        while(!q.empty()) {
            Medicine* t=q.front(); q.pop();
            cout<<t->name<<" ID:"<<t->id
                <<" Expiry:"<<t->expiry<<endl;
            if(t->left) q.push(t->left);
            if(t->right) q.push(t->right);
        }
    }

    void deleteMin() {
        if(!root) return;
        cout<<"Deleted Medicine: "<<root->name
            <<" Expiry: "<<root->expiry<<endl;

        if(!root->left && !root->right) {
            delete root; root=NULL; return;
        }

        queue<Medicine*> q;
        q.push(root);
        Medicine *last,*p=NULL;

        while(!q.empty()) {
            last=q.front(); q.pop();
            if(last->left) { p=last; q.push(last->left); }
            if(last->right) { p=last; q.push(last->right); }
        }

        root->name=last->name;
        root->id=last->id;
        root->expiry=last->expiry;

        if(p->right==last) p->right=NULL;
        else p->left=NULL;
        delete last;

        heapifyDown(root);
    }
};

int main() {
    MinHeap h;

    h.insert("Panadol",1,20271215);
    h.insert("Brufen",2,20261125);
    h.insert("Augmentin",3,20280110);
    h.insert("Calpol",4,20261220);
    h.insert("Disprin",5,20270315);
    h.insert("Flagyl",6,20261130);

    cout<<"Medicine Heap:\n";
    h.display();

    h.deleteMin();

    cout<<"\nUpdated Medicine Heap:\n";
    h.display();
}

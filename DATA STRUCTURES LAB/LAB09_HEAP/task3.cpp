#include <iostream>
#include <queue>
#include <algorithm>
using namespace std;

class Order {
public:
    int id, amount;
    string name;
    Order *left,*right;

    Order(int i,string n,int a) {
        id=i; name=n; amount=a;
        left=right=NULL;
    }
};

class MaxHeap {
    Order* root;

    Order* parent(Order* n) {
        queue<Order*> q;
        q.push(root);
        while(!q.empty()) {
            Order* t=q.front(); q.pop();
            if(t->left==n || t->right==n) return t;
            if(t->left) q.push(t->left);
            if(t->right) q.push(t->right);
        }
        return NULL;
    }

    void heapifyUp(Order* n) {
        while(n!=root) {
            Order* p=parent(n);
            if(n->amount<=p->amount) break;
            swap(n->id,p->id);
            swap(n->name,p->name);
            swap(n->amount,p->amount);
            n=p;
        }
    }

    void heapifyDown(Order* n) {
        Order* largest=n;
        if(n->left && n->left->amount>largest->amount)
            largest=n->left;
        if(n->right && n->right->amount>largest->amount)
            largest=n->right;

        if(largest!=n) {
            swap(n->id,largest->id);
            swap(n->name,largest->name);
            swap(n->amount,largest->amount);
            heapifyDown(largest);
        }
    }

public:
    MaxHeap() { root=NULL; }

    void insert(int id,string name,int amount) {
        Order* n=new Order(id,name,amount);
        if(!root) { root=n; return; }

        queue<Order*> q;
        q.push(root);
        while(!q.empty()) {
            Order* t=q.front(); q.pop();
            if(!t->left) { t->left=n; break; }
            if(!t->right) { t->right=n; break; }
            q.push(t->left);
            q.push(t->right);
        }
        heapifyUp(n);
    }

    int deleteMax() {
        if(!root) return -1;

        int value=root->amount;

        if(!root->left && !root->right) {
            delete root; root=NULL;
            return value;
        }

        queue<Order*> q;
        q.push(root);
        Order *last,*p=NULL;

        while(!q.empty()) {
            last=q.front(); q.pop();
            if(last->left) { p=last; q.push(last->left); }
            if(last->right) { p=last; q.push(last->right); }
        }

        root->id=last->id;
        root->name=last->name;
        root->amount=last->amount;

        if(p->right==last) p->right=NULL;
        else p->left=NULL;
        delete last;

        heapifyDown(root);
        return value;
    }
};

int main() {
    MaxHeap h;

    h.insert(1,"Ali",5000);
    h.insert(2,"Sara",3000);
    h.insert(3,"Ahmed",8000);
    h.insert(4,"Zara",2000);
    h.insert(5,"Usman",6000);
    h.insert(6,"Ayesha",4000);

    int result[6];

    for(int i=5;i>=0;i--)
        result[i]=h.deleteMax();

    cout<<"Orders in Ascending Order:\n";
    for(int i=0;i<6;i++)
        cout<<result[i]<<endl;
}

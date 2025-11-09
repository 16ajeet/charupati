#include <bits/stdc++.h>
using namespace std;

int stepCount;

struct BinaryHeap {
    int arr[10000];
    int size;

    BinaryHeap() { size = 0; }

    void heapifyDown(int i) {
        stepCount++;
        int l = 2*i+1, r = 2*i+2, smallest = i;
        if (l < size && arr[l] < arr[smallest]) smallest = l;
        if (r < size && arr[r] < arr[smallest]) smallest = r;
        if (smallest != i) {
            swap(arr[i], arr[smallest]);
            heapifyDown(smallest);
        }
    }

    void heapifyUp(int i) {
        stepCount++;
        while (i && arr[(i-1)/2] > arr[i]) {
            swap(arr[i], arr[(i-1)/2]);
            i = (i-1)/2;
        }
    }

    void insert(int key) {
        stepCount++;
        arr[size] = key;
        size++;
        heapifyUp(size-1);
    }

    void create(int n) {
        size = 0;
        for (int i = 0; i < n; i++) insert(rand()%1000);
    }

    int deleteMin() {
        if (size == 0) return -1;
        int root = arr[0];
        arr[0] = arr[size-1];
        size--;
        heapifyDown(0);
        return root;
    }

    void merge(BinaryHeap &other) {
        for (int i = 0; i < other.size; i++) insert(other.arr[i]);
    }
};

struct LeftistNode {
    int key, dist;
    LeftistNode *left, *right;
    LeftistNode(int k):key(k),dist(1),left(nullptr),right(nullptr){}
};

struct LeftistHeap {
    LeftistNode* root = nullptr;

    int dist(LeftistNode* h) { return h ? h->dist : 0; }

    LeftistNode* merge(LeftistNode* h1, LeftistNode* h2) {
        stepCount++;
        if (!h1) return h2;
        if (!h2) return h1;
        if (h1->key > h2->key) swap(h1,h2);
        h1->right = merge(h1->right,h2);
        if (dist(h1->left) < dist(h1->right)) swap(h1->left,h1->right);
        h1->dist = 1 + dist(h1->right);
        return h1;
    }

    void insert(int key) {
        stepCount++;
        root = merge(root, new LeftistNode(key));
    }

    void create(int n) {
        root = nullptr;
        for (int i = 0; i < n; i++) insert(rand()%1000);
    }

    int deleteMin() {
        if (!root) return -1;
        int res = root->key;
        root = merge(root->left, root->right);
        return res;
    }

    void mergeHeap(LeftistHeap &h2) {
        root = merge(root, h2.root);
    }
};

struct BNode {
    int key, degree;
    BNode *parent,*child,*sibling;
    BNode(int k):key(k),degree(0),parent(nullptr),child(nullptr),sibling(nullptr){}
};

struct BinomialHeap {
    list<BNode*> heap;

    BNode* mergeTrees(BNode* b1,BNode* b2) {
        stepCount++;
        if (b1->key > b2->key) swap(b1,b2);
        b2->parent=b1;
        b2->sibling=b1->child;
        b1->child=b2;
        b1->degree++;
        return b1;
    }

    list<BNode*> unionHeaps(list<BNode*> l1,list<BNode*> l2) {
        list<BNode*> newHeap;
        auto it1=l1.begin(),it2=l2.begin();
        while(it1!=l1.end() && it2!=l2.end()){
            stepCount++;
            if((*it1)->degree <= (*it2)->degree){ newHeap.push_back(*it1); ++it1;}
            else { newHeap.push_back(*it2); ++it2; }
        }
        while(it1!=l1.end()){ newHeap.push_back(*it1); ++it1; }
        while(it2!=l2.end()){ newHeap.push_back(*it2); ++it2; }
        return newHeap;
    }

    list<BNode*> adjust(list<BNode*> h) {
        if(h.size()<=1) return h;
        auto it1=h.begin(),it2=it1;++it2;auto it3=it2;
        if(it2!=h.end()) ++it3;
        while(it1!=h.end()){
            if(it2==h.end()) break;
            if((*it1)->degree!=(*it2)->degree || (it3!=h.end() && (*it1)->degree==(*it3)->degree)){
                ++it1;++it2;if(it3!=h.end())++it3;
            } else {
                if((*it1)->key<=(*it2)->key){
                    *it1=mergeTrees(*it1,*it2);
                    it2=h.erase(it2);
                    if(it3!=h.end())++it3;
                } else {
                    *it2=mergeTrees(*it1,*it2);
                    it1=h.erase(it1);
                    it2=it1;++it2;
                    if(it3!=h.end())++it3;
                }
            }
        }
        return h;
    }

    void insert(int key){
        stepCount++;
        BNode* node=new BNode(key);
        list<BNode*> temp; temp.push_back(node);
        heap=unionHeaps(heap,temp);
        heap=adjust(heap);
    }

    void create(int n){
        heap.clear();
        for(int i=0;i<n;i++) insert(rand()%1000);
    }

    BNode* getMin(){
        if(heap.empty()) return nullptr;
        auto it=heap.begin();
        BNode* mn=*it;
        for(;it!=heap.end();++it){
            if((*it)->key < mn->key) mn=*it;
        }
        return mn;
    }

    void deleteMin(){
        if(heap.empty()) return;
        BNode* mn=getMin();
        list<BNode*> newHeap;
        auto it=heap.begin();
        while(it!=heap.end()){
            if(*it==mn){ it=heap.erase(it); break; }
            else ++it;
        }
        BNode* child=mn->child;
        while(child){
            BNode* nxt=child->sibling;
            child->sibling=nullptr; child->parent=nullptr;
            newHeap.push_front(child);
            child=nxt;
        }
        heap=unionHeaps(heap,newHeap);
        heap=adjust(heap);
        delete mn;
    }

    void mergeHeap(BinomialHeap &h2){
        heap=unionHeaps(heap,h2.heap);
        heap=adjust(heap);
    }
};

int main(){
    BinaryHeap bh;
    LeftistHeap lh;
    BinomialHeap bih;

    int choice,n;

    while(true){
        cout<<"\nChoose Operation:\n1. Create\n2. Insert\n3. Delete Min\n4. Merge\n5. Exit\n";
        cin>>choice;
        switch(choice){
        case 1:
            cout<<"Enter n: ";cin>>n;
            stepCount=0; bh.create(n); cout<<"Binary Heap steps="<<stepCount<<endl;
            stepCount=0; lh.create(n); cout<<"Leftist Heap steps="<<stepCount<<endl;
            stepCount=0; bih.create(n); cout<<"Binomial Heap steps="<<stepCount<<endl;
            break;

        case 2:
            cout<<"Enter n: ";cin>>n;
            stepCount=0; for(int i=0;i<n;i++) bh.insert(rand()%1000); cout<<"Binary Heap steps="<<stepCount<<endl;
            stepCount=0; for(int i=0;i<n;i++) lh.insert(rand()%1000); cout<<"Leftist Heap steps="<<stepCount<<endl;
            stepCount=0; for(int i=0;i<n;i++) bih.insert(rand()%1000); cout<<"Binomial Heap steps="<<stepCount<<endl;
            break;

        case 3:
            stepCount=0; bh.deleteMin(); cout<<"Binary Heap steps="<<stepCount<<endl;
            stepCount=0; lh.deleteMin(); cout<<"Leftist Heap steps="<<stepCount<<endl;
            stepCount=0; bih.deleteMin(); cout<<"Binomial Heap steps="<<stepCount<<endl;
            break;

        case 4: {
            cout<<"Enter n for new heap to merge: ";
            cin>>n;
            BinaryHeap bh2; bh2.create(n);
            stepCount=0; bh.merge(bh2); cout<<"Binary Heap steps="<<stepCount<<endl;
            LeftistHeap lh2; lh2.create(n);
            stepCount=0; lh.mergeHeap(lh2); cout<<"Leftist Heap steps="<<stepCount<<endl;
            BinomialHeap bih2; bih2.create(n);
            stepCount=0; bih.mergeHeap(bih2); cout<<"Binomial Heap steps="<<stepCount<<endl;
            }
            break;
        case 5: 
            cout<<"Thank You!!!"<<endl;
            break;
        default: 
            cout<<"Invalid Choice!!!"<<endl;
            break;
        }
    }
    return 0;
}

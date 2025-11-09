#include <bits/stdc++.h>
using namespace std;
class MaxHeap {
public:
    vector<int> heap;
    void heapify(int index) {
        if (index == 0) return;
        int parent = (index - 1) / 2;
        if (heap[index] > heap[parent]) {
            swap(heap[index], heap[parent]);
            heapify(parent);
        }
    }
    void insert(int value) {
        heap.push_back(value);
        heapify(heap.size() - 1);
    }

    int getMax() {
        if (heap.empty()) {
            cout << "Heap is empty." << endl;
            return -1;
        }
        return heap[0];
    }
    void print() {
        for (int i = 0; i < heap.size(); i++) {
            cout << heap[i] << " ";
        }
        cout << endl;
    }
    
};

int main() {
    MaxHeap heap;
    int n, value;
    cout << "Enter number of elements: ";
    cin >> n;
    cout << "Enter " << n << " elements:\n";
    for (int i = 0; i < n; i++) {
        cin >> value;
        heap.insert(value);
    }
    
    heap.print();
    
    cout << "The maximum value is: " << heap.getMax() << endl;
    return 0;
}
#include<iostream> 
using namespace std; 
int MergeCount; 
struct node { 
int data; 
node* left; 
node* right;  
int s_x;  
};
node* createNode(int data) { 
node* newNode = new node(); 
newNode->data = data; 
newNode->left = NULL; 
newNode->right = NULL; 
newNode->s_x = 1; 
return newNode; 
} 
node* merge(node* root1, node* root2) { 
MergeCount++; 
if (root1 == NULL) return root2; 
if (root2 == NULL) return root1; 
if (root1->data > root2->data) swap(root1, root2); 
root1->right = merge(root1->right, root2); 
if (!root1->left || root1->left->s_x < root1->right->s_x) 
swap(root1->left, root1->right); 
root1->s_x = 1 + (root1->right ? root1->right->s_x : 0); 
return root1; 
} 
node* insert(node* root1, int data) { 
node* root2 = createNode(data); 
return merge(root1, root2); 
} 
node* buildHeap(int q[], int size) { 
int front = 0; 
int rear = size - 1; 
node* heap[100]; 
for (int i = 0; i < size; i++) { 
heap[i] = createNode(q[i]); 
} 
while (rear - front + 1 > 1) { 
node* root1 = heap[front++];
        node* root2 = heap[front++]; 
        node* merged = merge(root1, root2); 
        heap[++rear] = merged; 
    } 
    return heap[front]; 
} 
 
void PreorderTraverse(node* root) { 
    if (root != NULL) { 
        cout << root->data << " "; 
        PreorderTraverse(root->left); 
        PreorderTraverse(root->right); 
    } 
} 
void InorderTraverse(node* root) { 
    if (root != NULL) { 
        InorderTraverse(root->left); 
        cout << root->data << " "; 
        InorderTraverse(root->right); 
    } 
} 
void PostorderTraverse(node* root) { 
    if (root != NULL) { 
        PostorderTraverse(root->left); 
        PostorderTraverse(root->right); 
        cout << root->data << " "; 
    } 
} 
 
int main() { 
    node* root = NULL; 
    node* heap = NULL; 
    int capacity, choice, countNormal = 0; 
 
    while (true) { 
        cout << "\n1. Create leftist heap (using queue)" 
             << "\n2. Preorder Traversal" 
             << "\n3. Inorder Traversal" 
             << "\n4. Postorder Traversal" 
             << "\n5. Exit" 
             << "\nEnter choice: "; 
        cin >> choice; 
        switch (choice) { 
            case 1: { 
                cout << "Enter number of elements: "; 
                cin >> capacity; 
                int* q = new int[capacity]; 
                cout << "Enter elements of the heap: "; 
                MergeCount = 0; 
                root = NULL; 
 
                for (int i = 0; i < capacity; i++) { 
                    cin >> q[i]; 
                    root = insert(root, q[i]);   // normal insert 
                } 
                countNormal = MergeCount; 
 
                MergeCount = 0; 
                heap = buildHeap(q, capacity);   // queue-based build 
 
                cout << "\nNumber of merge calls in normal insertion approach: " << countNormal; 
                cout << "\nNumber of merge calls in queue-based build approach: " << MergeCount    
<< "\n"; 
 
                delete[] q; 
                break; 
            } 
 
            case 2: 
                cout << "\nPreorder Traversal: "; 
                PreorderTraverse(heap); 
                cout << "\n"; 
                break; 
 
            case 3: 
                cout << "\nInorder Traversal: "; 
                InorderTraverse(heap); 
                cout << "\n"; 
                break; 
 
            case 4: 
                cout << "\nPostorder Traversal: "; 
                PostorderTraverse(heap); 
                cout << "\n"; 
                break; 

            case 5: 
                cout << "Thank You!\n"; 
                return 0; 
 
            default: 
                cout << "Invalid choice, try again.\n"; 
        } 
    } 
}
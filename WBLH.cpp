#include <bits/stdc++.h>
using namespace std;

struct node {
    int data;
    node* left;
    node* right;
    int size;
};

node* createNode(int data) {
    node* newNode = new node();
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->size = 1;
    return newNode;
}

int getSize(node* root) {
    return (root == NULL) ? 0 : root->size;
}

node* merge(node* root1, node* root2) {
    if (root1 == NULL) return root2;
    if (root2 == NULL) return root1;

    if (root1->data > root2->data) swap(root1, root2);

    root1->right = merge(root1->right, root2);

    if (getSize(root1->left) < getSize(root1->right))
        swap(root1->left, root1->right);

    root1->size = 1 + getSize(root1->left) + getSize(root1->right);

    return root1;
}

node* insert(node* root, int data) {
    node* root2 = createNode(data);
    return merge(root, root2);
}

void InorderTraverse(node* root) {
    if (root != NULL) {
        InorderTraverse(root->left);
        cout << root->data << " ";
        InorderTraverse(root->right);
    }
}
void preTraverse(node* root) {
    if (root != NULL) {
        cout << root->data << " ";
        preTraverse(root->left);
        preTraverse(root->right);
    }
}
void postTraverse(node* root) {
    if (root != NULL) {
        postTraverse(root->left);
        postTraverse(root->right);
        cout << root->data << " ";
    }
}
void traverse(node* root){
    cout<<"Preorder traversal: ";
    preTraverse(root);
    cout<<endl;
    cout<<"Inorder traversal: ";
    InorderTraverse(root);
    cout<<endl;
    cout<<"Postorder traversal: ";
    postTraverse(root);
}

node* extractMin(node* root, int &minValue) {
    if (root == NULL) {
        cout << "Heap is empty..." << endl;
        return NULL;
    } else {
        minValue = root->data;
        node* newR = merge(root->left, root->right);
        delete root;
        return newR;
    }
}

int main() {
    node* root1 = NULL;
    node* root2 = NULL;
    int n1, n2, val, choice, c, minValue;
    int flag = 0;

    cout << "Enter number of elements for heap1: ";
    cin >> n1;
    cout << "Enter elements of heap1:" << endl;
    for (int i = 0; i < n1; i++) {
        cin >> val;
        root1 = insert(root1, val);
    }

    cout << "Enter number of elements for heap2: ";
    cin >> n2;
    cout << "Enter elements of heap2:" << endl;
    for (int i = 0; i < n2; i++) {
        cin >> val;
        root2 = insert(root2, val);
    }

    while (true) {
        cout << endl << "1. Merge\n2. Extract min\n3. Traverse\n4. Exit\nEnter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                root1 = merge(root1, root2);
                root2 = NULL;
                cout << "Merged tree traversal: "<<endl;
                traverse(root1);
                flag = 1;
                cout << endl;
                break;

            case 2:
                if(flag==1){
                    root1 = extractMin(root1 , minValue);
                    cout<<"Min of Merged heap: "<<minValue<<endl;
                }
                else{
                    cout << "Enter the heap number: ";
                    cin >> c;
                    if (c == 1) {
                        root1 = extractMin(root1, minValue);
                        if (root1 != NULL || minValue) cout << "Min of heap1 = " << minValue << endl;
                    } else if (c == 2) {
                        root2 = extractMin(root2, minValue);
                        if (root2 != NULL || minValue) cout << "Min of heap2 = " << minValue << endl;
                    }
                }
                break;

            case 3:
                if(flag == 1){
                    cout<<"Traversal of merged heap: "<<endl;
                    traverse(root1);
                    cout << endl;
                }
                else{
                    cout << "Enter the heap number: ";
                    cin >> c;
                    if (c == 1) {
                        cout << "Traversal of heap1 = "<<endl;
                        traverse(root1);
                        cout << endl;
                    } else if (c == 2) {
                        cout << "Traversal of heap2 = "<<endl;
                        traverse(root2);
                        cout << endl;
                    }
                }
                break;

            case 4:
                cout << "Thank You!" << endl;
                return 0;

            default:
                cout << "Invalid choice, try again." << endl;
        }
    }

    return 0;
}

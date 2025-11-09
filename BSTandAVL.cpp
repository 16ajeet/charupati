#include<bits/stdc++.h>
using namespace std;
struct node{
    node* left;
    int data;
    node* right;
};
node* ROOT = NULL;

 struct AVLnode{
    AVLnode* left;
    int data;
    AVLnode* right;
    int height;
 };

 AVLnode* AVLroot = NULL;

 int getHeight(AVLnode* node) {
    return (node == NULL) ? 0 : node->height;
}

int getBalance(AVLnode* node) {
    if (node == NULL) return 0;
    return getHeight(node->left) - getHeight(node->right);
}

AVLnode* rightRotate(AVLnode* y) {
    AVLnode* x = y->left;
    AVLnode* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;

    return x; 
}

AVLnode* leftRotate(AVLnode* x) {
    AVLnode* y = x->right;
    AVLnode* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = max(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

AVLnode* findMin(AVLnode* node) {
    AVLnode* current = node;
    while (current->left != NULL)
        current = current->left;
    return current;
}

AVLnode* insertAVL(AVLnode* node, int key) {

    if (node == NULL) {
        AVLnode* newNode = new AVLnode{NULL, key, NULL, 1};
        return newNode;
    }

    if (key < node->data)
        node->left = insertAVL(node->left, key);
    else if (key > node->data)
        node->right = insertAVL(node->right, key);
    else
        return node;

    node->height = 1 + max(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    if (balance > 1 && key < node->left->data) 
        return rightRotate(node);

    if (balance < -1 && key > node->right->data) 
        return leftRotate(node);

    if (balance > 1 && key > node->left->data) { 
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && key < node->right->data) { 
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

void AVLinorder(AVLnode* root) {
    if (root == NULL) return;
    AVLinorder(root->left);
    cout << root->data << " ";
    AVLinorder(root->right);
}
void AVLpreorder(AVLnode* root) {
    if (root == NULL) return;
    cout << root->data << " ";
    AVLpreorder(root->left);
    AVLpreorder(root->right);
}
void AVLpostorder(AVLnode* root) {
    if (root == NULL) return;
    AVLpostorder(root->left);
    AVLpostorder(root->right);
    cout << root->data << " ";
}

AVLnode* deleteAVL(AVLnode* root, int key) {
    if (root == NULL) 
    return root;

    if (key < root->data)
        root->left = deleteAVL(root->left, key);
    else if (key > root->data)
        root->right = deleteAVL(root->right, key);
    else {
        if (root->left == NULL || root->right == NULL) {
            AVLnode* temp = root->left ? root->left : root->right;

            if (temp == NULL) { 
                temp = root;
                root = NULL;
            } else { 
                *root = *temp;
            }
            delete temp;
        } else {

            AVLnode* temp = findMin(root->right);

            root->data = temp->data;

            root->right = deleteAVL(root->right, temp->data);
        }
    }

    if (root == NULL) return root;

    root->height = 1 + max(getHeight(root->left), getHeight(root->right));

    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}
void AVLsearchElement(int target){
    AVLnode* temp = AVLroot;
    int count= 0;
    if(temp == NULL){
       cout<<"AVL tree is Empty";
       return;
    }
    while(temp != NULL){
        count++;
        if(temp->data == target){
            cout<<"Element found in "<<count<<" comparison."<<endl;
            return ;
        }
        else if(temp->data < target){
            temp = temp->right;
        }
        else{
            temp = temp->left;
        }
    }
    cout<<"Not Found in the AVL tree after "<<count<<" comparison"<<endl;
    return ;
}
void insertNode(node* newNode){
    newNode->left = NULL;
    newNode->right = NULL;
    node* tempRoot = ROOT;
    node* prev = NULL;
     if(tempRoot == NULL)
     {
        ROOT = newNode;
        return;
     }
     else{
           while (tempRoot != NULL)
           {
               prev = tempRoot;
             if(tempRoot->data > newNode->data){
                tempRoot=tempRoot->left;
             }
             else{
                tempRoot= tempRoot->right;
             }
           }   
           if (newNode->data < prev->data)
              prev->left = newNode;
           else
              prev->right = newNode;
     }
}

void inorder(node* root){
    if(root == NULL) return;
    inorder(root->left);
    cout<<root->data<<" ";
    inorder(root->right);
}
void postorder(node* root){
    if(root == NULL) return;
    postorder(root->left);
    postorder(root->right);
    cout<<root->data<<" ";
}
void preorder(node* root){
    if(root == NULL) return;
    cout<<root->data<<" ";
    preorder(root->left);
    preorder(root->right);
}

void searchElement(int target){
    node* temp = ROOT;
    int count= 0;
    if(temp == NULL){
       cout<<"BST is Empty";
       return;
    }
    while(temp != NULL){
        count++;
        if(temp->data == target){
            cout<<"Element found in "<<count<<" comparison."<<endl;
            return ;
        }
        else if(temp->data < target){
            temp = temp->right;
        }
        else{
            temp = temp->left;
        }
    }
    cout<<"Not Found in the BST after "<<count<<" comparison"<<endl;
    return ;
}

void deleteNode(int key) {
    node* parent = nullptr;
    node* curr = ROOT;
    while (curr != nullptr && curr->data != key) {
        parent = curr;
        if (key < curr->data)
            curr = curr->left;
        else
            curr = curr->right;
    }
    if (curr == nullptr) {
        cout << "Element not found in BST" << endl;
        return;
    }
    if (curr->left == nullptr && curr->right == nullptr) {
        if (curr == ROOT) {
            ROOT = nullptr;
        } else if (parent->left == curr) {
            parent->left = nullptr;
        } else {
            parent->right = nullptr;
        }
        delete curr;
    }
    else if (curr->left == nullptr || curr->right == nullptr) {
        node* child = (curr->left != nullptr) ? curr->left : curr->right;

        if (curr == ROOT) {
            ROOT = child;
        } else if (parent->left == curr) {
            parent->left = child;
        } else {
            parent->right = child;
        }
        delete curr;
    }

    else {
        node* succParent = curr;
        node* succ = curr->right;
        while (succ->left != nullptr) {
            succParent = succ;
            succ = succ->left;
        }

        curr->data = succ->data;

        if (succParent->left == succ)
            succParent->left = succ->right;
        else
            succParent->right = succ->right;

        delete succ;
    }

    cout << "Element " << key << " deleted from BST" << endl;
}

int main()
{
    int quit1 = 1;
    cout<<"Choose: "<<endl<<"1. BST"<<endl<<"2. AVl"<<endl<<"3. End"<<endl;
    int choice;
    cin>>choice;
    if(choice == 1)
    {  
        while(quit1 != 0){
        cout<<endl;
        cout<<"Choose Operation: "<<endl<<"1. Insertion"<<endl<<"2. Deletion"<<endl<<"3. Traversing"<<endl<<"4. Searching"<<endl<<"5. Quit"<<endl;
        int operation;
        cin>>operation;
        switch (operation)
        {
        case 1:
            cout<<"Enter the no. of Elements:";
            int n;
            cin>>n;
            int value;
            for(int i = 0 ; i < n ; i++)
        {
            cout<<"Enter Elements "<<i+1<<": ";
            cin>>value;
            node* newNode = new node;
            newNode->data = value;
            insertNode(newNode);
        }
            break;
        case 2:
            if(ROOT == NULL){
                cout<<"BST is Empty."<<endl;
                break;
            }
            int key;
            cout << "Enter element to delete: ";
            cin >> key;
            deleteNode(key);
            break;
        case 3:
            if(ROOT == NULL){
             cout<<"BST is Empty";
             break;
            }
            cout << "Inorder Traversal: ";
            inorder(ROOT);

            cout <<endl<< "Preorder Traversal: ";
            preorder(ROOT);

            cout <<endl<< "Postorder Traversal: ";
            postorder(ROOT);
            cout<<endl;
            break;
        case 4:
            int target;
            cout<<"Enter the Element to search: ";
            cin>>target;
            searchElement(target);
            break;
        case 5: 
             quit1 = 0;
             cout<<"THANK YOU"<<endl;
             break;
        default:
            cout<<"Error"<<endl;
            break;
        }
      }
    }
    if(choice == 2)
    {
        int quit2 = 1;
        while(quit2 != 0){
        cout<<endl;
        cout<<"Choose Operation: "<<endl<<"1. Insertion"<<endl<<"2. Deletion"<<endl<<"3. Traversing"<<endl<<"4. Searching"<<endl<<"5. Quit"<<endl;
        int operation;
        cin>>operation;
        switch (operation)
        {
        case 1:
            cout<<"Enter the no. of Elements:";
            int n;
            cin>>n;
            int value;
            for(int i = 0 ; i < n ; i++)
            {
                cout<<"Enter the elements "<<i + 1<<": ";
                cin>>value;
                AVLroot = insertAVL(AVLroot , value);
            }
            break;
        case 2:
            if(AVLroot == NULL){
                cout<<"AVL Tree is Empty."<<endl;
                break;
            }
            int key;
            cout << "Enter element to delete: ";
            cin >> key;
            AVLroot = deleteAVL(AVLroot , key);
            break;
        case 3:
            if(AVLroot == NULL){
             cout<<"AVL Tree is Empty";
             break;
            }
            cout << "Inorder Traversal: ";
            AVLinorder(AVLroot);

            cout <<endl<< "Preorder Traversal: ";
            AVLpreorder(AVLroot);

            cout <<endl<< "Postorder Traversal: ";
            AVLpostorder(AVLroot);
            cout<<endl;
            break;
        case 4:
            int target;
            cout<<"Enter the Element to search: ";
            cin>>target;
            AVLsearchElement(target);
            break;
        case 5: 
             quit2 = 0;
             cout<<"THANK YOU"<<endl;
             break;
        default:
            cout<<"Error";
            break;
        }
      }
    }
    return 0;
}
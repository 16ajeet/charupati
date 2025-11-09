#include <bits/stdc++.h>
using namespace std;

struct Node
{
    int key, degree;
    Node *parent, *child, *sibling;
};

Node *newNode(int key)
{
    Node *temp = new Node;
    temp->key = key;
    temp->degree = 0;
    temp->parent = temp->child = temp->sibling = nullptr;
    return temp;
}

Node *mergeTrees(Node *b1, Node *b2)
{
    if (b1->key > b2->key)
        swap(b1, b2);

    b2->parent = b1;
    b2->sibling = b1->child;
    b1->child = b2;
    b1->degree++;

    return b1;
}

list<Node *> unionHeaps(list<Node *> l1, list<Node *> l2)
{
    list<Node *> newHeap;
    auto it1 = l1.begin(), it2 = l2.begin();

    while (it1 != l1.end() && it2 != l2.end())
    {
        if ((*it1)->degree <= (*it2)->degree)
        {
            newHeap.push_back(*it1);
            ++it1;
        }
        else
        {
            newHeap.push_back(*it2);
            ++it2;
        }
    }
    while (it1 != l1.end())
    {
        newHeap.push_back(*it1);
        ++it1;
    }
    while (it2 != l2.end())
    {
        newHeap.push_back(*it2);
        ++it2;
    }
    return newHeap;
}

list<Node *> adjust(list<Node *> heap)
{
    if (heap.size() <= 1)
        return heap;

    auto it1 = heap.begin();
    auto it2 = it1;
    ++it2;
    auto it3 = it2;
    if (it2 != heap.end())
        ++it3;

    while (it1 != heap.end())
    {
        if (it2 == heap.end())
            break;

        if ((*it1)->degree != (*it2)->degree ||
            (it3 != heap.end() && (*it1)->degree == (*it3)->degree))
        {
            ++it1;
            ++it2;
            if (it3 != heap.end())
                ++it3;
        }
        else
        {
            if ((*it1)->key <= (*it2)->key)
            {
                *it1 = mergeTrees(*it1, *it2);
                it2 = heap.erase(it2);
                if (it3 != heap.end())
                    ++it3;
            }
            else
            {
                *it2 = mergeTrees(*it1, *it2);
                it1 = heap.erase(it1);
                it2 = it1;
                ++it2;
                if (it3 != heap.end())
                    ++it3;
            }
        }
    }
    return heap;
}

list<Node *> insertNode(list<Node *> heap, int key)
{
    Node *temp = newNode(key);
    list<Node *> newHeap;
    newHeap.push_back(temp);

    heap = unionHeaps(heap, newHeap);
    heap = adjust(heap);
    return heap;
}

Node *getMinNode(list<Node *> heap)
{
    if (heap.empty())
        return nullptr;
    Node *minNode = *heap.begin();
    for (auto it = heap.begin(); it != heap.end(); ++it)
    {
        if ((*it)->key < minNode->key)
            minNode = *it;
    }
    return minNode;
}

list<Node *> deleteMin(list<Node *> heap)
{
    if (heap.empty())
        return heap;

    Node *minNode = getMinNode(heap);
    list<Node *> newHeap;

    auto it = heap.begin();
    while (it != heap.end())
    {
        if (*it == minNode)
        {
            it = heap.erase(it);
            break;
        }
        else
        {
            ++it;
        }
    }

    Node *child = minNode->child;
    while (child)
    {
        Node *next = child->sibling;
        child->sibling = nullptr;
        child->parent = nullptr;
        newHeap.push_front(child);
        child = next;
    }

    heap = unionHeaps(heap, newHeap);
    heap = adjust(heap);

    cout << "Deleted min = " << minNode->key << endl;
    delete minNode;
    return heap;
}

void traverseChildren(Node *child, int parentKey)
{
    Node *cur = child;
    Node *prev = nullptr;

    while (cur)
    {
        if (prev == nullptr)
            cout << cur->key << " (Child of " << parentKey << ")\n";
        else
            cout << cur->key << " (Child of " << parentKey << ", Sibling of " << prev->key << ")\n";

        if (cur->child)
            traverseChildren(cur->child, cur->key);

        prev = cur;
        cur = cur->sibling;
    }
}

void traverseHeapRelations(list<Node *> heap)
{
    int treeNo = 1;
    for (auto it = heap.begin(); it != heap.end(); ++it)
    {
        cout << "Tree " << treeNo++ << " (degree " << (*it)->degree << "):\n";
        cout << (*it)->key << " (Root, degree " << (*it)->degree << ")\n";
        if ((*it)->child)
            traverseChildren((*it)->child, (*it)->key);
        cout << endl;
    }
}


int main()
{
    list<Node *> heap;
    int choice;

    while (true)
    {
        cout << "1. Insert elements\n";
        cout << "2. Traverse heap (relation-based)\n";
        cout << "3. Delete Min\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            int n, val;
            cout << "Enter number of elements: ";
            cin >> n;
            for (int i = 0; i < n; i++)
            {
                cout << "Enter value: ";
                cin >> val;
                heap = insertNode(heap, val);
            }
            break;
        }
        case 2:
            traverseHeapRelations(heap);
            break;
        case 3:
            heap = deleteMin(heap);
            break;
        case 4:
            cout << "Thank You!!\n";
            return 0;
        default:
            cout << "Invalid choice!\n";
        }
    }
    return 0;
}

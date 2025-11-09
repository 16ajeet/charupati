#include <bits/stdc++.h>
using namespace std;

void arraydoubling(int n)
{
    int num;
    int oldCapicity = 1;
    int copycount = 0;
    int* arr = new int[oldCapicity];
    for (int i = 0; i < n; i++)
    {
        if (i < oldCapicity)
            arr[i] = i;
        else
        {
            oldCapicity = 2 * oldCapicity;
            int *newarr = new int[oldCapicity];
            for (int j = 0; j < i; j++)
            {
                newarr[j] = arr[j];
                copycount++;
            }
            delete[] arr;
            arr = newarr;
            arr[i] = i;
        }
    }
    cout<<"Array:- "<<endl;
    for(int i = 0 ; i < n ; i++){
        cout<<arr[i]<<" ";
    }
    cout<<endl<<endl<<"Total cost for Insertion: "<<n<<endl<<endl;
    cout<<"Total number of Copy Operation: "<<copycount<<endl;
    cout<<endl<<"Cost for array Doubling: "<<copycount + n<<endl;
}
int main()
{
    int n;
    cout << "Enter the number of elements: " << endl;
    cin >> n;
    arraydoubling(n);
    return 0;
}
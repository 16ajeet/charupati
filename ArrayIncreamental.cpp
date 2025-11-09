#include <bits/stdc++.h>
using namespace std;

void arrayincremental(int n)
{
    int num;
    int oldCapicity = 1;
    int copycount = 0;
    int k;
    cout<<"Enter Constant: ";
    cin>>k;
    int* arr = new int[oldCapicity];
    for (int i = 0; i < n; i++)
    {
        if (i == oldCapicity)
        {
            oldCapicity = oldCapicity + k;
            int *newarr = new int[oldCapicity];
            for (int j = 0; j < i; j++)
            {
                newarr[j] = arr[j];
                copycount++;
            }
            delete[] arr;
            arr = newarr;
        }
        arr[i] = i;
    }
    cout<<"Array:- "<<endl;
    for(int i = 0 ; i < n ; i++){
        cout<<arr[i]<<" ";
    }
    cout<<endl<<endl<<"Total cost for Insertion: "<<n<<endl<<endl;
    cout<<"Total number of Copy Operation: "<<copycount<<endl;
    cout<<endl<<"Cost for array Incremental: "<<copycount + n<<endl;
}
int main()
{
    int n;
    cout << "Enter the number of elements: " << endl;
    cin >> n;
    arrayincremental(n);
    return 0;
}
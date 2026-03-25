#include <bits/stdc++.h>
using namespace std;

int zoom(int* arr, int n, int key)
{
    int left = 0, right = n - 1, mid;
    while (left <= right)
    {
        mid = left + (right - left) / 2;
        if (arr[mid] == key)
            return mid;
        else if (arr[mid] > key)
            right = mid - 1;
        else
            left = mid + 1;
    }
    return -1;
}

int main()
{
    int n;
    cout << "Enter size of array: ";
    cin >> n;

    int* arr = new int[n];
    cout << "Enter " << n << " elements (sorted or unsorted): ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    sort(arr, arr + n);

    int x;
    cout << "Enter number to search: ";
    cin >> x;

    int idx = zoom(arr, n, x);

    if (idx != -1)
        cout << "Found " << x << " at index " << idx << "\n";
    else
        cout << x << " not found\n";

//    delete[] arr;
    return 0;
}

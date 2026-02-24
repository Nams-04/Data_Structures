// Merge-Insertion Sort:

// In this assignment, your task is 
// to modify the existing Merge Sort code to incorporate the Insertion Sort algorithm for small subarrays,
//  which will improve the efficiency of the sorting process.

 

// Tasks:

// Implement the insertionSort function that sorts a subarray using the Insertion Sort algorithm. 

// Modify the mergeSort function to include a check for the size of the subarray before applying 
// the Merge Sort algorithm. 
// If the size of the subarray is less than a threshold value, 
// call the insertionSort function to sort the subarray.

// Merge sort in C++
// Developed by: Namratha Reddy Mukthapuram
// Date: 02/18/25
// CSCI 3400

#include <iostream>
using namespace std;

// Merge two subarrays L and M into arr
void merge(int arr[], int p, int q, int r)
{

    // Create L ← A[p..q] and M ← A[q+1..r]
    int n1 = q - p + 1;
    int n2 = r - q;

    int L[n1], M[n2];

    for (int i = 0; i < n1; i++)
        L[i] = arr[p + i];
    for (int j = 0; j < n2; j++)
        M[j] = arr[q + 1 + j];

    // Maintain current index of sub-arrays and main array
    int i, j, k;
    i = 0;
    j = 0;
    k = p;

    // Until we reach either end of either L or M, pick larger among
    // elements L and M and place them in the correct position at A[p..r]
    while (i < n1 && j < n2)
    {
        if (L[i] <= M[j])
        {
            arr[k] = L[i]; // Task 6
            i++;
        }
        else
        {
            arr[k] = M[j]; // task 7
            j++;
        }
        k++;
    }

    // When we run out of elements in either L or M,
    // pick up the remaining elements and put in A[p..r]
    while (i < n1)
    {
        arr[k] = L[i]; // Task 8
        i++;
        k++;
    }

    while (j < n2)
    {
        arr[k] = M[j]; // Task 9
        j++;
        k++;
    }
}

void inserionSort(int arr[], int left, int right)
{
    for (int i = left + 1; i <= right; i++)
    {
        int key = arr[i];
        int j = i - 1;

        while (j >= left && arr[j] > key)
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}
// Divide the array into two subarrays, sort them and merge them
void mergeSort(int arr[], int left, int right, int threshold)
{
    if (right - left + 1 < threshold)
    { // Task 1
        inserionSort(arr, left, right);
    }
    else
    {
        if (left < right)
        {
            // mid is the point where the array is divided into two subarrays
            int mid = left + (right - left) / 2; // Task 2

            mergeSort(arr, left, mid, threshold);      // Task 3: recursively call the function for the left half
            mergeSort(arr, mid + 1, right, threshold); // Task 4: recursively call the function for the right half

            // Merge the sorted subarrays
            merge(arr, left, mid, right); // Task 5: merge the solutions of left and right sub arrays
        }
    }
}


// Print the array
void printArray(int arr[], int size)
{
    for (int i = 0; i < size; i++)
        cout << arr[i] << " ";
    cout << endl;
}

// Driver program
int main()
{
    int arr[] = {16, 55, 12, -23, 94, 11, 45, 2, -64, 7};
    int size = sizeof(arr) / sizeof(arr[0]);

    cout << "Unsorted array: ";
    printArray(arr, size);

    int threshold=10;
    mergeSort(arr, 0, size - 1,threshold);

    cout << "Sorted array: ";
    printArray(arr, size);
    return 0;
}
#include <stdlib.h>
#include <iostream>
#include <string.h>

using namespace std;

// https://stackoverflow.com/questions/70402/why-is-quicksort-better-than-mergesort


static void _merge_sort(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int leftArr[n1], rightArr[n2];

    for (i = 0; i < n1; i++) {
        leftArr[i] = arr[left + i];
    }
    for (j = 0; j < n2; j++) {
        rightArr[j] = arr[mid + 1 + j];
    }

    i = 0;
    j = 0;
    k = left;

    while (i < n1 && j < n2) {
        if (leftArr[i] <= rightArr[j]) {
            arr[k] = leftArr[i];
            i++;
        }
        else {
            arr[k] = rightArr[j];
            j++;
        }
        k++;
    }
    while (i < n1) {
        arr[k] = leftArr[i];
        i++;
        k++;
    }
    while (j < n2) {
        arr[k] = rightArr[j];
        j++;
        k++;
    }
}

// The subarray to be sorted is in the index range [left-right]
void merge_sort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        // O(log(N))
        merge_sort(arr, left, mid);
        merge_sort(arr, mid + 1, right);

        _merge_sort(arr, left, mid, right);
    }
}

void print_array(int *input_arr, size_t n)
{
    size_t i = 0;
    cout << "[ ";
    for (; i < n-1; i++)
    {
        cout << input_arr[i] << ", ";
    }
    cout << input_arr[i] << " ]" << endl;
}

int main(void) 
{
    int n;
    cout << "Enter size of array: ";
    if (scanf("%d", &n) != 1 || n <= 0) {
        return EXIT_FAILURE;
    }

    int test_arr[n];    
    srand(time(NULL));
    for (int i = 0; i < n; i++)
    {
        test_arr[i] = rand() % 100;
    }

    cout << "before merge_sort: "; print_array(test_arr, n);
    merge_sort(test_arr, 0, n);
    cout << "after merge_sort: "; print_array(test_arr, n);

    return 0;

}
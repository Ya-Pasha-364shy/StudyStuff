#include <stdlib.h>
#include <iostream>

using namespace std;

int arr_sum(int a[], size_t n, const size_t persistent_n)
{
    int diff = persistent_n - n;
    if (n == 1) {
        return a[diff]; 
    } else {
        return a[diff] + arr_sum(a, n-1, persistent_n);
    }
}

int main()
{
    int test_numbers[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10}; // sum must be eq 55
    size_t persistent_len = sizeof(test_numbers) / sizeof(test_numbers[0]);
    cout << "Sum of all items in array is: " << arr_sum(test_numbers, persistent_len, persistent_len) << endl;
    return 0;
}
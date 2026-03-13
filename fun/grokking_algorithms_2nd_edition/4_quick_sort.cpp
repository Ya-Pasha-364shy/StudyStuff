#include <stdlib.h>
#include <iostream>

using namespace std;

// divide and conquer approach 

// O(N*log(N))
void quick_sort(int a[], int n)
{
    if (n == 2) {
        if (a[0] > a[1]) {
            int tmp = a[0];
            a[0] = a[1];
            a[1] = tmp;
        }
    } else if (n > 2) {
        int i, l_c = 0, r_c = 0,
            mid_idx = n / 2, middle = a[mid_idx];
        int a_left[n - 1], a_right[n - 1];

        for (i = 0; i < mid_idx; i++) {
            if (a[i] < middle) {
                a_left[l_c++] = a[i];
            } else {
                a_right[r_c++] = a[i];
            }
        }
        for (++i; i < n; i++) {
            if (a[i] < middle) {
                a_left[l_c++] = a[i];
            } else {
                a_right[r_c++] = a[i];
            }
        }

        quick_sort(a_left, l_c);
        quick_sort(a_right, r_c);

        for (i = 0; i < l_c; i++) {
            a[i] = a_left[i];
        }
        a[i++] = middle;
        for (int j = 0; j < r_c; j++) {
            a[i++] = a_right[j];
        }
    } else {
        return;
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

int main() {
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
    cout << "before quick_sort: "; print_array(test_arr, n);
    cout << "after quick_sort: "; quick_sort(test_arr, n); print_array(test_arr, n);

    return 0;
}
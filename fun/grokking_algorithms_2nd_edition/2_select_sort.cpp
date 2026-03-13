#include <iostream>
#include <stdlib.h>
#include <time.h>
#include <string.h>

using namespace std;

/**
 * Complexity:
 * O(n) + O(n-1) + O(n-2) + O(n-3) + ... O(1) = O((n-1)^2/2)
 * but it's will be O(n^2)
 */
void select_sort(int *input_arr, size_t n)
{
    int tmp;
    size_t cur_max_idx = 0;
    for (size_t j = 0; j < n; j++)
    {
        // in this case tmp uses for find maximum
        tmp = -1;
        for (size_t i = j; i < n; i++)
        {
            if (input_arr[i] > tmp) {
                tmp = input_arr[i];
                cur_max_idx = i;
            }
        }
        // in this case tmp uses just for temporary memory
        tmp = input_arr[j];
        input_arr[j] = input_arr[cur_max_idx];
        input_arr[cur_max_idx] = tmp;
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
    int arr[10];
    srand(time(NULL));

    for (int i = 0; i < 10; i++)
    {
        arr[i] = rand() % 100;
    }

    size_t n = sizeof(arr) / (sizeof(arr[0]));

    print_array(arr, n);
    select_sort(arr, n);
    print_array(arr, n);

    return 0;
}
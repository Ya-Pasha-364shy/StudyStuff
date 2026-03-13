#include <stdlib.h>
#include <iostream>

using namespace std;

// use gcd for calculation
int get_biggest_square(int a, int b)
{
    int r, new_a, new_b;
    if (a > b) {
        r = a % b;
        new_a = r ? r : b;
        new_b = b;
    } else {
        r = b % a;
        new_a = a;
        new_b = r ? r : a;
    }

    if (r == 0) {
        return new_a;
    } else {
        return get_biggest_square(new_a, new_b);
    }
}

int main(void)
{
    int a, b, rc;
    cout << "Enter high and weight of your square: ";
    if (scanf("%dx%d", &a, &b) != 2) {
        cerr << "Failed to scan values from stdin" << endl;
        return EXIT_FAILURE;
    }
    rc = get_biggest_square(a, b);
    cout << "Biggest square for your input (" << a << "x" << b << ") is: " << rc << "x" << rc << endl;

    return EXIT_SUCCESS;
}
#include <stdlib.h>
#include <iostream>

using namespace std;

int factorial_calc(int num)
{
    if (num > 0) {
        return num * factorial_calc(num - 1);
    }
    return 1;
}

int main(void)
{
    int a = 0;
    if (scanf("%d", &a) != 1) {
        return EXIT_FAILURE;
    }
    cout << factorial_calc(a) << endl;
    
    return EXIT_SUCCESS;
}
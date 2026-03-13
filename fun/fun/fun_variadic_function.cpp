#include <iostream>
#include <string>
#include <initializer_list>

template<typename T>
void base_variadic_func(T t)
{
    std::cout << "base_variadic_func(T t): at this step: " << t << std::endl ;
}

template<typename T, typename... Args>
void base_variadic_func(T t, Args... args) // recursive variadic function
{
    std::cout << "base_variadic_func(T t, Args... args): at this step: " << t << std::endl ;

    // до тех пор, пока не останется один элемент
    // в массиве параметров, мы будем рекурсивно вызывать эту функцию,
    // после чего, когда параметр останется один, мы вызовем функцию base_variadic_func(T t)
    base_variadic_func(args...);
}

template<class T>
void base_variadic_func2(std::initializer_list<T> list)
{
    std::cout << "base_variadic_func2() call: ";
    for (auto elem : list)
    {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
}
 
void base_variadic_printf(const char* format) // base function
{
    std::cout << format;
}

template<typename T, typename... Targs>
void base_variadic_printf(const char* format, T value, Targs... Fargs) // recursive variadic function
{
    for (; *format != '\0'; format++)
    {
        if (*format == '%')
        {
            std::cout << value;
            base_variadic_printf(format + 1, Fargs...); // recursive call
            return;
        }
        std::cout << *format;
    }
}

template<typename... Ts>
void advanced_variadic_func(Ts... args)
{
    const int size = sizeof...(args) + 2;
    int res[size] = {1, args..., 2};
    std::cout << __FUNCTION__ << ": ";
    for (int i = 0; i < size; i++) {
        std::cout << res[i] << " ";
    }
    std::cout << std::endl;
}

int main()
{
    std::string str1( "Hello" ), str2( "world" );

    // different types in this call
    base_variadic_func(1,2.5,'a',str1);
    // equals types in this calls
    base_variadic_func2({10, 20, 30, 40 });
    base_variadic_func2({str1, str2});

    base_variadic_printf("% world% %\n", "Hello", '!', 123);

    advanced_variadic_func(123, 456, 7);

    return 0;
}
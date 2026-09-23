#include <iostream>

// Assumes positive integer is given
long long FibonacciArray(int n)
{
    if(n < 2) return n;

    long long* f = new long long[n + 1]; // Array for saving answers

    f[0] = 0;
    f[1] = 1;

    for (int i = 2; i <= n; i++)
    {
        f[i] = f[i - 1] + f[i - 2];
    }

    long long result = f[n];

    delete[] f; 

    return result;
}

// Assumes positive integer is given
long long Fibonacci(int n)
{
    if (n < 2) return n;

    long long current;
    long long minusOne = 1;
    long long minusTwo = 0;

    for (int i = 2; i <= n; i++)
    {
        current = minusOne + minusTwo;

        minusTwo = minusOne;
        minusOne = current;
    }

    return current;
}

int main()
{
    int n = 30;
    
    std::cout << "Fibonacci number for n=" << n << " is: " << FibonacciArray(n) << " (using array)" << std::endl;

    std::cout << "Fibonacci number for n=" << n << " is: " << Fibonacci(n) << " (not using array)" << std::endl;
}

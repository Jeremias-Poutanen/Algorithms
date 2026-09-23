#include <iostream>

int Ackerman(int m, int n)
{
    if(m == 0)
    {
        return n + 1;
    }
    else if (n == 0)
    {
        return Ackerman(m - 1, 1);
    }
    else
    {
        return Ackerman(m-1, Ackerman(m, n - 1));
    }
}

int main()
{
    int m = 2;
    int n = 2;

    std::cout << "A(" << m << "," << n << ") = " << Ackerman(m, n) << std::endl;
}

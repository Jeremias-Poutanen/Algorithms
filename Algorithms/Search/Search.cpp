#include <iostream>

namespace search 
{
    static long long int* AllocateArray(long long unsigned n) {

        std::cout << "Reserving memory...";
        long long int* array = new long long  int[n];
        std::cout << "Done!\n";

        std::cout << "Assigning data into array...";
        for(long long unsigned i = 0; i < n; i++)
        {
            array[i] = i;
        }
        std::cout << "Done!\n";

        return array;
    }

    // Linear search assumes that a[] is in ascending order
    long long int LinearSearch(long long int* a, long long int x, long long unsigned n)
    {
        long long int i = 0;

        while(i < n && a[i] <= x)
        {
            if(a[i] == x)
            {
                return a[i];
            }

            i++;
        }

        return -1;
    }

    // Linear search assumes that a[] is in ascending order
    long long int BinarySearch(long long int* a, long long int x, long long unsigned n)
    {
        // indecies for search area
        long long int left = 0;  
        long long int right = n - 1;
        long long int mid;

        while (left != right)
        {
            mid = (left + right) / 2;

            if (a[mid] == x) return mid; // optional check

            if(a[mid] > x) // middle ielement is bigger
            {
                right = mid - 1;
            }
            else
            {
                left = mid + 1; // Plus one only with optional check
            }
        }

        if(a[left] == x) return left;

        return -1;
    }
}

using namespace search;

int main()
{
    long long unsigned n = 2000000000;
    long long int* a = AllocateArray(n);
    long long int x = 999990999;

    // std::cout << "LinearSearch(a," << x << "," << n << ") = " << LinearSearch(a, x, n) << std::endl;
    std::cout << "BinarySearch(a," << x << "," << n << ") = " << BinarySearch(a, x, n) << std::endl;
}


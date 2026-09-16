#include <iostream>
#include <iomanip>
#include <chrono>
#include <random>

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
    long long unsigned size1 = 100000;
    long long unsigned size2 = 1000000;
    long long unsigned size3 = 10000000;

    // Random generator, as std::rand() has very low max values.
    std::mt19937_64 gen(std::random_device{}());

    std::uniform_int_distribution<long long unsigned> dist1(0, size1);
    std::uniform_int_distribution<long long unsigned> dist2(0, size2);
    std::uniform_int_distribution<long long unsigned> dist3(0, size3);

    long long int* a1 = AllocateArray(size1);
    long long int* a2 = AllocateArray(size2);
    long long int* a3 = AllocateArray(size3);


    // * Size 1 LinearSearch()

    auto startLinear1 = std::chrono::steady_clock::now();

    for(int i = 0; i < 10; i++)
    {
        long long unsigned x = dist1(gen);

        LinearSearch(a1, x, size1);
    }

    auto endLinear1 = std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsedLinear1 = endLinear1 - startLinear1;

    std::cout << "LinearSearch() average time with size " << size1 << ": " << std::fixed << std::setprecision(8) << elapsedLinear1.count() / 10 << "s" << std::endl;


    // * Size 2 LinearSearch()

    auto startLinear2 = std::chrono::steady_clock::now();

    for (int i = 0; i < 10; i++)
    {
        long long unsigned x = dist2(gen);

        LinearSearch(a2, x, size2);
    }

    auto endLinear2 = std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsedLinear2 = endLinear2 - startLinear2;

    std::cout << "LinearSearch() average time with size " << size2 << ": " << std::fixed << std::setprecision(8) << elapsedLinear2.count() / 10 << "s" << std::endl;


    // * Size 3 LinearSearch()

    auto startLinear3 = std::chrono::steady_clock::now();

    for (int i = 0; i < 10; i++)
    {
        long long unsigned x = dist3(gen);

        LinearSearch(a3, x, size3);
    }

    auto endLinear3 = std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsedLinear3 = endLinear3 - startLinear3;

    std::cout << "LinearSearch() average time with size " << size3 << ": " << std::fixed << std::setprecision(8) << elapsedLinear3.count() / 10 << "s" << std::endl;


    // * Size 1 BinarySearch()

    auto startBinary1 = std::chrono::steady_clock::now();

    for (int i = 0; i < 10; i++)
    {
        long long unsigned x = dist1(gen);

        BinarySearch(a1, x, size1);
    }

    auto endBinary1 = std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsedBinary1 = endBinary1 - startBinary1;

    std::cout << "BinarySearch() average time with size " << size1 << ": " << std::fixed << std::setprecision(8) << elapsedBinary1.count() / 10 << "s" << std::endl;

    // * Size 2 BinarySearch()

    auto startBinary2 = std::chrono::steady_clock::now();

    for (int i = 0; i < 10; i++)
    {
        long long unsigned x = dist2(gen);

        BinarySearch(a2, x, size2);
    }

    auto endBinary2 = std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsedBinary2 = endBinary2 - startBinary2;

    std::cout << "BinarySearch() average time with size " << size2 << ": " << std::fixed << std::setprecision(8) << elapsedBinary2.count() / 10 << "s" << std::endl;

    // * Size 3 BinarySearch()

    auto startBinary3 = std::chrono::steady_clock::now();

    for (int i = 0; i < 10; i++)
    {
        long long unsigned x = dist3(gen);

        BinarySearch(a3, x, size3);
    }

    auto endBinary3 = std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsedBinary3 = endBinary3 - startBinary3;

    std::cout << "BinarySearch() average time with size " << size3 << ": " << std::fixed << std::setprecision(8) << elapsedBinary3.count() / 10 << "s" << std::endl;
}

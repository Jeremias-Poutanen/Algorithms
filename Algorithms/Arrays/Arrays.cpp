#include <iostream>
/*

bool allocate_array(unsigned n) {

    std::cout << "Reserving memory...";
    int* array = new int[n];
    std::cout << "Done!\n";

    std::cout << "Assigning data into array...";
    for (unsigned i = 0; i < n; i++)
        array[i] = i;
    std::cout << "Done!\n";

    std::cout << "Freeing memory...";
    delete[] array;
    std::cout << "Done!\n";

    return true;
}

*/

int findMax(int* a, unsigned n) {

    int index = 0;

    for (unsigned i = 1; i < n; i++)
    {
        if (a[index] < a[i])
        {
            index = i;
        }
    }
    return index;
}

int main()
{
    unsigned n = 10;
    int* array = new int[n];

    std::srand(std::time(0));
    std::cout << "RAND_MAX =" << RAND_MAX << std::endl;

    for (unsigned i = 0; i < n; i++) {
        array[i] = std::rand();
        std::cout << array[i] << std::endl;
    }

    int index = findMax(array, n);

    std::cout << "GG: " << array[index];

    //for (int i = 0; i < 100; i++) {
    //    allocate_array(10000000000);
    //}

    //int array[255263];
    //for (int i = 0; i < 255263; i++)
    //    std::cout << "array [" << i << "]: " << array[i] << std::endl;
}
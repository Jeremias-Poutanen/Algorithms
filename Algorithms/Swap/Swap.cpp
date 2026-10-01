#include <iostream>
#include <chrono>
#include <random>
#include <utility>

void simpleSort(float* a, int n)
{
    for(int i = 0; i < n; ++i)
    {
        for(int j = 0; j < n; ++j)
        {
            if(a[j] < a[i])
            {
                std::swap(a[j], a[i]);
            }
        }
    }
}

int main()
{
    std::mt19937_64 gen(std::random_device{}());
    std::uniform_real_distribution<float> dist(0.0f, 1000000.0f);

    int size1 = 100000;
    int size2 = 1000000;
    int size3 = 10000000;

    // * Size 1

    float* a1 = new float[size1];
    for (int i = 0; i < size1; ++i)
    {
        a1[i] = dist(gen);
    }

    std::cout << "Calculating time for simpleSort(" << size1 << ")..." << std::endl;

    auto start1 = std::chrono::steady_clock::now();
    simpleSort(a1, size1);
    auto end1 = std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsed1 = end1 - start1;
    std::cout << "simpleSort(" << size1 << ") took " << elapsed1.count() << "s" << std::endl;

    delete[] a1;


    // * Size 2

    float* a2 = new float[size2];

    for (int i = 0; i < size2; i++)
    {
        a2[i] = dist(gen);
    }

    std::cout << "Calculating time for simpleSort(" << size2 << ")..." << std::endl;

    auto start2 = std::chrono::steady_clock::now();
    simpleSort(a2, size2);
    auto end2 = std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsed2 = end2 - start2;
    std::cout << "simpleSort(" << size2 << ") took " << elapsed2.count() << "s" << std::endl;

    delete[] a2;


    // * Size 3

    float* a3 = new float[size3];

    for(int i = 0; i < size3; i++)
    {
        a3[i] = dist(gen);
    }

    std::cout << "Calculating time for simpleSort(" << size3 << ")..." << std::endl;

    auto start3 = std::chrono::steady_clock::now();
    simpleSort(a3, size3);
    auto end3 = std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsed3 = end3 - start3;
    std::cout << "simpleSort(" << size3 << ") took " << elapsed3.count() << "s" << std::endl;

    delete[] a3;
}
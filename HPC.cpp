#include <bits/stdc++.h>
#include <omp.h>

using namespace std;
int main()
{
    int sum1 = 0;
#pragma omp parallel num_threads(100)
    {
        sum1++;
    }
    cout << "sum1 is: " << sum1 << endl;

    // ====================
    int sum2 = 0;
#pragma omp parallel num_threads(100)
    {
#pragma omp critical
        {
            sum2++; // SAFE: Only 1 thread enters at a time
        }
    }
    cout << "sum2 is: " << sum2 << endl; // Guaranteed to be 100 (if 100 threads spawn)
    // ====================

    int sum3 = 0;
#pragma omp parallel num_threads(100)
    {
#pragma omp atomic
        sum3++; // SAFE: Indivisible hardware memory update
    }
    cout << "sum3 is: " << sum3 << endl; // Guaranteed to be 100 (if 100 threads spawn)
}

// g++ -fopenmp HPC.cpp -o HPC && "/home/atwaa/ElJokrians/"HPC
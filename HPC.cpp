#include <bits/stdc++.h>
#include <omp.h>

using namespace std;
int main()
{
    int n = 10;
    int fib[n + 1];
    fib[0] = 1;
    fib[1] = 1;

#pragma omp parallel
    {
#pragma omp for ordered
        for (int i = 2; i <= n; i++)
        {
#pragma omp ordered
            {
                fib[i] = fib[i - 1] + fib[i - 2];
printf("Fib[%d] = %d\n", i, fib[i]);
            }
        }
    }
}

// g++ -fopenmp HPC.cpp -o HPC && "/home/atwaa/ElJokrians/"HPC
#include <bits/stdc++.h>
#include <omp.h>

using namespace std;
int main()
{
#pragma omp parallel
    {
#pragma omp for ordered
        for (int i = 0; i < 10; i++)
        {
#pragma omp ordered
            {
                int tid = omp_get_thread_num();
                printf("Thread %d executing iteration %d\\n", tid, i);
            }
        }
    }
}

// g++ -fopenmp HPC.cpp -o HPC && "/home/atwaa/ElJokrians/"HPC
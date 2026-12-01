#include <bits/stdc++.h>
#include <omp.h>

using namespace std;
int main()
{
    int sum = 0;
#pragma omp parallel num_threads(4)
    {
        #pragma omp atomic
        sum++; // Race condition
#pragma omp barrier
#pragma omp master
        {
            printf("sum is %d, printed by thread %d\\n",
                   sum, omp_get_thread_num());
        }
#pragma omp barrier
#pragma omp single
        {
            printf("sum is %d, printed by thread %d\\n",
                   sum, omp_get_thread_num());
        } // implicit barrier
    }
}

// g++ -fopenmp HPC.cpp -o HPC && "/home/atwaa/ElJokrians/"HPC
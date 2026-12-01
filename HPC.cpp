#include <omp.h>
#include <stdio.h>

omp_lock_t lock;

int main()
{
    int sum = 5;
#pragma omp parallel shared(sum)
    {
        sum++; // Race condition: several threads update the same variable
#pragma omp barrier
        printf("Sum: %d from thread %d\n", sum, omp_get_thread_num());
    }
 printf("Serial Sum: %d\n", sum);}

// g++ -fopenmp HPC.cpp -o HPC && "/home/atwaa/ElJokrians/"HPC
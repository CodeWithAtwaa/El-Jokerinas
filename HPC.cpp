#include <omp.h>
#include <stdio.h>

omp_lock_t lock;

int main()
{
    int firstprivateSum = 5;
#pragma omp parallel firstprivate(firstprivateSum)
    {
        firstprivateSum++;
        printf("firstprivateSum: %d from thread %d\n", firstprivateSum, omp_get_thread_num());
    }
    printf("Serial firstprivateSum: %d\n", firstprivateSum);
}
// g++ -fopenmp HPC.cpp -o HPC && "/home/atwaa/ElJokrians/"HPC
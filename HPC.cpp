#include <omp.h>
#include <stdio.h>

omp_lock_t lock;

int main()
{
    int lastprivateSum = 5;
#pragma omp parallel for firstprivate(lastprivateSum) lastprivate(lastprivateSum)
    for (int i = 0; i < 10; i++)
    {
        lastprivateSum++;
        printf("lastprivateSum: %d from thread %d\n", lastprivateSum, omp_get_thread_num());
    }
    printf("Serial lastprivateSum: %d\n", lastprivateSum);
}
// g++ -fopenmp HPC.cpp -o HPC && "/home/atwaa/ElJokrians/"HPC
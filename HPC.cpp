#include <omp.h>
#include <stdio.h>

omp_lock_t lock;

int main()
{
    int privateSum = 5;
#pragma omp parallel private(privateSum)
    {
        privateSum++; // Uses an uninitialized private copy
        printf("privateSum: %d\n", privateSum);
    }
    printf("Serial privateSum: %d\n", privateSum);
}
// g++ -fopenmp HPC.cpp -o HPC && "/home/atwaa/ElJokrians/"HPC
#include <omp.h>
#include <stdio.h>

omp_lock_t lock;

int main() {
    omp_init_lock(&lock); // 1. Initialize before parallel region

    #pragma omp parallel
    {
        int tid = omp_get_thread_num();

        omp_set_lock(&lock); // 2. Acquire lock (only 1 thread passes at a time)
        printf("Thread %d entered the critical section\n", tid);
        printf("Thread %d is executing the critical section\n", tid);
        printf("Thread %d is exiting the critical section\n", tid);
        omp_unset_lock(&lock); // 3. Release lock
    }

    omp_destroy_lock(&lock); // 4. Destroy after parallel region
    return 0;
}

// g++ -fopenmp HPC.cpp -o HPC && "/home/atwaa/ElJokrians/"HPC
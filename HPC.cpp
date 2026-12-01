#include <bits/stdc++.h>
#include <omp.h>

using namespace std;
int main()
{
    int sum2 = 0, sum4 = 0, N = 1000;

#pragma omp parallel num_threads(4)
{
    printf("midterm\n");
    #pragma omp barrier       // All 4 threads print "midterm" before any prints "final"
    printf("final\n");

    #pragma omp atomic
    sum2++;                   // UNSAFE: Race condition! Barrier below won't fix this.
    #pragma omp barrier
    printf("sum2 is %d\n", sum2);

    #pragma omp for
    for (int i = 0; i < N; i++) {
        #pragma omp atomic    // SAFE: Protects shared update inside the loop
        sum4++;
    } // Implicit barrier here unless 'nowait' is specified

    printf("sum4 is %d\n", sum4);
}
}

// g++ -fopenmp HPC.cpp -o HPC && "/home/atwaa/ElJokrians/"HPC
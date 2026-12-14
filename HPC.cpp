#include <omp.h>
#include <stdio.h>

int main() {
    // Enable nested parallelism
    omp_set_nested(1);

    #pragma omp parallel num_threads(4)
    {
        printf("Outer Thread ID: %d\n", omp_get_thread_num());
        printf("no of level is outer: %d\n", omp_get_active_level());

        #pragma omp braier

        #pragma omp parallel num_threads(2)
        {
            printf("Inner Thread ID: %d\n", omp_get_thread_num());
            printf("no of level is: %d\n", omp_get_active_level());
            printf("team size is: %d\n", omp_get_team_size(2));
            printf("no of ancestor is: %d\n", omp_get_ancestor_thread_num(2));
        }
    }

    return 0;
}
//  g++ -fopenmp HPC.cpp -o HPC && "/home/atwaa/ElJokrians/"HPC
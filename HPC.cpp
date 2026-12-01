#include <omp.h>
#include <stdio.h>
#include <iostream>
using namespace std;
omp_lock_t lock;
int c;
#pragma omp threadprivate(c)
int inc_c()
{
    c++;
    return c;
}
int main()
{
#pragma omp parallel
    {
        cout << inc_c() << endl;
    }
    cout << "----------------------------" << endl;
#pragma omp parallel
    {
        cout << inc_c() << endl;
    }
}
// g++ -fopenmp HPC.cpp -o HPC && "/home/atwaa/ElJokrians/"HPC
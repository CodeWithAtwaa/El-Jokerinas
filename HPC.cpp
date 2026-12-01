#include <bits/stdc++.h>
#include <omp.h>

using namespace std;
int main()
{
const int N = 1000;
int arr[N];
for (int i = 0; i < N; i++) arr[i] = 1;

int sum = 0; // Initialize to identity value (0 for addition)
omp_set_num_threads(100);

#pragma omp parallel for reduction(+:sum)
for (int i = 0; i < N; i++) {
    sum += arr[i]; // Each thread updates its own private copy
}
cout << "sum is: " << sum << endl; // Guaranteed to be 1000
}

// g++ -fopenmp HPC.cpp -o HPC && "/home/atwaa/ElJokrians/"HPC
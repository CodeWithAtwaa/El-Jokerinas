#include <bits/stdc++.h>
#include <omp.h>

using namespace std;
int main()
{
   int sum1 = 0;
#pragma omp parallel num_threads(100)
{
sum1++;
}
cout << "sum1 is: " << sum1 << endl;
}

// g++ -fopenmp HPC.cpp -o HPC && "/home/atwaa/ElJokrians/"HPC
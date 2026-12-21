/*
___________________________________________________________________________________________________
                                  بِسْمِ اللَّـهِ الرَّحْمَـ ٰنِ الرَّحِيمِ
___________________________________________________________________________________________________
   Author  Atwaa
___________________________________________________________________________________________________
   Time    : O(  )
   Space   : O(  )
___________________________________________________________________________________________________
*/

#include <bits/stdc++.h>
using namespace std;
// g++ -g -O0 temp.c++ -o temp
// gdb ./temp
// ctrl + shift + b
// f5

#define rep(i, x, n) for (int i = x; i < (int)(n); i++)
#define all(vec) vec.begin(), vec.end()
#define srtl(vec) sort(all(vec))
#define revl(vec) reverse(all(vec))

template <typename T>
ostream &operator<<(ostream &os, vector<T> &v)
{
    for (auto &i : v)
        os << i << ' ';
    return os;
}

template <typename T>
istream &operator>>(istream &is, vector<T> &v)
{
    for (auto &i : v)
        is >> i;
    return is;
}

void dbg_out() { cerr << endl; }
template <typename Head, typename... Tail>
void dbg_out(Head H, Tail... T)
{
    cerr << ' ' << H;
    dbg_out(T...);
}
#ifndef ONLINE_JUDGE
#define dbg(...) cerr << '[' << __FILE__ << ':' << __LINE__ << "] (" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)
#else
#define dbg(...)
#endif

#define ull unsigned long long
#define ll long long
#define int ll
#define vi vector<ll>
#define vvi vector<vi>

// ==================
// 2D array
// vector<vector<int>> arr(rows, vector<int>(cols));
// vvi arr(n, vi(m));
// ==================

#define ln "\n";
#define no cout << "NO\n";
#define yes cout << "YES\n";
#define dd     \
    int n;     \
    cin >> n;  \
    vi arr(n); \
    cin >> arr;

#define ios                      \
    ios::sync_with_stdio(false); \
    cin.tie(nullptr);

const int MOD = 1e7;

inline bool isPrime(int n)
{
    if (n <= 1)
        return false;
    if (n == 2 || n == 3)
        return true;
    if (n % 2 == 0)
        return false;
    for (int i = 3; i <= sqrt(n); i++)
    {
        if (n % i == 0)
            return false;
    }
    return true;
}

vector<int> prime;
vector<int> allPrime()
{
    // vector<bool> prime(51 , false);
    for (int i = 0; i < 51; i++)
    {
        if (isPrime(i))
            prime.push_back(i); // 2 3 5 7 11 13 17 19 23 29 31 37 41 43 47
    }
    return prime;
}

inline void Sokan_El_Leil()
{
    int n, m;
    cin >> n >> m;

    // ================================
    //  FISRT SOLUTION
    // ================================
    
    // vi arr = allPrime();
    
    // for (int i = 0; i < arr.size(); i++)
    // {
    //     if (arr[i] == n && arr[i + 1] == m)
    //     {
    //         yes;
    //         return;
    //     }
    // }
    // no

    // ================================
    //  Second SOLUTION
    // ================================

    int next = n +1 ;
    while(!isPrime(next)) next++;
    if(m == next) yes
    else no
}

int32_t main()
{
    ios;
    int t = 1;
    // cin >> t;
    while (t--)
    {
        Sokan_El_Leil();
    }
}
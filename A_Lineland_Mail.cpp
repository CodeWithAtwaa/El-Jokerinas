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

inline void Sokan_El_Leil()
{
    int n;
    cin >> n;
    vi arr(n);
    cin >> arr;
    // srtl(arr);
    // dbg(arr);

    // int current = 0;
    // while(current < n) {
    //     int d = 0;
    for (int i = 0; i < n; i++)
    {
        int mn = INT_MAX;
        // if( i == current) continue;
        // d = abs(arr[i] - arr[current]);
        // mn = min(d , mn);
        // mx = max(d , mx);

        if (i > 0)
        {
            mn = min(mn, (ll)arr[i] - arr[i - 1]);
        }
        if (i < n - 1)
        {
            mn = min(mn, (ll)arr[i + 1] - arr[i]);
        }

        ll mx = max((ll)arr[i] - arr[0], (ll)arr[n - 1] - arr[i]);
        cout << mn << " " << mx << "\n";
    }
    //     // dbg( current , d ,mn , mx);
    //     current++;
    // }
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
/*_       _________ _                _________ _
( (    /|\__   __/| \    /\|\     /|\__   __/( \
|  \  ( |   ) (   |  \  / /| )   ( |   ) (   | (
|   \ | |   | |   |  (_/ / | (___) |   | |   | |
| (\ \) | |   | |   |   _ (  |  ___  |   | |   | |
| | \   | |   | |   |  ( \ \ | (   ) |   | |   | |
| )  \  |___) (___|  /  \ \| )   ( |___) (___| (____/\
|/    )_)\_______/|_/    \/|/     \|\_______/(_______/
*/

#include <bits/stdc++.h>
using namespace std;

//----------------- Type Definitions -------------------
#define int long long
#define ll long long
#define vi vector<int>
#define pii pair<int, int>
#define vpi vector<pii>
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define ff first
#define ss second

//----------------- Fast IO -------------------
#define fastio                   \
    ios::sync_with_stdio(false); \
    cin.tie(0);                  \
    cout.tie(0);

//----------------- Constants -------------------
const int MOD = 1e9 + 7;
const int INF = 1e18;
const int N = 1e6 + 10;

vector<bool> is_prime(N, true);
vi primes;

void sieve()
{
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i < N; ++i)
    {
        if (is_prime[i])
        {
            for (int j = i * i; j < N; j += i)
                is_prime[j] = false;
        }
    }
    for (int i = 2; i < N; i++)
    {
        if (is_prime[i])
            primes.pb(i);
    }
}

vector<ll> findMultiplesInRange(ll n, ll l, ll r)
{
    vector<ll> ans;
    for (ll i = 1; i <= n; ++i)
    {
        ll x = ((l + i - 1) / i) * i;
        if (x > r)
            return {};
        ans.pb(x);
    }
    return ans;
}

vector<ll> generateDistribution(ll n, ll s, ll r)
{
    vector<ll> result;
    ll max_val = s - r;
    result.push_back(max_val);

    ll parts = n - 1;
    for (int i = 0; i < parts; ++i)
        result.push_back((r + i) / parts);

    return result;
}

bool isPrime(int n)
{
    if (n <= 1)
        return false;
    if (n == 2 || n == 3)
        return true;
    if (n % 2 == 0 || n % 3 == 0)
        return false;

    for (int i = 5; i * i <= n; i += 6)
    {
        if (n % i == 0 || n % (i + 2) == 0)
            return false;
    }
    return true;
}

ll firstMultipleGE(ll x, ll k)
{
    return ((x + k - 1) / k) * k;
}

ll firstMultipleInRange(ll l, ll r, ll k)
{
    ll m = firstMultipleGE(l, k);
    return (m <= r ? m : -1);
}

ll ceilDiv(ll a, ll b)
{
    return (a + b - 1) / b;
}

int gcd(int a, int b)
{
    return b == 0 ? a : gcd(b, a % b);
}

int lcm(int a, int b)
{
    return (a / gcd(a, b)) * b;
}

int countDivisibleByAAndB(int n, int a, int b)
{
    int lcm_ab = lcm(a, b);
    return n / lcm_ab;
}

int binpow(int a, int b)
{
    int res = 1;
    while (b > 0)
    {
        if (b & 1)
            res *= a;
        a *= a;
        b >>= 1;
    }
    return res;
}

int m_add(int a, int b)
{
    return (a % MOD + b % MOD) % MOD;
}

int m_sub(int a, int b)
{
    return (a % MOD - b % MOD + MOD) % MOD;
}

int m_mul(int a, int b)
{
    return ((a % MOD) * (b % MOD)) % MOD;
}

int m_pow(int base, int exp)
{
    int res = 1;
    base %= MOD;
    while (exp > 0)
    {
        if (exp % 2 == 1)
            res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

int m_inv(int n)
{
    return m_pow(n, MOD - 2);
}

int m_div(int a, int b)
{
    return m_mul(a, m_inv(b));
}

int xor_1_to_n(int n)
{
    if (n % 4 == 0)
        return n;
    if (n % 4 == 1)
        return 1;
    if (n % 4 == 2)
        return n + 1;
    return 0;
}

ll odd(ll k)
{
    if (k == 0)
        return 0;
    return k >> __builtin_ctzll(k);
}

ll oddop(ll k)
{
    return (k == 0) ? 0 : __builtin_ctzll(k);
}

int countBits(int n)
{
    return __builtin_popcountll(n);
}

int getBit(int n, int i)
{
    return (n >> i) & 1;
}

void setBit(int &n, int i)
{
    n |= (1LL << i);
}

void clearBit(int &n, int i)
{
    n &= ~(1LL << i);
}

#define dbg(x) cerr << #x << " = " << x << "\n";

//----------------- Solve Function -------------------
void solve()
{
    int n;
    cin >> n;
    vector<int> a(n);
    int idx = 0;
    vector<int> s(n);
    for (int i = 0; i < n; i++)
    {
        cin >> a[i];
        if (a[i] == n)
            idx = i;
    }
    vector<pair<int, int>> p;
    int last = -1;
    for (int i = 0; i < n; i++)
    {
        cin >> s[i];
        if (s[i] == 1)
        {
            p.push_back({last, i});
            last = i;
        }
    }
    p.push_back({last, n});

    // handled condition for zero
    if ((int)p.size() == 1)
    {
        if (n == 1)
        {
            cout << 0;
            return;
        }
        else if (idx != 0 && idx != n - 1)
        {
            cout << 2;
            return;
        }
        else
        {
            cout << 1;
            return;
        }
    }
    // for (auto it : p)
    // {
    //     cout << it.ff << " " << it.ss << endl;
    // }
    int st = 0;

    for (int i = 0; i < p.size(); i++)
    {
        if (p[i].ff <= idx && p[i].ss >= idx)
        {
            st = i;
            break;
        }
    }
    int ans = 0;
    // dbg(st);

    for (int i = 0; i < p.size(); i++)
    {
        if (st == i)
            continue;
        int l = p[i].ff + 1, r = p[i].ss - 1;
        int rl = p[i].ff, rr = p[i].ss;
        if (i == 0)
        {
            rl = -1;
            rr = a[p[i].ss];
        }
        else if (i == p.size() - 1)
        {

            rr = -1;
            rl = a[p[i].ff];
        }
        else
        {
            rl = a[p[i].ff];
            rr = a[p[i].ss];
        }
        int max1 = 0;
        for (int j = l; j <= r; j++)
        {
            max1 = max(max1, a[j]);
        }
        if (max1 > rl && max1 > rr)
        {

            ans++;
        }
    }
    // dbg(ans);

    int l = p[st].ff + 1, r = p[st].ss - 1;
    int rl = p[st].ff, rr = p[st].ss;
    if (st == 0)
    {
        rl = -1;
        rr = a[p[st].ss];
    }
    else if (st == p.size() - 1)
    {

        rr = -1;
        rl = a[p[st].ff];
    }
    else
    {
        rl = a[p[st].ff];
        rr = a[p[st].ss];
    }

    // int rl = p[st].ff;
    // int rr = p[st].ss;
    // int l = p[st].ff + 1;
    // int r = p[st].ss - 1;

    // if (st == 0)
    // {
    //     rl = -1;
    //     l--;
    // }
    // if (st == n - 1)
    // {
    //     rr = -1;
    //     r++;
    // }

    int max1 = 0;
    for (int i = l; i < idx; i++)
    {
        max1 = max(max1, a[i]);
    }
    if (max1 > rl && max1 != 0)
    {
        ans++;
    }
    // dbg(max1);

    max1 = 0;
    for (int i = idx + 1; i <= r; i++)
    {
        max1 = max(max1, a[i]);
    }
    if (max1 > rr && max1 != 0)
    {
        ans++;
    }
    // dbg(max1);

    int ss = accumulate(s.begin(), s.end(), 0);
    // dbg(ans + ss);
    cout << ans + ss;
}

/*
Gloden Rules:-
solutions are simple
proofs are simple
implementations are simple
*/

//----------------- Main Function -------------------
int32_t main()
{
    fastio;
    int t;
    cin >> t;
    while (t--)
    {
        solve();

        cout << endl;
    }
    return 0;
}
#pragma GCC optimize(3, "Ofast", "inline")
#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#ifndef _OJ_
#include <chrono>
#endif
using namespace std;

int M, N, m, n, k;
const int MAXM = 2e3 + 5, MAXN = 1e3 + 5;
const unsigned long long MOD1 = 1e9 + 7, MOD2 = 1e9 + 9;
const int base1 = 31, base2 = 131;     // base1, base2为两个互质的基数，取BKDRHash的base。base1为列方向，base2为行方向。
const int base3 = 1313, base4 = 13131; // base3为列方向，base4为行方向。
unsigned long long base1m, base2n, base3m, base4n;
unsigned long long base1p[MAXM], base2p[MAXN], base3p[MAXM], base4p[MAXN];
char T[MAXM][MAXN], P[15][15];
unsigned long long S1[MAXM][MAXN], S2[MAXM][MAXN]; // S为T的哈希矩阵，H为P的哈希矩阵。
unsigned long long V1[MAXM][MAXN], V2[MAXM][MAXN];

inline long long quickPow(long long a, long long b, unsigned long long mod) // 快速幂。
{
    long long ans = 1;
    while (b)
    {
        if (b & 1)
        {
            ans = ans * a % mod;
        }
        a = a * a % mod;
        b >>= 1;
    }
    return ans;
}

inline void init()
{
    for (int i = 1; i <= M; i++)
    {
        for (int j = 1; j <= N; j++)
        {
            S1[i][j] = (S1[i - 1][j] * base1 % MOD1 + S1[i][j - 1] * base2 % MOD1 - S1[i - 1][j - 1] * base1 % MOD1 * base2 % MOD1 + MOD1 + T[i][j] - 'A' + 1) % MOD1;
            S2[i][j] = (S2[i - 1][j] * base3 % MOD2 + S2[i][j - 1] * base4 % MOD2 - S2[i - 1][j - 1] * base3 % MOD2 * base4 % MOD2 + MOD2 + T[i][j] - 'A' + 1) % MOD2;
        }
    }
}
inline unsigned long long getSubMatrixHash1(int x, int y) // 获取T[x][y]为左上角的m*n子矩阵的哈希值1。
{
    unsigned long long hash1 = S1[x + m - 1][y + n - 1] % MOD1;
    hash1 = (hash1 - S1[x - 1][y + n - 1] * base1m % MOD1 + MOD1) % MOD1;
    hash1 = (hash1 - S1[x + m - 1][y - 1] * base2n % MOD1 + MOD1) % MOD1;
    hash1 = (hash1 + S1[x - 1][y - 1] * base1m % MOD1 * base2n % MOD1 + MOD1) % MOD1;
    return hash1;
}

inline unsigned long long getSubMatrixHash2(int x, int y) // 获取T[x][y]为左上角的m*n子矩阵的哈希值2。
{
    unsigned long long hash2 = S2[x + m - 1][y + n - 1] % MOD2;
    hash2 = (hash2 - S2[x - 1][y + n - 1] * base3m % MOD2 + MOD2) % MOD2;
    hash2 = (hash2 - S2[x + m - 1][y - 1] * base4n % MOD2 + MOD2) % MOD2;
    hash2 = (hash2 + S2[x - 1][y - 1] * base3m % MOD2 * base4n % MOD2 + MOD2) % MOD2;
    return hash2;
}
inline void init2()
{
    for (int i = 1; i <= M - m + 1; i++)
    {
        for (int j = 1; j <= N - n + 1; j++)
        {
            V1[i][j] = getSubMatrixHash1(i, j);
            V2[i][j] = getSubMatrixHash2(i, j);
        }
    }
}
inline bool check(int x, int y) // 检查T[x][y]为左上角的m*n子矩阵是否与P相同。
{
    for (int i = 1; i <= m; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if (T[x + i - 1][y + j - 1] != P[i][j])
            {
                return false;
            }
        }
    }
    return true;
}

inline void query()
{
    unsigned long long hash1 = 0, hash2 = 0, ans = 0;
    for (int i = 1; i <= m; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            hash1 += (P[i][j] - 'A' + 1) * base1p[m - i] % MOD1 * base2p[n - j] % MOD1;
            hash1 %= MOD1;
            hash2 += (P[i][j] - 'A' + 1) * base3p[m - i] % MOD2 * base4p[n - j] % MOD2;
            hash2 %= MOD2;
        }
    }
    for (int i = 1; i <= M - m + 1; i++)
    {
        for (int j = 1; j <= N - n + 1; j++)
        {
            if (V1[i][j] == hash1 && V2[i][j] == hash2) // 比较hash
            {
                ans++;
            }
        }
    }
    printf("%lld\n", ans);
}

const int MAX_BUFFER = 1 << 22;
char *buffer;

inline char
nextChar(char *&ptr)
{
    return *ptr++;
}

inline int nextInt(char *&ptr)
{
    int x = 0;
    char c = nextChar(ptr);
    while (c < '0' || c > '9')
        c = nextChar(ptr); // 跳过非数字字符
    while (c >= '0' && c <= '9')
    {
        x = x * 10 + (c - '0');
        c = nextChar(ptr);
    }
    return x;
}

int main()
{
#ifndef _OJ_
    freopen("pattern_matching.in", "r", stdin);
    freopen("pattern_matching.out", "w", stdout);
#endif
    buffer = (char *)mmap(nullptr, MAX_BUFFER, PROT_READ, MAP_PRIVATE, STDIN_FILENO, 0);
    char *ptr = buffer;
    M = nextInt(ptr);
    N = nextInt(ptr);
    m = nextInt(ptr);
    n = nextInt(ptr);
    k = nextInt(ptr);
    for (int i = 1; i <= M; ++i)
    {
        for (int j = 1; j <= N; ++j)
        {
            T[i][j] = nextChar(ptr); // 直接从输入流读取字符
        }
        nextChar(ptr); // 跳过换行符
    }
    base1p[0] = base2p[0] = base3p[0] = base4p[0] = 1;
    for (int i = 1; i <= m; i++)
    {
        base1p[i] = base1p[i - 1] * base1 % MOD1;
        base3p[i] = base3p[i - 1] * base3 % MOD2;
    }
    for (int i = 1; i <= n; i++)
    {
        base2p[i] = base2p[i - 1] * base2 % MOD1;
        base4p[i] = base4p[i - 1] * base4 % MOD2;
    }
    base1m = base1p[m], base2n = base2p[n], base3m = base3p[m], base4n = base4p[n];
    init(); // 预处理T矩阵，获得哈希矩阵S。
    init2();
    for (int i = 1; i <= k; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            for (int l = 1; l <= n; l++)
            {
                P[j][l] = nextChar(ptr);
            }
            nextChar(ptr); // 跳过换行符
        }
        query();
    }
    return 0;
}
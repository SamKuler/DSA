#include <iostream>
#include <cstdio>
#include <cstring>
#include <cstdlib>
using namespace std;

char *a, *b;
int n, m, k;
short f[501001][202];

int main()
{
    cin >> n >> m >> k;
    if (m - n > k)
    {
        cout << -1 << endl;
        return 0;
    }
    a = new char[n + 2];
    b = new char[m + 2];

    memset(f, 0x7f, sizeof(f));
    scanf("%s%s", a + 1, b + 1);

    for (int i = k; i <= (k << 1); i++)
    {
        f[0][i] = abs(i - k); // add cost
    }
    for (int i = 1; i <= n && i <= k; i++)
    {
        f[i][k - i] = i; // delete cost (j=0)
    }

    for (int i = 1; i <= n; i++)
    {
        int lb = max(1, i - k);
        int rb = min(m, i + k);
        for (int j = lb; j <= rb; j++)
        { // j is the position of b
            if (a[i] == b[j])
            { // when it is the same, we don't need to change
                // j - i + k is the distance between i and j and add k to make it positive
                f[i][j - i + k] = f[i - 1][j - i + k]; // relative distance is the same
            }
            else
            {
                if (j - i + k == 0) // if it is the first character, we can only delete to get the same
                    f[i][j - i + k] = min(f[i][j - i + k], short(f[i - 1][j - i + k + 1] + 1));
                else if (j - i == k) // if it is the last character, we can only add to get the same
                    f[i][j - i + k] = min(f[i][j - i + k], short(f[i][j - i + k - 1] + 1));
                else
                    f[i][j - i + k] = min(f[i][j - i + k], short(min(f[i - 1][j - i + k + 1], f[i][j - i + k - 1]) + 1));
            }
        }
    }
    if (f[n][m - n + k] > k)
        cout << -1 << endl;
    else
        cout << f[n][m - n + k] << endl;
    delete[] a;
    delete[] b;
    return 0;
}
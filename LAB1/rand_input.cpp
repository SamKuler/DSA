#include <cstdio>
#include <cstdlib>
#include <ctime>
int main()
{
    // randomly generate input data:
    // n between 1 and 2000,
    // m between 1 and 2000
    // matrix element between -100000 and 100000
    // q between 1 and 100000
    // x between 1 and n
    // y between 1 and m
    // a between 1 and n-x+1,
    // b between 1 and m-y+1
    FILE *f = fopen("size.csv", "a");
    FILE *rand_input = fopen("rand.in", "w");
    srand(time(0));
    int n = rand() % 100;
    int m = rand() % 100;
    fprintf(rand_input, "%d %d\n", n, m);
    // TODO: generate matrix, q, and queries.
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            fprintf(rand_input, "%d ", rand() % 200001 - 100000);
        }
        fprintf(rand_input, "\n");
    }
    int q = rand() % 100 + 1;
    fprintf(rand_input, "%d\n", q);
    for (int i = 1; i <= q; ++i)
    {
        int x = rand() % n + 1, y = rand() % m + 1;
        int a = rand() % (n - x + 1) + 1, b = rand() % (m - y + 1) + 1;
        fprintf(rand_input, "%d %d %d %d\n", x, y, a, b);
    }
    fprintf(f, "%d,%d,%d\n", n, m, q);
    fclose(f);
    fclose(rand_input);
    return 0;
}
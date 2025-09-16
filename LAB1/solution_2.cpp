#include <cstdio>
#include <chrono>

// int matrix[2000][2000];
// int rowsum[2000][2000];
int matrix[2001][2001];
int rowsum[2001][2001];

int main()
{
    FILE *f = fopen("s2time.csv", "a");
    FILE *rand_input = fopen("rand.in", "r");
    FILE *rand_output = fopen("2.out", "w");
    auto start = std::chrono::high_resolution_clock::now();
    int n, m, q;
    fscanf(rand_input, "%d%d", &n, &m);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            fscanf(rand_input, "%d", &matrix[i][j]);
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        rowsum[i][0] = 0;
        for (int j = 1; j <= m; ++j)
        {
            rowsum[i][j] = rowsum[i][j - 1] + matrix[i][j];
        }
    }
    fscanf(rand_input, "%d", &q);
    // int sum = 0;
    for (int i = 1; i <= q; ++i)
    {
        long long sum = 0;
        int x, y, a, b;
        fscanf(rand_input, "%d %d %d %d", &x, &y, &a, &b);
        for (int j = 0; j < a; ++j)
        {
            // sum += rowsum[x + j][y + b] - rowsum[x + j][y];
            sum += rowsum[x + j][y + b - 1] - rowsum[x + j][y - 1];
        }
        fprintf(rand_output, "%d\n", sum);
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    fprintf(f, "%f\n", elapsed.count());
    fclose(f);
    fclose(rand_input);
    fclose(rand_output);
    return 0;
}
#include <cstdio>
#include <chrono>

// int matrix[2000][2000];
int matrix[2001][2001];

int main()
{
    FILE *f = fopen("s1time.csv", "a");
    FILE *rand_input = fopen("rand.in", "r");
    FILE *rand_output = fopen("1.out", "w");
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
    fscanf(rand_input, "%d", &q);
    // int sum = 0;
    for (int i = 1; i <= q; ++i)
    {
        int x, y, a, b;
        long long sum = 0;
        fscanf(rand_input, "%d %d %d %d", &x, &y, &a, &b);
        for (int j = 0; j < a; ++j)
        {
            for (int k = 0; k < b; ++k)
            {
                sum += matrix[x + j][y + k];
            }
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
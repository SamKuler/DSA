#include <cstdio>
#include <chrono>

int matrix[2001][2001];
long long accsum[2001][2001];
int n, m, q, x, y, a, b;
long long sum, rowsum;

int main()
{
    FILE *f = fopen("s3time.csv", "a");
    FILE *rand_input = fopen("rand.in", "r");
    FILE *rand_output = fopen("3.out", "w");
    auto start = std::chrono::high_resolution_clock::now();
    fscanf(rand_input, "%d %d", &n, &m);
    for (int i = 1; i <= n; i++)
    {
        rowsum = 0;
        for (int j = 1; j <= m; j++)
        {
            fscanf(rand_input, "%d", &matrix[i][j]);
            accsum[i][j] = matrix[i][j] + accsum[i - 1][j] + rowsum;
            rowsum += matrix[i][j];
        }
    }
    fscanf(rand_input, "%d", &q);
    for (int i = 0; i < q; i++)
    {
        fscanf(rand_input, "%d %d %d %d", &x, &y, &a, &b);
        sum = accsum[x + a - 1][y + b - 1] - accsum[x - 1][y + b - 1] - accsum[x + a - 1][y - 1] + accsum[x - 1][y - 1];
        fprintf(rand_output, "%d\n", sum);
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    fprintf(f, "%f\n", elapsed.count());
    fclose(f);
    return 0;
}
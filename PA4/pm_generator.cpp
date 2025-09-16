#include <iostream>
#include <string>
#include <random>
#include <ctime>

using namespace std;

string generateString(int length)
{
    string characters = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    string result = "";
    for (int i = 0; i < length; i++)
    {
        result += characters[rand() % characters.length()];
    }
    return result;
}

int main()
{
    srand(time(0)); // 设置随机数种子
    freopen("pattern_matching.in", "w", stdout);

    int M = 2000; // 随机生成 M 的值
    int N = 1000; // 随机生成 N 的值
    int m = 10;   // 随机生成 m 的值
    int n = 10;   // 随机生成 n 的值
    int k = 100;  // 随机生成 k 的值

    cout << M << " " << N << " " << m << " " << n << " " << k << endl;

    // 生成矩阵 T
    for (int i = 0; i < M; i++)
    {
        cout << generateString(N) << endl;
    }

    // 生成 k 个目标矩阵 P
    for (int i = 0; i < k; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cout << generateString(n) << endl;
        }
    }

    return 0;
}
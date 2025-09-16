#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <algorithm>
#include <chrono>

using namespace std;

int main()
{
    system("g++ -std=c++14  generator.cpp -o generator");
    system("make clean");
    system("make");
    freopen("TimeRecord.txt", "w", stdout);
    const char *hash_str[2] = {"BKDR", "sum"};
    const char *collision_str[3] = {"linear", "biquadratic", "overflow"};
    const char *gn_cmd[3] = {"./generator -i ../dataset/poj.txt -o query.in -qn 2000 -in 3000 -shuffle",
                             "./generator -i ../dataset/poj.txt -o query.in -qn 200000 -in 200000 -shuffle",
                             "./generator -i ../dataset/poj.txt -o query.in -qn 200000 -in 200000 -instant"};
    for (int csn = 0; csn < 3; csn++)
    {
        system(gn_cmd[csn]);
        for (int i = 0; i < 2; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                cout << "Case " << csn + 1 << ": " << hash_str[i] << " " << collision_str[j] << endl;
                auto start = chrono::high_resolution_clock::now();
                int status = system(("timeout --kill-after=5s 200s ./main " + string(hash_str[i]) + " " + string(collision_str[j]) + " < query.in > query_res.out").c_str());
                auto end = chrono::high_resolution_clock::now();
                if (WIFEXITED(status) && WEXITSTATUS(status) == 124)
                    cout << "Time Limit Exceeded > 200s" << endl;
                else
                    cout << "Time: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << "ms" << endl;
            }
        }
    }
}
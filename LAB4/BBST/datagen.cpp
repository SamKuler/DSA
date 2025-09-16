#pragma GCC optimize(2)
#include <iostream>
#include <fstream>
#include <set>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <unordered_set>
#include <random>
using namespace std;
void print_usage()
{
    cout << "Usage: datagen [options] output_file\n";
    cout << "Options:\n";
    cout << "  -n N             Number of operations (default 1000000)\n";
    cout << "  -mode MODE       Data generation mode (default random)\n";
    cout << "                   Modes: random, sequential, repeating\n";
    cout << "  -range R         Range of keys (default 8500000)\n";
    cout << "  -seed S          Random seed (default device random)\n";
    cout << "  -prepeat P_R     Probability to repeat last accessed data (available in repeating mode, default 0.3)\n";
    cout << "  -rcount R_C      Maximum repeat count for repeat access (available in repeating mode, default 5)\n";
    cout << "  -ratio A:B:C     Ratio of A,B,C operations. (default 1:1:1)\n";
    cout << "Example:\n";
    cout << "  datagen -n 1000000 -mode random -ratio 1:1:1 data.txt\n";
}

int main(int argc, char *argv[])
{
    int n = 1000000;        // 生成条目数量
    string mode = "random"; // 模式
    int range = 8500000;    // 数据集访问
    double prepeat = 0.3;   // 局部访问概率
    int rcount = 5;         // 局部访问范围
    int seed = -1;          // 种子
    double pA = 0.334;
    double pB = 0.333;
    double pC = 0.333;
    string output_file;

    // Parse command-line arguments
    for (int i = 1; i < argc; ++i)
    {
        if (strcmp(argv[i], "-n") == 0)
        {
            n = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "-mode") == 0)
        {
            mode = argv[++i];
        }
        else if (strcmp(argv[i], "-range") == 0)
        {
            range = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "-seed") == 0)
        {
            seed = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "-prepeat") == 0)
        {
            prepeat = atof(argv[++i]);
        }
        else if (strcmp(argv[i], "-rcount") == 0)
        {
            rcount = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "-ratio") == 0)
        {
            sscanf(argv[++i], "%lf:%lf:%lf", &pA, &pB, &pC);
            double pT = pA + pB + pC;
            pA /= pT;
            pB /= pT;
            pC /= pT;
        }
        else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "-help") == 0)
        {
            print_usage();
            return 0;
        }
        else if (argv[i][0] == '-')
        {
            cerr << "Unknown option: " << argv[i] << "\n";
            print_usage();
            return 1;
        }
        else
        {
            output_file = argv[i];
        }
    }

    if (output_file.empty())
    {
        cerr << "Output file not specified.\n";
        print_usage();
        return 1;
    }

    ofstream ofs(output_file.c_str(), ios::out);
    if (!ofs.is_open())
    {
        cerr << "Failed to open output file " << output_file << "\n";
        return 1;
    }

    mt19937 gen; // Mersenne Twister 生成器，使用随机种子
    if (seed == -1)
    {
        random_device rd; // 随机设备（用于生成种子）
        gen.seed(rd());
    }
    else
    {
        gen.seed(seed);
    }
    uniform_int_distribution<> dis(0, range); // 均匀分布，范围 [0, range]
    uniform_real_distribution<> p(0, 1);

    unordered_set<int> current_keys; // 去重
    vector<int> key_pool_vec;

    ofs << n << "\n";

    if (mode == "random")
    {
        key_pool_vec.reserve(n);
        int miss_cnt[3] = {0}; // 因为树空而导致的其他操作减少的次数，用于恢复比例。
        for (int i = 0; i < n; i++)
        {
            double prob = p(gen); // A:B:C=pA:pB:pC
            int op_type = 0;
            if (prob <= pA)
                op_type = 0;
            else if (prob <= pA + pC)
                op_type = 2;
            else if (op_type <= pA + pB + pC)
                op_type = 1;
            if (current_keys.empty())
            {
                if (op_type) // 本该是删除或者查询操作，但是因为树空只能插入。此时记录因此导致的对应操作数减小的数量。
                {
                    miss_cnt[op_type]++;
                }
                op_type = 0; // 树空必然要插入
            }
            else if (op_type == 0 && (miss_cnt[1] || miss_cnt[2])) // 在下一次插入时弥补因树空导致的多的插入操作
            {
                prob = p(gen, uniform_real_distribution<>::param_type(0, pB + pC)); // 重新生成概率
                if (prob <= pB)
                {
                    if (miss_cnt[1])
                        op_type = 1, miss_cnt[1]--;
                    else
                        op_type = 2, miss_cnt[2]--;
                }
                else
                {
                    if (miss_cnt[2])
                        op_type = 2, miss_cnt[2]--;
                    else
                        op_type = 1, miss_cnt[1]--;
                }
            }

            if (op_type == 0)
            { // Insert
                int x;
                do
                {
                    x = dis(gen, uniform_int_distribution<>::param_type(0, range));
                } while (current_keys.find(x) != current_keys.end());
                current_keys.insert(x);
                key_pool_vec.push_back(x);
                ofs << "A " << x << "\n";
            }
            else if (op_type == 1)
            { // Delete
                // 从现有key中随机选取
                int idx = dis(gen, uniform_int_distribution<>::param_type(0, key_pool_vec.size() - 1));
                int x = key_pool_vec[idx];
                // 移除选择的key
                current_keys.erase(x);
                swap(key_pool_vec[idx], key_pool_vec.back());
                key_pool_vec.pop_back();
                ofs << "B " << x << "\n";
            }
            else
            { // Find
                int x = dis(gen, uniform_int_distribution<>::param_type(0, range));
                ofs << "C " << x << "\n";
            }
        }
    }
    else if (mode == "sequential") // zigzag pattern
    {
        int partA = n * pA, partB = n * pB;
        int partC = n - partA - partB;
        if (range < partA)
        {
            cerr << "Range must be greater than n/3.\n";
            return 1;
        }
        if (partB > partA)
        {
            cerr << "Delete operation must be no more than Insert operation.\n";
            return 1;
        }
        int st = dis(gen, uniform_int_distribution<>::param_type(0, range - partA));
        int x = st;
        for (int i = 0; i < partA; i++)
        {
            ofs << "A " << x << "\n";
            x++;
            if (x > range)
                x = 1;
        }
        x = st;
        for (int i = 0; i < partC; i++)
        {
            ofs << "C " << x << "\n";
            x++;
            if (x > range)
                x = 1;
        }
        x = st;
        for (int i = 0; i < partB; i++)
        {
            ofs << "B " << x << "\n";
            x++;
            if (x > range)
                x = 1;
        }
    }
    else if (mode == "repeating")
    {
        // Accessing repeating nodes
        int last_key = -1;
        int repeats = 0;
        int miss_cnt[3] = {0}; // 因为树空而导致的其他操作减少的次数，用于恢复比例。
        for (int i = 0; i < n; i++)
        {
            double prob = p(gen); // A:B:C=pA:pB:pC
            int op_type = 0;
            if (prob <= pA)
                op_type = 0;
            else if (prob <= pA + pC)
                op_type = 2;
            else if (op_type <= pA + pB + pC)
                op_type = 1;
            if (current_keys.empty())
            {
                if (op_type) // 本该是删除或者查询操作，但是因为树空只能插入。此时记录因此导致的对应操作数减小的数量。
                {
                    miss_cnt[op_type]++;
                }
                op_type = 0; // 树空必然要插入
            }
            else if (op_type == 0 && (miss_cnt[1] || miss_cnt[2])) // 在下一次插入时弥补因树空导致的多的插入操作
            {
                prob = p(gen, uniform_real_distribution<>::param_type(0, pB + pC)); // 重新生成概率
                if (prob <= pB)
                {
                    if (miss_cnt[1])
                        op_type = 1, miss_cnt[1]--;
                    else
                        op_type = 2, miss_cnt[2]--;
                }
                else
                {
                    if (miss_cnt[2])
                        op_type = 2, miss_cnt[2]--;
                    else
                        op_type = 1, miss_cnt[1]--;
                }
            }

            bool isRepeat = false;
            if (p(gen) <= prepeat)
                isRepeat = true;
            int x;
            if (op_type == 0)
            { // Insert
                do
                {
                    x = dis(gen, uniform_int_distribution<>::param_type(0, range));
                } while (current_keys.count(x));
                current_keys.insert(x);
                key_pool_vec.push_back(x);
                last_key = x;
                repeats = 0;
                ofs << "A " << x << "\n";
            }
            else if (op_type == 1)
            {
                if (isRepeat && last_key != -1 && current_keys.count(last_key) && repeats < rcount)
                {
                    x = last_key;
                    repeats = 0;
                    last_key = -1;
                    current_keys.erase(x);
                    key_pool_vec.erase(find(key_pool_vec.begin(), key_pool_vec.end(), x));
                }
                else
                {
                    int idx = dis(gen, uniform_int_distribution<>::param_type(0, key_pool_vec.size() - 1));
                    x = key_pool_vec[idx];
                    if (last_key == x)
                        last_key = -1, repeats = 0;
                    current_keys.erase(x);
                    swap(key_pool_vec[idx], key_pool_vec.back());
                    key_pool_vec.pop_back();
                }
                ofs << "B " << x << "\n";
            }
            else
            {
                if (isRepeat && last_key != -1 && repeats < rcount)
                {
                    x = last_key;
                    repeats++;
                }
                else
                {
                    x = dis(gen, uniform_int_distribution<>::param_type(0, range));
                    last_key = x;
                    repeats = 0;
                }
                ofs << "C " << x << "\n";
            }
        }
    }
    ofs.close();
    return 0;
}
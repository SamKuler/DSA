#include <iostream>
#include <chrono>
#include <fstream>
#include <cstring>
#include <vector>
#include <tuple>

using namespace std;

int main()
{
    cout << "Initializing...\n";
    fflush(stdout);
    system("g++ -Wall main.cpp -o main");
    system("g++ -Wall datagen.cpp -o datagen");
    system("mkdir -p datasets");
    cout << "Initialization complete.\n";
    fflush(stdout);
    vector<int> n = {10000,
                     100000,
                     1000000};
    vector<string> modes = {"random",
                            "sequential",
                            "repeating"};
    vector<string> tree_types = {"-avl",
                                 "-splay",
                                 "-rb"};
    vector<double> prepeat = {0.2, 0.5, 0.8};
    vector<tuple<int, int, int>> ratios = {{1, 1, 1}, {2, 1, 7}, {5, 4, 1}, {7, 1, 2}};
    int cnt = 0;
    ofstream ofs("results.csv", ios::out);
    ofs << "Test No.,N,MODE,PREPEAT,RATIO(A:B:C),Tree Type,Time 1,Time 2,Time 3,Average Time\n";
    int rep = 3;
    for (size_t i = 0; i < n.size(); i++) // n
    {
        for (size_t j = 0; j < modes.size(); j++) // modes
        {
            for (size_t k = 0; k < ratios.size(); k++)
            {
                if (modes[j] == "repeating")
                {
                    for (size_t l = 0; l < prepeat.size(); l++)
                    {
                        char cmd[1024], filename[256];
                        sprintf(filename, "./datasets/test_%d_%s_%lf_%d:%d:%d.in", n[i], modes[j].c_str(), prepeat[l], get<0>(ratios[k]), get<1>(ratios[k]), get<2>(ratios[k]));
                        sprintf(cmd, "./datagen -n %d -mode %s -prepeat %lf -ratio %d:%d:%d %s", n[i], modes[j].c_str(), prepeat[l], get<0>(ratios[k]), get<1>(ratios[k]), get<2>(ratios[k]), filename);
                        system(cmd);
                        for (size_t w = 0; w < tree_types.size(); w++) // tree type
                        {
                            sprintf(cmd, "./main %s < %s > test.tmp", tree_types[w].c_str(), filename);
                            ofs << ++cnt << "," << n[i] << "," << modes[j] << "," << prepeat[l] << ","
                                << get<0>(ratios[k]) << ":" << get<1>(ratios[k]) << ":" << get<2>(ratios[k]) << ","
                                << tree_types[w];
                            cout << "Test #" << cnt << " begin.\n";
                            fflush(stdout);
                            long long time = 0, totoal_time = 0;
                            for (int r = 0; r < rep; r++)
                            {
                                chrono::steady_clock::time_point t1 = chrono::steady_clock::now();
                                system(cmd);
                                chrono::steady_clock::time_point t2 = chrono::steady_clock::now();
                                time = chrono::duration_cast<chrono::milliseconds>(t2 - t1).count();
                                ofs << "," << time;
                                totoal_time += time;
                            }
                            ofs << "," << totoal_time * 1.0 / rep << endl;
                            cout << "Test #" << cnt << " end.\n";
                            fflush(stdout);
                        }
                    }
                }
                else
                {
                    char cmd[1024], filename[256];
                    sprintf(filename, "./datasets/test_%d_%s_%d:%d:%d.in", n[i], modes[j].c_str(), get<0>(ratios[k]), get<1>(ratios[k]), get<2>(ratios[k]));
                    sprintf(cmd, "./datagen -n %d -mode %s -ratio %d:%d:%d %s", n[i], modes[j].c_str(), get<0>(ratios[k]), get<1>(ratios[k]), get<2>(ratios[k]), filename);
                    system(cmd);
                    for (size_t w = 0; w < tree_types.size(); w++) // tree type
                    {
                        sprintf(cmd, "./main %s < %s > test.tmp", tree_types[w].c_str(), filename);
                        ofs << ++cnt << "," << n[i] << "," << modes[j] << "," << "N/A" << ","
                            << get<0>(ratios[k]) << ":" << get<1>(ratios[k]) << ":" << get<2>(ratios[k]) << ","
                            << tree_types[w];
                        cout << "Test #" << cnt << " begin.\n";
                        fflush(stdout);
                        long long time = 0, total_time = 0;
                        for (int r = 0; r < rep; r++)
                        {
                            chrono::steady_clock::time_point t1 = chrono::steady_clock::now();
                            system(cmd);
                            chrono::steady_clock::time_point t2 = chrono::steady_clock::now();
                            time = chrono::duration_cast<chrono::milliseconds>(t2 - t1).count();
                            ofs << "," << time;
                            total_time += time;
                        }
                        ofs << "," << total_time * 1.0 / rep << endl;
                        cout << "Test #" << cnt << " end.\n";
                        fflush(stdout);
                    }
                }
            }
        }
    }
    ofs.close();
    system("rm -f test.tmp");
    return 0;
}

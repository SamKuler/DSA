#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <algorithm>
#include <vector>
#include <fstream>
#include <map>

using namespace std;

ifstream fin;
ofstream fout;
int query_num = 0;
int insert_num = 0;
bool enabled_shuffle = false;
bool enabled_instant = false;

struct entry
{
    int id;
    string id_name;
    int rank;
    int cnt;
    entry(int id, string id_name, int rank, int cnt) : id(id), id_name(id_name), rank(rank), cnt(cnt) {}
};
vector<entry> data_list;
vector<entry> query_list;
vector<entry> insert_list;
vector<entry> output_list;
char BITMAP[1 << 20]; // 1MB, and we can store 8*1024*1024 bits, which is enough for 7e5 entries
void set_bitmap(int id)
{
    BITMAP[id >> 3] |= (1 << (id & 7));
}
bool get_bitmap(int id)
{
    return BITMAP[id >> 3] & (1 << (id & 7));
}

int main(int argc, char *argv[])
{
    srand(time(NULL));
    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "-h") == 0)
        {
            cout << "Usage: data generator" << endl
                 << "-i <input file>" << endl
                 << "-o <output file>" << endl
                 << "-qn <number of query. default is half the input file size>" << endl
                 << "-in <number of insert. default is half the input file size>" << endl
                 << "-shuffle [random shuffle queries, not compatible with -instant]" << endl
                 << "-instant [instant query after inserts, without this option, inserts are before queries]" << endl
                 << "-h [print this help message]" << endl;
            return 0;
        }
        else if (strcmp(argv[i], "-i") == 0)
        {
            fin.open(argv[i + 1]);
            if (!fin.is_open())
            {
                cout << "Error: cannot open file " << argv[i + 1] << endl;
                return 0;
            }
            i++;
        }
        else if (strcmp(argv[i], "-o") == 0)
        {
            fout.open(argv[i + 1]);
            if (!fout.is_open())
            {
                cout << "Error: cannot open file " << argv[i + 1] << endl;
                return 0;
            }
            i++;
        }
        else if (strcmp(argv[i], "-qn") == 0)
        {
            sscanf(argv[i + 1], "%d", &query_num);
            if (query_num < 0)
            {
                cout << "Error: invalid query number" << endl;
                return 0;
            }
            i++;
        }
        else if (strcmp(argv[i], "-in") == 0)
        {
            sscanf(argv[i + 1], "%d", &insert_num);
            if (insert_num < 0)
            {
                cout << "Error: invalid insert number" << endl;
                return 0;
            }
            i++;
        }
        else if (strcmp(argv[i], "-shuffle") == 0)
        {
            enabled_shuffle = true;
        }
        else if (strcmp(argv[i], "-instant") == 0)
        {
            enabled_instant = true;
        }
    }
    if (!fin.is_open())
    {
        cout << "Error: input file not specified" << endl;
        return 0;
    }
    if (!fout.is_open())
    {
        cout << "Error: output file not specified" << endl;
        return 0;
    }
    data_list.reserve(5e5 + 5);
    while (fin.peek() != EOF)
    {
        string id_name;
        int rank, cnt, id;
        fin >> id >> id_name >> rank >> cnt;
        data_list.push_back(entry(id, id_name, rank, cnt));
    }
    if (insert_num == 0)
    {
        insert_num = data_list.size() / 2;
    }
    if (query_num == 0)
    {
        query_num = data_list.size() / 2;
    }
    while (insert_num > 0)
    {
        int idx = rand() % data_list.size();
        if (get_bitmap(idx))
        {
            continue;
        }
        insert_list.push_back(data_list[idx]);
        set_bitmap(idx);
        insert_num--;
    }
    int idx = 0;
    while (query_num > 0)
    {
        if(idx >= insert_list.size())
        {
            int idc = rand() % data_list.size();
            if (get_bitmap(idc))
            {
                continue;
            }
            query_list.push_back(data_list[idc]);
            query_num--;
        }
        else
        {
            query_list.push_back(insert_list[idx++]);
            query_num--;
        }
    }
    if (enabled_instant)
    {
        int query_idx = 0, insert_idx = 0;
        while (query_idx < query_list.size() && insert_idx < insert_list.size())
        {
            fout << "0 " << insert_list[insert_idx].id_name << " " << insert_list[insert_idx].cnt << endl;
            insert_idx++;
            fout << "1 " << query_list[query_idx].id_name << endl;
            query_idx++;
        }
        while (insert_idx < insert_list.size())
        {
            fout << "0 " << insert_list[insert_idx].id_name << " " << insert_list[insert_idx].cnt << endl;
            insert_idx++;
        }
        while (query_idx < query_list.size())
        {
            fout << "1 " << query_list[query_idx].id_name << endl;
            query_idx++;
        }
    }
    else if (enabled_shuffle)
    {
        random_shuffle(query_list.begin(), query_list.end());
        for (int i = 0; i < insert_list.size(); i++)
        {
            fout << "0 " << insert_list[i].id_name << " " << insert_list[i].cnt << endl;
        }
        for (int i = 0; i < query_list.size(); i++)
        {
            fout << "1 " << query_list[i].id_name << endl;
        }
    }
    else
    {
        for (int i = 0; i < insert_list.size(); i++)
        {
            fout << "0 " << insert_list[i].id_name << " " << insert_list[i].cnt << endl;
        }
        for (int i = 0; i < query_list.size(); i++)
        {
            fout << "1 " << query_list[i].id_name << endl;
        }
    }
    fout << "2" << endl;
    fin.close();
    fout.close();
    return 0;
}
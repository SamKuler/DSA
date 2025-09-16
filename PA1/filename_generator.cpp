#include <fstream>
#include <cstdlib>
using namespace std;

int main()
{
    ofstream fout("filename.in");
    srand(time(0));
    int n = 501000, m = 501000, k = 100;
    fout << n << " " << m << " " << k << endl;
    for (int i = 0; i < n; i++)
    {
        fout << char(rand() % (126 - 33 + 1) + 33);
    }
    fout << endl;
    for (int i = 0; i < m; i++)
    {
        fout << char(rand() % (126 - 33 + 1) + 33);
    }
    fout << endl;
    fout.close();
    return 0;
}
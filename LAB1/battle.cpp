#include <cstdio>
#include <cstdlib>
int main()
{
    system("g++ rand_input.cpp -o rand_input");
    system("g++ solution_1.cpp -o solution_1");
    system("g++ solution_2.cpp -o solution_2");
    system("g++ solution_3.cpp -o solution_3");
    int n = 0;
    while (n++ < 40)
    {
        system("rand_input");
        system("solution_1");
        system("solution_2");
        system("solution_3");
        if (system("cmd /c fc 1.out 2.out") || system("cmd /c fc 2.out 3.out"))
        {
            printf("WA\n");
            break;
        }
        else
        {
            printf("AC\n");
        }
    }
    return 0;
}
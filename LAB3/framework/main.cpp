#include <cstdio>
#include "hashtable.h"

int main(int argc, char* argv[]){
    hashing_strategy* my_hashing;
    collision_strategy* my_collision;
    if (argc < 2)
    {
        my_hashing = new BKDR_hashing();
        my_collision = new biquadratic_probe();
    }
    else
    {
        for (int i = 1; i < argc; i++)
        {
            if (strcmp(argv[i], "BKDR") == 0)
            {
                my_hashing = new BKDR_hashing();
            }
            else if (strcmp(argv[i], "sum") == 0)
            {
                my_hashing = new sum_hashing();
            }
            else if (strcmp(argv[i], "linear") == 0)
            {
                my_collision = new linear_probe();
            }
            else if (strcmp(argv[i], "biquadratic") == 0)
            {
                my_collision = new biquadratic_probe();
            }
            else if (strcmp(argv[i], "overflow") == 0)
            {
                my_collision = new overflow_strategy();
            }
        }
    }
    if (my_hashing == NULL || my_collision == NULL)
    {
        printf("Error: hashing or collision strategy not specified\n");
        return 0;
    }
    int type;
    char buffer[1000];int data;
    hashtable table(TABLE_SIZE,my_hashing,my_collision);
    while(true){
        scanf("%d", &type);
        if(type == 0){
            scanf("%s", buffer);scanf("%d",&data);
            table.insert(hash_entry(buffer, data));
        }else if(type == 1){
            scanf("%s",buffer);
            printf("%d\n", table.query(buffer));
        }else break;
    }
    return 0;
}
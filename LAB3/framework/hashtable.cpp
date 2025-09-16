#include "hashtable.h"
int naive_hashing::operator()(char* str, int N){
    if(str == NULL) return 0;
    else return (str[0]+N)%N;
}

int linear_probe::operator()(hash_entry* Table, int table_size, int last_choice){
    return (last_choice + 1) % table_size;
}
void linear_probe::init(){
    return;// do nothing
}

/*
Implementatios of other hasing and collision strategies.
*/

/*
Hashing
*/

int BKDR_hashing::operator()(char* str, int N){
    if(str == NULL) return 0;
    int hash = 0;
    for(int i=0; str[i]!='\0'; i++){
        hash = (hash*31LL + str[i])%N;
    }
    return hash;
}

int sum_hashing::operator()(char* str, int N){
    if(str == NULL) return 0;
    int hash = 0;
    for(int i=0; str[i]!='\0'; i++){
        hash = (hash + str[i])%N;
    }
    return hash;
}

void biquadratic_probe::init(){
    radius = 0;
    direction = 1;// 1 for right,0 for left
    return;
}

int biquadratic_probe::operator()(hash_entry* Table, int table_size, int last_choice){
    if(direction)//right
    {
        radius++;
        int offset = 1ll*(radius-1)*(radius-1)%table_size+1ll*radius*radius%table_size;
        offset%=table_size;
        direction = 0;
        return (last_choice+offset)%table_size;
    }
    else{//left
        int offset = 2ll*radius*radius%table_size;
        direction = 1;
        return (last_choice-offset+table_size)%table_size;
    }
}

void overflow_strategy::init(){
    offset = 0;
    return;
}

int overflow_strategy::operator()(hash_entry* Table, int table_size, int last_choice){
    return OVERFLOW_IDX+offset++;
}

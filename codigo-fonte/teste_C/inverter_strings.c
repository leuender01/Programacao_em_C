#include <stdio.h>
#include <string.h>

void swap(char *ptr1, char *ptr2){
        char troca = *ptr1;
        *ptr1 = *ptr2;
        *ptr2 = troca;
}

void  inverter_string(char *string)
{
    int size = strlen(string);
    char *ptrInit = &string[0];
    char *ptrFinal = &string[size - 1];
    for(int i = 0; i < size / 2; i++){
        swap(ptrInit, ptrFinal);
        ptrInit++;
        ptrFinal--;
    }
}
int main(int argc, char *argv[])
{
    if(argc > 2 || argc < 2) return  -1;
    printf("%s\n", argv[1]);
    inverter_string(argv[1]);
    printf("%s\n", argv[1]);
    return 0;
}



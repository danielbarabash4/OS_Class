#include <stdio.h>
#include <ctype.h>
#include <string.h>

int digit_len(const char* str);
int digcmp(const char *str1,const char *str2);

int main(int argc, char *argv[]){

    if(argc != 3){
        printf("error\n");
        return -1;
    }

    return digcmp(argv[1],argv[2]);
}

int digit_len(const char* str){

    int res = 0;

    for(int i = 0; str[i] != '\0'; i++){
        if(str[i] >= '0' && str[i] <='9'){
            res++;
        }
    }

    return res;
}

int digcmp(const char *str1,const char *str2){

    if(digit_len(str1) > digit_len(str2)){
        return 1;
    }
    if(digit_len(str1) < digit_len(str2)){
        return 2;
    }

    return 0;
}
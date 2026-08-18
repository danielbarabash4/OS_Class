#include <stdio.h>
#include <string.h>

int lencmp(char *str1,char *str2);

int main(int argc,char *argv[]){
    
    if(argc != 3){
        printf("error\n");
        return -1;
    }

    return lencmp(argv[1],argv[2]);
}

int lencmp(char *str1,char *str2){

    if(strlen(str1) < strlen(str2)){
        return 1;
    }
    if(strlen(str1) > strlen(str2)){
        return 2;
    }
    
    return 0;
}
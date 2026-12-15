#include<stdio.h>
#include<string.h>
#include<stdlib.h>

int convert_age(char* c){
    char tmp[8];
    strcpy(tmp , c);
    int age = atoi(tmp);

    return age;
}



int main(){
    char name[20];
    char city[20];
    char tmp [20];
    printf("Whats your name : ");
    scanf("%20s" , name);
    printf("Welcome : ");
    printf(name);
    printf("\nCity : ");
    scanf("%20s" , city);
    printf("\nFrom : %s\n" , city);
    printf("Whats your age : ");
    scanf("%20s" , tmp);
    int age = convert_age(tmp);
    char desc[50];
    printf("Tell me something interestign about you : ");
    scanf("%50s" , desc);
    puts(desc);
    
    return 0;
}

void __attribute__((constructor)) 
init(){
    setbuf(stdout , NULL);
    setbuf(stdin , NULL);
}
// fmstr -> binary base & libc base -> pivot stack to got -> overwrite puts to system  
// compile : gcc chall.c -o chall
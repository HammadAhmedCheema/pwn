#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
int main(){
    
    char *name=malloc(50);
    char about[256];
    printf("What is your name : ");
    scanf("%50s" , name);
    printf("Welcome : ");
    printf(name);
    printf("\nTell me something interesting about you : ");
    scanf("%256s" ,about );
    printf("About : ");
    printf(about);
    printf("\nProcessing your info ..");
    free(name);
    sleep(1);
    printf("\n\nI've processed everything. I regret doing it.(-.-)\n");
    name=NULL;
}

void __attribute__((constructor)) init(){
    setbuf(stdout , NULL);
    setbuf(stdin , NULL);
}

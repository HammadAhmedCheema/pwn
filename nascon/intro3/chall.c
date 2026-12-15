#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

char padding[100];

struct __attribute__ ((packed)) player {
  char name[20];
  char city[20];
  int age;
  char *desc;
  int pad;
};


void init(){
    setbuf(stdout , NULL);
    setbuf(stdin , NULL);
    setbuf(stderr , NULL);

}

void get_int(const char *msg, void *pval) {
  printf("%s", msg);
  if (scanf("%ld%*c", (long*)pval) != 1)
    exit(1);
}

void get_str(const char *msg, char *pbuf , size_t s) {
    size_t n=s;
    printf("%s", msg);
    char format[10];
    sprintf(format , "%%%ds" , n-1);
    scanf(format , pbuf);
    *(pbuf + strcspn(pbuf, "\n")) = '\0';
}

int main() {
  struct player p={0};
  init(p.pad);
  printf("I will ask this just one last time , promise :)\n");
  get_str("Name : " , p.name , 20);
  get_str("City : " , p.city , 20);

  get_int("Age : ", &p.age);
  if (p.age < 0) {
    puts("[-] Invalid age");
    exit(1);
  }
  get_str("About : ", p.desc , 100);
  printf("+====================+\n"
         "| Name : %s\n"
         "| City : %s\n"
         "| Age  : %d\n"
         "| About: %s\n"
         "+=====================+\n",
         p.name, p.city, p.age , p.desc);

  free(p.desc);
  exit(0);
}



// gcc chall.c -no-pie -w -fstack-protector-all
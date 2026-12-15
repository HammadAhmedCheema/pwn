#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>

__uint32_t a=1;
__uint32_t b;
__uint32_t c;
__uint32_t d;
__uint32_t e;
__uint32_t f;
__uint32_t g;
int aura;

void init_(){
    int fd;
    int bytes_read;
    __uint32_t seed;
    __uint32_t rand_Val;
    fd = open("/dev/urandom" , O_RDONLY);
    if(fd<0)puts("Contact Admin , no urandom\n");
    bytes_read=read(fd ,&seed , 4);
    if(bytes_read<=0) puts("Contact Admin , bytes read error \n");

    close(fd);

    srand(seed);

    rand_Val=rand();
    a= rand_Val * -0x434353 + (0xcafebabe << 0xdeadbeef);
    rand_Val=rand();
    b= rand_Val * -0x434353 + (0xcafebabe << 0xdeadbeef);
    rand_Val=rand();
    c= rand_Val * -0x434353 + (0xcafebabe << 0xdeadbeef);
    rand_Val=rand();
    d= rand_Val * -0x434353 + (0xcafebabe << 0xdeadbeef);
    rand_Val=rand();
    e= rand_Val * -0x434353 + (0xcafebabe << 0xdeadbeef);
    rand_Val=rand();
    f= rand_Val * -0x434353 + (0xcafebabe << 0xdeadbeef);
    rand_Val=rand();
    g= rand_Val * -0x434353 + (0xcafebabe << 0xdeadbeef);

    aura=a+b+c+d+e+f+g;
    return ;

}

void A() {
    printf("no way you got that... did you peek at the stack or somethin'?\n");
    printf("~Aura = +%u\n", a);
    return ;
}

void B() {
    printf("bro's guessing like he's got debugger privileges. sus.\n");
    printf("~Aura = +%u\n", b);
}

void C() {
    printf("you're either psychic or you just leaked my seed... and i respect that.\n");
    printf("~Aura = +%u\n", c);
}

void D() {
    printf("hold up—you're not brute-forcing this, are you? 'cause that'd take like... forever.\n");
    printf("~Aura = +%u\n", d);
}

void E() {
    printf("at this point you're just reading my mind. or my memory. same diff.\n");
    printf("~Aura = +%u\n", e);
}

void F() {
    printf("you're not playing the game... you're playing *me*. and honestly? kinda hot.\n");
    printf("~Aura = +%u\n", f);
}

void G() {
    printf("alright fine. you win. here's your flag—go flex on the devs or whatever.\n");
    printf("~Aura = +%u\n", g);
}

void hint(){
    printf("Yo. guess all seven numbers right and you get mad aura points.\n");
    printf("spoiler: the odds are not in your favor… unless you cheat.\n");
}

void menu(){
    __uint32_t val;
    int x;
    printf("Enter any number you know : \n0.Fine I'm a looser...\n1.a\n2.b\n3.c\n4.d\n5.e\n6.f\n7.g\n");
    while(val!=0){
        printf(">> ");
        scanf("%u" , &val);
        if(val == a){
            A();
        
        }else if (val == c){
            C();
        
        }else if (val == d){
            D();
        
        }else if (val == e){
            E();
        
        }else if (val == f){
            F();
        
        }else if (val == g){
            G();
        
        }else if(val>0){
            printf("bruh, that's not even an option. touch grass and try again.\n");
        }
    }
    
    char buf[100];
    printf("\nHow much Aura you got : ");
    read(0 , buf , 300);
    x=atoi(buf);

    
    if(x == aura){
        int fd = open("/app/flag.txt", O_RDONLY);
        if(x != aura){
            printf("You really thought it was that easy (o_o)\n");
            exit(999);
        }
        if(fd <0 ) puts("\nContact Admin\n");
        int bytes_read = read(fd , buf , 100);
        buf[bytes_read]='\0';
        puts(buf);
        close(fd);
        exit(0);
    }else{
        printf("\neven a segfault got more aura than you :(\n");
    }

}


int main(){
    setvbuf(stdout , NULL , _IONBF , 0);
    setvbuf(stderr , NULL , _IONBF , 0);
    alarm(60);
    hint();
    init_();
    menu();

}
// shangrila_exact.c
// Faithful recreation of applestore's vulnerable behavior (Shangri-La themed strings).
// Preserve exact buffer sizes, calls and vulnerable primitives.
// WARNING: intentionally vulnerable. Only run in an isolated VM/lab.

#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

/* exact item layout used in original */
typedef struct item {
    char *name;          /* offset 0 */
    int   price;         /* offset 4 */
    struct item *next;   /* offset 8 */
    struct item *prev;   /* offset 12 */
} item;

/* global sentinel head (BSS area) */
item head;

/* forward declarations matching original names */
void banner(void);
void menu(void);
void handler(void);
void my_read(void *buf, size_t size);
void list(void);
void add(void);
item *create(const char *name, int price);
void insert(item *it);
void delete(void);
int cart(void);
void checkout(void);
void timeout_handler(int sig);

/* small safety timer to avoid long-hanging interactive sessions */
void timeout_handler(int sig) {
    (void)sig;
    _exit(0);
}

/* banner: restored pretty Shangri-La UI */
void banner(void) {
    printf("\n\033[1;35m");
    printf("  ╔══════════════════════════════════════════╗\n");
    printf("  ║        \033[1;36mS L F  —  D U N G E O N   I \033[1;35m      ║\n");
    printf("  ║     \033[0;37mPrepare your bag for the next run   \033[1;35m ║\n");
    printf("  ╚══════════════════════════════════════════╝\n");
    printf("\033[0m\n");
}


/* UI menu: keep Shangri-La strings but menu layout identical to original */
void menu(void) {
    puts("\033[1;33m=== Shifu's HuT ===\033[0m");
    printf("%d: List\n", 1);
    printf("%d: Add to BackPack\n", 2);
    printf("%d: Remove from BackPack\n", 3);
    printf("%d: List BackPack\n", 4);
    printf("%d: Checkout\n", 5);
    printf("%d: Exit\n", 6);
    return;
}

/* handler: read 0x15 and call functions via switch (exact semantics) */
void handler(void) {
    int choice;
    char buf[22];

    while (1) {
        printf("> ");
        fflush(stdout);
        my_read(buf, 0x15);            /* exactly as original: read size passed */
        choice = atoi(buf);
        switch (choice) {
        default:
            puts("OOP's seem you lost conciousness. Try again!");
            break;
        case 1:
            list();
            break;
        case 2:
            add();
            break;
        case 3:
            delete();
            break;
        case 4:
            cart();
            break;
        case 5:
            checkout();
            break;
        case 6:
            puts("\033[1;32mThank You for Your Purchase!\033[0m");
            return;
        }
    }
    return;
}

/* my_read: wrapper around read(); writes NUL at bytes_read (same as decompiled) */
void my_read(void *buf, size_t size) {
    ssize_t r = read(0, buf, size);
    if (r == -1) {
        puts("Input Error.");
    } else {
        ((unsigned char *)buf)[r] = 0;
    }
}

/* list: identical semantic (printing the catalog) */
void list(void) {
    puts("\033[1;35m====== Vault ======\033[0m");
    printf("%d: Healing Flask - $%d\n", 1, 50);
    printf("%d: Arcblade - $%d\n",    2, 250);
    printf("%d: Sky Talisman - $%d\n",3, 499);
    printf("%d: Pocket Golem - $%d\n",4, 199);
    printf("%d: Starseed Orb - $%d\n",5, 399);
    return;
}

/* add: reads 0x15 into local buffer and switches on atoi */
void add(void) {
    int choice;
    char c[22];
    item *it;

    printf("Relic Number> ");
    fflush(stdout);
    my_read(c, 0x15);
    choice = atoi(c);

    switch (choice) {
    default:
        puts("Stop doing that. Idiot!");
        return;
    case 1:
        it = create("Healing Flask", 50);
        break;
    case 2:
        it = create("Arcblade", 250);
        break;
    case 3:
        it = create("Sky Talisman", 499);
        break;
    case 4:
        it = create("Pocket Golem", 199);
        break;
    case 5:
        it = create("Starseed Orb", 399);
        break;
    }
    insert(it);
    printf("You've put *%s* in your pack.\n", it->name);
    puts("Brilliant! That's an amazing idea.");
    return;
}

/* create: malloc(16), price = price, asprintf(&name, "%s", name) (identical behavior) */
item *create(const char *name, int price) {
    item *it = (item *)malloc(16);
    if (!it) {
        puts("malloc failed");
        exit(1);
    }
    it->price = price;
    asprintf(&it->name, "%s", name); /* as in original: allocates string and stores pointer */
    it->next = NULL;
    it->prev = NULL;
    return it;
}

/* insert: walk until temp->next == NULL, then append (tail insert) */
void insert(item *it) {
    item *temp;
    for (temp = &head; temp->next != NULL; temp = temp->next) {
        /* iterate to end */
    }
    temp->next = it;
    it->prev = temp;
    return;
}

/* delete: vulnerable unlink using local buf and atoi conversion (same offsets) */
void delete(void) {
    char buf[22];
    int item_num;
    int i;
    item *to_del;
    item *fd;
    item *bk;

    i = 1;
    to_del = (item *)head.next;
    printf("\033[1;3mItem Number> \033[0m");
    fflush(stdout);
    my_read(buf, 21);           /* EXACT: read 21 bytes then NUL */
    item_num = atoi(buf);

    while (1) {
        if (to_del == NULL) {
            return;
        }
        if (i == item_num) {
            fd = (item *)to_del->next;
            bk = (item *)to_del->prev;
            if (bk != NULL) {
                bk->next = (item *)fd;   /* vulnerable write #1 */
            }
            if (fd != NULL) {
                fd->prev = (item *)bk;   /* vulnerable write #2 */
            }
            printf("Remove %d:%s from your pack.\n", i, to_del->name);
            return;
        }
        i++;
        to_del = (item *)to_del->next;
    }
    return;
}

/* cart: prompts, reads 21 bytes, if 'y' prints list and returns total (same behavior) */
int cart(void) {
    int i;
    int total;
    item *it;
    char yn[22];

    i = 1;
    total = 0;
    printf("Can i peek into your bag =;=.. ok? (y/n) > ");
    fflush(stdout);
    my_read(yn, 21);
    if (yn[0] == 'y') {
        puts("\033[1;35m====== BagPack ======\033[0m");
        for (it = (item *)head.next; it != NULL; it = (item *)it->next) {
            printf("%d: %s - $%d\n", i, it->name, it->price);
            total += it->price;
            i++;
        }
    }
    return total;
}


/* checkout: inserts a stack-allocated node if total == 9595 (your current magic) */
void checkout(void) {
    volatile char pad[4];    
    item special;
    int total;
    char *tmpname;
    total = cart();
    if (total == 2994) {
        puts("*: Shimmering Relic Bundle - $1");
        asprintf(&special.name, "%s", "Shimmering Relic Bundle");
        special.price = 6;
        /* note: inserting address of stack variable into global list -> use-after-scope */
        insert(&special);
        total = 3000;
    }
    printf("Total: $%d\n", total);
    puts("Want to checkout? Maybe next time!");
    return;
}

/* end of file */

/* main: zero head and enter banner+menu+handler like original style */
int main(void) {
    /* set a longer alarm for interactive testing */
    signal(SIGALRM, timeout_handler);
    alarm(80);

    /* zero the 16 bytes of head (same as original) */
    memset(&head, 0, sizeof(head));

    banner();
    menu();
    handler();
    return 0;
}

// gcc chall.c -m32 -no-pie -fno-pie -fstack-protector-all


__attribute__((constructor))
static void init_buffers(void) {
    setvbuf(stdin,  NULL, _IONBF, 0);     // no buffering
    setvbuf(stdout, NULL, _IONBF, 0);     // no buffering
    setvbuf(stderr, NULL, _IONBF, 0);     // no buffering
}

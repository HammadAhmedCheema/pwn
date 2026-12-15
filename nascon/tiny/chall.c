#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h> /* memfd_create */
#include <unistd.h>

void init() {
  setbuf(stdin, NULL);
  setbuf(stdout, NULL);
  setbuf(stderr, NULL);
}

int main(int argc, char **argv, char **envp) {
  char buffer[53];
  int fd;
  ssize_t n;

  init();

  puts("I'm sure you know how to write shellcode.(who doesn't! :P)");
  printf("But can you write an elf file?\n(You can atleast try :)");

  /* Create an anonymous in-memory file */
  fd = memfd_create("TinyElf", 0);
  if (fd < 0) {
    perror("[!] failed to execute memfd_create");
    exit(1);
  }

  /* Read up to 55 bytes of the user-supplied ELF from stdin */
  n = read(0, buffer, sizeof(buffer));
  if (n < 0) {
    perror("[!] failed to execute read");
    exit(1);
  }

  /* Validate ELF magic: first 4 bytes must be 0x7F 'E' 'L' 'F' */
  const unsigned char elf_magic[] = {0x7f, 'E', 'L', 'F'};

  if (memcmp(elf_magic, buffer, 4) != 0) {
    puts("[!] You know what an elf file is Right , Right ...... ?");
    exit(1);
  }

  /* Write the bytes into the memfd */
  if (write(fd, buffer, n) < 0) {
    perror("[!] failed to execute write");
    exit(1);
  }

  /* Execute the in-memory ELF, passing through argv and envp */
  if (fexecve(fd, argv, envp) < 0) {
    perror("[!] failed to execute fexecve");
    exit(1);
  }

  return 0;
}

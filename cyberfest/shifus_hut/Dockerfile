FROM theflash2k/pwn-chal:x86
ENV CHAL_NAME=chall
COPY ${CHAL_NAME} .
COPY libc.so.6 /lib/i386-linux-gnu/libc.so.6
COPY ld-linux.so.2 /lib/ld-linux.so.2
COPY flag.txt .

FROM theflash2k/pwn-chal:latest
ENV CHAL_NAME=INTRO3
COPY ./libc.so.6 .
COPY ./ld-linux-x86-64.so.2 .
COPY ${CHAL_NAME} .
COPY ./flag.txt .

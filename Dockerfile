FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

RUN dpkg --add-architecture i386 && \
    apt update && apt install -y \
    build-essential \
    gcc-multilib \
    libc6-dev-i386 \
    gdb \
    nasm \
    make \
    file \
    mingw-w64 \
    wine64 \
    wine32 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# docker build -t woody-env .

# docker run -it --rm -v $(pwd):/app woody-env
# gcc -m32 hello.c -o hello32

# x86_64-w64-mingw32-gcc hello.c -o hello.exe
# i686-w64-mingw32-gcc hello.c -o hello32.exe
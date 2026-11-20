FROM --platform=linux/amd64 debian:bookworm-slim
RUN dpkg --add-architecture i386 && apt-get update && apt-get install -y --no-install-recommends libc6:i386 binutils-mips-linux-gnu && rm -rf /var/lib/apt/lists/*

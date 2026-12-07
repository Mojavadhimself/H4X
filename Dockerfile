

FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential make python3 ca-certificates \
    gcc-riscv64-unknown-elf binutils-riscv64-unknown-elf \
    qemu-system-misc && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /opt/x4age
COPY . /opt/x4age

CMD ["make"]

# Ubuntu 20.04 manifest index. Package availability was checked for amd64.
FROM docker.io/library/ubuntu:20.04@sha256:8feb4d8ca5354def3d8fce243717141ce31e2c428701f6682bd2fafe15388214

ARG PYTHON_JOBS=1
ENV PATH="/opt/python/bin:/usr/local/bin:/usr/bin:/bin" \
    CC=gcc-9 CXX=g++-9 PYTHONDONTWRITEBYTECODE=1 LC_ALL=C.UTF-8

# Use the original Focal compiler family instead of the 9.4 update.
RUN set -eu; \
    test "$(dpkg --print-architecture)" = amd64; \
    rev=9.3.0-10ubuntu2; \
    apt-get update; \
    DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
      gcc-9-base=$rev cpp-9=$rev gcc-9=$rev g++-9=$rev \
      libgcc-9-dev=$rev libstdc++-9-dev=$rev libasan5=$rev \
      make libc6-dev pkg-config ca-certificates wget xz-utils \
      libsqlite3-dev libgsl-dev libxml2-dev libbz2-dev liblzma-dev \
      zlib1g-dev libffi-dev libssl-dev; \
    rm -rf /var/lib/apt/lists/*; \
    ln -s /usr/bin/gcc-9 /usr/local/bin/gcc; \
    ln -s /usr/bin/g++-9 /usr/local/bin/g++; \
    ln -s /usr/bin/gcc-9 /usr/local/bin/cc; \
    test "$(gcc -dumpfullversion)" = 9.3.0; \
    test "$(g++ -dumpfullversion)" = 9.3.0; \
    /usr/sbin/useradd --create-home --uid 1001 researcher; \
    install -d -o researcher -g researcher /work /results /opt/python

USER researcher
WORKDIR /work
RUN set -eu; \
    test "$PYTHON_JOBS" -ge 1; \
    tmp=$(mktemp -d); cd "$tmp"; \
    wget -q https://www.python.org/ftp/python/3.9.7/Python-3.9.7.tar.xz; \
    echo 'f8145616e68c00041d1a6399b76387390388f8359581abc24432bb969b5e3c57  Python-3.9.7.tar.xz' | sha256sum -c -; \
    tar -xf Python-3.9.7.tar.xz; cd Python-3.9.7; \
    ./configure --prefix=/opt/python --without-ensurepip; \
    make -j"$PYTHON_JOBS"; make install; \
    cd /work; rm -rf "$tmp"; \
    python3 -c 'import bz2, lzma, sqlite3, ssl, sys, zlib; assert sys.version_info[:3] == (3, 9, 7)'; \
    { cat /etc/os-release; gcc --version; g++ --version; python3 -VV; \
      for lib in sqlite3 gsl libxml-2.0; do echo "$lib"; pkg-config --modversion "$lib"; done; \
      dpkg-query -W; } > /opt/python/toolchain.txt

ENV JOBS=1
CMD ["/bin/bash"]

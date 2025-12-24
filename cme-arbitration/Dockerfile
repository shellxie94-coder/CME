FROM ubuntu:24.04

# Install build dependencies
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y \
    build-essential cmake git pkg-config libpcap-dev \
    && rm -rf /var/lib/apt/lists/*

# GoogleTest build (from apt for simplicity)
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y \
    libgtest-dev \
    && rm -rf /var/lib/apt/lists/* \
    && cd /usr/src/gtest && cmake . && make && cp lib/*.a /usr/lib

WORKDIR /app
COPY . /app

# Ensure any copied build artifacts or stale CMake cache are removed before configuring
# (avoids CMakeCache.txt path mismatch if the host build/ was copied into the image).
RUN rm -rf build CMakeCache.txt CMakeFiles || true && \
    cmake -S . -B build && cmake --build build --config Release && ctest --test-dir build

ENTRYPOINT ["/app/build/cme-arbitration"]
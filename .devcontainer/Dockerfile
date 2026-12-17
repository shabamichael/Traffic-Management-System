
# ==========================================
# Development Stage
# ==========================================
FROM mcr.microsoft.com/devcontainers/cpp:1-ubuntu-24.04 AS devcontainer

USER root

RUN apt-get update && apt-get install -y \
    clang-format \
    clangd \
    libgtest-dev \
    sqlite3 \
    libsqlite3-dev \
    ninja-build \
    && rm -rf /var/lib/apt/lists/*

VOLUME ["/mnt/Traffic_Management_System_vol"]

USER vscode



# ==========================================
# Build Stage
# ==========================================
FROM devcontainer AS build

WORKDIR /app

COPY . .

RUN cmake -S . -B build/release \
    -G Ninja \
    -DCMAKE_BUILD_TYPE=Release\
    libstdc++6 \
    libgcc-s1 \
    libsqlite3-0 \
    && rm -rf /var/lib/apt/lists/*

RUN cmake --build build/release


# ==========================================
# Production Stage
# ==========================================
FROM ubuntu:24.04 AS production

RUN apt-get update && apt-get install -y \
    libstdc++6 \
    libgcc-s1 \
    libsqlite3-0 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY --from=build /app/build/release/traffic_management_system /usr/local/bin/traffic_management_system

ENTRYPOINT ["/usr/local/bin/traffic_management_system"]

# ============================================
# ЭТАП 1: СБОРКА (builder)
# ============================================
FROM ubuntu:22.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive

# Установка зависимостей для сборки
RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    wget \
    qt6-base-dev \
    qt6-base-dev-tools \
    qt6-tools-dev \
    libgl1-mesa-dev \
    libglu1-mesa-dev \
    catch2 \
    libxkbcommon-dev \
    libxcb-util-dev \
    libxcb-icccm4-dev \
    libxcb-image0-dev \
    libxcb-keysyms1-dev \
    libxcb-randr0-dev \
    libxcb-render-util0-dev \
    libxcb-shape0-dev \
    libxcb-xinerama0-dev \
    libxcb-xfixes0-dev \
    libxcb-xkb-dev \
    libxcb-xv0-dev \
    libx11-xcb-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Копирование исходного кода
COPY include ./include
COPY src ./src
COPY tests ./tests
COPY CMakeLists.txt .
COPY test_graphs ./test_graphs

# Сборка проекта
RUN mkdir -p build && cd build && \
    cmake .. -DCMAKE_BUILD_TYPE=Release && \
    make -j$(nproc)

# ============================================
# ЭТАП 2: ФИНАЛЬНЫЙ ОБРАЗ (runtime)
# ============================================
FROM ubuntu:22.04 AS runtime

# Установка ТОЛЬКО runtime-зависимостей (без компиляторов)
RUN apt-get update && apt-get install -y \
    libgl1-mesa-glx \
    libxcb-icccm4 \
    libxcb-image0 \
    libxcb-keysyms1 \
    libxcb-randr0 \
    libxcb-render-util0 \
    libxcb-shape0 \
    libxcb-xinerama0 \
    libxcb-xfixes0 \
    libxcb-xkb1 \
    libx11-xcb1 \
    libxkbcommon-x11-0 \
    libqt6core6 \
    libqt6gui6 \
    libqt6widgets6 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

# Копирование собранных бинарных файлов из этапа builder
COPY --from=builder /app/build/GraphVisualizer /app/GraphVisualizer
COPY --from=builder /app/build/tests/GraphVisualizerTests /app/GraphVisualizerTests
COPY --from=builder /app/test_graphs ./test_graphs

# Запуск тестов по умолчанию
CMD ["/app/GraphVisualizerTests", "--success"]
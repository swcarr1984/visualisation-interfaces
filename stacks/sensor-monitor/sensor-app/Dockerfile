FROM ubuntu:24.04

# Install dependencies
RUN apt-get update && apt-get install -y \
    build-essential cmake git libcurl4-openssl-dev \
    && rm -rf /var/lib/apt/lists/*

# Install pre-built prometheus-cpp (much faster)
RUN git clone --depth 1 https://github.com/jupp0r/prometheus-cpp.git && \
    cd prometheus-cpp && mkdir build && cd build && \
    cmake .. -DCMAKE_BUILD_TYPE=Release \
             -DBUILD_SHARED_LIBS=ON \
             -DENABLE_PUSH=OFF -DENABLE_COMPRESSION=OFF && \
    make -j2 && make install && ldconfig

WORKDIR /app

COPY . .
RUN mkdir build && cd build && cmake .. -DCMAKE_BUILD_TYPE=Release && make -j2

CMD ["./build/sensor_app"]
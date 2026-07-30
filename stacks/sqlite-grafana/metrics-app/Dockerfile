FROM alpine:3.20

# Install only what you need
RUN apk add --no-cache \
    g++ \
    make \
    curl \
    curl-dev \
    sqlite \
    sqlite-dev

WORKDIR /app

# Copy your C++ file
COPY metrics_app.cpp .

# Build your program
RUN g++ metrics_app.cpp -o metrics_app \
    -lcurl -lsqlite3

# Run it
CMD ["./metrics_app"]

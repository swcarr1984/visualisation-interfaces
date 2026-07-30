📘 visualisation‑interfaces
A collection of containerised C++ → metrics → visualisation pipelines using Prometheus, SQLite, Grafana, and Docker
This repository contains two complete visualisation stacks, each demonstrating a different approach to collecting, storing, and visualising metrics from C++ programs.

Both stacks are fully containerised, reproducible, and designed for experimentation, learning, and extension.

🧭 Repository Overview
```
visualisation-interfaces/
│
├── stacks/
│   ├── sensor-monitor/      # Prometheus + Grafana + C++ sensor app
│   └── sqlite-grafana/      # SQLite + Grafana + C++ metrics app
│
├── .gitignore
└── README.md                # (this file)
```
Each stack is self-contained, with its own Dockerfiles, docker-compose.yml, configuration files, 
and C++ source code.
🛰️ Stack 1 — sensor-monitor
Prometheus-scraped C++ metrics → Grafana dashboards
This stack demonstrates a live metrics pipeline using Prometheus and Grafana.
A C++ program (sensor-app) exposes metrics via an HTTP endpoint using the Prometheus C++ library. Prometheus scrapes these metrics and Grafana visualises them.

✔ Components
sensor-app  
The simple C++ program generates randomised sensor/transmitter values at fixed intervals.
Uses Prometheus C++ client library + built-in HTTP exposer.

Prometheus  
Scrapes metrics from the C++ app at defined intervals.
Configured via prometheus/prometheus.yml.

Grafana  
Visualises Prometheus metrics using dashboards and provisioning.

Folder Structure
```
sensor-monitor/
│   .dockerignore
│   .env
│   .gitignore
│   docker-compose.yml
│
├── grafana/
│   ├── dashboards/
│   └── provisioning/
│       ├── dashboards/dashboard.json
│       └── datasources/datasource.yml
│
├── prometheus/
│   └── prometheus.yml
│
└── sensor-app/
    ├── CMakeLists.txt
    ├── Dockerfile
    └── src/main.cpp
```
✔ How it works
sensor-app exposes metrics at localhost:8080/metrics

Prometheus scrapes them (default: every 5s)

Grafana queries Prometheus and displays the data

✔ Build & Run
Make sure Docker Desktop is running.
```
docker compose up --build -d
```
Stop the stack:
```
docker compose down
```
✔ Access
Grafana: http://localhost:3000
Prometheus UI: http://localhost:9090
Raw metrics: http://localhost:8080/metrics

🧱 Stack 2 — sqlite-grafana
SQLite-backed C++ metrics → Grafana dashboards (via SQLite plugin)
This stack demonstrates a lightweight metrics pipeline using SQLite instead of Prometheus like the first example. Useful to be able to see two examples. Approx stack size delta is a few hundred MB's.
The C++ program (metrics_app.cpp) writes metrics directly into a SQLite database inside a shared Docker volume. Grafana reads the DB using the frser-sqlite-datasource plugin.

✔ Components
metrics-app  
C++ program generating CPU + request counters every 5 seconds.
Writes directly to SQLite.

Grafana  
Reads SQLite DB using the SQLite plugin.

✔ Folder Structure
```
sqlite-grafana/
│
├── metrics-app/
│   ├── metrics_app.cpp
│   ├── Dockerfile
│
├── docker-compose.yml
│
└── db/                     # empty on host, populated inside container
```
✔ SQLite DB Path (shared volume)
```
/var/lib/grafana/metricsdb/metrics.db
```
Both containers mount this path.
✔ Build & Run
```
docker compose down
docker compose build --no-cache
docker compose up -d
```

🧩 Why Two Stacks?
These stacks demonstrate two different approaches to visualising C++ metrics:

✔ Prometheus stack
Best for live metrics, time-series, exporters, and scalable monitoring.

✔ SQLite stack
Best for lightweight, embedded, local, or offline metrics pipelines.

Both are useful patterns for real-world systems.
🛠️ Development Notes

*** Note: All stacks require Docker Desktop running. ***

.gitignore excludes DB files, volumes, logs, and build artifacts.

- Each stack is fully isolated and can be run independently.
- Grafana provisioning allows automatic dashboard setup.
- Both stacks are ready for extension (alerts, exporters, more metrics).
📘 sqlite‑grafana: C++ Metrics + SQLite + Grafana (Alpine Docker Tutorial)
A minimal, reproducible setup for running a C++ metrics generator inside a tiny Linux Docker container, storing metrics in SQLite, and visualising them in Grafana using the SQLite plugin.

This tutorial reflects the final working structure for a minimalist data and display project:

- SQLite DB lives inside the container volume
- Both containers share the same named volume
- Metrics app writes to: 
```
/var/lib/grafana/metricsdb/metrics.db
```
- Grafana reads from the same path
- Grafana uses the frser-sqlite-datasource plugin
 
 Project Structure:
 ```
 sqlite-grafana/
│
├── metrics_app.cpp        # Your C++ metrics generator
├── Dockerfile             # Builds the metrics container
├── docker-compose.yml     # Runs metrics + Grafana together
│
├── db/                    # Named volume mount point (empty on host)
│   └── metrics.db         # Created automatically inside container
│
└── README.md              # This tutorial
```
Provides structure to build and run a simple C++ program inside a lightweight Linux Docker container that:
- Writes metrics into SQLite3
- Uses libcurl (optional HTTP calls)
- Runs continuously in a minimal Alpine environment
- Exposes the SQLite DB to Grafana
- Lets Grafana scrape and visualise the metrics

🐧 Base Image Choice
Use Alpine Linux:
- ~5 MB base image
- Fast builds
- Minimal footprint
- Perfect for C++ + SQLite + libcurl

🔧 Dockerfile (Alpine)
This installs only the essentials:
- g++
- sqlite + sqlite-dev
- curl + curl-dev
Then builds your C++ file inside the container ~40MB.

🧠 C++ Program (metrics_app.cpp)
This simple program writes metrics into SQLite using path:
```
/var/lib/grafana/metricsdb/metrics.db
```
This path is shared with Grafana via a named volume. This:
- Creates a metrics table
- Inserts CPU + request counters every 5 seconds
- Runs forever (persistently)

🐳 docker-compose.yml 
This runs two containers:
- metrics — your C++ app
- grafana — visualisation UI
- both share the same named volume.
This ensures:
- metrics writes to  /var/lib/grafana/metricsdb/metrics.db
- grafana reads from /var/lib/grafana/metricsdb/metrics.db

🚀 Build & Run
Full clean rebuild (recommended)

*** Make sure Docker Desktop is open and showing ‘running’. ***

```
docker compose down
docker compose build --no-cache
docker compose up -d
```
Check logs with this command:
```
docker logs -f sqlite-grafana-metrics-1
```
This should produce:
```
Starting metrics generation (mock)...
Logged data: CPU=16.7%, Requests=10
Logged data: CPU=17.9%, Requests=20
...
```
Verify the DB instance is created and up:
```
docker exec -it sqlite-grafana-grafana-1 sh
ls -l /var/lib/grafana/metricsdb
```
This should return:
```
metrics.db
```
📊 8. Grafana Setup
Open Grafana. In Browser enter:
```
http://localhost:3000
```
Add a datasource:
Go to Connections → Data Sources
-Choose SQLite (Already added plugin during build)

If running Grafana without compose (standalone) then use the below command:
```
docker run -d -p 3000:3000 \
  -e GF_INSTALL_PLUGINS="frser-sqlite-datasource" \
  -v metricsdb:/var/lib/grafana/metricsdb \
  --name grafana \
  grafana/grafana:latest
```
This is the plugin for SQLite that Grafana needs to allow selection within
the interface:
```
GF_INSTALL_PLUGINS="frser-sqlite-datasource"
```
Set path:
```
/var/lib/grafana/metricsdb/metrics.db
```
Click Save and Test, this should return success in green.

📈 Create a Dashboard Panel
Add a new panel → choose Time series → paste this SQL:
```
SELECT
  strftime('%s', timestamp) AS time,
  cpu_usage AS value
FROM metrics
WHERE timestamp >= datetime($__from / 1000, 'unixepoch')
  AND timestamp < datetime($__to / 1000, 'unixepoch')
ORDER BY timestamp;
```
Click Refresh and the log should start to show time series data for the CPU.
🎉 Summary
This simple containerised program provides:
- A tiny Alpine C++ metrics generator
- SQLite storage inside a shared Docker volume
- Grafana reading the same DB file
- A working time‑series dashboard
- A reproducible build + run workflow

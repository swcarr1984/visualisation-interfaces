This program covers developing a simple graphical display linked to a Prometheus C++ program which scrapes data from sensor_app.cpp and serves it to a Grafana display interface. 

- Install Docker Desktop to manage the container.
- Create the below tree structure in VSCode –
  (Stripped from terminal)
```
C:\dev\sensor-monitor>tree /f /a
Folder PATH listing for volume Windows-SSD
Volume serial number is 9C6C-380B
C:.
|   .dockerignore
|   .env
|   .gitignore
|   docker-compose.yml
|   git
|
+---grafana
|   +---dashboards
|   \---provisioning
|       +---dashboards
|       |       dashboard.json
|       |
|       \---datasources
|               datasource.yml
|
+---prometheus
|       prometheus.yml
|
\---sensor-app
    |   CMakeLists.txt
    |   Dockerfile
    |
    +---.vscode
    |       c_cpp_properties.json
    |
    \---src
            main.cpp
```
Then create a C++ program which utilises the Prometheus.cpp library (built-in HTTP exposer) Simulates numerous transmitter/sensor values updating randomly at set interval, purely for graphical testing.
(See sensor-app/src/main.cpp)

1. Create the CMakeLists.txt - Required to build the program. It tells CMake what your project is, what files to compile, what libraries to link, and how to generate the final executable(s).
2. Create the Dockerfile
This defines -
- The base environmentThis tells Docker what OS + runtime your app needs.
- What files to copy into the container
- What dependencies to install
- What command to run when the container starts
- What ports to expose
- Environment variables
3. Create the Prometheus Configuration file
-	the prometheus.yml file tells Prometheus what to collect, how often, and where to send alerts. Grafana simply connects to Prometheus’s API and queries whatever Prometheus has scraped
-	A prometheus.yml file defines Prometheus’s scrape jobs, alerting rules, and global settings. When you create a Grafana instance, this file determines what data Grafana will be able to display, because Grafana only shows what Prometheus has scraped.
4. Create the Grafana Provisioning data source config
- A Grafana provisioning data source file (usually named something like datasource.yaml under provisioning/datasources/) is Grafana’s way of auto creating and auto configuring data sources at startup — without needing to manually create through the Grafana UI.
5. Create a base Grafana dashboard configuration within provisioning as json file.
-	Similar to the above but this configures the display for the data automatically saving time when setting up or initialising. The raw code can also be grabbed after a manually created display has been confirgured direct from the Grafana interface.
6. Create the Docker compose file.
- A Docker Compose file: Defines and runs multi container Docker applications using a single YAML configuration.
It tells Docker:
•	Which containers to start
•	How they connect to each other
•	What volumes, networks, and environment variables they use
So instead of running many docker run commands, Compose starts the whole stack with one command.
Used in this case to run the Grafana instance, sensor-app and prometheus instance.

Once complete build and run locally to test the setup.

*** Make sure Docker Desktop is open and showing ‘running’. ***

Within bash:
```
docker compose up -–build -d
```
To stop use:
```
docker compose down
```
run 'docker –help' if needing to check commands.

Then acess via Grafana interface in localhost:3000
- Can also view Prometheus metrics at localhost:9090
- And raw metrics at localhost:8080/metrics
Push to github .create .dockerignore and .gitignore
These are listed in repo.








#include <sqlite3.h>
#include <iostream>
#include <string>
#include <cstdlib>
#include <unistd.h>

// Helper to execute SQLite setup
void executeSQL(sqlite3* db, const char* sql) {
    char* err_msg = nullptr;
    int rc = sqlite3_exec(db, sql, nullptr, nullptr, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "SQL error: " << err_msg << std::endl;
        sqlite3_free(err_msg);
    }
}

int main() {
    sqlite3* db;
    if (sqlite3_open("/var/lib/grafana/metricsdb/metrics.db", &db)) {
        std::cerr << "Can't open database: " << sqlite3_errmsg(db) << std::endl;
        return 1;
    }

    const char* create_table = "CREATE TABLE IF NOT EXISTS metrics("
                               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                               "timestamp DATETIME DEFAULT CURRENT_TIMESTAMP, "
                               "cpu_usage REAL, "
                               "requests_processed INTEGER);";
    executeSQL(db, create_table);

    // Simulate metrics loop & HTTP server logic
    double cpu = 15.5;
    int requests = 0;

    std::cout << "Starting metrics generation (mock)...\n";
    
    while (true) {
        // Simulate data change
        cpu += 1.2;
        requests += 10;

        // Insert into SQLite
        std::string insert_sql = "INSERT INTO metrics (cpu_usage, requests_processed) VALUES (" + 
                                  std::to_string(cpu) + ", " + std::to_string(requests) + ");";
        executeSQL(db, insert_sql.c_str());

        std::cout << "Logged data: CPU=" << cpu << "%, Requests=" << requests << std::endl;
        sleep(5);
    }

    sqlite3_close(db);
    return 0;
}
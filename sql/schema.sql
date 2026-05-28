DROP TABLE IF EXISTS temperature_logs;

CREATE TABLE temperature_logs (
    id INTEGER PRIMARY KEY,
    temperature REAL NOT NULL,
    status TEXT NOT NULL
);

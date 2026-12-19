-- Create database
CREATE DATABASE IF NOT EXISTS parking_lot;

-- Select database
USE parking_lot;


-- 1. Currently Parked Vehicles
CREATE TABLE IF NOT EXISTS parked
(
    slot_no INT PRIMARY KEY,
    vehicle_no VARCHAR(15) UNIQUE NOT NULL,
    vehicle_type VARCHAR(10) NOT NULL,
    entry_time DATETIME NOT NULL
);


-- 2. Waiting Queue
CREATE TABLE IF NOT EXISTS waiting
(
    wait_id INT AUTO_INCREMENT PRIMARY KEY,
    vehicle_no VARCHAR(15) UNIQUE NOT NULL,
    vehicle_type VARCHAR(10) NOT NULL,
    queue_position INT UNIQUE NOT NULL
);


-- 3. Parking History
CREATE TABLE IF NOT EXISTS parking_log
(
    log_id INT AUTO_INCREMENT PRIMARY KEY,
    vehicle_no VARCHAR(15) NOT NULL,
    vehicle_type VARCHAR(10) NOT NULL,
    slot_no INT NOT NULL,
    entry_time DATETIME NOT NULL,
    exit_time DATETIME NOT NULL,
    fee INT NOT NULL
);
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "LoadBalancer.h"

/**
 * @mainpage Load Balancer Simulation — CSCE 412 Project 3
 *
 * @section intro_sec Overview
 * This project implements a clock-cycle-driven load balancer simulation in C++.
 * The system distributes incoming web requests across a dynamic pool of web servers,
 * scales the server count up or down based on queue demand, and filters requests
 * using an IP-based firewall.
 *
 * @section features_sec Features
 * - **Request Generation**: Each request has a random source IP, destination IP,
 *   processing time (1–10 cycles), and job type (P=processing, S=streaming).
 * - **Firewall (IPBlocker)**: Requests from blocked IP prefixes are rejected before
 *   entering the queue, simulating DoS/IP-range blocking.
 * - **Dynamic Scaling**: The load balancer adds a server when the queue exceeds
 *   80 × num_servers requests, and removes one when it drops below 50 × num_servers.
 *   A configurable cooldown prevents rapid thrashing.
 * - **Configuration File**: All parameters (server count, cycle count, thresholds,
 *   cooldown) are loaded from config.txt without recompiling.
 * - **Color-Coded Logging**: All events are logged to both the console (with ANSI
 *   color codes) and loadbalancer.log for analysis.
 *
 * @section classes_sec Class Structure
 * - \ref Request — Data struct for a single web request
 * - \ref RequestQueue — Queue wrapper holding pending requests
 * - \ref WebServer — Single server that processes one request at a time
 * - \ref IPBlocker — Firewall that blocks requests by IP prefix
 * - \ref LoadBalancer — Central coordinator managing servers, queue, and simulation loop
 *
 * @section author_sec Author
 * Lucas Sauvage | CSCE 412 | Texas A&M University
 */

/**
 * @file main.cpp
 * @brief Driver program for the Load Balancer simulation.
 *
 * Reads configuration from config.txt (or prompts user), then runs the simulation.
 *
 * @author Lucas Sauvage
 * @date 2025
 */

// ANSI color codes for prompts
#define COLOR_RESET  "\033[0m"
#define COLOR_CYAN   "\033[36m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_GREEN  "\033[32m"

/**
 * @brief Loads configuration from a file if it exists.
 * @param filename The config file path.
 * @param num_servers Output: number of initial servers.
 * @param total_cycles Output: total simulation cycles.
 * @param min_queue Output: min queue ratio per server.
 * @param max_queue Output: max queue ratio per server.
 * @param req_interval Output: cycles between new request batches.
 * @param req_per_interval Output: requests per interval.
 * @param cooldown Output: server adjustment cooldown cycles.
 * @return true if config loaded successfully, false otherwise.
 */
bool loadConfig(const std::string& filename, int& num_servers, int& total_cycles,
                int& min_queue, int& max_queue, int& req_interval,
                int& req_per_interval, int& cooldown) {
    std::ifstream f(filename);
    if (!f.is_open()) return false;

    std::string line;
    while (std::getline(f, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream ss(line);
        std::string key;
        int value;
        if (std::getline(ss, key, '=') && (ss >> value)) {
            if (key == "num_servers")       num_servers = value;
            else if (key == "total_cycles") total_cycles = value;
            else if (key == "min_queue")    min_queue = value;
            else if (key == "max_queue")    max_queue = value;
            else if (key == "req_interval") req_interval = value;
            else if (key == "req_per_interval") req_per_interval = value;
            else if (key == "cooldown")     cooldown = value;
        }
    }
    return true;
}

/**
 * @brief Entry point. Sets up and runs the load balancer simulation.
 * @return 0 on success.
 */
int main() {
    // Default configuration values
    int num_servers      = 10;
    int total_cycles     = 10000;
    int min_queue        = 50;
    int max_queue        = 80;
    int req_interval     = 10;
    int req_per_interval = 5;
    int cooldown         = 100;

    // Try loading config file first
    bool config_loaded = loadConfig("config.txt", num_servers, total_cycles,
                                    min_queue, max_queue, req_interval, req_per_interval, cooldown);

    if (config_loaded) {
        std::cout << COLOR_CYAN << "\n[CONFIG] Loaded settings from config.txt" << COLOR_RESET << "\n";
    } else {
        // Interactive setup
        std::cout << COLOR_CYAN << "\n===== Load Balancer Simulation =====" << COLOR_RESET << "\n";
        std::cout << COLOR_YELLOW << "Enter number of web servers: " << COLOR_RESET;
        std::cin >> num_servers;
        std::cout << COLOR_YELLOW << "Enter simulation duration (clock cycles): " << COLOR_RESET;
        std::cin >> total_cycles;
    }

    std::cout << COLOR_GREEN << "\n[INIT] Starting with " << num_servers
              << " servers for " << total_cycles << " cycles.\n" << COLOR_RESET;

    // Create LoadBalancer
    LoadBalancer lb(num_servers, "loadbalancer.log", "LB-1");

    // Apply configuration
    lb.configure(min_queue, max_queue, req_interval, req_per_interval, cooldown);

    // Add some blocked IP ranges (DoS/firewall simulation)
    lb.blockIPRange("10.0.0");
    lb.blockIPRange("192.168.99");
    lb.blockIPRange("172.16.0");

    // Pre-fill queue: servers * 100
    int initial_queue_size = num_servers * 100;
    lb.fillInitialQueue(initial_queue_size);

    // Run the simulation
    lb.run(total_cycles);

    std::cout << COLOR_GREEN << "\n[DONE] Simulation complete. Log saved to loadbalancer.log\n" << COLOR_RESET;

    return 0;
}

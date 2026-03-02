#include "LoadBalancer.h"
#include <iostream>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <algorithm>

/**
 * @file LoadBalancer.cpp
 * @brief Implementation of the LoadBalancer class.
 */

// ANSI color codes
#define COLOR_RESET   "\033[0m"
#define COLOR_GREEN   "\033[32m"
#define COLOR_RED     "\033[31m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_CYAN    "\033[36m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_WHITE   "\033[37m"

LoadBalancer::LoadBalancer(int initial_servers, const std::string& log_filename, const std::string& name)
    : clock_cycle(0), next_server_id(1), adjust_cooldown(100), cycles_since_adjust(0),
      total_requests_received(0), total_requests_blocked(0), total_requests_processed(0),
      starting_queue_size(0), peak_queue_size(0),
      min_task_time(INT_MAX), max_task_time(0),
      servers_added(0), servers_removed(0),
      lb_name(name), min_queue_ratio(50), max_queue_ratio(80),
      new_req_interval(10), new_req_per_interval(5) {

    srand((unsigned int)time(nullptr));

    // Open log file
    log_file.open(log_filename);
    if (!log_file.is_open()) {
        std::cerr << COLOR_RED << "[ERROR] Could not open log file: " << log_filename << COLOR_RESET << "\n";
    }

    // Create initial servers
    for (int i = 0; i < initial_servers; i++) {
        servers.push_back(new WebServer(next_server_id++));
    }

    logEvent("[" + lb_name + "] Initialized with " + std::to_string(initial_servers) + " servers.", COLOR_CYAN);
}

LoadBalancer::~LoadBalancer() {
    for (auto* s : servers) {
        delete s;
    }
    servers.clear();
    if (log_file.is_open()) {
        log_file.close();
    }
}

void LoadBalancer::configure(int min_ratio, int max_ratio, int req_interval, int req_per_interval, int cooldown) {
    min_queue_ratio = min_ratio;
    max_queue_ratio = max_ratio;
    new_req_interval = req_interval;
    new_req_per_interval = req_per_interval;
    adjust_cooldown = cooldown;
    logEvent("[" + lb_name + "] Configuration set: min=" + std::to_string(min_ratio) +
             " max=" + std::to_string(max_ratio) + " interval=" + std::to_string(req_interval) +
             " reqs/interval=" + std::to_string(req_per_interval) + " cooldown=" + std::to_string(cooldown), COLOR_BLUE);
}

std::string LoadBalancer::generateRandomIP() {
    // Generate a random dotted-quad IP address
    int a = rand() % 256;
    int b = rand() % 256;
    int c = rand() % 256;
    int d = rand() % 256;
    return std::to_string(a) + "." + std::to_string(b) + "." + std::to_string(c) + "." + std::to_string(d);
}

Request* LoadBalancer::generateRandomRequest() {
    std::string ip_in  = generateRandomIP();
    std::string ip_out = generateRandomIP();
    int proc_time = (rand() % 10) + 1; // 1-10 cycles
    char job_type = (rand() % 2 == 0) ? 'P' : 'S';
    if (proc_time < min_task_time) min_task_time = proc_time;
    if (proc_time > max_task_time) max_task_time = proc_time;
    return new Request(ip_in, ip_out, proc_time, job_type);
}

void LoadBalancer::logEvent(const std::string& message, const std::string& color) {
    // Console output with color
    if (!color.empty()) {
        std::cout << color << message << COLOR_RESET << "\n";
    } else {
        std::cout << message << "\n";
    }
    // Log file output (no color codes)
    if (log_file.is_open()) {
        log_file << message << "\n";
    }
}

void LoadBalancer::blockIPRange(const std::string& range) {
    ip_blocker.addRange(range);
    logEvent("[" + lb_name + "] Blocked IP range: " + range, COLOR_RED);
}

void LoadBalancer::fillInitialQueue(int count) {
    for (int i = 0; i < count; i++) {
        Request* req = generateRandomRequest();
        addRequest(req);
    }
    starting_queue_size = request_queue.size();
    if (starting_queue_size > peak_queue_size) peak_queue_size = starting_queue_size;
    logEvent("[" + lb_name + "] Initial queue filled with " + std::to_string(count) +
             " requests. Starting queue size: " + std::to_string(starting_queue_size), COLOR_CYAN);
}

void LoadBalancer::addRequest(Request* req) {
    total_requests_received++;
    if (ip_blocker.isBlocked(req->ip_in)) {
        total_requests_blocked++;
        logEvent("[" + lb_name + "] [CYCLE " + std::to_string(clock_cycle) +
                 "] BLOCKED request from " + req->ip_in, COLOR_RED);
        delete req;
        return;
    }
    request_queue.enqueue(req);
}

void LoadBalancer::distributeRequests() {
    for (auto* server : servers) {
        if (server->isIdle() && !request_queue.isEmpty()) {
            Request* req = request_queue.dequeue();
            server->assignRequest(req);
            logEvent("[" + lb_name + "] [CYCLE " + std::to_string(clock_cycle) +
                     "] Server " + std::to_string(server->getId()) +
                     " assigned request from " + req->ip_in +
                     " (type=" + req->job_type + ", time=" + std::to_string(req->processing_time) + ")",
                     COLOR_GREEN);
        }
    }
}

void LoadBalancer::addServer() {
    servers.push_back(new WebServer(next_server_id++));
    servers_added++;
    logEvent("[" + lb_name + "] [CYCLE " + std::to_string(clock_cycle) +
             "] >>> ADDED server. Total servers: " + std::to_string(servers.size()), COLOR_YELLOW);
}

void LoadBalancer::removeServer() {
    // Find the last idle server and remove it
    for (int i = (int)servers.size() - 1; i >= 0; i--) {
        if (servers[i]->isIdle()) {
            delete servers[i];
            servers.erase(servers.begin() + i);
            servers_removed++;
            logEvent("[" + lb_name + "] [CYCLE " + std::to_string(clock_cycle) +
                     "] <<< REMOVED server. Total servers: " + std::to_string(servers.size()), COLOR_MAGENTA);
            return;
        }
    }
}

void LoadBalancer::balanceServers() {
    if (servers.empty()) return;

    cycles_since_adjust++;
    if (cycles_since_adjust < adjust_cooldown) return;

    int queue_size = request_queue.size();
    int num_servers = (int)servers.size();

    if (queue_size > max_queue_ratio * num_servers) {
        addServer();
        cycles_since_adjust = 0;
    } else if (queue_size < min_queue_ratio * num_servers && num_servers > 1) {
        removeServer();
        cycles_since_adjust = 0;
    }
}

void LoadBalancer::run(int cycles) {
    logEvent("\n[" + lb_name + "] ===== SIMULATION START (" + std::to_string(cycles) + " cycles) =====\n", COLOR_CYAN);

    for (int c = 0; c < cycles; c++) {
        clock_cycle = c;

        // Add new requests at intervals to simulate ongoing traffic
        if (rand() % new_req_interval == 0) {
            for (int i = 0; i < new_req_per_interval; i++) {
                Request* req = generateRandomRequest();
                addRequest(req);
            }
        }

        // Track peak queue size
        if (request_queue.size() > peak_queue_size)
            peak_queue_size = request_queue.size();

        // Distribute queued requests to idle servers
        distributeRequests();

        // Process one cycle on all servers
        for (auto* server : servers) {
            bool was_busy = !server->isIdle();
            server->process();
            if (was_busy && server->isIdle()) {
                total_requests_processed++;
                logEvent("[" + lb_name + "] [CYCLE " + std::to_string(c) +
                         "] Server " + std::to_string(server->getId()) + " completed job. Total done: " +
                         std::to_string(total_requests_processed), COLOR_WHITE);
            }
        }

        // Balance servers based on queue size
        balanceServers();

        // Status every 500 cycles
        if (c % 500 == 0) {
            int idle = 0;
            for (auto* s : servers) if (s->isIdle()) idle++;
            logEvent("[" + lb_name + "] [CYCLE " + std::to_string(c) +
                     "] STATUS | Servers: " + std::to_string(servers.size()) +
                     " (busy: " + std::to_string((int)servers.size() - idle) +
                     ", idle: " + std::to_string(idle) +
                     ") | Queue: " + std::to_string(request_queue.size()) +
                     " | Processed: " + std::to_string(total_requests_processed) +
                     " | Blocked: " + std::to_string(total_requests_blocked), COLOR_BLUE);
        }
    }

    logEvent("\n[" + lb_name + "] ===== SIMULATION END =====\n", COLOR_CYAN);
    printSummary();
}

void LoadBalancer::printSummary() {
    std::string sep = "==============================================";

    // Count idle vs busy servers
    int idle_servers = 0, busy_servers = 0;
    for (auto* s : servers) {
        if (s->isIdle()) idle_servers++;
        else             busy_servers++;
    }

    logEvent(sep, COLOR_CYAN);
    logEvent("[" + lb_name + "] SUMMARY REPORT", COLOR_CYAN);
    logEvent(sep, COLOR_CYAN);

    // --- Required: queue sizes and task time range ---
    logEvent("  Starting Queue Size:      " + std::to_string(starting_queue_size), COLOR_CYAN);
    logEvent("  Ending Queue Size:        " + std::to_string(request_queue.size()), COLOR_YELLOW);
    logEvent("  Task Time Range:          " + std::to_string(min_task_time) +
             " - " + std::to_string(max_task_time) + " clock cycles", COLOR_WHITE);

    // --- Request accounting ---
    logEvent("  Total Requests Received:  " + std::to_string(total_requests_received), COLOR_WHITE);
    logEvent("  Total Requests Blocked:   " + std::to_string(total_requests_blocked), COLOR_RED);
    logEvent("  Total Requests Processed: " + std::to_string(total_requests_processed), COLOR_GREEN);
    logEvent("  Requests Still in Queue:  " + std::to_string(request_queue.size()), COLOR_YELLOW);

    // --- Additional: server dynamics ---
    logEvent("  Peak Queue Size:          " + std::to_string(peak_queue_size), COLOR_MAGENTA);
    logEvent("  Servers Added Dynamically:" + std::to_string(servers_added), COLOR_YELLOW);
    logEvent("  Servers Removed Dynamically:" + std::to_string(servers_removed), COLOR_MAGENTA);

    // --- End status ---
    logEvent("  Active Servers (total):   " + std::to_string(servers.size()), COLOR_WHITE);
    logEvent("  Active Servers (idle):    " + std::to_string(idle_servers), COLOR_GREEN);
    logEvent("  Active Servers (busy):    " + std::to_string(busy_servers), COLOR_YELLOW);
    logEvent("  Blocked IP Ranges:        " + std::to_string(ip_blocker.getBlockedRanges().size()), COLOR_RED);
    logEvent("  Final Clock Cycle:        " + std::to_string(clock_cycle), COLOR_WHITE);

    // --- Per-server breakdown ---
    logEvent("\n  Per-Server Jobs Completed:", COLOR_BLUE);
    for (auto* s : servers) {
        std::string status = s->isIdle() ? "idle" : "busy";
        logEvent("    Server " + std::to_string(s->getId()) + ": " +
                 std::to_string(s->getJobsCompleted()) + " jobs  [" + status + "]", COLOR_WHITE);
    }
    logEvent(sep, COLOR_CYAN);
}

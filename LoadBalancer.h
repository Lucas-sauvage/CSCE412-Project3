#ifndef LOADBALANCER_H
#define LOADBALANCER_H

#include "Request.h"
#include "RequestQueue.h"
#include "WebServer.h"
#include "IPBlocker.h"

#include <vector>
#include <string>
#include <fstream>

/**
 * @file LoadBalancer.h
 * @brief Defines the LoadBalancer class managing servers and request distribution.
 * @author Lucas Sauvage
 * @date 2025
 */

/**
 * @class LoadBalancer
 * @brief Manages a pool of web servers and a request queue.
 *
 * Dynamically adds/removes servers to keep queue size between 50*servers and 80*servers.
 * Integrates an IPBlocker firewall to reject blocked IPs.
 * Logs all events to a log file and the console with color-coded output.
 */
class LoadBalancer {
private:
    RequestQueue request_queue;             ///< Queue of pending requests
    std::vector<WebServer*> servers;        ///< Active web servers
    int clock_cycle;                        ///< Current clock cycle
    int next_server_id;                     ///< ID counter for new servers
    int adjust_cooldown;                    ///< Cycles to wait before re-adjusting server count
    int cycles_since_adjust;                ///< Cycles since last server adjustment
    int total_requests_received;            ///< Total requests received (including blocked)
    int total_requests_blocked;             ///< Requests blocked by firewall
    int total_requests_processed;           ///< Requests fully processed
    int starting_queue_size;                ///< Queue size after initial fill
    int peak_queue_size;                    ///< Largest queue size observed during simulation
    int min_task_time;                      ///< Shortest task time seen
    int max_task_time;                      ///< Longest task time seen
    int servers_added;                      ///< Total servers dynamically added
    int servers_removed;                    ///< Total servers dynamically removed
    IPBlocker ip_blocker;                   ///< Firewall / IP blocker
    std::ofstream log_file;                 ///< Log file stream
    std::string lb_name;                    ///< Name of this load balancer (for multi-LB setups)

    // Configuration
    int min_queue_ratio;    ///< Min queue size per server (default 50)
    int max_queue_ratio;    ///< Max queue size per server (default 80)
    int new_req_interval;   ///< How often (in cycles) to add new random requests
    int new_req_per_interval; ///< How many requests to add per interval

    /**
     * @brief Generates a random IP address string.
     * @return A random IP string like "xxx.xxx.xxx.xxx".
     */
    std::string generateRandomIP();

    /**
     * @brief Generates a random Request object.
     * @return Pointer to a newly allocated Request.
     */
    Request* generateRandomRequest();

    /**
     * @brief Logs a message to both console (with color) and log file.
     * @param message The message to log.
     * @param color ANSI color code string (e.g., "\033[32m" for green).
     */
    void logEvent(const std::string& message, const std::string& color = "");

    /**
     * @brief Adds a new WebServer to the pool.
     */
    void addServer();

    /**
     * @brief Removes the last idle WebServer from the pool.
     */
    void removeServer();

public:
    /**
     * @brief Constructs a LoadBalancer.
     * @param initial_servers Number of web servers to start with.
     * @param log_filename Path to the log file.
     * @param name Name identifier for this load balancer.
     */
    LoadBalancer(int initial_servers, const std::string& log_filename = "loadbalancer.log",
                 const std::string& name = "LB-1");

    /**
     * @brief Destructor. Cleans up all servers.
     */
    ~LoadBalancer();

    /**
     * @brief Adds a request to the queue (after firewall check).
     * @param req Pointer to the request to add.
     */
    void addRequest(Request* req);

    /**
     * @brief Distributes queued requests to idle servers.
     */
    void distributeRequests();

    /**
     * @brief Checks queue size and adds/removes servers as needed.
     */
    void balanceServers();

    /**
     * @brief Runs the simulation for a given number of clock cycles.
     * @param cycles Number of clock cycles to simulate.
     */
    void run(int cycles);

    /**
     * @brief Pre-fills the queue with an initial batch of requests.
     * @param count Number of requests to generate initially.
     */
    void fillInitialQueue(int count);

    /**
     * @brief Adds a blocked IP range to the firewall.
     * @param range IP prefix to block.
     */
    void blockIPRange(const std::string& range);

    /**
     * @brief Sets configuration parameters.
     * @param min_ratio Min queue size per server threshold.
     * @param max_ratio Max queue size per server threshold.
     * @param req_interval Cycles between new request generation.
     * @param req_per_interval Requests generated per interval.
     * @param cooldown Cycles to wait between server adjustments.
     */
    void configure(int min_ratio, int max_ratio, int req_interval, int req_per_interval, int cooldown);

    /**
     * @brief Prints a summary of operations to console and log.
     */
    void printSummary();
};

#endif // LOADBALANCER_H

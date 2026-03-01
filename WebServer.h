#ifndef WEBSERVER_H
#define WEBSERVER_H

#include "Request.h"

/**
 * @file WebServer.h
 * @brief Defines the WebServer class representing a single web server instance.
 * @author Lucas Sauvage
 * @date 2025
 */

/**
 * @class WebServer
 * @brief Represents a single web server that processes one request at a time.
 *
 * A WebServer holds a current request and counts down its processing time
 * each clock cycle until the job is complete.
 */
class WebServer {
private:
    bool is_busy;               ///< Whether the server is currently processing a request
    Request* current_request;   ///< Pointer to the current request being processed
    int time_remaining;         ///< Clock cycles remaining to finish the current request
    int server_id;              ///< Unique identifier for this server
    int jobs_completed;         ///< Total jobs completed by this server

public:
    /**
     * @brief Constructs a WebServer with a given ID.
     * @param id The server's unique identifier.
     */
    WebServer(int id);

    /**
     * @brief Destructor. Cleans up current request if any.
     */
    ~WebServer();

    /**
     * @brief Assigns a new request to this server.
     * @param req Pointer to the request to process.
     */
    void assignRequest(Request* req);

    /**
     * @brief Processes one clock cycle (decrements time_remaining).
     */
    void process();

    /**
     * @brief Returns whether the server is idle (not processing anything).
     * @return true if idle, false if busy.
     */
    bool isIdle() const;

    /**
     * @brief Completes the current job and frees the server.
     */
    void completeJob();

    /**
     * @brief Returns the server's unique ID.
     * @return Server ID.
     */
    int getId() const;

    /**
     * @brief Returns the number of jobs this server has completed.
     * @return Jobs completed count.
     */
    int getJobsCompleted() const;

    /**
     * @brief Returns remaining time for current request.
     * @return Time remaining in clock cycles.
     */
    int getTimeRemaining() const;
};

#endif // WEBSERVER_H

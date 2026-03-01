#ifndef REQUESTQUEUE_H
#define REQUESTQUEUE_H

#include "Request.h"
#include <queue>

/**
 * @file RequestQueue.h
 * @brief Defines the RequestQueue class wrapping a queue of Request pointers.
 * @author Lucas Sauvage
 * @date 2025
 */

/**
 * @class RequestQueue
 * @brief A queue of Request pointers used by the load balancer to hold pending requests.
 */
class RequestQueue {
private:
    std::queue<Request*> q; ///< Internal queue of request pointers

public:
    /**
     * @brief Constructs an empty RequestQueue.
     */
    RequestQueue();

    /**
     * @brief Destructor. Frees all remaining requests.
     */
    ~RequestQueue();

    /**
     * @brief Adds a request to the back of the queue.
     * @param req Pointer to the request to enqueue.
     */
    void enqueue(Request* req);

    /**
     * @brief Removes and returns the front request.
     * @return Pointer to the front request, or nullptr if empty.
     */
    Request* dequeue();

    /**
     * @brief Returns the number of requests currently in the queue.
     * @return Queue size.
     */
    int size() const;

    /**
     * @brief Checks if the queue is empty.
     * @return true if empty, false otherwise.
     */
    bool isEmpty() const;
};

#endif // REQUESTQUEUE_H

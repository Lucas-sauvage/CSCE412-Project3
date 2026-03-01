#include "RequestQueue.h"

/**
 * @file RequestQueue.cpp
 * @brief Implementation of the RequestQueue class.
 */

RequestQueue::RequestQueue() {}

RequestQueue::~RequestQueue() {
    while (!q.empty()) {
        delete q.front();
        q.pop();
    }
}

void RequestQueue::enqueue(Request* req) {
    q.push(req);
}

Request* RequestQueue::dequeue() {
    if (q.empty()) return nullptr;
    Request* req = q.front();
    q.pop();
    return req;
}

int RequestQueue::size() const {
    return (int)q.size();
}

bool RequestQueue::isEmpty() const {
    return q.empty();
}

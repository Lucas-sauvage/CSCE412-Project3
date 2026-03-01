#include "WebServer.h"

/**
 * @file WebServer.cpp
 * @brief Implementation of the WebServer class.
 */

WebServer::WebServer(int id)
    : is_busy(false), current_request(nullptr), time_remaining(0), server_id(id), jobs_completed(0) {}

WebServer::~WebServer() {
    if (current_request) {
        delete current_request;
        current_request = nullptr;
    }
}

void WebServer::assignRequest(Request* req) {
    current_request = req;
    time_remaining = req->processing_time;
    is_busy = true;
}

void WebServer::process() {
    if (is_busy && time_remaining > 0) {
        time_remaining--;
        if (time_remaining == 0) {
            completeJob();
        }
    }
}

bool WebServer::isIdle() const {
    return !is_busy;
}

void WebServer::completeJob() {
    if (current_request) {
        delete current_request;
        current_request = nullptr;
    }
    is_busy = false;
    time_remaining = 0;
    jobs_completed++;
}

int WebServer::getId() const {
    return server_id;
}

int WebServer::getJobsCompleted() const {
    return jobs_completed;
}

int WebServer::getTimeRemaining() const {
    return time_remaining;
}

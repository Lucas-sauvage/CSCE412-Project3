#ifndef REQUEST_H
#define REQUEST_H

#include <string>

/**
 * @file Request.h
 * @brief Defines the Request struct representing an incoming web request.
 * @author Lucas Sauvage
 * @date 2025
 */

/**
 * @struct Request
 * @brief Represents a single web request with source/destination IPs, processing time, and job type.
 */
struct Request {
    std::string ip_in;        ///< Source IP address
    std::string ip_out;       ///< Destination IP address
    int processing_time;      ///< Time (in clock cycles) to process the request
    char job_type;            ///< Job type: 'P' for processing, 'S' for streaming

    /**
     * @brief Constructs a Request with given parameters.
     * @param in Source IP address
     * @param out Destination IP address
     * @param time Processing time in clock cycles
     * @param type Job type ('P' or 'S')
     */
    Request(const std::string& in, const std::string& out, int time, char type)
        : ip_in(in), ip_out(out), processing_time(time), job_type(type) {}

    /**
     * @brief Default constructor.
     */
    Request() : ip_in(""), ip_out(""), processing_time(0), job_type('P') {}
};

#endif // REQUEST_H

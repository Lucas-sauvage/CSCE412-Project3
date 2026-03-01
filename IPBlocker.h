#ifndef IPBLOCKER_H
#define IPBLOCKER_H

#include <string>
#include <vector>

/**
 * @file IPBlocker.h
 * @brief Defines the IPBlocker class for firewall/DoS prevention.
 * @author Lucas Sauvage
 * @date 2025
 */

/**
 * @class IPBlocker
 * @brief Checks incoming IP addresses against a list of blocked ranges to act as a firewall.
 *
 * Blocked ranges are stored as IP prefixes (e.g., "192.168.1" blocks all 192.168.1.x addresses).
 */
class IPBlocker {
private:
    std::vector<std::string> blocked_ranges; ///< List of blocked IP prefixes

public:
    /**
     * @brief Constructs an IPBlocker with an empty block list.
     */
    IPBlocker();

    /**
     * @brief Checks whether a given IP address is blocked.
     * @param ip The IP address to check.
     * @return true if the IP is blocked, false otherwise.
     */
    bool isBlocked(const std::string& ip) const;

    /**
     * @brief Adds an IP range prefix to the block list.
     * @param range The IP prefix to block (e.g., "10.0.0").
     */
    void addRange(const std::string& range);

    /**
     * @brief Returns all blocked ranges.
     * @return Const reference to the blocked ranges vector.
     */
    const std::vector<std::string>& getBlockedRanges() const;
};

#endif // IPBLOCKER_H

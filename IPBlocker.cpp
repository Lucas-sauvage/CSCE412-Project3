#include "IPBlocker.h"
#include <algorithm>

/**
 * @file IPBlocker.cpp
 * @brief Implementation of the IPBlocker class.
 */

IPBlocker::IPBlocker() {}

void IPBlocker::addRange(const std::string& range) {
    blocked_ranges.push_back(range);
}

bool IPBlocker::isBlocked(const std::string& ip) const {
    for (const auto& range : blocked_ranges) {
        // Check if ip starts with the blocked prefix
        if (ip.substr(0, range.size()) == range) {
            return true;
        }
    }
    return false;
}

const std::vector<std::string>& IPBlocker::getBlockedRanges() const {
    return blocked_ranges;
}

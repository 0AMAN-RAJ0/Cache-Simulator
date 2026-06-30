#include "CacheSet.h"
#include <algorithm>
#include <stdexcept>
#include <cctype>

ReplacementPolicy parseReplacementPolicy(const std::string& policyName) {
    std::string upper = policyName;
    std::transform(upper.begin(), upper.end(), upper.begin(),
                    [](unsigned char c) { return std::toupper(c); });

    if (upper == "LRU") return ReplacementPolicy::LRU;
    if (upper == "FIFO") return ReplacementPolicy::FIFO;

    throw std::invalid_argument(
        "Unknown replacement policy '" + policyName + "'. Use LRU or FIFO.");
}

CacheSet::CacheSet(int associativity)
    : ways(associativity), associativity(associativity) {}

int CacheSet::findVictim(ReplacementPolicy policy) const {
    // Prefer an empty (invalid) way first, if one exists.
    for (int i = 0; i < associativity; ++i) {
        if (!ways[i].valid) {
            return i;
        }
    }

    // All ways are occupied -> pick a victim based on the policy.
    int victim = 0;
    uint64_t oldest = ways[0].valid ? 0 : 0;

    if (policy == ReplacementPolicy::FIFO) {
        oldest = ways[0].loadTime;
        for (int i = 1; i < associativity; ++i) {
            if (ways[i].loadTime < oldest) {
                oldest = ways[i].loadTime;
                victim = i;
            }
        }
    } else { // LRU
        oldest = ways[0].lastUsedTime;
        for (int i = 1; i < associativity; ++i) {
            if (ways[i].lastUsedTime < oldest) {
                oldest = ways[i].lastUsedTime;
                victim = i;
            }
        }
    }

    return victim;
}

bool CacheSet::access(uint64_t tag, ReplacementPolicy policy, uint64_t currentTime) {
    // Step 1: Check for a hit.
    for (int i = 0; i < associativity; ++i) {
        if (ways[i].valid && ways[i].tag == tag) {
            ways[i].touch(currentTime);
            return true; // HIT
        }
    }

    // Step 2: Miss -> find a victim slot (empty slot or one chosen by policy)
    // and load the new block into it.
    int victim = findVictim(policy);
    ways[victim].load(tag, currentTime);
    return false; // MISS
}

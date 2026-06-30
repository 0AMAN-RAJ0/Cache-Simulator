#ifndef CACHE_SET_H
#define CACHE_SET_H

#include <vector>
#include <string>
#include <cstdint>
#include "CacheBlock.h"

// The two replacement policies supported by the simulator.
enum class ReplacementPolicy {
    LRU,
    FIFO
};

// Converts a string like "LRU" or "FIFO" (case-insensitive) into the enum.
// Throws std::invalid_argument if the string is not recognized.
ReplacementPolicy parseReplacementPolicy(const std::string& policyName);

// A CacheSet models one "row" of the cache: a group of N blocks (ways)
// that a given memory block can be placed into, where N == associativity.
// For a Direct Mapped cache, associativity == 1, so every set effectively
// behaves like a single CacheBlock.
class CacheSet {
private:
    std::vector<CacheBlock> ways;
    int associativity;

    // Returns the index (within `ways`) of the block that should be
    // evicted next, according to the given replacement policy.
    int findVictim(ReplacementPolicy policy) const;

public:
    explicit CacheSet(int associativity);

    // Performs a single access to this set for the given tag.
    // Returns true on a cache hit, false on a cache miss.
    // On a miss, the appropriate block is loaded/evicted in place.
    bool access(uint64_t tag, ReplacementPolicy policy, uint64_t currentTime);
};

#endif // CACHE_SET_H

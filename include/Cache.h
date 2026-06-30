#ifndef CACHE_H
#define CACHE_H

#include <vector>
#include <cstdint>
#include "CacheSet.h"

// Models the full cache (either Direct Mapped or Set Associative,
// depending on the associativity value passed in).
//
//   associativity == 1  -> Direct Mapped Cache
//   associativity  > 1  -> Set Associative Cache
//
// The cache is configured with three numbers (size, block size,
// associativity) from which the number of sets and the address-bit
// layout (tag / index / offset) are derived.
class Cache {
private:
    int cacheSize;          // total cache size in bytes
    int blockSize;          // size of one block/line in bytes
    int associativity;      // number of ways per set
    int numSets;            // total number of sets in the cache
    ReplacementPolicy policy;

    int offsetBits;         // bits used for the block offset
    int indexBits;          // bits used for the set index

    std::vector<CacheSet> sets;
    uint64_t accessCounter; // logical "time" used by FIFO/LRU; increments per access

    // Statistics
    long totalAccesses;
    long totalHits;
    long totalMisses;

    // Returns true if n is a power of two (n > 0).
    static bool isPowerOfTwo(long n);

    // log2 for values known to be exact powers of two.
    static int log2Exact(long n);

public:
    // Validates the configuration and throws std::invalid_argument with a
    // descriptive message if it is not valid.
    Cache(int cacheSize, int blockSize, int associativity, ReplacementPolicy policy);

    // Performs one memory access for the given address.
    // Updates internal statistics and returns true if it was a hit.
    bool access(uint64_t address);

    // Accessors for reporting / display purposes.
    int getCacheSize() const { return cacheSize; }
    int getBlockSize() const { return blockSize; }
    int getAssociativity() const { return associativity; }
    int getNumSets() const { return numSets; }
    ReplacementPolicy getPolicy() const { return policy; }

    long getTotalAccesses() const { return totalAccesses; }
    long getTotalHits() const { return totalHits; }
    long getTotalMisses() const { return totalMisses; }
};

#endif // CACHE_H

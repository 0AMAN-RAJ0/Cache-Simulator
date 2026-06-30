#include "Cache.h"
#include <stdexcept>
#include <cmath>

bool Cache::isPowerOfTwo(long n) {
    return n > 0 && (n & (n - 1)) == 0;
}

int Cache::log2Exact(long n) {
    int bits = 0;
    while (n > 1) {
        n >>= 1;
        ++bits;
    }
    return bits;
}

Cache::Cache(int cacheSize, int blockSize, int associativity, ReplacementPolicy policy)
    : cacheSize(cacheSize),
      blockSize(blockSize),
      associativity(associativity),
      policy(policy),
      accessCounter(0),
      totalAccesses(0),
      totalHits(0),
      totalMisses(0) {

    if (cacheSize <= 0 || blockSize <= 0 || associativity <= 0) {
        throw std::invalid_argument("Cache size, block size, and associativity must all be positive.");
    }
    if (!isPowerOfTwo(blockSize)) {
        throw std::invalid_argument("Block size must be a power of two.");
    }
    if (!isPowerOfTwo(cacheSize)) {
        throw std::invalid_argument("Cache size must be a power of two.");
    }
    if (cacheSize % (static_cast<long>(blockSize) * associativity) != 0) {
        throw std::invalid_argument(
            "Cache size must be evenly divisible by (block size * associativity).");
    }

    numSets = cacheSize / (blockSize * associativity);
    if (!isPowerOfTwo(numSets)) {
        throw std::invalid_argument(
            "Resulting number of sets (cacheSize / (blockSize * associativity)) "
            "must be a power of two.");
    }

    offsetBits = log2Exact(blockSize);
    indexBits = log2Exact(numSets);

    sets.assign(numSets, CacheSet(associativity));
}

bool Cache::access(uint64_t address) {
    // Break the address into: [ tag | index | block offset ]
    uint64_t blockAddress = address >> offsetBits;
    uint64_t index = (numSets > 1) ? (blockAddress & (static_cast<uint64_t>(numSets) - 1)) : 0;
    uint64_t tag = blockAddress >> indexBits;

    ++accessCounter;
    ++totalAccesses;

    bool hit = sets[index].access(tag, policy, accessCounter);

    if (hit) {
        ++totalHits;
    } else {
        ++totalMisses;
    }

    return hit;
}

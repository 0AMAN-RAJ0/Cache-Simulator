#ifndef CACHE_BLOCK_H
#define CACHE_BLOCK_H

#include <cstdint>

// Represents a single cache line (one "way" inside a CacheSet).
// Keeps just enough metadata to support hit/miss detection and
// FIFO / LRU replacement decisions.
class CacheBlock {
public:
    bool valid;                    // Does this block currently hold data?
    uint64_t tag;                  // Tag bits identifying which memory block is stored
    uint64_t loadTime;             // Timestamp when block was loaded (used by FIFO)
    uint64_t lastUsedTime;         // Timestamp of last access (used by LRU)

    CacheBlock();

    // Loads new data into this block (used on a miss, whether the
    // slot was empty or being evicted/reused).
    void load(uint64_t newTag, uint64_t currentTime);

    // Marks this block as accessed "now" (used on a hit, for LRU bookkeeping).
    void touch(uint64_t currentTime);
};

#endif // CACHE_BLOCK_H

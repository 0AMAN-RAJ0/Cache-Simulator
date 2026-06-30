#include "CacheBlock.h"

CacheBlock::CacheBlock()
    : valid(false), tag(0), loadTime(0), lastUsedTime(0) {}

void CacheBlock::load(uint64_t newTag, uint64_t currentTime) {
    valid = true;
    tag = newTag;
    loadTime = currentTime;
    lastUsedTime = currentTime;
}

void CacheBlock::touch(uint64_t currentTime) {
    lastUsedTime = currentTime;
}

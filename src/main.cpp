#include <iostream>
#include <string>
#include <cstdlib>
#include "Cache.h"
#include "CacheSet.h"
#include "Simulator.h"

namespace {

void printUsage(const char* programName) {
    std::cerr << "Usage: " << programName
              << " <cache_size_bytes> <block_size_bytes> <associativity> "
                 "<replacement_policy: LRU|FIFO> <trace_file_path>\n\n"
              << "Example:\n  " << programName << " 1024 32 4 LRU input/trace1.txt\n\n"
              << "Notes:\n"
              << "  - cache_size_bytes, block_size_bytes must be powers of two.\n"
              << "  - associativity = 1  -> Direct Mapped Cache\n"
              << "  - associativity > 1  -> Set Associative Cache\n";
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc != 6) {
        printUsage(argv[0]);
        return 1;
    }

    try {
        int cacheSize = std::stoi(argv[1]);
        int blockSize = std::stoi(argv[2]);
        int associativity = std::stoi(argv[3]);
        std::string policyStr = argv[4];
        std::string traceFilePath = argv[5];

        ReplacementPolicy policy = parseReplacementPolicy(policyStr);

        Cache cache(cacheSize, blockSize, associativity, policy);
        Simulator simulator(cache, traceFilePath);

        simulator.run();
        simulator.printReport();

    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n\n";
        printUsage(argv[0]);
        return 1;
    }

    return 0;
}

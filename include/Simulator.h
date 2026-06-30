#ifndef SIMULATOR_H
#define SIMULATOR_H

#include <string>
#include "Cache.h"

// Reads a memory trace file (one hexadecimal address per line) and
// drives it through a Cache instance, then reports the final statistics.
class Simulator {
private:
    Cache& cache;
    std::string traceFilePath;

    // Parses a single trace line into an address.
    // Accepts formats like "0x1A2B", "1a2b", with optional surrounding
    // whitespace. Returns false if the line should be skipped
    // (blank line or comment starting with '#').
    static bool parseAddressLine(const std::string& line, uint64_t& addressOut);

public:
    Simulator(Cache& cache, const std::string& traceFilePath);

    // Runs the full simulation. Throws std::runtime_error if the trace
    // file cannot be opened.
    void run();

    // Prints a human-readable summary report to standard output.
    void printReport() const;
};

#endif // SIMULATOR_H

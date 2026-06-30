#include "Simulator.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <iomanip>

Simulator::Simulator(Cache& cache, const std::string& traceFilePath)
    : cache(cache), traceFilePath(traceFilePath) {}

bool Simulator::parseAddressLine(const std::string& line, uint64_t& addressOut) {
    // Trim leading/trailing whitespace.
    size_t start = line.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return false; // blank line
    }
    size_t end = line.find_last_not_of(" \t\r\n");
    std::string trimmed = line.substr(start, end - start + 1);

    if (trimmed.empty() || trimmed[0] == '#') {
        return false; // blank or comment line
    }

    // Strip an optional "0x"/"0X" prefix; std::stoull with base 16 also
    // accepts it directly, but we strip it ourselves to be explicit and
    // to give cleaner error messages.
    std::string hexPart = trimmed;
    if (hexPart.size() > 1 && hexPart[0] == '0' && (hexPart[1] == 'x' || hexPart[1] == 'X')) {
        hexPart = hexPart.substr(2);
    }

    if (hexPart.empty()) {
        throw std::runtime_error("Malformed address on trace line: '" + line + "'");
    }

    try {
        size_t consumed = 0;
        addressOut = std::stoull(hexPart, &consumed, 16);
        if (consumed != hexPart.size()) {
            throw std::runtime_error("Malformed address on trace line: '" + line + "'");
        }
    } catch (const std::exception&) {
        throw std::runtime_error("Malformed address on trace line: '" + line + "'");
    }

    return true;
}

void Simulator::run() {
    std::ifstream traceFile(traceFilePath);
    if (!traceFile.is_open()) {
        throw std::runtime_error("Could not open trace file: " + traceFilePath);
    }

    std::string line;
    int lineNumber = 0;
    while (std::getline(traceFile, line)) {
        ++lineNumber;
        uint64_t address = 0;
        try {
            if (parseAddressLine(line, address)) {
                cache.access(address);
            }
        } catch (const std::exception& ex) {
            std::cerr << "Warning: skipping line " << lineNumber
                      << " (" << ex.what() << ")\n";
        }
    }

    traceFile.close();
}

void Simulator::printReport() const {
    long total = cache.getTotalAccesses();
    long hits = cache.getTotalHits();
    long misses = cache.getTotalMisses();

    double hitRate = (total > 0) ? (100.0 * static_cast<double>(hits) / total) : 0.0;
    double missRate = (total > 0) ? (100.0 * static_cast<double>(misses) / total) : 0.0;

    std::cout << "\n===== Cache Simulation Report =====\n";
    std::cout << "Cache Size     : " << cache.getCacheSize() << " bytes\n";
    std::cout << "Block Size     : " << cache.getBlockSize() << " bytes\n";
    std::cout << "Associativity  : " << cache.getAssociativity()
               << (cache.getAssociativity() == 1 ? " (Direct Mapped)" : "-way Set Associative") << "\n";
    std::cout << "Number of Sets : " << cache.getNumSets() << "\n";
    std::cout << "Replacement    : " << (cache.getPolicy() == ReplacementPolicy::LRU ? "LRU" : "FIFO") << "\n";
    std::cout << "------------------------------------\n";
    std::cout << "Total Accesses : " << total << "\n";
    std::cout << "Cache Hits     : " << hits << "\n";
    std::cout << "Cache Misses   : " << misses << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Hit Rate       : " << hitRate << " %\n";
    std::cout << "Miss Rate      : " << missRate << " %\n";
    std::cout << "====================================\n";
}

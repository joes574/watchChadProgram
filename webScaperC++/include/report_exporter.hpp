#ifndef REPORT_EXPORTER_HPP
#define REPORT_EXPORTER_HPP

#include "watch_item.hpp"
#include "price_analyzer.hpp"
#include <vector>
#include <string>

namespace rolex {

class ReportExporter {
public:
    ReportExporter();

    // Print formatted ANSI terminal table to console
    void printTerminalReport(const std::vector<WatchItem>& listings, const MarketSummary& summary) const;

    // Export listings to JSON file format
    bool exportJSON(const std::string& filePath, const std::vector<WatchItem>& listings, const MarketSummary& summary) const;

    // Export listings to CSV spreadsheet format
    bool exportCSV(const std::string& filePath, const std::vector<WatchItem>& listings) const;

    // Export interactive modern HTML dashboard
    bool exportHTML(const std::string& filePath, const std::vector<WatchItem>& listings, const MarketSummary& summary) const;
};

} // namespace rolex

#endif // REPORT_EXPORTER_HPP

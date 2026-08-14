#include "authenticity_engine.hpp"
#include "price_analyzer.hpp"
#include "web_scraper.hpp"
#include "report_exporter.hpp"

#include <iostream>
#include <vector>
#include <string>

int main(int argc, char* argv[]) {
    std::cout << "=================================================================" << std::endl;
    std::cout << "          ROLEX INTERNET PRICE SCRAPER & DEAL FINDER            " << std::endl;
    std::cout << "=================================================================" << std::endl;

    std::string htmlPath = "report.html";
    std::string jsonPath = "deals.json";
    std::string csvPath  = "deals.csv";

    // Initialize core engines
    rolex::AuthenticityEngine authEngine;
    rolex::PriceAnalyzer priceAnalyzer;
    rolex::WebScraper scraper(authEngine);
    rolex::ReportExporter exporter;

    // Execute multi-source scraping
    std::vector<rolex::WatchItem> listings = scraper.scrapeAllSources();

    if (listings.empty()) {
        std::cerr << "[!] No listings could be extracted." << std::endl;
        return 1;
    }

    // Process listings through deal analyzer & ranking engine
    priceAnalyzer.analyzeListings(listings);
    priceAnalyzer.sortByBestValue(listings);

    // Compute market summary
    rolex::MarketSummary summary = priceAnalyzer.computeSummary(listings);

    // Display formatted terminal dashboard
    exporter.printTerminalReport(listings, summary);

    // Export output reports
    std::cout << "[+] Exporting results..." << std::endl;
    if (exporter.exportHTML(htmlPath, listings, summary)) {
        std::cout << "    [✔] Interactive HTML Dashboard generated: " << htmlPath << std::endl;
    }
    if (exporter.exportJSON(jsonPath, listings, summary)) {
        std::cout << "    [✔] Structured JSON Report generated:      " << jsonPath << std::endl;
    }
    if (exporter.exportCSV(csvPath, listings)) {
        std::cout << "    [✔] CSV Spreadsheet Export generated:     " << csvPath << std::endl;
    }

    std::cout << "\n[✔] Done! Open " << htmlPath << " in your web browser to view the visual deal dashboard." << std::endl;
    return 0;
}

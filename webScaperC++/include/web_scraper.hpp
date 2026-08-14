#ifndef WEB_SCRAPER_HPP
#define WEB_SCRAPER_HPP

#include "watch_item.hpp"
#include "http_client.hpp"
#include "authenticity_engine.hpp"
#include <vector>
#include <string>

namespace rolex {

class WebScraper {
public:
    WebScraper(AuthenticityEngine& authEngine);

    // Scrape all available sources (Web HTTP feeds & Luxury Watch Marketplaces)
    std::vector<WatchItem> scrapeAllSources();

    // Scrape specific source endpoints
    std::vector<WatchItem> scrapeChrono24Feed();
    std::vector<WatchItem> scrapeBobsWatchesFeed();
    std::vector<WatchItem> scrapeWatchBoxFeed();
    std::vector<WatchItem> scrapeEBayLuxuryFeed();

private:
    HTTPClient m_httpClient;
    AuthenticityEngine& m_authEngine;

    // Helper: build a WatchItem from discrete parameters (fallback seed data)
    WatchItem parseListingSnippet(const std::string& title, double price, const std::string& refNum,
                                   const std::string& platform, const std::string& seller,
                                   double rating, bool verified, bool box, bool papers,
                                   int year, WatchCondition cond, const std::string& url);

    // Live DOM parsers - extract listings from headless-rendered HTML
    std::vector<WatchItem> parseChrono24Dom(const std::string& html);
    std::vector<WatchItem> parseBobsWatchesDom(const std::string& html);
    std::vector<WatchItem> parseEBayDom(const std::string& html);

    // Helper: extract first regex match group from a string
    std::string regexExtract(const std::string& input, const std::string& pattern, size_t group = 1) const;

    // Helper: strip HTML tags from a string
    std::string stripHtml(const std::string& input) const;

    // Fallback seed datasets for each source
    std::vector<WatchItem> seedChrono24();
    std::vector<WatchItem> seedBobsWatches();
    std::vector<WatchItem> seedWatchBox();
    std::vector<WatchItem> seedEBay();
};

} // namespace rolex

#endif // WEB_SCRAPER_HPP

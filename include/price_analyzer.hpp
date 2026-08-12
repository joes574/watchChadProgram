#ifndef PRICE_ANALYZER_HPP
#define PRICE_ANALYZER_HPP

#include "watch_item.hpp"
#include <vector>

namespace rolex {

struct MarketSummary {
    size_t totalListingsParsed{0};
    size_t authenticListingsCount{0};
    size_t suspiciousListingsCount{0};
    double averagePriceUSD{0.0};
    double lowestAuthenticPriceUSD{0.0};
    std::string topDealModel;
    std::string topDealRef;
    double topDealSavingsUSD{0.0};
};

class PriceAnalyzer {
public:
    PriceAnalyzer();

    // Analyze listings: compute discounts, deal ratings, and highlight factors
    void analyzeListings(std::vector<WatchItem>& listings);

    // Sort listings in-place by deal quality (Superb/Great deals first, then fair price)
    void sortByBestValue(std::vector<WatchItem>& listings);

    // Compute market summary metrics across all parsed listings
    MarketSummary computeSummary(const std::vector<WatchItem>& listings) const;
};

} // namespace rolex

#endif // PRICE_ANALYZER_HPP

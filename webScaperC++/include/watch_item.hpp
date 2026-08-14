#ifndef WATCH_ITEM_HPP
#define WATCH_ITEM_HPP

#include <string>
#include <vector>
#include <iomanip>
#include <sstream>

namespace rolex {

enum class WatchCondition {
    Unworn,
    Mint,
    Excellent,
    Good,
    Fair,
    Unknown
};

enum class DealRating {
    SuperbDeal,  // > 15% below market & verified authentic
    GreatDeal,   // 8-15% below market
    FairPrice,   // Market value (+/- 7%)
    Overpriced,  // > 8% above market
    Suspicious   // Price too low to be authentic or bad indicators
};

struct WatchItem {
    std::string brand;
    std::string id;
    std::string modelName;       // e.g. "Submariner Date", "Daytona", "GMT-Master II"
    std::string referenceNumber; // e.g. "116610LN", "116500LN", "126710BLRO"
    double priceUSD{0.0};
    double estimatedMarketValueUSD{0.0};
    std::string sellerName;
    std::string platform;        // e.g. "Chrono24", "Bob's Watches", "WatchBox", "eBay"
    double sellerRating{0.0};    // 0.0 - 5.0
    bool sellerVerified{false};
    bool boxIncluded{false};
    bool papersIncluded{false};
    int yearProduced{0};
    WatchCondition condition{WatchCondition::Unknown};
    std::string listingUrl;
    std::string imageUrl;
    
    // Calculated Analysis Metrics
    double authenticityScore{0.0}; // 0 - 100%
    double priceDiscountPct{0.0};  // e.g. +12.5% means 12.5% below market value
    DealRating dealRating{DealRating::FairPrice};
    
    // Watch Quality / Desirability Score (0 - 100)
    double watchScore{0.0};
    std::string watchScoreBadge;

    std::vector<std::string> authenticityFlags;
    std::vector<std::string> dealHighlights;

    std::string conditionToString() const {
        switch (condition) {
            case WatchCondition::Unworn: return "Unworn / New";
            case WatchCondition::Mint: return "Mint";
            case WatchCondition::Excellent: return "Excellent";
            case WatchCondition::Good: return "Good";
            case WatchCondition::Fair: return "Fair";
            default: return "Unknown";
        }
    }

    std::string dealRatingToString() const {
        switch (dealRating) {
            case DealRating::SuperbDeal: return "SUPERB DEAL";
            case DealRating::GreatDeal:  return "GREAT DEAL";
            case DealRating::FairPrice:  return "FAIR PRICE";
            case DealRating::Overpriced: return "OVERPRICED";
            case DealRating::Suspicious: return "SUSPICIOUS / RISK";
            default: return "N/A";
        }
    }

    std::string formatPrice(double amount) const {
        std::ostringstream oss;
        oss << "$" << std::fixed << std::setprecision(0) << amount;
        return oss.str();
    }
};

} // namespace rolex

#endif // WATCH_ITEM_HPP

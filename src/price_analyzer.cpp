#include "price_analyzer.hpp"
#include <algorithm>
#include <sstream>
#include <iomanip>

namespace rolex {

PriceAnalyzer::PriceAnalyzer() {}

void PriceAnalyzer::analyzeListings(std::vector<WatchItem>& listings) {
    for (auto& item : listings) {
        item.dealHighlights.clear();

        if (item.estimatedMarketValueUSD <= 0.0) {
            item.estimatedMarketValueUSD = item.priceUSD;
        }

        double diff = item.estimatedMarketValueUSD - item.priceUSD;
        item.priceDiscountPct = (diff / item.estimatedMarketValueUSD) * 100.0;

        // Deal Rating Classification
        if (item.authenticityScore < 45.0 || item.priceDiscountPct > 65.0) {
            item.dealRating = DealRating::Suspicious;
            item.dealHighlights.push_back("FLAGGED: High replica/counterfeit risk - price or seller indicators failed");
        } else if (item.priceDiscountPct >= 12.0 && item.authenticityScore >= 75.0) {
            item.dealRating = DealRating::SuperbDeal;
            std::ostringstream oss;
            oss << "Save $" << std::fixed << std::setprecision(0) << diff << " (" << std::setprecision(1) << item.priceDiscountPct << "% below market)";
            item.dealHighlights.push_back(oss.str());
            item.dealHighlights.push_back("Verified authentic set with high deal score");
        } else if (item.priceDiscountPct >= 6.0 && item.authenticityScore >= 65.0) {
            item.dealRating = DealRating::GreatDeal;
            std::ostringstream oss;
            oss << "Save $" << std::fixed << std::setprecision(0) << diff << " (" << std::setprecision(1) << item.priceDiscountPct << "% below market)";
            item.dealHighlights.push_back(oss.str());
        } else if (item.priceDiscountPct >= -6.0) {
            item.dealRating = DealRating::FairPrice;
            item.dealHighlights.push_back("Priced within standard market value tier");
        } else {
            item.dealRating = DealRating::Overpriced;
            std::ostringstream oss;
            oss << "Priced $" << std::fixed << std::setprecision(0) << std::abs(diff) << " above market baseline";
            item.dealHighlights.push_back(oss.str());
        }
    }
}

void PriceAnalyzer::sortByBestValue(std::vector<WatchItem>& listings) {
    std::sort(listings.begin(), listings.end(), [](const WatchItem& a, const WatchItem& b) {
        // Priority 1: Exclude suspicious items to the bottom
        bool aSusp = (a.dealRating == DealRating::Suspicious);
        bool bSusp = (b.dealRating == DealRating::Suspicious);
        if (aSusp != bSusp) return !aSusp; // Non-suspicious first

        // Priority 2: Rating tier weight
        int aWeight = static_cast<int>(a.dealRating);
        int bWeight = static_cast<int>(b.dealRating);
        if (aWeight != bWeight) return aWeight < bWeight;

        // Priority 3: Combined score = discount percentage + authenticity score weight
        double aScore = a.priceDiscountPct * 0.6 + a.authenticityScore * 0.4;
        double bScore = b.priceDiscountPct * 0.6 + b.authenticityScore * 0.4;
        return aScore > bScore;
    });
}

MarketSummary PriceAnalyzer::computeSummary(const std::vector<WatchItem>& listings) const {
    MarketSummary summary;
    summary.totalListingsParsed = listings.size();

    double totalPriceSum = 0.0;
    double maxSavings = -1.0;
    double lowestAuthPrice = 999999.0;

    for (const auto& item : listings) {
        if (item.dealRating == DealRating::Suspicious) {
            summary.suspiciousListingsCount++;
            continue;
        }

        summary.authenticListingsCount++;
        totalPriceSum += item.priceUSD;

        if (item.priceUSD < lowestAuthPrice) {
            lowestAuthPrice = item.priceUSD;
        }

        double savings = item.estimatedMarketValueUSD - item.priceUSD;
        if (savings > maxSavings && item.authenticityScore >= 70.0) {
            maxSavings = savings;
            summary.topDealModel = item.modelName;
            summary.topDealRef = item.referenceNumber;
            summary.topDealSavingsUSD = savings;
        }
    }

    if (summary.authenticListingsCount > 0) {
        summary.averagePriceUSD = totalPriceSum / summary.authenticListingsCount;
        summary.lowestAuthenticPriceUSD = lowestAuthPrice;
    }

    return summary;
}

} // namespace rolex

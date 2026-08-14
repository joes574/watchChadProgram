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

        // 1. Deal Rating Classification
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

        // 2. Watch Rating & Desirability Score (0 - 100 Points)
        if (item.dealRating == DealRating::Suspicious) {
            item.watchScore = 0.0;
            item.watchScoreBadge = "FLAGGED / RISK";
        } else {
            double score = 0.0;

            // Factor A: Horological Prestige & Model Tier (Max 35 pts)
            std::string ref = item.referenceNumber;
            if (ref == "116500LN" || ref == "126500LN" || ref == "126710BLRO" || ref == "126710BLNR" || 
                ref == "228238"   || ref == "228235"   || ref == "126610LV"   || ref == "16610LV"   || ref == "326934") {
                score += 35.0; // S-Tier Grails & Holy Grails
            } else if (ref == "116610LN" || ref == "126610LN" || ref == "114060"   || ref == "124060" ||
                       ref == "14270"    || ref == "124270"   || ref == "126334"   || ref == "126600" || ref == "126622") {
                score += 30.0; // A-Tier Iconic Classics
            } else if (ref == "116900" || ref == "126900" || ref == "116400GV" || ref == "126000" || ref == "16233" || ref == "16570") {
                score += 25.0; // B-Tier Popular Classics
            } else {
                score += 20.0; // Standard Rolex Tier
            }

            // Factor B: Authenticity & Trust (Max 25 pts)
            score += (item.authenticityScore / 100.0) * 25.0;

            // Factor C: Deal Savings & Value (Max 20 pts)
            if (item.priceDiscountPct >= 15.0) score += 20.0;
            else if (item.priceDiscountPct >= 10.0) score += 16.0;
            else if (item.priceDiscountPct >= 5.0) score += 12.0;
            else if (item.priceDiscountPct >= 0.0) score += 8.0;
            else score += 4.0;

            // Factor D: Condition & Full Set (Box & Papers) (Max 20 pts)
            if (item.condition == WatchCondition::Unworn) score += 8.0;
            else if (item.condition == WatchCondition::Mint) score += 7.0;
            else if (item.condition == WatchCondition::Excellent) score += 6.0;
            else score += 4.0;

            if (item.boxIncluded && item.papersIncluded) score += 12.0; // Full collector set
            else if (item.papersIncluded) score += 8.0;
            else if (item.boxIncluded) score += 4.0;

            item.watchScore = std::min(100.0, score);

            if (item.watchScore >= 90.0) item.watchScoreBadge = "S-Tier Grail (Masterpiece)";
            else if (item.watchScore >= 80.0) item.watchScoreBadge = "A-Tier Premium Icon";
            else if (item.watchScore >= 70.0) item.watchScoreBadge = "B-Tier Great Value";
            else item.watchScoreBadge = "C-Tier Standard";
        }
    }
}

void PriceAnalyzer::sortByBestValue(std::vector<WatchItem>& listings) {
    // Sort in-place based on Watch Desirability & Quality Score ("How good of a watch it is")
    std::sort(listings.begin(), listings.end(), [](const WatchItem& a, const WatchItem& b) {
        // Exclude suspicious items to bottom
        bool aSusp = (a.dealRating == DealRating::Suspicious);
        bool bSusp = (b.dealRating == DealRating::Suspicious);
        if (aSusp != bSusp) return !aSusp;

        // Primary: Watch Quality / Desirability Score (highest first)
        if (std::abs(a.watchScore - b.watchScore) > 0.01) {
            return a.watchScore > b.watchScore;
        }

        // Secondary: Deal discount percentage
        return a.priceDiscountPct > b.priceDiscountPct;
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

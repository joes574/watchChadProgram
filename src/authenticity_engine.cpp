#include "authenticity_engine.hpp"
#include <algorithm>

namespace rolex {

AuthenticityEngine::AuthenticityEngine() {
    initializeDefaultBaselines();
}

void AuthenticityEngine::initializeDefaultBaselines() {
    // Current fair market value baselines (USD) for key authentic Rolex reference numbers
    m_marketBaselines["116610LN"] = 13500.0; // Submariner Date 40mm Ceramic
    m_marketBaselines["126610LN"] = 14200.0; // Submariner Date 41mm
    m_marketBaselines["116500LN"] = 27500.0; // Daytona Ceramic White "Panda" / Black
    m_marketBaselines["126500LN"] = 29000.0; // New Daytona 126500LN
    m_marketBaselines["126710BLRO"] = 19800.0; // GMT-Master II "Pepsi"
    m_marketBaselines["126710BLNR"] = 16500.0; // GMT-Master II "Batman/Batgirl"
    m_marketBaselines["126334"]   = 12500.0; // Datejust 41 Fluted Bezel Jubilee
    m_marketBaselines["228238"]   = 41000.0; // Day-Date 40 Yellow Gold President
    m_marketBaselines["124270"]   = 8200.0;  // Explorer I 36mm
    m_marketBaselines["14270"]    = 7800.0;  // Used Rolex Explorer 36 Black Arabic Dial
    m_marketBaselines["114270"]   = 7200.0;  // Rolex Explorer 36mm
    m_marketBaselines["126610LV"] = 15500.0; // Submariner Date "Starbucks"
    m_marketBaselines["116900"]   = 7500.0;  // Air-King 40mm
    m_marketBaselines["126200"]   = 7600.0;  // Datejust 36 Smooth Bezel
    m_marketBaselines["126622"]   = 13200.0; // Yacht-Master 40 Rhodium
    m_marketBaselines["126600"]   = 12800.0; // Sea-Dweller 43mm Red Line
    m_marketBaselines["126000"]   = 6800.0;  // Oyster Perpetual 36
    m_marketBaselines["114060"]   = 11500.0; // Submariner No Date 40mm
    m_marketBaselines["126720VTNR"] = 18500.0; // GMT-Master II "Sprite" Left-Hand
    m_marketBaselines["326934"]   = 20500.0; // Sky-Dweller Blue Dial
    m_marketBaselines["16610LV"]  = 15200.0; // Submariner Date "Kermit" 40mm
    m_marketBaselines["116400GV"] = 10800.0; // Milgauss Z-Blue Dial
    m_marketBaselines["16233"]    = 6800.0;  // Datejust 36 Two-Tone 18k/SS
}

void AuthenticityEngine::setMarketBaselinePrice(const std::string& refNum, double baselinePriceUSD) {
    m_marketBaselines[refNum] = baselinePriceUSD;
}

double AuthenticityEngine::getMarketBaselinePrice(const std::string& refNum) const {
    auto it = m_marketBaselines.find(refNum);
    if (it != m_marketBaselines.end()) {
        return it->second;
    }
    return 12000.0; // Fallback default estimate if ref unknown
}

void AuthenticityEngine::evaluateAuthenticity(WatchItem& item) {
    item.authenticityFlags.clear();
    double score = 50.0; // Base baseline score

    double marketPrice = getMarketBaselinePrice(item.referenceNumber);
    item.estimatedMarketValueUSD = marketPrice;

    // 1. Price Outlier Safeguard (Crucial Counterfeit Risk Check)
    if (item.priceUSD < (marketPrice * 0.40)) {
        score -= 45.0;
        item.authenticityFlags.push_back("CRITICAL RISK: Price < 40% of market value (High Replica/Fake Probability)");
    } else if (item.priceUSD < (marketPrice * 0.65)) {
        score -= 25.0;
        item.authenticityFlags.push_back("WARNING: Unusually low price (Verify seller background)");
    } else {
        score += 15.0;
        item.authenticityFlags.push_back("Price aligns with authentic pre-owned market brackets");
    }

    // 2. Box & Papers Verification
    if (item.boxIncluded && item.papersIncluded) {
        score += 25.0;
        item.authenticityFlags.push_back("Full Set: Original Box & Warranty Papers present (+25% trust)");
    } else if (item.papersIncluded) {
        score += 15.0;
        item.authenticityFlags.push_back("Warranty Papers present (+15% trust)");
    } else if (item.boxIncluded) {
        score += 5.0;
        item.authenticityFlags.push_back("Original Box included");
    } else {
        item.authenticityFlags.push_back("Naked Watch (No original box/papers - inspect serial & movement)");
    }

    // 3. Seller Trust & Platform Reputation
    if (item.sellerVerified) {
        score += 10.0;
        item.authenticityFlags.push_back("Seller is platform-verified dealer");
    }
    if (item.sellerRating >= 4.7) {
        score += 10.0;
        item.authenticityFlags.push_back("Top Tier Seller Rating (" + std::to_string(item.sellerRating).substr(0, 3) + "/5.0)");
    } else if (item.sellerRating < 3.5 && item.sellerRating > 0.0) {
        score -= 15.0;
        item.authenticityFlags.push_back("Low Seller Rating - Proceed with caution");
    }

    // 4. Recognized Platform Trust
    if (item.platform == "Bob's Watches" || item.platform == "WatchBox" || item.platform == "Chrono24 (Buyer Protection)") {
        score += 10.0;
        item.authenticityFlags.push_back("Established Luxury Watch Specialist Platform (" + item.platform + ")");
    }

    // Bound score between 0.0 and 100.0
    item.authenticityScore = std::max(0.0, std::min(100.0, score));
}

} // namespace rolex

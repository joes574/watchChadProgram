#include "authenticity_engine.hpp"
#include <algorithm>

namespace rolex {

AuthenticityEngine::AuthenticityEngine() {
    initializeDefaultBaselines();
}

void AuthenticityEngine::initializeDefaultBaselines() {
    // Current fair market value baselines (USD) for authentic Rolex reference numbers
    // 1. Daytona Collection
    m_marketBaselines["116500LN"] = 27500.0; // Daytona Ceramic Steel White "Panda" / Black
    m_marketBaselines["126500LN"] = 29000.0; // Daytona Ceramic 40mm New Generation
    m_marketBaselines["116520"]   = 19500.0; // Daytona Stainless Steel Steel Bezel
    m_marketBaselines["116508"]   = 42000.0; // Daytona 18k Yellow Gold Green Dial ("John Mayer")
    m_marketBaselines["116519LN"] = 36500.0; // Daytona 18k White Gold Oysterflex

    // 2. Submariner Collection
    m_marketBaselines["116610LN"] = 13500.0; // Submariner Date 40mm Ceramic
    m_marketBaselines["126610LN"] = 14200.0; // Submariner Date 41mm Ceramic
    m_marketBaselines["126610LV"] = 15500.0; // Submariner Date "Starbucks" Green Bezel
    m_marketBaselines["16610LV"]  = 15200.0; // Submariner Date 50th Anniversary "Kermit"
    m_marketBaselines["114060"]   = 11500.0; // Submariner No Date 40mm Ceramic
    m_marketBaselines["124060"]   = 12200.0; // Submariner No Date 41mm Ceramic
    m_marketBaselines["16610"]    = 9800.0;  // Submariner Date Aluminum Bezel Neo-Vintage
    m_marketBaselines["5513"]     = 14500.0; // Submariner Vintage Matte Dial 1970s

    // 3. GMT-Master II Collection
    m_marketBaselines["126710BLRO"] = 19800.0; // GMT-Master II "Pepsi" Jubilee/Oyster
    m_marketBaselines["126710BLNR"] = 16500.0; // GMT-Master II "Batgirl / Batman" Jubilee
    m_marketBaselines["116710BLNR"] = 14800.0; // GMT-Master II "Batman" Original Ceramic
    m_marketBaselines["126720VTNR"] = 18500.0; // GMT-Master II "Sprite" Left-Handed
    m_marketBaselines["126711CHNR"] = 18200.0; // GMT-Master II "Root Beer" Two-Tone Everose
    m_marketBaselines["16710"]      = 13800.0; // GMT-Master II Neo-Vintage Pepsi/Coke

    // 4. Explorer & Explorer II Collection
    m_marketBaselines["14270"]    = 7800.0;  // Used Rolex Explorer 36 Black Arabic Dial
    m_marketBaselines["124270"]   = 8200.0;  // Explorer I 36mm Caliber 3230
    m_marketBaselines["114270"]   = 7200.0;  // Explorer I 36mm Caliber 3130
    m_marketBaselines["226570"]   = 10500.0; // Explorer II 42mm Polar White / Black
    m_marketBaselines["16570"]    = 8400.0;  // Explorer II 40mm Neo-Vintage Polar White

    // 5. Datejust & Day-Date Collection
    m_marketBaselines["126334"]   = 12500.0; // Datejust 41 Fluted Bezel Blue/Green Jubilee
    m_marketBaselines["126234"]   = 10200.0; // Datejust 36 Fluted Bezel Mint Green
    m_marketBaselines["126200"]   = 7600.0;  // Datejust 36 Smooth Bezel Oyster
    m_marketBaselines["16233"]    = 6800.0;  // Datejust 36 Two-Tone 18k Yellow Gold/Steel
    m_marketBaselines["228238"]   = 41000.0; // Day-Date 40 Yellow Gold President
    m_marketBaselines["228235"]   = 44500.0; // Day-Date 40 Everose Gold Olive Green Dial
    m_marketBaselines["18238"]    = 17500.0; // Day-Date 36 Vintage 18k Yellow Gold

    // 6. Sea-Dweller & Deepsea Collection
    m_marketBaselines["126600"]   = 12800.0; // Sea-Dweller 43mm Single Red
    m_marketBaselines["136660"]   = 14500.0; // Deepsea 44mm James Cameron D-Blue
    m_marketBaselines["16600"]    = 9200.0;  // Sea-Dweller 40mm Neo-Vintage

    // 7. Yacht-Master & Sky-Dweller Collection
    m_marketBaselines["126622"]   = 13200.0; // Yacht-Master 40 Rhodium / Blue Platinum Bezel
    m_marketBaselines["226659"]   = 28500.0; // Yacht-Master 42 18k White Gold Oysterflex
    m_marketBaselines["326934"]   = 20500.0; // Sky-Dweller Blue / Bright Black Dial
    m_marketBaselines["326938"]   = 43000.0; // Sky-Dweller 18k Yellow Gold Jubilee

    // 8. Air-King, Milgauss, Oyster Perpetual
    m_marketBaselines["116900"]   = 7500.0;  // Air-King 40mm
    m_marketBaselines["126900"]   = 8400.0;  // Air-King 40mm Crown Guard New Gen
    m_marketBaselines["116400GV"] = 10800.0; // Milgauss Z-Blue Dial Green Sapphire
    m_marketBaselines["126000"]   = 6800.0;  // Oyster Perpetual 36 Bright Blue
    m_marketBaselines["124300"]   = 8900.0;  // Oyster Perpetual 41 Green / Celebration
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

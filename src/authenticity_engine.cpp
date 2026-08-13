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

    // 9. Other Brands
    m_marketBaselines["15500ST"]   = 32000.0; // AP Royal Oak
    m_marketBaselines["15710ST"]   = 24500.0; // AP Royal Oak Offshore Diver
    m_marketBaselines["16202ST"]   = 38000.0; // AP Royal Oak Jumbo
    m_marketBaselines["26470ST"]   = 22000.0; // AP Royal Oak Offshore Chrono
    m_marketBaselines["BN0150-28E"] = 250.0;  // Citizen Promaster Diver
    m_marketBaselines["NJ0150-81X"] = 350.0;  // Citizen Tsuyosa
    m_marketBaselines["JY8020-52E"] = 600.0;  // Citizen Promaster Skyhawk
    m_marketBaselines["BM8180-03E"] = 140.0;  // Citizen Eco-Drive Garrison
    m_marketBaselines["SO33M100"]  = 350.0;   // Swatch Moonswatch Moon
    m_marketBaselines["SO33N100"]  = 420.0;   // Swatch Moonswatch Neptune
    m_marketBaselines["YIS401G"]   = 215.0;   // Swatch Sistem51
    m_marketBaselines["GB743"]     = 65.0;    // Swatch Once Again
    m_marketBaselines["TW2T80700V3"]= 179.0;  // Timex Q
    m_marketBaselines["TW2P97500"] = 80.0;    // Timex Weekender
    m_marketBaselines["TW2U04300"] = 139.0;   // Timex Waterbury
    m_marketBaselines["TW4B04700"] = 55.0;    // Timex Expedition
}

void AuthenticityEngine::setMarketBaselinePrice(const std::string& refNum, double baselinePriceUSD) {
    m_marketBaselines[refNum] = baselinePriceUSD;
}

double AuthenticityEngine::getMarketBaselinePrice(const std::string& modelName, const std::string& refNum, const std::string& brand) const {
    // 1. Direct reference number match
    if (!refNum.empty()) {
        auto it = m_marketBaselines.find(refNum);
        if (it != m_marketBaselines.end()) {
            return it->second;
        }
    }

    // 2. Product Name / Title pattern matching
    std::string nameLower = modelName;
    std::transform(nameLower.begin(), nameLower.end(), nameLower.begin(), ::tolower);

    if (nameLower.find("daytona") != std::string::npos) {
        if (nameLower.find("john mayer") != std::string::npos || nameLower.find("116508") != std::string::npos) return 42000.0;
        if (nameLower.find("oysterflex") != std::string::npos || nameLower.find("white gold") != std::string::npos) return 36500.0;
        if (nameLower.find("panda") != std::string::npos || nameLower.find("116500") != std::string::npos) return 27500.0;
        if (nameLower.find("126500") != std::string::npos) return 29000.0;
        return 22000.0;
    }
    if (nameLower.find("day-date") != std::string::npos || nameLower.find("president") != std::string::npos) {
        if (nameLower.find("everose") != std::string::npos || nameLower.find("228235") != std::string::npos) return 44500.0;
        if (nameLower.find("yellow gold") != std::string::npos || nameLower.find("228238") != std::string::npos) return 41000.0;
        return 25000.0;
    }
    if (nameLower.find("gmt-master") != std::string::npos || nameLower.find("gmt master") != std::string::npos) {
        if (nameLower.find("pepsi") != std::string::npos) return 19800.0;
        if (nameLower.find("sprite") != std::string::npos) return 18500.0;
        if (nameLower.find("root beer") != std::string::npos) return 18200.0;
        if (nameLower.find("batgirl") != std::string::npos || nameLower.find("batman") != std::string::npos) return 16500.0;
        return 16000.0;
    }
    if (nameLower.find("submariner") != std::string::npos) {
        if (nameLower.find("starbucks") != std::string::npos || nameLower.find("126610lv") != std::string::npos) return 15500.0;
        if (nameLower.find("kermit") != std::string::npos || nameLower.find("16610lv") != std::string::npos) return 15200.0;
        if (nameLower.find("no date") != std::string::npos) return 11500.0;
        return 13500.0;
    }
    if (nameLower.find("explorer") != std::string::npos) {
        if (nameLower.find("explorer ii") != std::string::npos) return 9800.0;
        return 7800.0;
    }
    if (nameLower.find("sky-dweller") != std::string::npos) return 20500.0;
    if (nameLower.find("yacht-master") != std::string::npos) return 13200.0;
    if (nameLower.find("sea-dweller") != std::string::npos) return 12800.0;
    if (nameLower.find("datejust") != std::string::npos) return 11000.0;
    if (nameLower.find("air-king") != std::string::npos) return 7500.0;
    if (nameLower.find("milgauss") != std::string::npos) return 10800.0;
    if (nameLower.find("oyster perpetual") != std::string::npos) return 7200.0;

    std::string bLower = brand;
    std::transform(bLower.begin(), bLower.end(), bLower.begin(), ::tolower);
    if (bLower == "audemars piguet" || bLower == "ap") return 35000.0;
    if (bLower == "citizen") return 300.0;
    if (bLower == "swatch") return 150.0;
    if (bLower == "timex") return 80.0;
    if (bLower == "rolex") return 12000.0;

    return 5000.0; // Fallback default estimate for unknown brands
}

void AuthenticityEngine::evaluateAuthenticity(WatchItem& item) {
    item.authenticityFlags.clear();
    double score = 50.0; // Base baseline score

    double marketPrice = getMarketBaselinePrice(item.modelName, item.referenceNumber, item.brand);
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

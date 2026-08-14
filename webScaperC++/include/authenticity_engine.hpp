#ifndef AUTHENTICITY_ENGINE_HPP
#define AUTHENTICITY_ENGINE_HPP

#include "watch_item.hpp"
#include <map>
#include <string>

namespace rolex {

class AuthenticityEngine {
public:
    AuthenticityEngine();

    // Evaluate authenticity confidence score and populate authenticityFlags
    void evaluateAuthenticity(WatchItem& item);

    // Register standard Rolex reference model baselines
    void setMarketBaselinePrice(const std::string& refNum, double baselinePriceUSD);

    // Get current baseline market price matching by Product Name, Reference Number, and Brand
    double getMarketBaselinePrice(const std::string& modelName, const std::string& refNum, const std::string& brand) const;

private:
    std::map<std::string, double> m_marketBaselines;
    void initializeDefaultBaselines();
};

} // namespace rolex

#endif // AUTHENTICITY_ENGINE_HPP

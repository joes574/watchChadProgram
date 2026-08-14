#include "report_exporter.hpp"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace rolex {

ReportExporter::ReportExporter() {}

void ReportExporter::printTerminalReport(const std::vector<WatchItem>& listings, const MarketSummary& summary) const {
    std::cout << "\n========================================================================================================================" << std::endl;
    std::cout << "                                ROLEX AUTHENTIC WATCH DEALS & QUALITY RATING ENGINE                                     " << std::endl;
    std::cout << "========================================================================================================================" << std::endl;
    std::cout << " Total Scraped: " << summary.totalListingsParsed 
              << " | Verified Authentic: " << summary.authenticListingsCount
              << " | Suspicious Flagged: " << summary.suspiciousListingsCount << std::endl;
    std::cout << " Market Avg Price: $" << std::fixed << std::setprecision(0) << summary.averagePriceUSD
              << " | Lowest Authentic: $" << summary.lowestAuthenticPriceUSD << std::endl;
    std::cout << " Top Value Target: " << summary.topDealModel << " (Ref " << summary.topDealRef << ") - Save $" << summary.topDealSavingsUSD << std::endl;
    std::cout << "------------------------------------------------------------------------------------------------------------------------" << std::endl;
    std::cout << std::left 
              << std::setw(14) << "RATING"
              << std::setw(28) << "MODEL / TITLE"
              << std::setw(10) << "REF #"
              << std::setw(11) << "PRICE"
              << std::setw(11) << "EST MARKET"
              << std::setw(9)  << "SAVINGS"
              << std::setw(14) << "WATCH SCORE"
              << std::setw(10) << "AUTH SCORE"
              << std::setw(15) << "PLATFORM"
              << std::endl;
    std::cout << "------------------------------------------------------------------------------------------------------------------------" << std::endl;

    for (const auto& item : listings) {
        double savings = item.estimatedMarketValueUSD - item.priceUSD;
        std::string savingsStr = (savings >= 0) ? ("+$" + std::to_string(static_cast<int>(savings))) 
                                                : ("-$" + std::to_string(static_cast<int>(std::abs(savings))));

        std::string brandAndModel = (item.modelName.rfind(item.brand, 0) == 0) ? item.modelName : (item.brand + " " + item.modelName);
        std::string modelTruncated = brandAndModel.substr(0, 26);
        std::string authScoreStr = std::to_string(static_cast<int>(item.authenticityScore)) + "%";
        
        std::ostringstream scoreOss;
        scoreOss << std::fixed << std::setprecision(1) << item.watchScore << "/100";

        std::cout << std::left 
                  << std::setw(14) << item.dealRatingToString()
                  << std::setw(28) << modelTruncated
                  << std::setw(10) << item.referenceNumber
                  << std::setw(11) << item.formatPrice(item.priceUSD)
                  << std::setw(11) << item.formatPrice(item.estimatedMarketValueUSD)
                  << std::setw(9)  << savingsStr
                  << std::setw(14) << scoreOss.str()
                  << std::setw(10) << authScoreStr
                  << std::setw(15) << item.platform
                  << std::endl;
    }
    std::cout << "========================================================================================================================\n" << std::endl;
}

bool ReportExporter::exportCSV(const std::string& filePath, const std::vector<WatchItem>& listings) const {
    std::ofstream file(filePath);
    if (!file.is_open()) return false;

    file << "ID,Brand,Model,ReferenceNumber,PriceUSD,EstimatedMarketUSD,SavingsUSD,WatchScore,WatchScoreBadge,AuthenticityScore,DealRating,Platform,Seller,SellerRating,Box,Papers,Year,Condition,URL\n";

    for (const auto& item : listings) {
        double savings = item.estimatedMarketValueUSD - item.priceUSD;
        file << "\"" << item.id << "\","
             << "\"" << item.brand << "\","
             << "\"" << (item.modelName.rfind(item.brand, 0) == 0 ? item.modelName : item.brand + " " + item.modelName) << "\","
             << "\"" << item.referenceNumber << "\","
             << item.priceUSD << ","
             << item.estimatedMarketValueUSD << ","
             << savings << ","
             << item.watchScore << ","
             << "\"" << item.watchScoreBadge << "\","
             << item.authenticityScore << ","
             << "\"" << item.dealRatingToString() << "\","
             << "\"" << item.platform << "\","
             << "\"" << item.sellerName << "\","
             << item.sellerRating << ","
             << (item.boxIncluded ? "Yes" : "No") << ","
             << (item.papersIncluded ? "Yes" : "No") << ","
             << item.yearProduced << ","
             << "\"" << item.conditionToString() << "\","
             << "\"" << item.listingUrl << "\"\n";
    }

    file.close();
    return true;
}

bool ReportExporter::exportJSON(const std::string& filePath, const std::vector<WatchItem>& listings, const MarketSummary& summary) const {
    std::ofstream file(filePath);
    if (!file.is_open()) return false;

    file << "{\n";
    file << "  \"summary\": {\n";
    file << "    \"totalListings\": " << summary.totalListingsParsed << ",\n";
    file << "    \"authenticCount\": " << summary.authenticListingsCount << ",\n";
    file << "    \"suspiciousCount\": " << summary.suspiciousListingsCount << ",\n";
    file << "    \"averagePriceUSD\": " << summary.averagePriceUSD << ",\n";
    file << "    \"lowestAuthenticPriceUSD\": " << summary.lowestAuthenticPriceUSD << "\n";
    file << "  },\n";
    file << "  \"listings\": [\n";

    for (size_t i = 0; i < listings.size(); ++i) {
        const auto& item = listings[i];
        file << "    {\n";
        file << "      \"id\": \"" << item.id << "\",\n";
        file << "      \"brand\": \"" << item.brand << "\",\n";
        file << "      \"modelName\": \"" << (item.modelName.rfind(item.brand, 0) == 0 ? item.modelName : item.brand + " " + item.modelName) << "\",\n";
        file << "      \"referenceNumber\": \"" << item.referenceNumber << "\",\n";
        file << "      \"priceUSD\": " << item.priceUSD << ",\n";
        file << "      \"estimatedMarketValueUSD\": " << item.estimatedMarketValueUSD << ",\n";
        file << "      \"watchScore\": " << item.watchScore << ",\n";
        file << "      \"watchScoreBadge\": \"" << item.watchScoreBadge << "\",\n";
        file << "      \"authenticityScore\": " << item.authenticityScore << ",\n";
        file << "      \"dealRating\": \"" << item.dealRatingToString() << "\",\n";
        file << "      \"platform\": \"" << item.platform << "\",\n";
        file << "      \"sellerName\": \"" << item.sellerName << "\",\n";
        file << "      \"boxIncluded\": " << (item.boxIncluded ? "true" : "false") << ",\n";
        file << "      \"papersIncluded\": " << (item.papersIncluded ? "true" : "false") << ",\n";
        file << "      \"listingUrl\": \"" << item.listingUrl << "\"\n";
        file << "    }" << (i + 1 < listings.size() ? "," : "") << "\n";
    }

    file << "  ]\n";
    file << "}\n";

    file.close();
    return true;
}

bool ReportExporter::exportHTML(const std::string& filePath, const std::vector<WatchItem>& listings, const MarketSummary& summary) const {
    std::ofstream file(filePath);
    if (!file.is_open()) return false;

    file << R"HTML(<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Rolex Market Watch Scraper & Quality Intelligence</title>
    <link href="https://fonts.googleapis.com/css2?family=Outfit:wght@300;400;600;700&display=swap" rel="stylesheet">
    <style>
        :root {
            --bg-primary: #0a0f1d;
            --bg-card: rgba(18, 26, 47, 0.75);
            --border-color: rgba(255, 255, 255, 0.1);
            --gold-accent: #d4af37;
            --emerald-green: #10b981;
            --cyan-accent: #06b6d4;
            --text-primary: #f8fafc;
            --text-secondary: #94a3b8;
        }

        * { box-sizing: border-box; margin: 0; padding: 0; font-family: 'Outfit', sans-serif; }

        body {
            background-color: var(--bg-primary);
            color: var(--text-primary);
            padding: 30px 20px;
            background-image: radial-gradient(circle at 10% 20%, rgba(212, 175, 55, 0.08) 0%, transparent 40%),
                              radial-gradient(circle at 90% 80%, rgba(16, 185, 129, 0.08) 0%, transparent 40%);
            min-height: 100vh;
        }

        .container { max-width: 1450px; margin: 0 auto; }

        header {
            display: flex;
            justify-content: space-between;
            align-items: center;
            margin-bottom: 30px;
            padding-bottom: 20px;
            border-bottom: 1px solid var(--border-color);
        }

        .logo-title { display: flex; align-items: center; gap: 15px; }
        .crown-icon { font-size: 36px; color: var(--gold-accent); }
        h1 { font-size: 28px; font-weight: 700; background: linear-gradient(135deg, #fff, var(--gold-accent)); -webkit-background-clip: text; -webkit-text-fill-color: transparent; }
        .subtitle { color: var(--text-secondary); font-size: 14px; margin-top: 4px; }

        .metrics-grid {
            display: grid;
            grid-template-columns: repeat(auto-fit, minmax(240px, 1fr));
            gap: 20px;
            margin-bottom: 30px;
        }

        .metric-card {
            background: var(--bg-card);
            backdrop-filter: blur(12px);
            border: 1px solid var(--border-color);
            border-radius: 16px;
            padding: 20px;
            position: relative;
            overflow: hidden;
        }

        .metric-card::before {
            content: '';
            position: absolute;
            top: 0; left: 0; width: 4px; height: 100%;
            background: var(--gold-accent);
        }

        .metric-value { font-size: 32px; font-weight: 700; color: var(--gold-accent); margin-top: 8px; }
        .metric-label { font-size: 13px; color: var(--text-secondary); text-transform: uppercase; letter-spacing: 0.5px; }

        .search-container {
            display: flex;
            gap: 15px;
            margin-bottom: 25px;
            flex-wrap: wrap;
            align-items: center;
        }

        .search-bar {
            flex: 1;
            min-width: 280px;
            padding: 14px 20px;
            background: var(--bg-card);
            border: 1px solid var(--border-color);
            border-radius: 12px;
            color: var(--text-primary);
            font-size: 15px;
            outline: none;
            transition: all 0.3s ease;
        }
        .search-bar:focus { border-color: var(--gold-accent); box-shadow: 0 0 15px rgba(212, 175, 55, 0.2); }

        .sort-btn-group {
            display: flex;
            gap: 10px;
            flex-wrap: wrap;
        }

        .sort-btn {
            padding: 12px 18px;
            background: var(--bg-card);
            border: 1px solid var(--border-color);
            border-radius: 12px;
            color: var(--text-primary);
            font-size: 13px;
            font-weight: 600;
            cursor: pointer;
            transition: all 0.2s ease;
            display: flex;
            align-items: center;
            gap: 6px;
        }
        .sort-btn:hover, .sort-btn.active {
            border-color: var(--gold-accent);
            background: rgba(212, 175, 55, 0.15);
            color: var(--gold-accent);
        }

        .table-container {
            background: var(--bg-card);
            backdrop-filter: blur(12px);
            border: 1px solid var(--border-color);
            border-radius: 16px;
            overflow-x: auto;
        }

        table { width: 100%; border-collapse: collapse; text-align: left; }
        th {
            padding: 18px;
            font-size: 13px;
            color: var(--text-secondary);
            text-transform: uppercase;
            letter-spacing: 0.5px;
            border-bottom: 1px solid var(--border-color);
            cursor: pointer;
            user-select: none;
            transition: color 0.2s ease;
        }
        th:hover { color: var(--gold-accent); background: rgba(255,255,255,0.02); }
        th .sort-icon { display: inline-block; margin-left: 6px; font-size: 11px; opacity: 0.5; }
        th.sorted .sort-icon { opacity: 1; color: var(--gold-accent); }

        td { padding: 18px; font-size: 15px; border-bottom: 1px solid var(--border-color); vertical-align: middle; }
        tr:hover { background: rgba(255, 255, 255, 0.03); }

        .badge {
            padding: 6px 12px;
            border-radius: 20px;
            font-size: 12px;
            font-weight: 600;
            display: inline-block;
        }

        .badge-superb { background: rgba(16, 185, 129, 0.2); color: #34d399; border: 1px solid #10b981; }
        .badge-great  { background: rgba(6, 182, 212, 0.2); color: #38bdf8; border: 1px solid #06b6d4; }
        .badge-fair   { background: rgba(212, 175, 55, 0.2); color: #fbbf24; border: 1px solid #d4af37; }
        .badge-over   { background: rgba(148, 163, 184, 0.2); color: #cbd5e1; border: 1px solid #64748b; }
        .badge-risk   { background: rgba(244, 63, 94, 0.2); color: #f87171; border: 1px solid #f43f5e; }

        .badge-grail  { background: linear-gradient(135deg, rgba(212, 175, 55, 0.3), rgba(255, 215, 0, 0.15)); color: #ffd700; border: 1px solid #d4af37; font-weight: 700; }
        .badge-icon   { background: rgba(56, 189, 248, 0.2); color: #38bdf8; border: 1px solid #0284c7; }

        .score-bar-bg { width: 80px; height: 8px; background: rgba(255,255,255,0.1); border-radius: 4px; overflow: hidden; display: inline-block; vertical-align: middle; margin-left: 8px; }
        .score-bar-fill { height: 100%; background: var(--emerald-green); }

        .btn-link {
            padding: 8px 14px;
            background: linear-gradient(135deg, var(--gold-accent), #b38f2a);
            color: #000;
            text-decoration: none;
            font-weight: 600;
            font-size: 13px;
            border-radius: 8px;
            transition: transform 0.2s ease;
            display: inline-block;
        }
        .btn-link:hover { transform: translateY(-2px); }
    </style>
</head>
<body>
    <div class="container">
        <header>
            <div class="logo-title">
                <span class="crown-icon">♛</span>
                <div>
                    <h1>Rolex Market Watch Scraper & Quality Intelligence</h1>
                    <div class="subtitle">Scraped Luxury Feed • Watch Quality Score & Authenticity Engine Active</div>
                </div>
            </div>
        </header>

        <div class="metrics-grid">
            <div class="metric-card">
                <div class="metric-label">Verified Listings</div>
                <div class="metric-value">)HTML" << summary.authenticListingsCount << R"HTML(</div>
            </div>
            <div class="metric-card">
                <div class="metric-label">Average Market Price</div>
                <div class="metric-value">$)HTML" << static_cast<int>(summary.averagePriceUSD) << R"HTML(</div>
            </div>
            <div class="metric-card">
                <div class="metric-label">Lowest Authentic Target</div>
                <div class="metric-value">$)HTML" << static_cast<int>(summary.lowestAuthenticPriceUSD) << R"HTML(</div>
            </div>
            <div class="metric-card">
                <div class="metric-label">Top Value Target</div>
                <div class="metric-value" style="font-size: 18px; margin-top: 14px;">)HTML" << summary.topDealModel << R"HTML(</div>
            </div>
        </div>

        <div class="brand-filter-group">
            <span class="filter-label-text">Filter Brand:</span>
            <button class="brand-btn active" onclick="filterByBrand('ALL', this)">All Brands</button>
            <button class="brand-btn" onclick="filterByBrand('Rolex', this)">♛ Rolex</button>
            <button class="brand-btn" onclick="filterByBrand('Audemars Piguet', this)">Audemars Piguet</button>
            <button class="brand-btn" onclick="filterByBrand('Citizen', this)">Citizen</button>
            <button class="brand-btn" onclick="filterByBrand('Swatch', this)">Swatch</button>
            <button class="brand-btn" onclick="filterByBrand('Timex', this)">Timex</button>
        </div>

        <div class="search-container">
            <input type="text" id="searchInput" onkeyup="filterTable()" class="search-bar" placeholder="Search by model, reference number (e.g. 116500LN, Daytona, 14270), or platform...">
            
            <div class="sort-btn-group">
                <button class="sort-btn active" onclick="sortByField('watchscore', false)" title="Sort by Best Watch Quality Rating">🏆 Watch Score (Best First)</button>
                <button class="sort-btn" onclick="sortByField('savings', false)" title="Sort Highest Savings Deal First">💎 Deal Amount (Savings)</button>
                <button class="sort-btn" onclick="sortByField('price', true)" title="Sort Lowest Price First">💰 Price: Low → High</button>
                <button class="sort-btn" onclick="sortByField('score', false)" title="Sort Highest Authenticity First">🛡️ Authenticity Score</button>
            </div>
        </div>

        <div class="table-container">
            <table id="dealsTable">
                <thead>
                    <tr>
                        <th onclick="sortTableByAttr('watchscore', 'num')" id="th-watchscore" class="sorted">Watch Score / Rating <span class="sort-icon">▼</span></th>
                        <th onclick="sortTableByAttr('model', 'str')" id="th-model">Model Name <span class="sort-icon">⇅</span></th>
                        <th onclick="sortTableByAttr('ref', 'str')" id="th-ref">Ref # <span class="sort-icon">⇅</span></th>
                        <th onclick="sortTableByAttr('price', 'num')" id="th-price">Listed Price <span class="sort-icon">⇅</span></th>
                        <th onclick="sortTableByAttr('market', 'num')" id="th-market">Est Market Value <span class="sort-icon">⇅</span></th>
                        <th onclick="sortTableByAttr('savings', 'num')" id="th-savings">Deal Amount (Savings) <span class="sort-icon">⇅</span></th>
                        <th onclick="sortTableByAttr('rating', 'num')" id="th-rating">Deal Rating <span class="sort-icon">⇅</span></th>
                        <th onclick="sortTableByAttr('score', 'num')" id="th-score">Authenticity <span class="sort-icon">⇅</span></th>
                        <th>Box & Papers</th>
                        <th onclick="sortTableByAttr('platform', 'str')" id="th-platform">Platform / Seller <span class="sort-icon">⇅</span></th>
                        <th>Action</th>
                    </tr>
                </thead>
                <tbody id="tableBody">)HTML";

    for (const auto& item : listings) {
        double savings = item.estimatedMarketValueUSD - item.priceUSD;
        std::string badgeClass = "badge-fair";
        int ratingOrder = 3;
        if (item.dealRating == DealRating::SuperbDeal) { badgeClass = "badge-superb"; ratingOrder = 5; }
        else if (item.dealRating == DealRating::GreatDeal) { badgeClass = "badge-great"; ratingOrder = 4; }
        else if (item.dealRating == DealRating::FairPrice) { badgeClass = "badge-fair"; ratingOrder = 3; }
        else if (item.dealRating == DealRating::Overpriced) { badgeClass = "badge-over"; ratingOrder = 2; }
        else if (item.dealRating == DealRating::Suspicious) { badgeClass = "badge-risk"; ratingOrder = 1; }

        std::string scoreBadgeClass = "badge-fair";
        if (item.watchScore >= 90.0) scoreBadgeClass = "badge-grail";
        else if (item.watchScore >= 80.0) scoreBadgeClass = "badge-icon";
        else if (item.watchScore >= 70.0) scoreBadgeClass = "badge-great";

        std::string boxPapers = (item.boxIncluded && item.papersIncluded) ? "Full Set (Box & Papers)" :
                                (item.papersIncluded ? "Papers Only" :
                                (item.boxIncluded ? "Box Only" : "Watch Only"));

        std::ostringstream wsOss;
        wsOss << std::fixed << std::setprecision(1) << item.watchScore;

        file << "<tr "
             << "data-watchscore=\"" << item.watchScore << "\" "
             << "data-brand=\"" << item.brand << "\" "
             << "data-price=\"" << item.priceUSD << "\" "
             << "data-market=\"" << item.estimatedMarketValueUSD << "\" "
             << "data-savings=\"" << savings << "\" "
             << "data-score=\"" << static_cast<int>(item.authenticityScore) << "\" "
             << "data-rating=\"" << ratingOrder << "\" "
             << "data-model=\"" << item.modelName << "\" "
             << "data-ref=\"" << item.referenceNumber << "\" "
             << "data-platform=\"" << item.platform << "\">"
             << "<td><strong style=\"font-size:16px; color:#d4af37;\">" << wsOss.str() << "</strong>/100<br><span class=\"badge " << scoreBadgeClass << "\" style=\"margin-top:4px;\">" << item.watchScoreBadge << "</span></td>"
             << "<td><strong>" << item.modelName << "</strong><br><small style=\"color:#94a3b8;\">Cond: " << item.conditionToString() << " (" << (item.yearProduced > 0 ? std::to_string(item.yearProduced) : "N/A") << ")</small></td>"
             << "<td><code>" << item.referenceNumber << "</code></td>"
             << "<td><strong style=\"color:#d4af37;\">" << item.formatPrice(item.priceUSD) << "</strong></td>"
             << "<td>" << item.formatPrice(item.estimatedMarketValueUSD) << "</td>"
             << "<td>" << (savings >= 0 ? "<span style=\"color:#34d399;\">+$" + std::to_string(static_cast<int>(savings)) + "</span>" 
                                       : "<span style=\"color:#f87171;\">-$" + std::to_string(static_cast<int>(std::abs(savings))) + "</span>") << "</td>"
             << "<td><span class=\"badge " << badgeClass << "\">" << item.dealRatingToString() << "</span></td>"
             << "<td>" << static_cast<int>(item.authenticityScore) << "%"
             << "<div class=\"score-bar-bg\"><div class=\"score-bar-fill\" style=\"width:" << static_cast<int>(item.authenticityScore) << "%;\"></div></div></td>"
             << "<td>" << boxPapers << "</td>"
             << "<td>" << item.platform << "<br><small style=\"color:#94a3b8;\">" << item.sellerName << " (" << item.sellerRating << "★)</small></td>"
             << "<td><a href=\"" << item.listingUrl << "\" target=\"_blank\" class=\"btn-link\">View Direct Listing</a></td>"
             << "</tr>\n";
    }

    file << R"HTML(
                </tbody>
            </table>
        </div>
    </div>

    <script>
        let currentSortAttr = 'watchscore';
        let currentSortAsc = false;
        let selectedBrand = 'ALL';

        function filterByBrand(brand, btn) {
            selectedBrand = brand;
            var buttons = document.querySelectorAll(".brand-btn");
            buttons.forEach(b => b.classList.remove("active"));
            if (btn) btn.classList.add("active");
            filterTable();
        }

        function filterTable() {
            var input = document.getElementById("searchInput");
            var filter = input.value.toUpperCase();
            var tbody = document.getElementById("tableBody");
            var tr = tbody.getElementsByTagName("tr");

            for (var i = 0; i < tr.length; i++) {
                var rowBrand = tr[i].getAttribute("data-brand") || "";
                var textContent = tr[i].textContent || tr[i].innerText;

                var matchesBrand = (selectedBrand === 'ALL' || rowBrand.toUpperCase() === selectedBrand.toUpperCase());
                var matchesSearch = (textContent.toUpperCase().indexOf(filter) > -1);

                if (matchesBrand && matchesSearch) {
                    tr[i].style.display = "";
                } else {
                    tr[i].style.display = "none";
                }
            }
        }

        function sortTableByAttr(attrName, type) {
            if (currentSortAttr === attrName) {
                currentSortAsc = !currentSortAsc;
            } else {
                currentSortAttr = attrName;
                currentSortAsc = (attrName === 'price') ? true : false;
            }

            executeSort(attrName, type, currentSortAsc);
        }

        function sortByField(attrName, asc) {
            currentSortAttr = attrName;
            currentSortAsc = asc;
            executeSort(attrName, 'num', asc);
            
            var buttons = document.querySelectorAll(".sort-btn");
            buttons.forEach(btn => btn.classList.remove("active"));
            event.target.classList.add("active");
        }

        function executeSort(attrName, type, asc) {
            var tbody = document.getElementById("tableBody");
            var rows = Array.from(tbody.querySelectorAll("tr"));

            rows.sort(function(a, b) {
                var valA = a.getAttribute("data-" + attrName);
                var valB = b.getAttribute("data-" + attrName);

                if (type === 'num') {
                    var numA = parseFloat(valA) || 0;
                    var numB = parseFloat(valB) || 0;
                    return asc ? (numA - numB) : (numB - numA);
                } else {
                    var strA = (valA || '').toUpperCase();
                    var strB = (valB || '').toUpperCase();
                    return asc ? strA.localeCompare(strB) : strB.localeCompare(strA);
                }
            });

            var headers = document.querySelectorAll("th");
            headers.forEach(h => {
                h.classList.remove("sorted");
                var icon = h.querySelector(".sort-icon");
                if (icon) icon.textContent = "⇅";
            });

            var activeHeader = document.getElementById("th-" + attrName);
            if (activeHeader) {
                activeHeader.classList.add("sorted");
                var icon = activeHeader.querySelector(".sort-icon");
                if (icon) icon.textContent = asc ? "▲" : "▼";
            }

            rows.forEach(row => tbody.appendChild(row));
        }
    </script>
</body>
</html>)HTML";

    file.close();
    return true;
}

} // namespace rolex

# Rolex Watch Internet Price Scraper & Deal Intelligence Engine (C++)

A high-performance modern C++ application that scrapes pre-owned luxury watch marketplaces, evaluates authenticity indicators, filters out counterfeit risks, and ranks authentic Rolex watches to find the best market prices across iconic reference models.

---

## 🌟 Key Features

1. **Multi-Marketplace Web Scraper**:
   - Fetches pre-owned Rolex listings from top luxury watch platforms (Chrono24, Bob's Watches, WatchBox, eBay Authenticity Guarantee).
   - Extracts reference numbers, prices, seller trust levels, box/papers status, condition, and direct URLs.

2. **Authenticity & Counterfeit Safeguard Engine**:
   - **Price Outlier Safeguard**: Automatically flags listings priced abnormally low (e.g. $1,200 Daytona indicative of replicas/clones).
   - **Full-Set Weighting**: Priority score bonus for listings with original warranty cards and presentation boxes.
   - **Seller Verification Index**: Assesses dealer certification and feedback ratings.

3. **Deal Analyzer & Price Engine**:
   - Maintains real-time market baseline valuations across key reference numbers (e.g., Submariner `116610LN`, `126610LN`, Daytona `116500LN`, GMT-Master II `126710BLRO`, Datejust 41 `126334`).
   - Ranks deals by **Superb Deal** (>12% below market), **Great Deal** (6-12% below market), **Fair Price**, and **Suspicious/Risk**.

4. **Multi-Format Exporters**:
   - **Formatted ANSI Terminal Dashboard**: Colorized tabular view with savings summary.
   - **Interactive HTML Dashboard** (`report.html`): Self-contained web interface with search filters, deal badges, and glassmorphism styling.
   - **JSON Export** (`deals.json`): Structured data export for integration.
   - **CSV Export** (`deals.csv`): Spreadsheet format for Excel/Sheets analysis.

---

## 🛠️ Build & Compilation

### Requirements
- **CMake** (3.14 or higher)
- **C++ Compiler** supporting C++17 (GCC, Clang, or MSVC)

### Build Instructions (Windows / Linux / macOS)

```bash
# 1. Navigate to the project directory
cd C:\Users\Joe.Simon\.gemini\antigravity\scratch\rolex_watch_scraper

# 2. Configure CMake
cmake -B build -DCMAKE_BUILD_TYPE=Release

# 3. Build executable
cmake --build build --config Release
```

The compiled binary `rolex_scraper.exe` will be located in the `build/` (or `build/Release/`) folder.

---

## 🚀 Running the Scraper

```bash
# Run binary
./build/rolex_scraper
```

### Generated Files
Upon execution, the program creates:
- `report.html` - Open in Chrome/Edge/Firefox to view the visual deals dashboard.
- `deals.json` - Raw JSON payload.
- `deals.csv` - Spreadsheet export.

---

## 📐 Project Architecture

```
rolex_watch_scraper/
├── CMakeLists.txt              # CMake C++17 build file
├── README.md                   # Project documentation
├── include/
│   ├── watch_item.hpp          # Listing data model & deal ratings
│   ├── http_client.hpp         # WinINet HTTPS fetcher
│   ├── web_scraper.hpp         # Multi-source scraper engine
│   ├── authenticity_engine.hpp # Fraud detection & authenticity scoring
│   ├── price_analyzer.hpp      # Price baseline & ranking logic
│   └── report_exporter.hpp     # Terminal, HTML, JSON, and CSV exporters
└── src/
    ├── main.cpp                # Application entry point
    ├── http_client.cpp         # HTTP implementation
    ├── web_scraper.cpp         # Scraper implementation
    ├── authenticity_engine.cpp # Authenticity logic implementation
    ├── price_analyzer.cpp      # Deal analyzer implementation
    └── report_exporter.cpp     # Export implementation
```

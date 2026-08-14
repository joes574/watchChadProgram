cmake_minimum_required(VERSION 3.14)
project(rolex_watch_scraper VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

set(SOURCES
    src/main.cpp
    src/http_client.cpp
    src/web_scraper.cpp
    src/authenticity_engine.cpp
    src/price_analyzer.cpp
    src/report_exporter.cpp
)

add_executable(rolex_scraper ${SOURCES})

if(WIN32)
    target_link_libraries(rolex_scraper PRIVATE wininet)
endif()

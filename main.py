"""
main.py — orchestrator for the watch price scraper.
Runs all scrapers concurrently and writes results to watches.json.
"""
import asyncio
import json
import time
from playwright.async_api import async_playwright

from scrapers import bobs_watches, chrono24, swatch, timex, citizen, shinola, the1916company, kay


SCRAPERS = [
    ("Bob's Watches",    bobs_watches.scrape,    True),
    ("Chrono24",         chrono24.scrape,         True),
    ("Swatch",           swatch.scrape,           True),
    ("Timex",            timex.scrape,            False),  # API-only, no browser needed
    ("Citizen Watch",    citizen.scrape,          True),
    ("Shinola",          shinola.scrape,          False),  # API-only, no browser needed
    ("The 1916 Company", the1916company.scrape,   True),
    ("Kay Jewelers",     kay.scrape,              True),
]


async def run_all() -> list[dict]:
    all_results = []
    async with async_playwright() as pw:
        browser = await pw.chromium.launch(
            headless=True,
            args=[
                "--no-sandbox",
                "--disable-blink-features=AutomationControlled",
                "--disable-infobars",
                "--window-size=1440,900",
            ],
        )

        # Run API-only scrapers immediately (no browser context needed)
        api_tasks = [
            scraper_fn(None)
            for name, scraper_fn, needs_browser in SCRAPERS
            if not needs_browser
        ]

        # Run browser scrapers sequentially to avoid getting flagged
        browser_scrapers = [
            (name, scraper_fn)
            for name, scraper_fn, needs_browser in SCRAPERS
            if needs_browser
        ]

        # Kick off API tasks in background
        api_coros = asyncio.gather(*api_tasks, return_exceptions=True)

        # Run browser scrapers one at a time
        browser_results = []
        for name, scraper_fn in browser_scrapers:
            print(f"  >> Scraping {name}...")
            try:
                results = await scraper_fn(browser)
                print(f"  [OK] {name}: {len(results)} listings found")
                browser_results.extend(results)
            except Exception as e:
                print(f"  [ERR] {name}: {e}")

        # Collect API results
        api_results_list = await api_coros
        for res in api_results_list:
            if isinstance(res, list):
                all_results.extend(res)

        all_results.extend(browser_results)
        await browser.close()

    return all_results


def main():
    print("\n" + "=" * 60)
    print("  WATCH PRICE SCRAPER — 7-Site Run")
    print("=" * 60 + "\n")

    start = time.time()
    results = asyncio.run(run_all())
    elapsed = time.time() - start

    # Write output
    output_path = "watches.json"
    with open(output_path, "w", encoding="utf-8") as f:
        json.dump(results, f, indent=2, ensure_ascii=False)

    # Summary
    print(f"\n{'=' * 60}")
    print(f"  [DONE] in {elapsed:.1f}s -- {len(results)} total listings")
    print(f"  Output: {output_path}")

    by_site = {}
    for r in results:
        by_site.setdefault(r["site"], 0)
        by_site[r["site"]] += 1
    for site, count in sorted(by_site.items()):
        print(f"     {site}: {count} listings")

    # Verify all URLs are absolute
    bad_urls = [r for r in results if not r.get("direct_store_url", "").startswith("http")]
    if bad_urls:
        print(f"  [WARN] {len(bad_urls)} entries have non-absolute URLs!")
    else:
        print(f"  [OK] All {len(results)} URLs are absolute https:// links")

    print(f"\n{'=' * 60}")
    print("  PREVIEW -- First 5 Results:")
    print(f"{'=' * 60}")
    for r in results[:5]:
        print(f"  [{r['site']}] {r['title'][:55]}")
        print(f"           {r['price']}  ->  {r['direct_store_url'][:70]}")
    print("=" * 60 + "\n")


if __name__ == "__main__":
    main()

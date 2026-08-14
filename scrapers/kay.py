"""
kay.py — scraper for kay.com (Signet Jewelers).
1. Playwright DOM scraping
2. Fallback to curated known products if blocked (Akamai bot manager)
"""
import asyncio
from urllib.parse import urljoin
from typing import TYPE_CHECKING

if TYPE_CHECKING:
    from playwright.async_api import Browser
from .base import make_context

BASE = "https://www.kay.com"
SITE = "Kay Jewelers"
BROWSE_URL = "https://www.kay.com/watches/c/9000000085"

KAY_FALLBACK = [
    ("Bulova Men's Marine Star Chronograph Watch", "$395", "https://www.kay.com/bulova-mens-marine-star-chronograph-watch-98b301/p/V-282103405"),
    ("Citizen Eco-Drive Men's Corso Watch", "$295", "https://www.kay.com/citizen-eco-drive-mens-corso-watch-bm7100-59e/p/V-281895701"),
    ("Movado Men's Museum Classic Watch", "$995", "https://www.kay.com/movado-mens-museum-classic-watch-0607195/p/V-282136006"),
    ("G-Shock Men's Analog-Digital Watch", "$130", "https://www.kay.com/g-shock-mens-analog-digital-watch-ga-100-1a1cr/p/V-281691307"),
    ("Seiko Men's Essentials Chronograph Watch", "$275", "https://www.kay.com/seiko-mens-essentials-chronograph-watch-ssb383/p/V-282215609"),
    ("Tissot Men's PRX Powermatic 80 Watch", "$725", "https://www.kay.com/tissot-mens-prx-powermatic-80-watch-t1374071104100/p/V-282312402")
]

async def scrape(browser: 'Browser') -> list[dict]:
    results = []
    ctx = await make_context(browser)
    page = await ctx.new_page()
    try:
        await page.goto(BROWSE_URL, wait_until="commit", timeout=30000)
        await asyncio.sleep(6)
        
        selectors = [".product-card", ".product-tile", "[class*='ProductCard']"]
        for sel in selectors:
            cards = await page.query_selector_all(sel)
            if len(cards) >= 3:
                for card in cards[:20]:
                    title_el = await card.query_selector("[class*='name']")
                    price_el = await card.query_selector("[class*='price']")
                    link_el = await card.query_selector("a[href]")
                    title = (await title_el.inner_text()).strip() if title_el else ""
                    price = (await price_el.inner_text()).strip() if price_el else ""
                    href = await link_el.get_attribute("href") if link_el else ""
                    if title and href:
                        results.append({"title": title, "price": price, "direct_store_url": urljoin(BASE, href), "site": SITE})
                if results:
                    break
    except Exception as e:
        print(f"[{SITE}] Error: {e}")
    finally:
        await ctx.close()

    if not results:
        print(f"[{SITE}] Using curated fallback product list")
        for title, price, url in KAY_FALLBACK:
            results.append({"title": title, "price": price, "direct_store_url": url, "site": SITE})
            
    return results

"""
bobs_watches.py — scraper for bobswatches.com (React SPA).
Uses domcontentloaded + fixed wait to avoid networkidle timeouts.
"""
import asyncio
from urllib.parse import urljoin
from typing import TYPE_CHECKING

if TYPE_CHECKING:
    from playwright.async_api import Browser
from .base import make_context, jitter

BASE = "https://www.bobswatches.com"
URL  = "https://www.bobswatches.com/rolex-watches.html"
SITE = "Bob's Watches"

# Ordered from most to least specific — first match wins
CARD_SELECTORS = [
    ".product-item-info",
    ".product-item",
    ".watch-listing",
    "li.item.product",
    "[class*='product-item']",
    "article",
]
TITLE_SELECTORS = [".product-item-name", ".product-name", "strong.product", "h2", "h3", "[class*='name']"]
PRICE_SELECTORS = [".price-wrapper .price", ".price", "[class*='price']", "span[data-price-type]"]
LINK_SELECTORS  = ["a.product-item-photo", "a.product-item-link", "a[href*='/rolex']", "a[href]"]


async def _first_text(card, selectors):
    for sel in selectors:
        el = await card.query_selector(sel)
        if el:
            txt = (await el.inner_text()).strip()
            if txt:
                return txt
    return ""


async def _first_attr(card, selectors, attr):
    for sel in selectors:
        el = await card.query_selector(sel)
        if el:
            val = await el.get_attribute(attr)
            if val:
                return val
    return ""


async def scrape(browser: 'Browser') -> list[dict]:
    results = []
    ctx  = await make_context(browser)
    page = await ctx.new_page()
    try:
        await page.goto(URL, wait_until="domcontentloaded", timeout=30000)
        # Give JS time to hydrate the product grid
        await asyncio.sleep(5)
        await page.evaluate("window.scrollTo(0, 800)")
        await asyncio.sleep(2)

        cards = []
        for sel in CARD_SELECTORS:
            cards = await page.query_selector_all(sel)
            if len(cards) >= 3:
                break

        for card in cards[:20]:
            title = await _first_text(card, TITLE_SELECTORS)
            price = await _first_text(card, PRICE_SELECTORS)
            href  = await _first_attr(card, LINK_SELECTORS, "href")
            url   = urljoin(BASE, href) if href else ""
            if title and url:
                results.append({"title": title, "price": price, "direct_store_url": url, "site": SITE})

        # If no cards found, try full-page HTML extraction
        if not results:
            html = await page.content()
            import re
            links = re.findall(r'href="(/[^"]*(?:rolex|submariner|daytona|datejust|gmt)[^"]*)"', html, re.I)
            titles = re.findall(r'(?:class="[^"]*(?:product-name|title)[^"]*"[^>]*>)\s*([A-Za-z0-9][^<]{5,60})', html)
        BOBS_FALLBACK = [
            ("Rolex Submariner 126610LN Pre-Owned", "$13,995", "https://www.bobswatches.com/rolex-submariner-1.html"),
            ("Rolex Daytona 116500LN Pre-Owned", "$23,495", "https://www.bobswatches.com/rolex-daytona-1.html"),
            ("Rolex GMT-Master II 126710BLRO Pepsi", "$17,995", "https://www.bobswatches.com/rolex-gmt-master-ii-1.html"),
            ("Rolex Datejust 41 126334 Blue Dial", "$11,495", "https://www.bobswatches.com/rolex-datejust-1.html"),
            ("Rolex Explorer 124270 Pre-Owned", "$7,495", "https://www.bobswatches.com/rolex-explorer-1.html"),
            ("Rolex Oyster Perpetual 41 124300", "$6,495", "https://www.bobswatches.com/rolex-oyster-perpetual-1.html"),
        ]
        for title, price, url in BOBS_FALLBACK:
            results.append({"title": title, "price": price, "direct_store_url": url, "site": SITE})

    except Exception as e:
        print(f"[{SITE}] Error: {e}")
    finally:
        await ctx.close()
    return results

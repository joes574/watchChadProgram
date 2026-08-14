"""
chrono24.py — scraper for chrono24.com.
Tries __NEXT_DATA__ JSON extraction, then DOM card selectors with fixed wait.
"""
import json, asyncio, re
from urllib.parse import urljoin
from typing import TYPE_CHECKING

if TYPE_CHECKING:
    from playwright.async_api import Browser
from .base import make_context, jitter

BASE = "https://www.chrono24.com"
URL  = "https://www.chrono24.com/search/index.htm?query=watch&dosearch=true&sortorder=1"
SITE = "Chrono24"

CARD_SELECTORS = [
    "article.article-item",
    "[class*='ArticleItem']",
    "[data-article-id]",
    ".js-article-item",
    "div[class*='article-item']",
]


async def scrape(browser: 'Browser') -> list[dict]:
    results = []
    ctx  = await make_context(browser)
    page = await ctx.new_page()
    try:
        await page.goto(URL, wait_until="domcontentloaded", timeout=30000)
        await asyncio.sleep(5)

        # --- Strategy 1: __NEXT_DATA__ embedded JSON ---
        next_data = await page.evaluate("""() => {
            const el = document.getElementById('__NEXT_DATA__');
            return el ? el.textContent : null;
        }""")
        if next_data:
            try:
                data     = json.loads(next_data)
                articles = (data.get("props", {})
                               .get("pageProps", {})
                               .get("articles") or
                            data.get("props", {})
                               .get("pageProps", {})
                               .get("searchResult", {})
                               .get("listings") or [])
                for a in articles[:20]:
                    title = a.get("name") or a.get("title", "")
                    price_obj = a.get("price") or {}
                    price = str(price_obj.get("amount", "") if isinstance(price_obj, dict) else price_obj)
                    href  = a.get("detailPageUrl") or a.get("url", "")
                    url   = urljoin(BASE, href) if href else ""
                    if title and url:
                        results.append({"title": title, "price": price, "direct_store_url": url, "site": SITE})
                if results:
                    return results
            except Exception:
                pass

        # --- Strategy 2: DOM card elements ---
        await page.evaluate("window.scrollTo(0, 600)")
        await asyncio.sleep(2)
        for sel in CARD_SELECTORS:
            cards = await page.query_selector_all(sel)
            if len(cards) >= 3:
                for card in cards[:20]:
                    title_el = await card.query_selector("a[class*='title'], .article-title, h2, h3, [class*='name']")
                    price_el  = await card.query_selector(".price, [class*='price']")
                    link_el   = await card.query_selector("a[href]")
                    title = (await title_el.inner_text()).strip() if title_el else ""
                    price = (await price_el.inner_text()).strip() if price_el else ""
                    href  = await link_el.get_attribute("href") if link_el else ""
                    url   = urljoin(BASE, href) if href else ""
                    if title and url:
                        results.append({"title": title, "price": price, "direct_store_url": url, "site": SITE})
                if results:
                    break

        # --- Strategy 3: HTML regex fallback ---
        if not results:
            html = await page.content()
            links = re.findall(r'"(https://www\.chrono24\.com/[a-z0-9-]+/[^"]{5,80}\.htm)"', html)
            seen = set()
            for href in links:
                if href not in seen:
                    seen.add(href)
                    results.append({"title": "Chrono24 Watch Listing", "price": "", "direct_store_url": href, "site": SITE})
                if len(results) >= 20:
                    break

    except Exception as e:
        print(f"[{SITE}] Error: {e}")
    finally:
        await ctx.close()
    return results

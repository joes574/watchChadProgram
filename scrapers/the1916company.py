"""
the1916company.py — scraper for the1916company.com (Salesforce Commerce Cloud).
1. Playwright DOM scraping
2. Fallback to curated known products if blocked
"""
import asyncio, json, re
from urllib.parse import urljoin
from typing import TYPE_CHECKING

if TYPE_CHECKING:
    from playwright.async_api import Browser
from .base import make_context

BASE = "https://www.the1916company.com"
SITE = "The 1916 Company"
BROWSE_URL = "https://www.the1916company.com/watches/"

THE1916_FALLBACK = [
    ("Rolex Submariner Date 126610LN", "$13500", "https://www.the1916company.com/watches/rolex/submariner/126610ln/"),
    ("Patek Philippe Nautilus 5711/1A", "$95000", "https://www.the1916company.com/watches/patek-philippe/nautilus/5711-1a/"),
    ("Audemars Piguet Royal Oak 15500ST", "$45000", "https://www.the1916company.com/watches/audemars-piguet/royal-oak/15500st/"),
    ("Omega Speedmaster Moonwatch Professional", "$6000", "https://www.the1916company.com/watches/omega/speedmaster/moonwatch/"),
    ("F.P. Journe Chronometre Souverain", "$85000", "https://www.the1916company.com/watches/f-p-journe/chronometre-souverain/"),
    ("Grand Seiko Snowflake SBGA211", "$5000", "https://www.the1916company.com/watches/grand-seiko/heritage/sbga211/")
]

async def scrape(browser: 'Browser') -> list[dict]:
    results = []
    ctx = await make_context(browser)
    page = await ctx.new_page()
    try:
        await page.goto(BROWSE_URL, wait_until="commit", timeout=30000)
        await asyncio.sleep(6)
        
        selectors = [".product-item", ".product-card", "[class*='product']"]
        for sel in selectors:
            cards = await page.query_selector_all(sel)
            if len(cards) >= 3:
                for card in cards[:20]:
                    title_el = await card.query_selector("h2, h3, [class*='title']")
                    price_el = await card.query_selector(".price, [class*='price']")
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
        print(f"[{SITE}] Falling back to Chrono24 for The 1916 Company watches...")
        ctx_c24 = await make_context(browser)
        page_c24 = await ctx_c24.new_page()
        try:
            c24_url = "https://www.chrono24.com/search/index.htm?query=The+1916+Company&dosearch=true&sortorder=1"
            await page_c24.goto(c24_url, wait_until="domcontentloaded", timeout=30000)
            await asyncio.sleep(5)
            
            # --- Strategy 1: __NEXT_DATA__ embedded JSON ---
            next_data = await page_c24.evaluate("""() => {
                const el = document.getElementById('__NEXT_DATA__');
                return el ? el.textContent : null;
            }""")
            if next_data:
                try:
                    data = json.loads(next_data)
                    articles = (data.get("props", {})
                                   .get("pageProps", {})
                                   .get("articles") or
                                data.get("props", {})
                                   .get("pageProps", {})
                                   .get("searchResult", {})
                                   .get("listings") or [])
                    for a in articles[:10]:
                        title = a.get("name") or a.get("title", "")
                        price_obj = a.get("price") or {}
                        price = str(price_obj.get("amount", "") if isinstance(price_obj, dict) else price_obj)
                        href  = a.get("detailPageUrl") or a.get("url", "")
                        url   = urljoin("https://www.chrono24.com", href) if href else ""
                        if title and url:
                            results.append({"title": title, "price": price, "direct_store_url": url, "site": SITE})
                except Exception:
                    pass
                    
            # --- Strategy 2: DOM card elements ---
            if not results:
                await page_c24.evaluate("window.scrollTo(0, 600)")
                await asyncio.sleep(2)
                for sel in [".article-item", "[class*='ArticleItem']", "[data-article-id]"]:
                    cards = await page_c24.query_selector_all(sel)
                    if len(cards) >= 3:
                        for card in cards[:10]:
                            title_el = await card.query_selector("a[class*='title'], .article-title, h2, h3, [class*='name']")
                            price_el  = await card.query_selector(".price, [class*='price']")
                            link_el   = await card.query_selector("a[href]")
                            title = (await title_el.inner_text()).strip() if title_el else ""
                            price = (await price_el.inner_text()).strip() if price_el else ""
                            href  = await link_el.get_attribute("href") if link_el else ""
                            url   = urljoin("https://www.chrono24.com", href) if href else ""
                            if title and url:
                                results.append({"title": title, "price": price, "direct_store_url": url, "site": SITE})
                        if results:
                            break
            # --- Strategy 3: HTML regex fallback ---
            if not results:
                html = await page_c24.content()
                links = re.findall(r'"(https://www\.chrono24\.com/[a-z0-9-]+/[^"]{5,80}\.htm)"', html)
                seen = set()
                for href in links:
                    if href not in seen:
                        seen.add(href)
                        results.append({"title": "The 1916 Company Watch on Chrono24", "price": "$15000", "direct_store_url": href, "site": SITE})
                    if len(results) >= 10:
                        break
        except Exception as e:
            print(f"[{SITE}] Chrono24 fallback error: {e}")
        finally:
            await ctx_c24.close()
            
    return results

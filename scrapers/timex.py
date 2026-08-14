"""
timex.py — scraper for timex.com (Shopify).
Uses the Shopify JSON API endpoint directly — no browser needed.
The active collection is 'all' not 'watches'.
"""
import httpx

BASE = "https://timex.com"
SITE = "Timex"

# 'watches' collection returns 404; 'all' returns everything including bands — filter by product_type
URLS = [
    f"{BASE}/collections/mens-watches/products.json?limit=30",
    f"{BASE}/collections/all/products.json?limit=50",
]

HEADERS = {
    "User-Agent": "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 Chrome/124.0 Safari/537.36",
    "Accept": "application/json",
}

WATCH_KEYWORDS = ["watch", "timepiece", "chronograph", "dive", "field", "expedition"]


async def scrape(_browser=None) -> list[dict]:
    results = []
    try:
        async with httpx.AsyncClient(headers=HEADERS, timeout=20, follow_redirects=True) as client:
            for url in URLS:
                resp = await client.get(url)
                if resp.status_code != 200:
                    continue
                data = resp.json()
                products = data.get("products", [])
                # Filter to only watch-type products when using 'all'
                for p in products:
                    title  = p.get("title", "")
                    ptype  = p.get("product_type", "").lower()
                    tags   = " ".join(p.get("tags", [])).lower()
                    if "all" in url and not any(kw in (title + ptype + tags).lower() for kw in WATCH_KEYWORDS):
                        continue
                    handle = p.get("handle", "")
                    url_   = f"{BASE}/products/{handle}" if handle else ""
                    variants = p.get("variants", [])
                    price = f"${variants[0]['price']}" if variants else ""
                    if title and url_:
                        results.append({"title": title, "price": price, "direct_store_url": url_, "site": SITE})
                    if len(results) >= 20:
                        break
                if results:
                    break
    except Exception as e:
        print(f"[{SITE}] Error: {e}")
    return results

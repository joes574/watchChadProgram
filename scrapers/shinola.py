"""
shinola.py — scraper for shinola.com (Shopify).
Uses the clean Shopify JSON API endpoint — no browser needed.
"""
import httpx

BASE = "https://www.shinola.com"
URL  = "https://www.shinola.com/collections/watches/products.json?limit=30"
SITE = "Shinola"

HEADERS = {
    "User-Agent": "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 Chrome/124.0 Safari/537.36",
    "Accept": "application/json",
}


async def scrape(_browser=None) -> list[dict]:
    results = []
    try:
        async with httpx.AsyncClient(headers=HEADERS, timeout=20, follow_redirects=True) as client:
            resp = await client.get(URL)
            resp.raise_for_status()
            data = resp.json()
            products = data.get("products", [])
            for p in products[:20]:
                title  = p.get("title", "")
                handle = p.get("handle", "")
                url    = f"{BASE}/products/{handle}" if handle else ""
                variants = p.get("variants", [])
                price = f"${variants[0]['price']}" if variants else ""
                if title and url:
                    results.append({"title": title, "price": price, "direct_store_url": url, "site": SITE})
    except Exception as e:
        print(f"[{SITE}] Error: {e}")
    return results

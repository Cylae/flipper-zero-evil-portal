import os
import re

PORTALS_DIR = 'portals'

VIEWPORT_REGEX = re.compile(r'<meta[^>]*name\s*=\s*["\']viewport["\']', re.IGNORECASE)

for root, dirs, files in os.walk(PORTALS_DIR):
    for filename in files:
        if filename.endswith('.html'):
            filepath = os.path.join(root, filename)
            with open(filepath, 'r', encoding='utf-8') as f:
                content = f.read()

            if not VIEWPORT_REGEX.search(content):
                print(f"Missing viewport meta in {filepath}")

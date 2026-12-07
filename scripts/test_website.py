"""Browser acceptance checks. Start preview_website.py first.

Requires Python Playwright and an installed Chrome browser.
Run: python scripts/test_website.py
Screenshots and machine-readable results remain in tmp/website (not published).
"""
import json
import re
from pathlib import Path
from urllib.parse import urljoin, urlsplit, unquote
from playwright.sync_api import sync_playwright

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / 'tmp' / 'website'
BASE = 'http://127.0.0.1:8000/final-project-t18/'
OUT.mkdir(parents=True, exist_ok=True)
checks = []
errors = []

def check(name, condition):
    checks.append({'check': name, 'passed': bool(condition)})
    if not condition:
        raise AssertionError(name)

def capture(page, name):
    # Exercise actual scrolling so IntersectionObserver reveals are included.
    page.evaluate('document.documentElement.style.scrollBehavior="auto"')
    for y in range(0, page.evaluate('document.body.scrollHeight'), 600):
        page.evaluate('(y)=>window.scrollTo(0,y)', y)
        page.wait_for_timeout(35)
    page.evaluate('window.scrollTo(0,0)')
    page.wait_for_timeout(800)
    page.screenshot(path=str(OUT / (name + '.png')), full_page=True)

def check_images(page):
    page.locator('img').evaluate_all('(imgs)=>imgs.forEach(i=>i.loading="eager")')
    page.wait_for_function('Array.from(document.images).every(i=>i.complete)', timeout=15000)
    return page.locator('img[src]').evaluate_all('(imgs)=>imgs.filter(i=>!i.naturalWidth).map(i=>i.getAttribute("src"))')

with sync_playwright() as p:
    browser = p.chromium.launch(channel='chrome', headless=True)
    page = browser.new_page(viewport={'width': 1440, 'height': 1000}, device_scale_factor=1)
    page.on('pageerror', lambda error: errors.append(str(error)))
    page.on('console', lambda message: errors.append(message.text) if message.type == 'error' else None)
    page.goto(BASE, wait_until='networkidle')
    check('Home title', page.title().startswith('NEXI'))
    check('13 original requirements', page.locator('#validation-rows tr').count() == 13)
    check('Desktop home images load', not check_images(page))
    check('Desktop no page overflow', page.evaluate('document.documentElement.scrollWidth<=innerWidth'))
    for key in ['stm', 'esp', 'tof', 'imu', 'ir', 'light', 'lcd', 'driver', 'motors']:
        page.locator(f'[data-module="{key}"]').click()
        check('Architecture module ' + key, page.locator(f'[data-module="{key}"]').get_attribute('aria-pressed') == 'true')
        check('Architecture source ' + key, page.locator('#module-source').get_attribute('href').startswith('https://github.com/upenn-embedded/final-project-t18/'))
    page.locator('[data-module="stm"]').click()
    for index in range(5):
        page.locator(f'[data-state="{index}"]').click()
        check('State phase ' + str(index), page.locator(f'[data-state="{index}"]').get_attribute('aria-pressed') == 'true')
    page.locator('[data-state="0"]').click()
    for group, count in [('SRS', 6), ('HRS', 7), ('all', 13)]:
        page.locator(f'[data-filter="{group}"]').click()
        check('Validation filter ' + group, page.locator('#validation-rows tr:visible').count() == count)
    page.locator('[data-lightbox]').first.click()
    check('Lightbox opens', page.locator('#lightbox').evaluate('(d)=>d.open'))
    check('Lightbox image loads', page.locator('#lightbox-image').evaluate('(i)=>i.complete&&i.naturalWidth>0'))
    page.keyboard.press('ArrowRight')
    check('Lightbox next', page.locator('#lightbox-image').get_attribute('src') == 'Image8.jpeg')
    page.keyboard.press('ArrowLeft')
    check('Lightbox previous', page.locator('#lightbox-image').get_attribute('src') == 'Image7.jpeg')
    page.keyboard.press('Escape')
    check('Lightbox Escape', not page.locator('#lightbox').evaluate('(d)=>d.open'))
    check('Lightbox restores focus', page.locator('[data-lightbox]').first.evaluate('(b)=>document.activeElement===b'))
    page.locator('.interior .photo-button').click()
    check('Interior enlargement', page.locator('#lightbox-image').get_attribute('src').endswith('Image10.jpeg'))
    page.locator('.lightbox-close').click()
    page.locator('.original-diagram summary').click()
    check('Original diagrams expand', page.locator('.original-diagram').get_attribute('open') is not None)
    page.locator('.original-diagram summary').click()
    capture(page, 'desktop')

    # Verify every local navigation destination and anchor, including full-report fragments.
    local_links = page.locator('a[href]').evaluate_all('(as)=>as.map(a=>a.href).filter(h=>h.startsWith(location.origin))')
    for link in set(local_links):
        parsed = urlsplit(link)
        if parsed.path.rstrip('/') == urlsplit(BASE).path.rstrip('/') or parsed.path.endswith('/index.html'):
            if parsed.fragment:
                check('Home anchor #' + parsed.fragment, page.locator('[id="' + unquote(parsed.fragment) + '"]').count() == 1)
        else:
            response = page.request.get(link)
            check('Local destination ' + parsed.path, response.ok)

    for width, height, label in [(768, 1024, 'tablet'), (390, 844, 'mobile'), (320, 720, 'mobile-small')]:
        page.set_viewport_size({'width': width, 'height': height})
        page.goto(BASE, wait_until='networkidle')
        check(label + ' no page overflow', page.evaluate('document.documentElement.scrollWidth<=innerWidth'))
        if width < 761:
            page.locator('.menu-toggle').click()
            check(label + ' menu opens', page.locator('.menu-toggle').get_attribute('aria-expanded') == 'true')
            page.locator('#primary-nav a[href="#architecture"]').click()
            check(label + ' menu navigation', page.evaluate('location.hash') == '#architecture')
            check(label + ' menu closes', page.locator('.menu-toggle').get_attribute('aria-expanded') == 'false')
            page.locator('[data-module="tof"]').click()
            check(label + ' architecture detail', page.locator('#module-title').inner_text() == 'VL53L0X ToF')
        capture(page, label)

    page.set_viewport_size({'width': 1440, 'height': 1000})
    page.goto(BASE + 'report.html#final-report', wait_until='networkidle')
    check('Internal Final Report exists', page.locator('#final-report').count() == 1)
    headings = page.locator('#report-content h2').all_text_contents()
    check('All seven README chapters', len(headings) == 7)
    for chapter in ['Final Project Proposal', 'Sprint Review #1', 'Sprint Review #2', 'MVP Demo', 'Final Report', 'Appendix — Firmware and external libraries', 'References']:
        check('README chapter ' + chapter, chapter in headings)
    check('README tables retained', page.locator('#report-content table').count() >= 20)
    expected_images = re.findall(r'!\[[^\]]*\]\(([^)]+)\)', (ROOT / 'README.md').read_text(encoding='utf-8'))
    displayed_images = page.locator('#report-content img').evaluate_all('(imgs)=>imgs.map(i=>i.getAttribute("src"))')
    check('Report images excluding omitted scope figure', displayed_images == [src for src in expected_images if src != 'pwmDC.png'])
    check('Report images load', not check_images(page))
    check('Report has no unrendered Liquid', '{% capture' not in page.locator('#report-content').inner_text())
    check('Report source links target GitHub', page.locator('#report-content a[href^="nexi/"]').count() == 0)
    toc_links = page.locator('#report-toc a').evaluate_all('(as)=>as.map(a=>a.hash.slice(1))')
    for anchor in toc_links:
        check('Report TOC #' + anchor, page.locator('[id="' + anchor + '"]').count() == 1)
    for link in set(local_links):
        parsed = urlsplit(link)
        if parsed.path.endswith('report.html') and parsed.fragment:
            check('Cross-page report anchor #' + parsed.fragment, page.locator('[id="' + parsed.fragment + '"]').count() == 1)
    report_text = page.locator('#report-content').inner_text()
    check('Original final results unchanged in report', 'Confirmed. ToF ranging period set to 50 ms' in report_text)
    capture(page, 'report-desktop')
    page.set_viewport_size({'width': 390, 'height': 844})
    check('Report mobile no page overflow', page.evaluate('document.documentElement.scrollWidth<=innerWidth'))
    capture(page, 'report-mobile')
    page.emulate_media(media='print')
    check('Report print hides navigation', not page.locator('.site-header').is_visible())
    page.emulate_media(media='screen', reduced_motion='reduce')
    page.goto(BASE, wait_until='networkidle')
    check('Reduced-motion content visible', page.locator('#overview').evaluate('(e)=>getComputedStyle(e).opacity') == '1')
    # Excluded source files should not be published by the preview / Jekyll configuration.
    for path in ['NEXI_Blynk_Bridge.ino', 'Nexi_ESP32_code.ino', 'nexi/Src/main.c', 'debug.log']:
        check('Excluded private source ' + path, page.request.get(BASE + path).status == 404)
    check('No local JavaScript / Console errors', not errors)

    # Separate external playback checks from local acceptance: permissions/network can vary.
    video_page = browser.new_page(viewport={'width': 1200, 'height': 900})
    external = []
    video_page.on('requestfailed', lambda req: external.append({'url': req.url, 'failure': req.failure}) if 'drive.google.com' in req.url else None)
    video_page.goto(BASE, wait_until='networkidle')
    for i in range(4):
        video_page.locator(f'[data-video="{i}"]').click()
        frame = video_page.locator('#video-screen iframe')
        check('Video ' + str(i) + ' embeds', '/preview' in frame.get_attribute('src'))
        check('Video ' + str(i) + ' fallback matches', frame.get_attribute('src').replace('/preview', '/view?usp=sharing') == video_page.locator('#video-direct').get_attribute('href'))
        video_page.wait_for_timeout(1000)
    video_page.close()
    browser.close()

result = {'passed': len(checks), 'checks': checks, 'local_console_errors': errors, 'external_video_request_failures': external,
          'notes': ['Local report renderer: Mistune. Production: native GitHub Pages Jekyll/Kramdown.', 'Video permission, duration <=5 minutes and audio quality require manual confirmation.']}
(OUT / 'test-results.json').write_text(json.dumps(result, ensure_ascii=False, indent=2), encoding='utf-8')
print(json.dumps({'passed': len(checks), 'console_errors': errors, 'external_failures': len(external)}, ensure_ascii=True))

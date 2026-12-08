"""Preview the Pages site at its production subpath without a Ruby install.

Run: python scripts/preview_website.py
Requires mistune for the README render only: python -m pip install mistune
Production uses GitHub Pages' native Jekyll/Kramdown, not this server.
"""
from http.server import ThreadingHTTPServer, SimpleHTTPRequestHandler
from pathlib import Path
from urllib.parse import unquote, urlsplit
import argparse
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
PREFIX = '/final-project-t18/'
EXCLUDED = {'nexi', 'NEXI_Blynk_Bridge', 'STM_UART', 'tmp', 'scripts',
            'README.html', 'README.pdf', 'debug.log', 'WEBSITE.md', 'WEBSITE-TESTS.md'}

def render_report():
    try:
        import mistune
    except ImportError:
        raise RuntimeError('Report preview requires mistune: python -m pip install mistune')
    source = (ROOT / 'README.md').read_text(encoding='utf-8')
    history, heading, final_report = source.partition('## Final Report')
    history = ''.join(
        line.replace('SRS-05', 'SRS-04').replace('SRS-06', 'SRS-05')
        for line in history.splitlines(keepends=True) if '| SRS-04 |' not in line
    )
    source = history + heading + final_report
    template = (ROOT / 'report.html').read_text(encoding='utf-8')
    expression = re.search(r'{{\s*project_readme\b.*?\|\s*markdownify\s*}}', template, re.S).group()
    for omitted in re.findall(r"\|\s*remove:\s*'([^']*)'", expression):
        source = source.replace(omitted, '')
    for old, new in re.findall(r"\|\s*replace:\s*'([^']*)',\s*'([^']*)'", expression):
        source = source.replace(old, new)
    if hasattr(mistune, 'create_markdown'):
        rendered = mistune.create_markdown(escape=False, plugins=['table', 'strikethrough'])(source)
    else:
        rendered = mistune.markdown(source)  # Compatibility with the installed 0.8 renderer.
    # Provide anchors before JS, matching the report enhancement.
    seen = {}
    def heading(match):
        level, text = match.group(1), match.group(2)
        plain = re.sub('<[^>]+>', '', text).lower()
        slug = re.sub(r'[^\w\s-]', '', plain).replace(' ', '-')
        count = seen.get(slug, 0); seen[slug] = count + 1
        return f'<h{level} id="{slug + ("-" + str(count) if count else "")}">{text}</h{level}>'
    rendered = re.sub(r'<h([1-6])>(.*?)</h\1>', heading, rendered)
    template = re.sub(r'^---\r?\n.*?\r?\n---\r?\n', '', template, count=1, flags=re.S)
    start = template.index('{% capture original_readme %}')
    template = template[:start] + template[template.index(expression, start):]
    template = template.replace(expression, rendered)
    return template.encode('utf-8')

class Preview(SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, directory=str(ROOT), **kwargs)

    def do_GET(self):
        request = unquote(urlsplit(self.path).path)
        if request == '/':
            self.send_response(302); self.send_header('Location', PREFIX); self.end_headers(); return
        if not request.startswith(PREFIX):
            self.send_error(404); return
        relative = request[len(PREFIX):]
        parts = Path(relative).parts
        if '..' in parts or any(part.startswith('.') for part in parts) or (parts and parts[0] in EXCLUDED) or Path(relative).suffix in {'.ino', '.c', '.h'}:
            self.send_error(404); return
        if relative == 'report.html':
            try:
                body = render_report()
            except RuntimeError as error:
                self.send_error(500, str(error)); return
            self.send_response(200); self.send_header('Content-Type', 'text/html; charset=utf-8')
            self.send_header('Content-Length', str(len(body))); self.end_headers(); self.wfile.write(body); return
        self.path = '/' + relative
        super().do_GET()

    def list_directory(self, path):
        self.send_error(404)

if __name__ == '__main__':
    parser = argparse.ArgumentParser(); parser.add_argument('--port', type=int, default=8000)
    args = parser.parse_args()
    render_report()  # Fail early with an actionable message if preview renderer is missing.
    print(f'NEXI preview: http://127.0.0.1:{args.port}{PREFIX}', flush=True)
    try:
        ThreadingHTTPServer(('127.0.0.1', args.port), Preview).serve_forever()
    except KeyboardInterrupt:
        sys.exit(0)

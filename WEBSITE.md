# NEXI website maintenance

The portfolio lives in this repository and targets the existing GitHub Pages project path `/final-project-t18/`. No repository, visibility, Pages setting, commit or push has been changed automatically.

## Files

- `index.html`: project portfolio, real hardware photos and final demo entry point.
- `assets/css/style.css`: responsive navy / Penn Red / cyan design and print styles.
- `assets/js/main.js`: interactive architecture, Auto state walkthrough, evidence filters, video selection, menu, scroll feedback and accessible native-dialog gallery.
- `assets/js/report.js`: full-document table of contents, stable anchors, source-link routing, table scrolling and print action.
- `assets/favicon.svg`: code-drawn robot favicon.
- `report.html`: Jekyll page that renders **the existing README.md directly** using `include_relative` and `markdownify`. Do not copy the report into a second Markdown file.
- `_config.yml`: existing repository's Pages path and Jekyll configuration. Firmware, debug logs, preview scripts and temporary test files are excluded from website output.
- `scripts/preview_website.py`: local preview at the production subpath using Python and Mistune. Production rendering uses GitHub Pages' native Jekyll/Kramdown.
- `scripts/test_website.py`: optional Chrome / Playwright acceptance checks.
- `WEBSITE-TESTS.md`: verification results, course requirements and remaining manual checks.

## Preview locally

From the repository root:

```powershell
python -m pip install mistune
python scripts/preview_website.py
```

Open **http://127.0.0.1:8000/final-project-t18/**. The complete report is at `report.html`. Keep the terminal running and use Ctrl+C to stop it. The server binds only to 127.0.0.1. An alternate port is supported with `--port 8001`.

If the browser reports “connection refused”, restart the preview command in the repository terminal and keep that terminal open. Open the URL on the computer running the preview. A phone or another computer resolves 127.0.0.1 to itself.

Do not open `report.html` directly with `file://` or a plain static file server: its README include must be rendered. The Python preview does that without needing Ruby. For a production-identical build, use an existing GitHub Pages-compatible Jekyll installation with `jekyll serve --baseurl /final-project-t18`; no Ruby build was executed in this environment.

Optional browser checks (Chrome must already be installed):

```powershell
python -m pip install playwright
python scripts/test_website.py
```

Screenshots and JSON results are written under `tmp/website/`; do not stage that folder or its downloaded dependencies.

## Commit and publish when ready

Review `git status` and stage only these website files. `README.pdf` was already modified before website work and must be reviewed separately with its owner.

```powershell
git diff -- README.md nexi NEXI_Blynk_Bridge STM_UART NEXI_Blynk_Bridge.ino Nexi_ESP32_code.ino uart_STM32andESP32_test.c
git add index.html report.html _config.yml assets/css/style.css assets/js/main.js assets/js/report.js assets/favicon.svg scripts/.gitignore scripts/preview_website.py scripts/test_website.py WEBSITE.md WEBSITE-TESTS.md
git diff --cached --stat
git diff --cached
git commit -m "Add NEXI engineering portfolio and full project documentation"
```

Only after your review, manually run `git push origin main`. This is an instruction for you; the website work has **not** pushed anything. Reuse the existing repository and Pages site. If its existing deployment serves `main` / repository root through Jekyll, these files fit that setup. If it currently serves `/docs` or uses a custom Actions build, the owner needs to confirm how to include the root website; this task did not inspect or change remote Pages settings.

After deployment, inspect the existing Pages build result and open https://upenn-embedded.github.io/final-project-t18/ and its `report.html#final-report` entry. Confirm all internal links, videos and images under that actual subpath.

## Content provenance and maintenance

All project photography and Google Drive video IDs come from the current README. No synthetic project photography is used. The homepage explains the final implementation; proposal diagrams are labeled historical. The report retains all README content, section structure, original team name, numbering and historical plans.

The user-requested portfolio team name is **404 Brain Not Found**; the preserved README says **404 Not Found**. Confirm the final public naming with the team without silently editing the README.

The original Proposal numbers wireless control as SRS-05 and edge/low-voltage safety as SRS-06. The Final Report reuses SRS-04 / SRS-05 for those functions. The homepage explicitly maps to the Proposal IDs and retains the omitted scan/map requirement. It also distinguishes source configuration, demonstrations, measured evidence and missing validation.

The checked-in firmware is authoritative where historical MVP prose differs: low/high manual commands are 50% / 80%, Auto is capped at 50%, and the right-wheel gain is 80%. The MVP prose still describes 60%. Future source changes require updating the homepage's engineering summaries and evidence table; report body changes need only a README update by the team.

## Existing source credentials

A read-only scan found credential-like literal assignments in the existing ESP32 source files. Values were not printed, copied into website files or modified. Locations needing owner review:

- `NEXI_Blynk_Bridge.ino`: lines 4, 10–11.
- `NEXI_Blynk_Bridge/NEXI_Blynk_Bridge.ino`: lines 4, 10–11.
- `Nexi_ESP32_code.ino`: lines 35, 37–38.

The Jekyll configuration excludes these files and firmware directories from Pages output. This does **not** remove credentials from GitHub source or history. Owners should review and rotate actual credentials, and arrange source/history cleanup separately. That work is outside the authorized website-only changes. Do not print the values in issues, reports or commit descriptions.

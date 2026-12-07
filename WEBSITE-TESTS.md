# Website verification record

## Scope and result

Tested locally with real headless Google Chrome through Python Playwright, serving the project at `/final-project-t18/` through `scripts/preview_website.py`. The browser acceptance run passed **132 checks**, with **zero local JavaScript or Console errors**. Screenshots and detailed JSON results are in `tmp/website/` and are not website deployment assets.

Desktop (1440 × 1000), tablet (768 × 1024), mobile (390 × 844) and narrow mobile (320 × 720) were exercised. An initial tablet overflow caused by the hero glow was corrected and the suite rerun successfully.

Checks cover:

- Home and full report images load; no page-level horizontal overflow at tested widths. Wide tables scroll within their own regions.
- Nine architecture modules expose descriptions and source links; five Auto phases expose the corresponding behavior.
- SRS / HRS / all filters show 6 / 7 / 13 original requirements.
- Gallery opens, changes photos with arrow keys, closes with Escape and restores focus. The interior image enlarges; proposal diagrams expand.
- Mobile menu opens, follows the selected navigation and closes.
- Local homepage destinations, cross-page report anchors and generated report directory links resolve.
- The report retains seven major README chapters, tables and every Markdown image reference, including the complete Final Report, library appendix and references.
- Firmware links in the report route to GitHub source, since firmware files are excluded from Pages output.
- Print styles hide navigation; reduced-motion preference keeps content visible.
- Four real README video IDs produce matching Google Drive preview iframes and direct-view fallback links.
- Preview requests for excluded firmware and debug files return 404.

## Verification limits

The local renderer is Mistune; production uses GitHub Pages' native Jekyll/Kramdown. Ruby/Jekyll was not installed here, and no remote Pages deployment or settings change was performed. The final native Pages build must be checked after the owner publishes.

The browser checked iframe creation, video selection and direct-link consistency. Rapid video switching produced aborted external frame requests; a longer sandboxed attempt returned `ERR_NETWORK_ACCESS_DENIED`. A separate network-enabled, signed-out Chrome check reached all four existing Drive preview URLs and observed a Google sign-in page for each. These links therefore cannot be certified as anonymously playable. The teaching team's authorized Penn-account access, video duration (main demo ≤5 minutes) and audio quality need human confirmation. External hosting availability is separate from local site correctness. Network-check screenshots and results are saved locally under `tmp/website/video-*`.

## Course website requirements

The supplied ESE5190 Fall 2026 Final Project Manual, especially pages 15–16, requires the same semester repository, all project documentation on the website, a final-product video of at most five minutes, final exterior/interior photos, validation of at least three SRS and three HRS based on quantified performance and proof of work, and a reflection/conclusion. Page 5 permits thoughtful AI use for web development while prohibiting AI-written project firmware. This task only changes website files.

Implemented website coverage:

| Requirement | Website implementation | Remaining owner check |
|---|---|---|
| Existing repository / Pages | Root site and `/final-project-t18/` paths | Existing remote Pages source/build configuration |
| Complete documentation | README included directly in `report.html` | Native Pages build after publishing |
| Final product video | Four existing final-demo links, lazy-loaded Drive player and fallback | Access, main video ≤5 minutes, audio and visual quality |
| Exterior/interior imagery | Final Figures 7–10, gallery and interior section | None identified for local display |
| Software validation | All six Proposal SRS IDs, status, evidence and limitations | Missing latency/rate measurements; servo scan omitted; low-voltage protection absent |
| Hardware validation | All seven HRS IDs, scope capture, source review and video references | Missing sensor accuracy datasets, ripple, drop height, runtime and battery ADC validation |
| Reflection | Achievements, design changes, challenges, lessons and future work | Team review of wording |
| External library appendix | Full original appendix in internal report | Team confirms explanation meets instructor expectations |

The website does not manufacture quantitative results or claim that functional demonstrations establish every original numerical requirement. The existing evidence is insufficient to certify that the Manual's minimum quantified validation has been fully satisfied. In particular, configured periods and thresholds are explicitly identified as configuration rather than measurements.

## Preservation and security

`README.md`, all firmware and existing assets were left unchanged. The pre-existing `README.pdf` modification was preserved. A before/after hash comparison of originally tracked files is part of the final check; the expected sole pre-existing difference from Git HEAD remains `README.pdf`.

Credential-like literals were found in existing ESP32 sources; values were never printed. See `WEBSITE.md` for file/line locations and the distinction between excluding source from Pages and removing credentials from the source repository. Website source does not include those credential values. Review and rotation remain the owners' responsibility.

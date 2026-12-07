'use strict';
const content = document.getElementById('report-content');
// Normalize heading anchors consistently across Kramdown and local preview.
const counts = new Map();
content.querySelectorAll('h1,h2,h3,h4,h5,h6').forEach(heading => {
  const base = heading.textContent.toLowerCase().replace(/[^\p{L}\p{N}\s_-]/gu, '').replace(/\s/g, '-');
  const count = counts.get(base) || 0; counts.set(base, count + 1);
  heading.id = count ? `${base}-${count}` : base;
});
const toc = document.getElementById('report-toc'); toc.replaceChildren();
content.querySelectorAll('h2,h3').forEach(heading => {
  const link = document.createElement('a'); link.href = '#' + heading.id; link.textContent = heading.textContent;
  if (heading.tagName === 'H3') link.className = 'subchapter';
  toc.append(link);
});
content.querySelectorAll('table').forEach(table => {
  const wrapper = document.createElement('div'); wrapper.className = 'table-scroll'; wrapper.tabIndex = 0;
  wrapper.setAttribute('role', 'region'); wrapper.setAttribute('aria-label', 'Scrollable project documentation table');
  table.before(wrapper); wrapper.append(table);
});
const repo = 'https://github.com/upenn-embedded/final-project-t18/';
content.querySelectorAll('a[href]').forEach(link => {
  const path = link.getAttribute('href');
  if (/^(nexi|NEXI_Blynk_Bridge|STM_UART)\//.test(path)) link.href = repo + (path.endsWith('/') || /\/Src\/?$/.test(path) ? 'tree/' : 'blob/') + 'main/' + path;
});
content.querySelectorAll('img').forEach(img => { img.loading = 'lazy'; img.decoding = 'async'; });
document.getElementById('print-report').addEventListener('click', () => window.print());
if ('IntersectionObserver' in window) {
  const observer = new IntersectionObserver(entries => entries.forEach(entry => {
    if (entry.isIntersecting) toc.querySelectorAll('a').forEach(link => link.classList.toggle('active', link.hash === '#' + entry.target.id));
  }), { rootMargin: '-10% 0px -70% 0px' });
  content.querySelectorAll('h2,h3').forEach(heading => observer.observe(heading));
}
// The browser may resolve the original fragment before the normalized IDs exist.
if (location.hash) {
  const target = document.getElementById(decodeURIComponent(location.hash.slice(1)));
  if (target) requestAnimationFrame(() => target.scrollIntoView({ behavior: 'instant', block: 'start' }));
}

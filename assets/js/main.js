'use strict';
const sourceRoot = 'https://github.com/upenn-embedded/final-project-t18/blob/main/';
const modules = {
  stm: ['STM32F411RE', 'The primary application controller. Runs sensing, facial expressions, manual and autonomous motion, and safety interlocks in register-level C using CMSIS definitions.', '100 MHz system clock; super loop with a 1 ms SysTick time base.', 'nexi/Src/main.c'],
  esp: ['ESP32 Feather / Blynk', 'Receives smartphone controls and forwards commands to the STM32. Supplies connectivity while the STM32 retains robot application and safety decisions.', 'Wi-Fi to Blynk; USART6 on STM32 PC6 TX / PC7 RX, 115200 baud, 8N1; four-byte validated frames.', 'nexi/Src/esp_link.c'],
  tof: ['VL53L0X ToF', 'Measures forward distance. The final robot uses a fixed sensor, without the proposed scanning servo or polar map. Obstacle guard engages below 15 cm and releases above 18 cm.', 'Shared I²C1, PB8 SCL / PB9 SDA, 100 kHz. Continuous ranging configured for 50 ms.', 'nexi/Src/vl53l0x.c'],
  imu: ['LSM6DSO IMU', 'Reports orientation and tilt. Tilt drives the dizzy expression and motor protection. Invalid or stale IMU samples block autonomous motion.', 'Shared I²C1 at 100 kHz; sampled every 20 ms. Tilt threshold 30°, release at 25°.', 'nexi/Src/imu.c'],
  ir: ['QRE1113 analog IR sensors', 'Two downward-facing reflectance sensors detect left and right table edges. The edge side informs the Auto turn direction; unresolved edge conditions keep the robot stopped.', 'ADC1: left PA4 / channel 4; right PB0 / channel 8. Sampled every 5 ms. Edge above 4000; table below 3800 (12-bit ADC).', 'nexi/Src/edge.c'],
  light: ['Ambient light sensor', 'A photoresistor divider supplies ambient-light data for expression selection. The dark threshold is calibrated against the startup ambient level.', 'ADC1 channel 0 on PA0. Ambient light and IMU tasks are scheduled every 20 ms.', 'nexi/Src/main.c'],
  lcd: ['ST7735R LCD', 'Displays sensor-driven facial expressions and live distance. LCD graphics reuse the team’s Lab 4 work, adapted to STM32 peripherals.', 'SPI2: PB13 SCK, PB15 MOSI, PB12 CS. Additional GPIO controls; backlight via TIM2 CH3.', 'nexi/Inc/ST7735.h'],
  driver: ['TB6612FNG motor driver', 'Controls two motors independently using PWM and direction/standby signals. Motor and logic circuits use separate supply paths with a common ground.', 'TIM3 CH1 / CH2, PA6 / PA7, configured at 20 kHz. Direction PC0–PC3; standby PC4.', 'nexi/Src/motor.c'],
  motors: ['Two TT DC motors', 'Differential drive produces forward, reverse and turning motion. The right wheel is scaled down to compensate for unequal wheel speeds; wheel-speed feedback is a future improvement.', 'Two independent TB6612FNG outputs. Left gain 100%, right gain 80%; a 50% command produces 50:40 duty.', 'nexi/Inc/board.h']
};
document.querySelectorAll('[data-module]').forEach(button => {
  button.setAttribute('aria-pressed', String(button.classList.contains('selected')));
  button.addEventListener('click', () => {
    const [title, description, connection, file] = modules[button.dataset.module];
    document.getElementById('module-title').textContent = title;
    document.getElementById('module-description').textContent = description;
    document.getElementById('module-interface').textContent = connection;
    document.getElementById('module-source').href = sourceRoot + file;
    document.querySelectorAll('[data-module]').forEach(item => {
      item.classList.toggle('selected', item === button);
      item.setAttribute('aria-pressed', String(item === button));
    });
  });
});
const states = [
  ['Cruise / Forward motion', 'Drive forward with the Auto duty capped at 50% before right-wheel compensation. An edge or forward obstacle below 15 cm triggers Brake.'],
  ['Brake / 100 ms configured hold', 'Stop before recovery. Remember which edge was detected: a left edge selects a right turn; a right-only edge selects a left turn. Obstacle-only recovery turns right.'],
  ['Backup / 350 ms configured window', 'Reverse only within the bounded backup window. After backing up, skip Turn if either IR sensor still sees an edge; enter Wait instead. There are no rear sensors.'],
  ['Turn / 500 ms configured window', 'Spin in place away from the detected edge. An edge during turning triggers Brake. After the turn, enter Wait and reevaluate the sensor conditions.'],
  ['Wait / Reevaluate before moving', 'Cruise resumes only when both IR sensors see the table and ToF reads at least 18 cm. A persistent obstacle permits another in-place turn after 300 ms, without another backup. An unresolved edge requires manual repositioning. Invalid/stale ToF or IMU data, or excess tilt, also forces Wait.']
];
document.querySelectorAll('[data-state]').forEach(button => {
  button.setAttribute('aria-pressed', String(button.classList.contains('active')));
  button.addEventListener('click', () => {
    const [title, text] = states[Number(button.dataset.state)];
    document.getElementById('state-title').textContent = title;
    document.getElementById('state-description').textContent = text;
    document.querySelectorAll('[data-state]').forEach(item => { item.classList.toggle('active', item === button); item.setAttribute('aria-pressed', String(item === button)); });
  });
});
const videos = [
  ['1V6a49H3zdtaqTIGLdWkYuzAlDnuJ7QMd', 'General functionality — phone control & Auto avoidance'],
  ['1k-goR9WnvfqQallJFg-f5vGsIXIMH3uV', 'IR edge detection — tabletop safety response'],
  ['16EWpB_-cWzklqKfyWm_pgLIdERBI7c8D', 'IMU tilt response — orientation-driven expression'],
  ['1XVlxjJ3mYqbUiLzGSWq32W3P2WBvRR4f', 'ToF distance readings — live distance on the LCD']
];
function chooseVideo(index) {
  const [id, title] = videos[index];
  const frame = document.createElement('iframe');
  frame.src = `https://drive.google.com/file/d/${id}/preview`;
  frame.title = `NEXI: ${title}`;
  frame.allow = 'fullscreen'; frame.allowFullscreen = true;
  frame.referrerPolicy = 'strict-origin-when-cross-origin';
  document.getElementById('video-screen').replaceChildren(frame);
  document.getElementById('video-direct').href = `https://drive.google.com/file/d/${id}/view?usp=sharing`;
  document.getElementById('video-caption').textContent = `0${index + 1} / ${title}`;
  document.querySelectorAll('[data-video]').forEach(button => { const active = Number(button.dataset.video) === index; button.classList.toggle('active', active); button.setAttribute('aria-pressed', String(active)); });
}
document.getElementById('load-video').addEventListener('click', () => chooseVideo(0));
document.querySelectorAll('[data-video]').forEach(button => {
  button.setAttribute('aria-pressed', String(button.classList.contains('active')));
  button.addEventListener('click', () => chooseVideo(Number(button.dataset.video)));
});
document.querySelectorAll('[data-demo]').forEach(link => link.addEventListener('click', () => chooseVideo(Number(link.dataset.demo))));
const evidence = [
  ['SRS-01', 'Distance updates ≤100 ms', 'Function Demonstrated', 'ToF video shows LCD readings changing. Firmware configures 50 ms ranging and 100 ms LCD updates.', 'No measured maximum LCD interval is included. The task period alone does not prove ≤100 ms under load.', 'report.html#final-report'],
  ['SRS-02', 'Expression response ≤200 ms', 'Function Demonstrated', 'IMU video and Figure 9 show the dizzy response; light-driven face logic exists in source.', '20 ms sampling is configured. Event-to-display latency and a separate quantified light test are not supplied.', 'report.html#final-report'],
  ['SRS-03', '20 kHz PWM & obstacle stop', 'Partially Achieved', 'The team measured one motor at 20 kHz / 50% duty. General demo documents avoidance; source sets 15/18 cm hysteresis.', 'Both-channel sweeps, 1% duty steps, and measured ≤100 ms stop latency are not documented.', 'report.html#final-report'],
  ['SRS-04', '180° servo scan & polar map', 'Not Implemented', 'Final conclusion explicitly states the ToF was not mounted on a servo. The final sensor is fixed.', 'No servo sweep, ≤10° scan steps, <3 s sweep measurement or polar map in the final implementation.', 'report.html#final-report'],
  ['SRS-05', 'Wireless commands & 500 ms timeout', 'Function Demonstrated', 'General demo documents phone control. Source validates UART frames and configures the 500 ms wireless timeout.', 'A release-to-stop demo does not measure loss-of-link timeout. No measured disconnect-to-brake trace is supplied.', 'report.html#final-report'],
  ['SRS-06', 'Edge stop & low-voltage protection', 'Partially Achieved', 'IR video shows edge response; firmware samples IR every 5 ms and implements edge interlocks.', 'Measured ≤50 ms edge-stop latency is missing. Battery monitoring / 1 s low-voltage protection is not implemented.', 'report.html#final-report'],
  ['HRS-01', 'Register-level STM32 firmware', 'Verified', 'Source review: STM32F411RE, CMSIS register definitions, direct I²C/SPI/ADC/timer/UART configuration, no HAL application drivers.', 'Verified scope: source architecture. 100 MHz is the configured clock, not an independently measured clock result.', sourceRoot + 'nexi/Inc/board.h'],
  ['HRS-02', 'ToF range 5–100 cm / ±3 cm', 'Function Demonstrated', 'Final ToF video shows live distance readings; source performs range validity checks.', 'No calibrated 5–100 cm dataset or repeated-reading error analysis establishing ±3 cm is included.', 'report.html#final-report'],
  ['HRS-03', 'Shared I²C & tilt accuracy ±5°', 'Partially Achieved', 'ToF and IMU share I²C1; source and the report document bus operation and tilt-driven expressions.', 'Reference-angle measurements at 0°, 30°, 60°, 90° are absent; ±5° accuracy remains unverified.', 'report.html#final-report'],
  ['HRS-04', 'Independent dual-motor drive', 'Function Demonstrated', 'General demo, chassis photos and PWM capture support motor operation. Source applies 100% / 80% wheel gains.', 'One PWM operating point is captured; logic-rail ripple under switching is not quantified.', 'report.html#final-report'],
  ['HRS-05', 'ESP32 wireless / STM32 application', 'Function Demonstrated', 'Phone control demo and source establish the Wi-Fi → ESP32 → USART6 → STM32 path (115200 baud, 8N1).', 'UART configuration is supported by source; no logic-analyzer capture of the final UART traffic is included.', sourceRoot + 'nexi/Src/esp_link.c'],
  ['HRS-06', 'Two IR sensors / >3 cm drop-off', 'Function Demonstrated', 'IR video and Figure 6 support surface/edge response. Source sets ADC hysteresis at 4000 / 3800 of 4095.', 'Actual per-sensor ADC margins and measured drop height are not recorded in a quantitative dataset.', 'report.html#final-report'],
  ['HRS-07', 'Portable power / runtime / ADC', 'Design Changed', 'Final Report documents a USB power bank with capacitors instead of the proposed 8×AA pack.', '45-minute runtime and ±0.1 V battery ADC accuracy are not established. No battery-voltage monitoring implementation.', 'report.html#final-report']
];
const badgeClass = { 'Verified': 'verified', 'Function Demonstrated': 'demonstrated', 'Partially Achieved': 'partial', 'Not Implemented': 'omitted', 'Design Changed': 'changed' };
const rows = document.getElementById('validation-rows');
evidence.forEach(([id, title, status, proof, limits, url]) => {
  const tr = document.createElement('tr'); tr.dataset.kind = id.slice(0, 3);
  const heading = document.createElement('td'); const label = document.createElement('strong'); label.textContent = id; heading.append(label, document.createTextNode(title));
  const state = document.createElement('td'); const badge = document.createElement('span'); badge.className = `badge ${badgeClass[status]}`; badge.textContent = status; state.append(badge);
  const found = document.createElement('td'); found.append(document.createTextNode(proof + ' ')); const link = document.createElement('a'); link.href = url; link.textContent = 'Evidence ↗'; found.append(link);
  const missing = document.createElement('td'); missing.textContent = limits;
  tr.append(heading, state, found, missing); rows.append(tr);
});
document.querySelectorAll('[data-filter]').forEach(button => button.addEventListener('click', () => {
  const filter = button.dataset.filter; let count = 0;
  rows.querySelectorAll('tr').forEach(row => { row.hidden = filter !== 'all' && row.dataset.kind !== filter; if (!row.hidden) count++; });
  document.querySelectorAll('[data-filter]').forEach(item => { item.classList.toggle('active', item === button); item.setAttribute('aria-pressed', String(item === button)); });
  document.getElementById('validation-count').textContent = `Showing ${count} ${filter === 'all' ? 'original' : filter} requirements`;
}));
const menu = document.querySelector('.menu-toggle'); const nav = document.getElementById('primary-nav');
function closeMenu() { nav.classList.remove('open'); menu.setAttribute('aria-expanded', 'false'); }
menu.addEventListener('click', () => { const open = nav.classList.toggle('open'); menu.setAttribute('aria-expanded', String(open)); });
nav.querySelectorAll('a').forEach(link => link.addEventListener('click', closeMenu));
document.addEventListener('keydown', event => { if (event.key === 'Escape') closeMenu(); });
document.addEventListener('click', event => { if (!event.target.closest('.site-header')) closeMenu(); });
const dialog = document.getElementById('lightbox');
const photos = [...document.querySelectorAll('[data-lightbox]')];
let photoIndex = 0;
function showPhoto(index) {
  photoIndex = (index + photos.length) % photos.length;
  const button = photos[photoIndex]; const img = document.getElementById('lightbox-image');
  img.src = button.dataset.lightbox; img.alt = button.querySelector('img').alt;
  document.getElementById('lightbox-caption').textContent = `${photoIndex + 1} / ${photos.length} — ${button.dataset.caption}`;
}
photos.forEach((button, i) => button.addEventListener('click', () => { showPhoto(i); dialog.showModal(); document.body.style.overflow = 'hidden'; }));
document.querySelectorAll('.zoomable').forEach(img => {
  const button = document.createElement('button'); button.className = 'photo-button'; button.setAttribute('aria-label', `Enlarge: ${img.alt}`); img.before(button); button.append(img);
  button.addEventListener('click', () => {
    photoIndex = -1; document.getElementById('lightbox-image').src = img.src; document.getElementById('lightbox-image').alt = img.alt;
    document.getElementById('lightbox-caption').textContent = img.alt;
    dialog.querySelector('.lightbox-prev').hidden = true; dialog.querySelector('.lightbox-next').hidden = true;
    dialog.showModal(); document.body.style.overflow = 'hidden';
  });
});
function nextPhoto(direction) { if (photoIndex >= 0) showPhoto(photoIndex + direction); }
dialog.querySelector('.lightbox-close').addEventListener('click', () => dialog.close());
dialog.querySelector('.lightbox-prev').addEventListener('click', () => nextPhoto(-1));
dialog.querySelector('.lightbox-next').addEventListener('click', () => nextPhoto(1));
dialog.addEventListener('click', event => { if (event.target === dialog) dialog.close(); });
dialog.addEventListener('keydown', event => { if (event.key === 'ArrowRight') nextPhoto(1); if (event.key === 'ArrowLeft') nextPhoto(-1); });
dialog.addEventListener('close', () => { document.body.style.overflow = ''; dialog.querySelector('.lightbox-prev').hidden = false; dialog.querySelector('.lightbox-next').hidden = false; });
if ('IntersectionObserver' in window) {
  document.documentElement.classList.add('js-motion');
  const reveal = new IntersectionObserver(entries => entries.forEach(entry => { if (entry.isIntersecting) { entry.target.classList.add('visible'); reveal.unobserve(entry.target); } }), { threshold: .06 });
  document.querySelectorAll('.reveal').forEach(section => reveal.observe(section));
  const navObserver = new IntersectionObserver(entries => entries.forEach(entry => { if (entry.isIntersecting) nav.querySelectorAll('a').forEach(link => link.classList.toggle('active', link.hash === '#' + entry.target.id)); }), { rootMargin: '-20% 0px -55% 0px' });
  document.querySelectorAll('main>section[id]').forEach(section => navObserver.observe(section));
}

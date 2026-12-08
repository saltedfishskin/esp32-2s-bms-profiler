const char PAGE_TOP[] PROGMEM = R"rawliteral(<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<meta name="theme-color" content="#fbf5e9" media="(prefers-color-scheme: light)">
<meta name="theme-color" content="#0a1640" media="(prefers-color-scheme: dark)">
<title>IoT-Enabled 2S Li-ion BMS Profiler</title>
<style>
/* Fonts */
@font-face { font-family: "Inter"; src: url("/f/inter-latin.woff2") format("woff2"); font-weight: 100 900; font-style: normal; font-display: swap; unicode-range: U+0000-00FF, U+0131, U+0152-0153, U+02BB-02BC, U+02C6, U+02DA, U+02DC, U+0304, U+0308, U+0329, U+2000-206F, U+20AC, U+2122, U+2191, U+2193, U+2212, U+2215, U+FEFF, U+FFFD; }
@font-face { font-family: "Inter"; src: url("/f/inter-greek.woff2") format("woff2"); font-weight: 100 900; font-style: normal; font-display: swap; unicode-range: U+0370-0377, U+037A-037F, U+0384-038A, U+038C, U+038E-03A1, U+03A3-03FF; }
/* Light theme */
:root, [data-theme="light"] {
  --bg: #fbf5e9;
  --grain-1: #f6da7e;
  --grain-2: #fee6bf;
  --grain-3: #c9daf0;
  --surface: #ffffff;
  --surface-sunken: #f5eedf;
  --surface-raised: #ffffff;
  --line: #e9dfcb;
  --line-strong: #9a917e;
  --track: #e3d8c2;
  --ink: #16233f;
  --ink-muted: #4e576b;
  --primary: #3e69ae;
  --on-primary: #ffffff;
  --primary-alt: #407bb5;
  --accent: #f6da7e;
  --on-accent: #16233f;
  --series-2: #1c3768;
  --soft: #fee6bf;
  --ok: #17734a;
  --ok-soft: #e3f4ea;
  --ok-fill: #2f8f5f;
  --warn: #8a5a00;
  --warn-soft: #fdf0cc;
  --warn-fill: #a26e06;
  --fault: #b3261e;
  --fault-soft: #fbe4e1;
  --fault-fill: #c8382d;
  --focus: #3e69ae;
  --shadow-card: 0 1px 2px rgba(22,35,63,0.06), 0 6px 16px rgba(22,35,63,0.05);
  --shadow-raised: 0 2px 6px rgba(22,35,63,0.08), 0 16px 40px rgba(22,35,63,0.14);
}
/* Dark theme */
[data-theme="dark"] {
  --bg: #0a1640;
  --grain-1: #1a2bc2;
  --grain-2: #0a1640;
  --grain-3: #2c3f99;
  --surface: #111f55;
  --surface-sunken: #0c1848;
  --surface-raised: #263a88;
  --line: #22357e;
  --line-strong: #5c72c4;
  --track: #1e2f72;
  --ink: #eaf2fe;
  --ink-muted: #a9bce8;
  --primary: #7891ff;
  --on-primary: #0a1640;
  --primary-alt: #1a2bc2;
  --accent: #abd2fb;
  --on-accent: #0a1640;
  --series-2: #abd2fb;
  --soft: #1b2a78;
  --ok: #6ee7b7;
  --ok-soft: #0f3b3a;
  --ok-fill: #6ee7b7;
  --warn: #f6da7e;
  --warn-soft: #3a3214;
  --warn-fill: #f6da7e;
  --fault: #ff9b93;
  --fault-soft: #47161e;
  --fault-fill: #ff8378;
  --focus: #abd2fb;
  --shadow-card: inset 0 1px 0 rgba(171,210,251,0.06), 0 2px 6px rgba(3,8,30,0.35);
  --shadow-raised: inset 0 1px 0 rgba(171,210,251,0.08), 0 20px 48px rgba(3,8,30,0.6);
}

/* Sizes and type */
:root {
  --space-1: 4px;
  --space-2: 8px;
  --space-3: 12px;
  --space-4: 16px;
  --space-5: 20px;
  --space-6: 24px;
  --space-8: 32px;
  --radius-sm: 8px;
  --radius-md: 12px;
  --radius-lg: 18px;
  --radius-pill: 999px;
  --font-sans: "Inter", system-ui, -apple-system, "Segoe UI", sans-serif;
  --font-num: "Inter", system-ui, -apple-system, "Segoe UI", sans-serif;
}
.title { font-family: var(--font-sans); font-size: 22px; line-height: 28px; font-weight: 800; letter-spacing: -0.01em; }
.heading { font-family: var(--font-sans); font-size: 15px; line-height: 22px; font-weight: 700; }
.body { font-family: var(--font-sans); font-size: 14px; line-height: 20px; font-weight: 500; }
.label { font-family: var(--font-sans); font-size: 11px; line-height: 16px; font-weight: 700; letter-spacing: 0.08em; }
.caption { font-family: var(--font-sans); font-size: 12px; line-height: 16px; font-weight: 500; }
.reading-xl { font-family: var(--font-num); font-size: 44px; line-height: 48px; font-weight: 700; letter-spacing: -0.03em; }
.reading-lg { font-family: var(--font-num); font-size: 26px; line-height: 32px; font-weight: 700; letter-spacing: -0.02em; }
.reading-md { font-family: var(--font-num); font-size: 14px; line-height: 20px; font-weight: 500; }

/* Base */
*, *::before, *::after { box-sizing: border-box; }
html { color-scheme: light; }
[data-theme="dark"] { color-scheme: dark; }
body { margin: 0; font-family: var(--font-sans); font-size: 14px; line-height: 20px; font-weight: 500; background: var(--bg); color: var(--ink); -webkit-font-smoothing: antialiased; }
:root { --glass: color-mix(in srgb, var(--surface) 72%, transparent); --glass-well: color-mix(in srgb, #efe3c8 60%, transparent); --glass-line: color-mix(in srgb, #ffffff 70%, transparent); --glass-blur: blur(22px) saturate(1.5); }
[data-theme="dark"] { --glass: color-mix(in srgb, #060d33 72%, transparent); --glass-well: color-mix(in srgb, #142468 55%, transparent); --glass-line: color-mix(in srgb, var(--accent) 22%, transparent); --glass-blur: blur(22px) saturate(1.4); }
.bms-grainient { position: fixed; inset: 0; width: 100%; height: 100%; display: block; z-index: -1; pointer-events: none; }
::selection { background: var(--accent); color: var(--on-accent); }
:focus-visible { outline: 2px solid var(--focus); outline-offset: 2px; }
* { scrollbar-color: var(--line-strong) transparent; scrollbar-width: thin; }
.bms-range-scale, .bms-balance-scale, .bms-chart text, .bms-legend b, .bms-fault-since, .bms-top-meta, .bms-pulse-bar-head, .bms-session-status, .bms-chip, .bms-banner-detail { font-variant-numeric: tabular-nums; }
.bms-num { font-family: var(--font-num); font-variant-numeric: tabular-nums; }
.bms-unit { font-family: var(--font-sans); font-weight: 600; color: var(--ink-muted); margin-left: 3px; font-size: .5em; letter-spacing: 0; }
.bms-label { font-size: 11px; line-height: 16px; font-weight: 700; letter-spacing: .08em; text-transform: uppercase; color: var(--ink-muted); }
.bms-muted { color: var(--ink-muted); }
.bms-sr { position: absolute; width: 1px; height: 1px; overflow: hidden; clip-path: inset(50%); white-space: nowrap; }
.bms-stage { padding: var(--space-6); display: flex; flex-wrap: wrap; gap: var(--space-4); align-items: flex-start; }
.bms-stack { display: grid; gap: var(--space-3); }
.bms-stack > :is(.bms-range, .bms-unknown-line) + :is(.bms-range, .bms-unknown-line) { margin-top: var(--space-3); }
.bms-icon { width: 20px; height: 20px; flex: none; fill: none; stroke: currentColor; stroke-width: 1.9; stroke-linecap: round; stroke-linejoin: round; }

/* Card */
.bms-card { --tone-soft: transparent; --tone-ink: var(--ink); background: var(--glass); -webkit-backdrop-filter: var(--glass-blur); backdrop-filter: var(--glass-blur); border-radius: var(--radius-lg); box-shadow: var(--shadow-card); --card-pad: var(--space-5); padding: var(--card-pad); min-width: 0; display: flex; flex-direction: column; }
.bms-card[data-tone="warn"] { --tone-soft: var(--warn-soft); --tone-ink: var(--warn); }
.bms-card[data-tone="fault"] { --tone-soft: var(--fault-soft); --tone-ink: var(--fault); }
.bms-card[data-tone="warn"] .bms-card-head, .bms-card[data-tone="fault"] .bms-card-head { margin: calc(-1 * var(--card-pad)) calc(-1 * var(--card-pad)) var(--space-4); padding: var(--card-pad) var(--card-pad) var(--space-3); background: var(--tone-soft); border-radius: var(--radius-lg) var(--radius-lg) 0 0; }
.bms-card-head { display: flex; align-items: center; justify-content: space-between; gap: var(--space-3); margin-bottom: var(--space-4); flex-wrap: wrap; }
.bms-card-title { margin: 0; font-size: 21px; line-height: 28px; font-weight: 800; letter-spacing: -.012em; }
.bms-card-sub { margin: 2px 0 0; font-size: 12px; line-height: 16px; color: var(--ink-muted); }
.bms-card-tools { display: flex; align-items: center; gap: var(--space-2); flex-wrap: wrap; }
.bms-divider { height: 1px; background: var(--line); border: 0; margin: var(--space-4) 0; }
.bms-col { display: flex; flex-direction: column; gap: var(--space-4); min-width: 0; }
.bms-col > .bms-card:last-child { flex: 1; }

/* Chip */
.bms-chip { display: inline-flex; align-items: center; gap: 6px; height: 26px; padding: 0 10px; border-radius: var(--radius-pill); font-size: 12px; line-height: 16px; font-weight: 700; white-space: nowrap; background: var(--soft); color: var(--ink); }
.bms-chip[data-tone="primary"] { background: var(--primary); color: var(--on-primary); }
.bms-chip[data-tone="load"] { background: var(--accent); color: var(--on-accent); }
.bms-chip[data-tone="ok"] { background: var(--ok-soft); color: var(--ok); }
.bms-chip[data-tone="warn"] { background: var(--warn-soft); color: var(--warn); }
.bms-chip[data-tone="fault"] { background: var(--fault-soft); color: var(--fault); }
.bms-chip[data-tone="outline"] { background: transparent; color: var(--ink-muted); box-shadow: inset 0 0 0 1px var(--line-strong); }
.bms-dot { width: 8px; height: 8px; border-radius: 50%; background: currentColor; flex: none; }
.bms-chip[data-tone="ok"] .bms-dot { background: var(--ok-fill); }
.bms-chip[data-tone="warn"] .bms-dot { background: var(--warn-fill); }
.bms-chip[data-tone="fault"] .bms-dot { background: var(--fault-fill); }
.bms-dot[data-pulse] { animation: bms-pulse 1.6s cubic-bezier(.16, 1, .3, 1) infinite; }
@keyframes bms-pulse { 0% { box-shadow: 0 0 0 0 color-mix(in srgb, currentColor 55%, transparent); } 100% { box-shadow: 0 0 0 7px transparent; } }

/* Status banner */
.bms-banner { display: flex; align-items: center; gap: var(--space-3); padding: var(--space-3) var(--space-4); border-radius: var(--radius-lg); background: var(--ok-soft); color: var(--ok); }
.bms-banner[data-tone="warn"] { background: var(--warn-soft); color: var(--warn); }
.bms-banner[data-tone="fault"] { background: var(--fault-soft); color: var(--fault); }
.bms-banner[data-tone="stale"] { background: var(--surface-sunken); color: var(--ink); }
.bms-banner-icon { width: 36px; height: 36px; border-radius: 50%; display: grid; place-items: center; flex: none; background: var(--ok-fill); color: var(--surface); }
.bms-banner[data-tone="warn"] .bms-banner-icon { background: var(--warn-fill); }
.bms-banner[data-tone="fault"] .bms-banner-icon { background: var(--fault-fill); }
.bms-banner[data-tone="stale"] .bms-banner-icon { background: var(--line-strong); }
.bms-banner-icon .bms-icon { width: 18px; height: 18px; stroke-width: 2.4; }
.bms-banner-text { flex: 1; min-width: 0; }
.bms-banner-title { font-size: 16px; line-height: 22px; font-weight: 800; }
.bms-banner-detail { font-size: 13px; line-height: 18px; text-wrap: pretty; }
.bms-banner-more { font-size: 12px; line-height: 16px; margin-top: 2px; display: -webkit-box; -webkit-line-clamp: 2; -webkit-box-orient: vertical; overflow: hidden; overflow-wrap: anywhere; }
.bms-banner > #b-retry { flex: none; margin-left: auto; background: color-mix(in srgb, currentColor 12%, transparent); color: inherit; box-shadow: inset 0 0 0 1px color-mix(in srgb, currentColor 35%, transparent); }
.bms-banner > #b-retry[hidden] { display: none; }
.bms-banner[hidden] { display: none; }

/* Header */
.bms-top-id { display: flex; align-items: flex-start; gap: var(--space-3); min-width: 0; }
.bms-nav-wrap { position: relative; flex: none; }
.bms-menu-btn, .bms-nav { display: none; }
.bms-top { display: flex; align-items: center; justify-content: space-between; gap: var(--space-4); flex-wrap: wrap; }
.bms-topbar { position: sticky; top: 0; z-index: 30; background: color-mix(in srgb, var(--bg) 45%, transparent); -webkit-backdrop-filter: var(--glass-blur); backdrop-filter: var(--glass-blur); }
.bms-topbar > .bms-top { max-width: 1240px; margin: 0 auto; padding: var(--space-4) var(--space-6); }
.bms-top-name { margin: 0; font-size: 32px; line-height: 38px; font-weight: 800; letter-spacing: -.015em; }
/* Title letter swap */
.bms-swap { user-select: none; }
.bms-swap-word { display: inline-block; white-space: nowrap; }
.bms-swap-box { --half: .6em; display: inline-block; position: relative; height: 1.2em; line-height: 1.2em; transform-style: preserve-3d;
  transform: perspective(600px) translateZ(calc(var(--half) * -1)) rotateX(0deg);
  transition: transform .6s cubic-bezier(.16, 1, .3, 1) calc(var(--i) * .03s); }
.bms-swap-face { display: block; backface-visibility: hidden; transform: translateZ(var(--half)); }
.bms-swap-back { position: absolute; inset: 0; transform: rotateX(-90deg) translateZ(var(--half)); }
@media (prefers-reduced-motion: no-preference) {
  .bms-top-name:hover .bms-swap-box { transform: perspective(600px) translateZ(calc(var(--half) * -1)) rotateX(90deg); }
}
.bms-top-meta { display: flex; align-items: center; gap: var(--space-2); flex-wrap: wrap; margin-top: 4px; font-size: 12px; line-height: 16px; color: var(--ink-muted); font-weight: 600; }
.bms-top-meta .bms-num { color: var(--ink); }
/* Uptime roller */
.bms-roll { display: inline-flex; font-size: 13px; font-weight: 700; }
.bms-roll-col { display: inline-grid; overflow: hidden; }
.bms-roll-col > span { grid-area: 1 / 1; }
.bms-roll-in { animation: bms-roll-in .5s cubic-bezier(.16,1,.3,1) both; }
.bms-roll-out { animation: bms-roll-out .5s cubic-bezier(.16,1,.3,1) both; }
@keyframes bms-roll-in { from { transform: translateY(100%); opacity: 0; } }
@keyframes bms-roll-out { to { transform: translateY(-100%); opacity: 0; } }
.bms-top-actions { display: flex; align-items: center; gap: var(--space-2); flex-wrap: wrap; }
.bms-top-chips { display: flex; align-items: center; gap: var(--space-2); flex-wrap: wrap; }
.bms-top-chips:not(:has(.bms-chip)) { display: none; }

/* Metric tile */
.bms-tile { display: grid; gap: 2px; padding: var(--space-3) var(--space-4); border-radius: var(--radius-md); background: var(--glass-well); min-width: 0; }
.bms-tile-value { font-family: var(--font-num); font-variant-numeric: tabular-nums; font-size: 24px; line-height: 30px; font-weight: 700; letter-spacing: -.02em; white-space: nowrap; }
.bms-tile-foot { font-size: 12px; line-height: 16px; color: var(--ink-muted); }
.bms-tile[data-tone="warn"] .bms-tile-value { color: var(--warn); }
.bms-tile[data-tone="fault"] .bms-tile-value { color: var(--fault); }
.bms-tiles { display: grid; grid-template-columns: repeat(2, minmax(0, 1fr)); gap: var(--space-2); }

/* Hero readings */
.bms-hero { display: flex; align-items: baseline; justify-content: space-between; gap: var(--space-3); margin-bottom: var(--space-4); flex-wrap: wrap; }
.bms-reading-xl { font-family: var(--font-num); font-variant-numeric: tabular-nums; font-size: 44px; line-height: 48px; font-weight: 700; letter-spacing: -.035em; }
.bms-reading-lg { font-family: var(--font-num); font-variant-numeric: tabular-nums; font-size: 24px; line-height: 30px; font-weight: 700; letter-spacing: -.02em; }
.bms-hero-side { display: grid; justify-items: end; gap: 0; }
[data-tone="warn"] > .bms-reading-xl, .bms-reading-xl[data-tone="warn"], .bms-reading-lg[data-tone="warn"] { color: var(--warn); }
[data-tone="fault"] > .bms-reading-xl, .bms-reading-xl[data-tone="fault"], .bms-reading-lg[data-tone="fault"] { color: var(--fault); }

/* Big percentages (SoC and SoH) */
.bms-pcts { display: grid; grid-template-columns: repeat(auto-fit, minmax(120px, 1fr)); gap: var(--space-2); }
.bms-pct { display: grid; gap: 2px; padding: var(--space-3) var(--space-4); border-radius: var(--radius-md); background: var(--glass-well); min-width: 0; }
.bms-pct-value { font-family: var(--font-num); font-variant-numeric: tabular-nums; font-size: 36px; line-height: 42px; font-weight: 700; letter-spacing: -.03em; white-space: nowrap; }
.bms-pct-note { font-size: 12px; line-height: 16px; color: var(--ink-muted); }
.bms-unknown-line { display: flex; align-items: center; justify-content: space-between; gap: var(--space-3); padding: var(--space-2) var(--space-3); border-radius: var(--radius-sm); border: 1px dashed var(--line-strong); font-size: 12px; line-height: 16px; color: var(--ink-muted); }

/* Range bar */
.bms-range { --min: 0; --max: 100; --lo: 20; --hi: 80; --value: 50; display: grid; gap: 6px; }
.bms-range-head { display: flex; justify-content: space-between; align-items: baseline; gap: var(--space-2); }
.bms-range-status { font-size: 12px; line-height: 16px; font-weight: 600; color: var(--ink-muted); }
.bms-range[data-state="warn"] .bms-range-status { color: var(--warn); font-weight: 700; }
.bms-range[data-state="fault"] .bms-range-status { color: var(--fault); font-weight: 700; }
.bms-range-track { position: relative; height: 8px; border-radius: var(--radius-pill); background: var(--track); }
.bms-range-zone { position: absolute; top: 0; bottom: 0; border-radius: var(--radius-pill); background: color-mix(in srgb, var(--ok-fill) 50%, var(--track));
  left: calc((var(--lo) - var(--min)) / (var(--max) - var(--min)) * 100%);
  width: calc((var(--hi) - var(--lo)) / (var(--max) - var(--min)) * 100%); }
.bms-range-mark { position: absolute; top: 50%; width: 16px; height: 16px; border-radius: 50%; background: var(--surface); border: 3px solid var(--ink); transform: translate(-50%, -50%); transition: left .5s cubic-bezier(.16, 1, .3, 1);
  left: clamp(0%, calc((var(--value) - var(--min)) / (var(--max) - var(--min)) * 100%), 100%); }
.bms-range[data-state="warn"] .bms-range-mark { border-color: var(--warn-fill); width: 20px; height: 20px; border-width: 5px; }
.bms-range[data-state="fault"] .bms-range-mark { border-color: var(--fault-fill); background: var(--fault-fill); width: 20px; height: 20px; }
.bms-range-scale { display: flex; justify-content: space-between; font-size: 11px; line-height: 14px; color: var(--ink-muted); font-family: var(--font-num); }

.bms-range-trip { position: absolute; top: -5px; bottom: -5px; width: 2px; margin-left: -1px; border-radius: 1px; background: var(--fault-fill);
  left: calc((var(--at) - var(--min)) / (var(--max) - var(--min)) * 100%); }

/* Charge / discharge switches */
.bms-paths { display: grid; grid-template-columns: repeat(2, minmax(0, 1fr)); gap: var(--space-2); margin-top: var(--space-3); }
.bms-pathbtn { font: inherit; display: flex; align-items: center; justify-content: space-between; gap: var(--space-2); width: 100%; min-width: 0; padding: 10px var(--space-3); border: 0; border-radius: var(--radius-md); cursor: pointer; text-align: left; color: var(--surface); background: var(--ok); box-shadow: 0 2px 8px color-mix(in srgb, var(--ok) 30%, transparent); }
.bms-pathbtn:hover { filter: brightness(1.07); }
.bms-pathbtn[data-state="off"], .bms-pathbtn[data-state="held"] { background: var(--fault); box-shadow: 0 2px 8px color-mix(in srgb, var(--fault) 30%, transparent); }
.bms-pathbtn[aria-disabled="true"] { opacity: .55; cursor: not-allowed; box-shadow: none; }
.bms-pathbtn[aria-disabled="true"]:hover { filter: none; }
.bms-pathbtn[data-state="switching"] { background: var(--glass-well); color: var(--ink-muted); box-shadow: inset 0 0 0 1.5px var(--line-strong); cursor: progress; }
.bms-pathbtn-text { display: grid; gap: 1px; min-width: 0; }
.bms-pathbtn-label { font-size: 11px; line-height: 16px; font-weight: 700; letter-spacing: .08em; text-transform: uppercase; }
.bms-pathbtn-state { font-size: 15px; line-height: 20px; font-weight: 800; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }
.bms-pathbtn .bms-icon { width: 22px; height: 22px; stroke-width: 2.3; }

/* Fault list */
.bms-faults { list-style: none; margin: 0; padding: 0; display: grid; gap: var(--space-2); }
.bms-fault { display: grid; gap: 2px; padding: 10px var(--space-3); border-radius: var(--radius-md); background: var(--fault-soft); color: var(--fault); box-shadow: inset 0 0 0 1px color-mix(in srgb, var(--fault-fill) 45%, transparent); }
.bms-fault[data-level="warn"] { background: var(--warn-soft); color: var(--warn); box-shadow: inset 0 0 0 1px color-mix(in srgb, var(--warn-fill) 45%, transparent); }
.bms-fault-top { display: flex; justify-content: space-between; gap: var(--space-2); align-items: baseline; }
.bms-fault-code { font-family: var(--font-num); font-size: 13px; line-height: 18px; font-weight: 700; }
.bms-fault-since { font-family: var(--font-num); font-size: 11px; line-height: 16px; }
.bms-fault-name { font-size: 13px; line-height: 18px; font-weight: 700; }
.bms-fault-meta { font-size: 12px; line-height: 16px; }
.bms-faults-none { margin: 0; font-size: 13px; line-height: 18px; color: var(--ink-muted); }

/* Balance meter */
.bms-balance { --mv: 0; --range: 50; --thresh: 20; display: grid; gap: 6px; }
.bms-balance-track { position: relative; height: 28px; border-radius: var(--radius-sm); background: var(--track); overflow: hidden; }
.bms-balance-band { position: absolute; top: 0; bottom: 0; background: color-mix(in srgb, var(--ok-fill) 22%, var(--track));
  left: calc(50% - var(--thresh) / var(--range) * 50%); width: calc(var(--thresh) / var(--range) * 100%); }
.bms-balance-th { position: absolute; top: 4px; bottom: 4px; width: 0; border-left: 2px dashed var(--line-strong); }
.bms-balance-th.lo { left: calc(50% - var(--thresh) / var(--range) * 50%); }
.bms-balance-th.hi { left: calc(50% + var(--thresh) / var(--range) * 50%); }
.bms-balance-center { position: absolute; left: 50%; top: 0; bottom: 0; width: 2px; margin-left: -1px; background: var(--ink); }
.bms-balance-bar { position: absolute; top: 7px; bottom: 7px; border-radius: 4px; background: var(--ok-fill); transition: left .5s cubic-bezier(.16, 1, .3, 1), width .5s cubic-bezier(.16, 1, .3, 1);
  left: calc(50% + max(min(var(--mv), 0), -1 * var(--range)) / var(--range) * 50%);
  width: calc(min(max(var(--mv), -1 * var(--mv)), var(--range)) / var(--range) * 50%); }
.bms-balance[data-state="warn"] .bms-balance-bar { background: var(--warn-fill); }
.bms-balance[data-state="fault"] .bms-balance-bar { background: var(--fault-fill); }
.bms-balance-scale { display: grid; grid-template-columns: 1fr auto 1fr; font-size: 11px; line-height: 14px; color: var(--ink-muted); font-family: var(--font-num); }
.bms-balance-scale span:last-child { text-align: right; }

/* Status lights */
.bms-lights { display: grid; gap: var(--space-2); }
.bms-light { display: flex; align-items: center; gap: var(--space-3); padding: 10px var(--space-3); border-radius: var(--radius-md); background: var(--glass-well); }
.bms-light-lamp { width: 12px; height: 12px; border-radius: 50%; flex: none; box-shadow: inset 0 0 0 2px var(--line-strong); }
.bms-light[data-on="true"] .bms-light-lamp { background: var(--primary); box-shadow: 0 0 0 4px color-mix(in srgb, var(--primary) 22%, transparent); }
.bms-light[data-on="true"][data-tone="load"] .bms-light-lamp { background: var(--accent); box-shadow: 0 0 0 4px color-mix(in srgb, var(--accent) 35%, transparent), inset 0 0 0 1px var(--line-strong); }
.bms-light[data-tone="fault"] .bms-light-lamp { background: var(--fault-fill); box-shadow: 0 0 0 4px color-mix(in srgb, var(--fault-fill) 25%, transparent); }
.bms-light-text { flex: 1; min-width: 0; display: grid; }
.bms-light-name { font-family: var(--font-num); font-size: 13px; line-height: 18px; font-weight: 700; }
.bms-light-state { font-size: 12px; font-weight: 800; letter-spacing: .06em; color: var(--ink-muted); text-align: right; }
.bms-light[data-on="true"] .bms-light-state { color: var(--ink); }
.bms-light[data-tone="fault"] .bms-light-state { color: var(--fault); }

/* Theme fade */
html.bms-theming, html.bms-theming *, html.bms-theming *::before, html.bms-theming *::after {
  transition: background-color .28s cubic-bezier(.4, 0, .2, 1), color .28s cubic-bezier(.4, 0, .2, 1), border-color .28s cubic-bezier(.4, 0, .2, 1),
              fill .28s cubic-bezier(.4, 0, .2, 1), stroke .28s cubic-bezier(.4, 0, .2, 1), box-shadow .28s cubic-bezier(.4, 0, .2, 1) !important; }
html.bms-theming .bms-toggle-knob { transition: transform .35s cubic-bezier(.16, 1, .3, 1), background-color .28s cubic-bezier(.4, 0, .2, 1), box-shadow .28s cubic-bezier(.4, 0, .2, 1) !important; }

/* Theme toggle */
.bms-toggle { position: relative; display: inline-flex; padding: 4px; border-radius: var(--radius-pill); background: var(--glass); -webkit-backdrop-filter: var(--glass-blur); backdrop-filter: var(--glass-blur); box-shadow: inset 0 0 0 1.5px var(--glass-line), var(--shadow-card); }
.bms-toggle-knob { position: absolute; top: 4px; left: 4px; width: 36px; height: 36px; border-radius: 50%; background: var(--primary); box-shadow: 0 2px 8px color-mix(in srgb, var(--primary) 45%, transparent); transition: transform .35s cubic-bezier(.16, 1, .3, 1); }
.bms-toggle[data-pref="dark"] .bms-toggle-knob, .bms-toggle[data-pref="i"] .bms-toggle-knob { transform: translateX(36px); }
.bms-toggle[data-pref="auto"] .bms-toggle-knob, .bms-toggle[data-pref="t"] .bms-toggle-knob { transform: translateX(72px); }
/* Round button */
.bms-roundbtn { display: grid; place-items: center; width: 44px; height: 44px; padding: 0; border: 0; border-radius: 50%; background: var(--glass); -webkit-backdrop-filter: var(--glass-blur); backdrop-filter: var(--glass-blur); box-shadow: inset 0 0 0 1.5px var(--glass-line), var(--shadow-card); color: var(--ink); cursor: pointer; transition: background-color .25s, color .25s; }
.bms-roundbtn:hover { filter: brightness(1.1); }
.bms-roundbtn[aria-pressed="true"] { background: var(--primary); color: var(--on-primary); box-shadow: 0 2px 8px color-mix(in srgb, var(--primary) 45%, transparent); }
.bms-roundbtn .bms-icon { width: 19px; height: 19px; stroke-width: 2.2; }
.bms-toggle-btn { position: relative; z-index: 1; display: grid; place-items: center; width: 36px; height: 36px; padding: 0; border: 0; border-radius: 50%; background: transparent; color: var(--ink-muted); cursor: pointer; transition: color .25s; }
.bms-toggle-btn:hover { color: var(--ink); }
.bms-toggle-btn[aria-pressed="true"] { color: var(--on-primary); }
.bms-toggle-btn .bms-icon { width: 19px; height: 19px; stroke-width: 2; }

/* Button */
.bms-btn { font: inherit; display: inline-flex; align-items: center; justify-content: center; gap: var(--space-2); height: 38px; padding: 0 var(--space-4); border-radius: var(--radius-md); border: 1px solid var(--line-strong); background: var(--surface); color: var(--ink); font-size: 14px; font-weight: 700; cursor: pointer; white-space: nowrap; transition: background .15s, filter .15s; }
.bms-btn:hover { background: var(--surface-sunken); }
.bms-btn[data-variant="primary"] { background: var(--primary); border-color: var(--primary); color: var(--on-primary); }
.bms-btn[data-variant="primary"]:hover { filter: brightness(1.08); }
.bms-btn[data-variant="rec"] { background: var(--fault); border-color: var(--fault); color: var(--surface); }
.bms-btn[data-variant="rec"]:hover { filter: brightness(1.08); }
.bms-btn[data-variant="rec"] .bms-rec-dot { background: currentColor; }
.bms-btn[data-variant="stop"] { background: var(--fault-soft); border-color: var(--fault-fill); color: var(--fault); }
.bms-btn[data-variant="rec"][aria-pressed="true"] { background: var(--fault-soft); border-color: var(--fault-fill); color: var(--fault); }
.bms-btn[aria-disabled="true"], .bms-btn:disabled { background: var(--surface-sunken); border-color: var(--line); color: var(--ink-muted); cursor: not-allowed; filter: none; }
.bms-btn .bms-icon { width: 18px; height: 18px; }
.bms-btn-sm { height: 32px; padding: 0 12px; font-size: 13px; }
.bms-rec-dot { width: 10px; height: 10px; border-radius: 50%; background: var(--fault-fill); flex: none; }

/* Toast */
.bms-toasts { position: fixed; bottom: var(--space-4); right: var(--space-4); display: grid; gap: var(--space-2); z-index: 10; width: min(400px, calc(100vw - 2 * var(--space-4))); }
.bms-toast { display: flex; align-items: center; gap: var(--space-3); width: 100%; padding: var(--space-3) var(--space-3) var(--space-3) var(--space-4); border-radius: var(--radius-lg); background: var(--surface-raised); color: var(--ink); box-shadow: var(--shadow-raised), inset 0 0 0 1px var(--line); }
.bms-toast[data-tone="ok"] { background: var(--ok-soft); box-shadow: var(--shadow-raised), inset 0 0 0 1px color-mix(in srgb, var(--ok) 25%, transparent); }
.bms-toast[data-tone="warn"] { background: var(--warn-soft); box-shadow: var(--shadow-raised), inset 0 0 0 1px color-mix(in srgb, var(--warn) 25%, transparent); }
.bms-toast[data-tone="fault"] { background: var(--fault-soft); box-shadow: var(--shadow-raised), inset 0 0 0 1px color-mix(in srgb, var(--fault) 25%, transparent); }
.bms-toast-icon { color: var(--primary); display: grid; }
.bms-toast[data-tone="ok"] .bms-toast-icon { color: var(--ok); }
.bms-toast[data-tone="warn"] .bms-toast-icon { color: var(--warn); }
.bms-toast[data-tone="fault"] .bms-toast-icon { color: var(--fault); }
.bms-toast-text { flex: 1; min-width: 0; }
.bms-toast-title { font-weight: 800; font-size: 14px; line-height: 20px; }
.bms-toast-body { font-size: 13px; line-height: 18px; color: var(--ink-muted); }
.bms-toast[data-tone="ok"] .bms-toast-body { color: var(--ok); }
.bms-toast[data-tone="warn"] .bms-toast-body { color: var(--warn); }
.bms-toast[data-tone="fault"] .bms-toast-body { color: var(--fault); }
.bms-toast-action { font: inherit; font-size: 13px; font-weight: 700; height: 32px; padding: 0 12px; border: 0; border-radius: 10px; cursor: pointer; color: var(--ink); background: color-mix(in srgb, var(--ink) 9%, transparent); }
.bms-toast-action:hover { background: color-mix(in srgb, var(--ink) 15%, transparent); }
.bms-toast[data-enter] { animation: bms-toast-in .35s cubic-bezier(.16, 1, .3, 1); }
@keyframes bms-toast-in { from { opacity: 0; transform: translateY(8px); filter: blur(4px); } }

/* Health table */
.bms-table { width: 100%; border-collapse: separate; border-spacing: 0; font-size: 14px; line-height: 20px; }
.bms-table th, .bms-table td { padding: 10px var(--space-3); text-align: right; border-bottom: 1px solid var(--line); white-space: nowrap; vertical-align: top; }
.bms-table thead th { font-size: 11px; line-height: 16px; font-weight: 700; letter-spacing: .08em; text-transform: uppercase; color: var(--ink-muted); background: var(--surface-sunken); border-bottom: 0; }
.bms-table thead th:first-child { text-align: left; border-radius: var(--radius-sm) 0 0 var(--radius-sm); }
.bms-table thead th:last-child { border-radius: 0 var(--radius-sm) var(--radius-sm) 0; }
.bms-table tbody th { text-align: left; font-weight: 600; color: var(--ink); }
.bms-table tbody th small { display: block; font-weight: 500; }
.bms-table td { font-family: var(--font-num); font-variant-numeric: tabular-nums; }
.bms-table tbody tr:last-child > * { border-bottom: 0; }
.bms-table .bms-na { color: var(--ink-muted); font-family: var(--font-sans); white-space: normal; text-align: left; }
.bms-table small { font-family: var(--font-sans); font-size: 12px; color: var(--ink-muted); font-weight: 600; }
.bms-delta { display: block; font-size: 11px; line-height: 14px; color: var(--ink-muted); }
.bms-delta[data-dir="up"] { color: var(--warn); }
.bms-flash { animation: bms-flash 1.6s cubic-bezier(.16, 1, .3, 1); }
@keyframes bms-flash { from { background: color-mix(in srgb, var(--accent) 55%, transparent); } }
.bms-minibar { display: inline-block; vertical-align: middle; width: 56px; height: 6px; margin-left: var(--space-2); border-radius: var(--radius-pill); background: var(--track); position: relative; overflow: hidden; }
.bms-minibar::after { content: ""; position: absolute; inset: 0 auto 0 0; border-radius: inherit; background: var(--primary); width: clamp(0%, calc(var(--v) / var(--max) * 100%), 100%); }
.bms-minibar[data-state="warn"]::after { background: var(--warn-fill); }

/* Charts */
.bms-chart { display: flex; flex-direction: column; gap: var(--space-3); flex: 1; min-height: 0; }
.bms-chart-plot { position: relative; flex: 1; min-height: 200px; }
.bms-chart-plot svg { position: absolute; inset: 0; display: block; width: 100%; height: 100%; overflow: visible; }
.bms-chart .grid { stroke: var(--line); stroke-width: 1; }
.bms-chart .axis { fill: var(--ink-muted); font-family: var(--font-num); font-size: 11px; }
.bms-chart .zero { stroke: var(--line-strong); stroke-width: 1; stroke-dasharray: 3 4; }
.bms-chart .s1 { stroke: var(--primary); stroke-width: 2.5; fill: none; stroke-linejoin: round; stroke-linecap: round; }
.bms-chart .s1-area { fill: var(--primary); fill-opacity: .12; stroke: none; }
.bms-chart .s2 { stroke: var(--series-2); stroke-width: 2; fill: none; stroke-dasharray: 6 4; stroke-linejoin: round; stroke-linecap: round; }
.bms-chart .head-dot { fill: var(--surface); stroke: var(--primary); stroke-width: 2.5; }
.bms-chart .head-dot.s2c { stroke: var(--series-2); }
.bms-chart .end-label { font-family: var(--font-num); font-size: 11px; font-weight: 700; fill: var(--primary); }
.bms-chart .end-label.s2c { fill: var(--series-2); }
.bms-chart .load-win { fill: var(--accent); fill-opacity: .28; }
.bms-chart .load-label { fill: var(--ink); font-size: 11px; font-weight: 700; font-family: var(--font-sans); }
.bms-chart .probe { stroke: var(--line-strong); stroke-width: 1; stroke-dasharray: 2 3; }
.bms-chart .probe-label { fill: var(--ink-muted); font-family: var(--font-num); font-size: 10px; }
.bms-legend { display: flex; gap: var(--space-4); flex-wrap: wrap; font-size: 12px; line-height: 16px; color: var(--ink-muted); font-weight: 600; }
.bms-legend span { display: inline-flex; align-items: center; gap: 6px; }
.bms-legend i { width: 18px; height: 0; border-top: 2.5px solid var(--primary); display: inline-block; }
.bms-legend i.s2 { border-top: 2px dashed var(--series-2); }
.bms-legend b { font-family: var(--font-num); color: var(--ink); font-weight: 700; }
.bms-empty { display: grid; place-items: center; align-content: center; text-align: center; gap: 4px; padding: var(--space-6) var(--space-4); border-radius: var(--radius-md); border: 1px dashed var(--line-strong); color: var(--ink-muted); font-size: 13px; line-height: 18px; }
.bms-empty strong { color: var(--ink); font-size: 14px; }

/* Pulse test */
.bms-pulse-bar { display: grid; gap: 6px; padding: var(--space-3) var(--space-4); border-radius: var(--radius-md); background: color-mix(in srgb, var(--accent) 28%, var(--surface)); margin-bottom: var(--space-4); }
.bms-pulse-bar-head { display: flex; justify-content: space-between; gap: var(--space-3); font-size: 13px; line-height: 18px; font-weight: 700; }
.bms-progress { height: 8px; border-radius: var(--radius-pill); background: var(--track); overflow: hidden; }
.bms-progress > span { display: block; height: 100%; width: calc(var(--p) * 1%); background: var(--accent); box-shadow: inset 0 0 0 1px color-mix(in srgb, var(--on-accent) 20%, transparent); border-radius: inherit; transition: width .1s linear; }
.bms-pulse-reason { font-size: 12px; line-height: 16px; color: var(--ink-muted); text-align: right; }
.bms-pulse-reason[data-tone="warn"] { color: var(--warn); font-weight: 600; }
.bms-pulse-grid { display: grid; grid-template-columns: minmax(0, 1fr); gap: var(--space-4); flex: 1; }
.bms-pulse-grid .bms-chart-plot { min-height: 210px; }
.bms-result-note { margin: var(--space-3) 0 0; font-size: 12px; line-height: 16px; color: var(--ink-muted); text-wrap: pretty; }
.bms-result-note[data-tone="fault"] { color: var(--fault); font-weight: 600; }
.bms-result-note:empty { display: none; }

/* Session */
.bms-session-status { display: flex; align-items: center; gap: var(--space-2); font-size: 13px; line-height: 18px; margin-bottom: var(--space-3); }



/* Stale data */
.bms-stale .bms-reading-xl, .bms-stale .bms-reading-lg, .bms-stale .bms-tile-value, .bms-stale .bms-pct-value, .bms-stale .bms-range, .bms-stale .bms-balance, .bms-stale .bms-chart-plot { opacity: .4; filter: grayscale(.6); transition: opacity .3s; }

/* Dashboard layout */
.bms-dash { max-width: 1240px; margin: 0 auto; padding: var(--space-6); display: grid; gap: var(--space-4); }
.bms-grid { display: grid; grid-template-columns: repeat(12, minmax(0, 1fr)); gap: var(--space-4); }
.bms-span-4 { grid-column: span 4; } .bms-span-8 { grid-column: span 8; } .bms-span-12 { grid-column: span 12; }
/* Tablet */
@media (max-width: 1080px) {
  .bms-grid > * { grid-column: span 6; }
  .bms-grid > .bms-wide { grid-column: span 12; }
  .bms-col { display: contents; }
  .bms-col > * { grid-column: span 6; }
  .bms-o-pack { order: 1; } .bms-o-cell { order: 2; } .bms-o-balance { order: 3; } .bms-o-trend { order: 4; } .bms-o-pulse { order: 5; } .bms-o-side { order: 6; } .bms-o-session { order: 7; }
}
/* Phone */
@media (max-width: 680px) {
  .bms-dash { padding: max(var(--space-4), env(safe-area-inset-top)) max(var(--space-3), env(safe-area-inset-right)) max(var(--space-6), env(safe-area-inset-bottom)) max(var(--space-3), env(safe-area-inset-left)); }
  .bms-top { display: grid; grid-template-columns: auto 1fr; grid-template-areas: "menu actions" "title title" "chips chips"; align-items: center; gap: var(--space-3); }
  .bms-top-chips { grid-area: chips; margin-top: calc(-1 * var(--space-1)); }
  .bms-top-id { display: contents; }
  .bms-nav-wrap { grid-area: menu; }
  .bms-top-title { grid-area: title; }
  .bms-top-actions { display: contents; }
  .bms-top-actions > .bms-toggle { grid-area: actions; justify-self: end; }
  .bms-top-name { font-size: 24px; line-height: 30px; }
  .bms-topbar > .bms-top { padding: max(var(--space-3), env(safe-area-inset-top)) max(var(--space-3), env(safe-area-inset-right)) var(--space-3) max(var(--space-3), env(safe-area-inset-left)); }
  .bms-menu-btn { display: inline-flex; align-items: center; gap: 6px; height: 44px; padding: 0 10px 0 12px; border: 1px solid var(--glass-line); border-radius: var(--radius-md); background: var(--glass); -webkit-backdrop-filter: var(--glass-blur); backdrop-filter: var(--glass-blur); box-shadow: var(--shadow-card); color: var(--ink); font: inherit; font-size: 14px; font-weight: 700; cursor: pointer; white-space: nowrap; }
  .bms-menu-btn .bms-menu-chev { width: 16px; height: 16px; transition: transform .2s cubic-bezier(.16, 1, .3, 1); }
  .bms-menu-btn[aria-expanded="true"] .bms-menu-chev { transform: rotate(180deg); }
  .bms-nav:not([hidden]) { display: grid; gap: 2px; position: absolute; top: calc(100% + 6px); left: 0; z-index: 30; width: min(300px, calc(100vw - 2 * var(--space-3))); padding: 6px; border-radius: var(--radius-lg); background: color-mix(in srgb, var(--surface) 90%, transparent); -webkit-backdrop-filter: var(--glass-blur); backdrop-filter: var(--glass-blur); box-shadow: var(--shadow-raised), inset 0 0 0 1px var(--line); animation: bms-menu-in .2s cubic-bezier(.16, 1, .3, 1); }
  @keyframes bms-menu-in { from { opacity: 0; transform: translateY(-6px); } }
  .bms-nav-item { display: flex; align-items: flex-start; gap: 12px; width: 100%; min-height: 48px; padding: 10px 12px; border: 0; border-radius: var(--radius-md); background: transparent; color: var(--ink); font: inherit; font-size: 15px; line-height: 20px; font-weight: 700; text-align: left; cursor: pointer; }
  .bms-nav-item:hover { background: var(--glass-well); }
  .bms-nav-item small { display: block; margin-top: 1px; font-size: 12px; line-height: 16px; font-weight: 500; color: var(--ink-muted); }
  .bms-nav-item[aria-current="page"] { background: var(--primary); color: var(--on-primary); }
  .bms-nav-item[aria-current="page"] small { color: var(--on-primary); }
  .bms-col { display: contents; }
  .bms-col > * { grid-column: span 12; }
  .bms-o-session { order: 7; }
  .bms-dash[data-view="home"] [data-mview]:not([data-mview~="home"]),
  .bms-dash[data-view="trends"] [data-mview]:not([data-mview~="trends"]),
  .bms-dash[data-view="pulse"] [data-mview]:not([data-mview~="pulse"]) { display: none; }
  .bms-grid > * { grid-column: span 12; }
  .bms-o-pack { order: 1; } .bms-o-cell { order: 2; } .bms-o-pulse { order: 3; } .bms-o-balance { order: 4; } .bms-o-trend { order: 5; } .bms-o-side { order: 6; }
  .bms-card { --card-pad: var(--space-4); }
  .bms-banner { align-items: flex-start; flex-wrap: wrap; }
  .bms-banner > .bms-banner-text { flex: 1 1 calc(100% - 36px - var(--space-3)); }
  .bms-banner > #b-retry { margin-left: calc(36px + var(--space-3)); }
  .bms-card-head > .bms-card-tools { width: 100%; }
  .bms-reading-xl { font-size: 38px; line-height: 42px; }
  .bms-chart-plot { min-height: 180px; }
  .bms-table thead { display: none; }
  .bms-table, .bms-table tbody, .bms-table tr { display: block; }
  .bms-table tr { padding: var(--space-2) 0; border-bottom: 1px solid var(--line); }
  .bms-table tbody tr:last-child { border-bottom: 0; }
  .bms-table th, .bms-table td { display: flex; justify-content: space-between; align-items: baseline; gap: var(--space-3); border: 0; padding: 4px 0; white-space: normal; }
  .bms-table tbody th { display: block; }
  .bms-table td[data-label]::before { content: attr(data-label); font-family: var(--font-sans); font-size: 12px; font-weight: 600; color: var(--ink-muted); }
  .bms-table td > .bms-cellval { text-align: right; }
}
/* Hover and press */
.bms-btn, .bms-roundbtn, .bms-menu-btn { --glow: var(--line-strong); }
.bms-btn[data-variant="primary"], .bms-roundbtn[aria-pressed="true"] { --glow: var(--primary); }
.bms-btn[data-variant="stop"], .bms-btn[data-variant="rec"] { --glow: var(--fault-fill); }
.bms-pathbtn { --glow: var(--ok); }
.bms-pathbtn[data-state="off"], .bms-pathbtn[data-state="held"] { --glow: var(--fault); }
.bms-toast-action { --glow: var(--ink-muted); }
.bms-btn, .bms-pathbtn, .bms-roundbtn, .bms-menu-btn, .bms-toast-action {
  transition: transform .45s cubic-bezier(.34, 1.8, .64, 1), box-shadow .25s, background-color .2s, color .2s, filter .2s; }
@media (hover: hover) {
  .bms-btn:not(:disabled):not([aria-disabled="true"]):hover,
  .bms-pathbtn:not([aria-disabled="true"]):not([data-state="switching"]):hover,
  .bms-roundbtn:hover, .bms-menu-btn:hover, .bms-toast-action:hover { box-shadow: 0 10px 22px -8px color-mix(in srgb, var(--glow) 85%, transparent); }
  .bms-roundbtn:not([aria-pressed="true"]):hover { box-shadow: inset 0 0 0 1.5px var(--glass-line), 0 10px 22px -8px color-mix(in srgb, var(--glow) 85%, transparent); }
}
@media (hover: hover) and (prefers-reduced-motion: no-preference) {
  .bms-btn:not(:disabled):not([aria-disabled="true"]):hover,
  .bms-pathbtn:not([aria-disabled="true"]):not([data-state="switching"]):hover,
  .bms-roundbtn:hover, .bms-menu-btn:hover, .bms-toast-action:hover { transform: translateY(-2px) scale(1.04); }
}
.bms-btn:not(:disabled):not([aria-disabled="true"]):active,
.bms-pathbtn:not([aria-disabled="true"]):not([data-state="switching"]):active,
.bms-roundbtn:active, .bms-menu-btn:active, .bms-toast-action:active { transform: scale(.97); transition-duration: .1s; }

/* Reduced motion */
@media (prefers-reduced-motion: reduce) { *, *::before, *::after { animation: none !important; transition: none !important; } }

</style>
</head>
<body>
<canvas class="bms-grainient" id="grainient" aria-hidden="true"></canvas>
<div class="bms-topbar">
  <header class="bms-top">
    <div class="bms-top-id">
      <div class="bms-nav-wrap">
        <button class="bms-menu-btn" id="menu-btn" aria-haspopup="true" aria-expanded="false" aria-controls="nav-menu"><svg class="bms-icon" viewBox="0 0 24 24" aria-hidden="true"><path d="M4 7h16M4 12h16M4 17h16"/></svg><span id="menu-label">Home</span><svg class="bms-icon bms-menu-chev" viewBox="0 0 24 24" aria-hidden="true"><path d="M7 10l5 5 5-5"/></svg></button>
        <nav class="bms-nav" id="nav-menu" aria-label="Sections" hidden>
          <button class="bms-nav-item" data-view="home"><svg class="bms-icon" viewBox="0 0 24 24" aria-hidden="true"><path d="M4 11l8-7 8 7v9h-5v-6H9v6H4z"/></svg><span>Home<small>Status, pack, cells, balance, protection</small></span></button>
          <button class="bms-nav-item" data-view="trends"><svg class="bms-icon" viewBox="0 0 24 24" aria-hidden="true"><path d="M3 17l5-6 4 4 8-9"/><path d="M3 21h18"/></svg><span>Trends<small>Charts, recording and CSV export</small></span></button>
          <button class="bms-nav-item" data-view="pulse"><svg class="bms-icon" viewBox="0 0 24 24" aria-hidden="true"><path d="M3 12h4l2.5-6 4 12 2.5-6H21"/></svg><span>Pulse test<small>Run a test, resistance results</small></span></button>
        </nav>
      </div>
      <div class="bms-top-title">
        <h1 class="bms-top-name" id="title">IoT-Enabled 2S Li-ion BMS Profiler</h1>
        <div class="bms-top-meta" id="meta">uptime <span class="bms-num bms-roll" id="uptime" aria-hidden="true"></span><span class="bms-sr" id="uptime-sr"></span></div>
      </div>
    </div>
    <div class="bms-top-actions">
      <div class="bms-top-chips"><span id="loadchip"></span><span id="recchip"></span></div>
      <div class="bms-toggle" id="theme-toggle" role="group" aria-label="Theme" data-pref="auto">
        <span class="bms-toggle-knob" aria-hidden="true"></span>
        <button class="bms-toggle-btn" data-theme-btn="light" aria-pressed="false" aria-label="Light theme" title="Light"><svg class="bms-icon" viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="4"/><path d="M12 2.5v2M12 19.5v2M2.5 12h2M19.5 12h2M5.3 5.3l1.4 1.4M17.3 17.3l1.4 1.4M5.3 18.7l1.4-1.4M17.3 6.7l1.4-1.4"/></svg></button>
        <button class="bms-toggle-btn" data-theme-btn="dark" aria-pressed="false" aria-label="Dark theme" title="Dark"><svg class="bms-icon" viewBox="0 0 24 24" aria-hidden="true"><path d="M20 14.5A8 8 0 0 1 9.5 4a8 8 0 1 0 10.5 10.5z" fill="currentColor" stroke="none"/></svg></button>
        <button class="bms-toggle-btn" data-theme-btn="auto" aria-pressed="false" aria-label="Match the system theme" title="Auto (match the system)"><svg class="bms-icon" viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="8"/><path d="M12 4a8 8 0 0 1 0 16z" fill="currentColor" stroke="none"/></svg></button>
      </div>
    </div>
  </header>
</div>
<div class="bms-dash" id="dash">

  <div class="bms-banner" id="banner">
    <span class="bms-banner-icon" id="b-icon"></span>
    <div class="bms-banner-text"><div class="bms-banner-title" id="b-title"></div><div class="bms-banner-detail" id="b-detail"></div><div class="bms-banner-more" id="b-more"></div></div>
    <button class="bms-btn bms-btn-sm" id="b-retry" hidden>Retry now</button>
  </div>
  <div class="bms-sr" aria-live="polite" id="sr-status"></div>
  <div class="bms-sr" role="alert" id="sr-alert"></div>

  <section class="bms-grid">
    <article class="bms-card bms-span-4 bms-o-pack" id="pack" data-mview="home">
      <div id="pack-top"></div>
      <div class="bms-paths" role="group" aria-label="Power paths">
        <button class="bms-pathbtn" id="sw-CHG" data-path="CHG" data-state="on" aria-pressed="true"><span class="bms-pathbtn-text"><span class="bms-pathbtn-label">Charging</span><span class="bms-pathbtn-state" id="sw-CHG-state">On</span></span><svg class="bms-icon" viewBox="0 0 24 24" aria-hidden="true"><path d="M12 3v8"/><path d="M6.3 7.5a8 8 0 1 0 11.4 0"/></svg></button>
        <button class="bms-pathbtn" id="sw-DIS" data-path="DIS" data-state="on" aria-pressed="true"><span class="bms-pathbtn-text"><span class="bms-pathbtn-label">Discharging</span><span class="bms-pathbtn-state" id="sw-DIS-state">On</span></span><svg class="bms-icon" viewBox="0 0 24 24" aria-hidden="true"><path d="M12 3v8"/><path d="M6.3 7.5a8 8 0 1 0 11.4 0"/></svg></button>
      </div>
      <hr class="bms-divider">
      <div class="bms-tiles" id="pack-tiles"></div>
    </article>
    <article class="bms-card bms-span-4 bms-o-cell" id="cell1" data-mview="home"></article>
    <article class="bms-card bms-span-4 bms-o-cell" id="cell2" data-mview="home"></article>

    <article class="bms-card bms-span-8 bms-wide bms-o-trend" id="trend-card" data-mview="trends">
      <div class="bms-card-head">
        <h2 class="bms-card-title">Trends</h2>
        <div class="bms-card-tools">
          <div class="bms-toggle" id="trend-toggle" role="group" aria-label="Signal" data-pref="v">
            <span class="bms-toggle-knob" aria-hidden="true"></span>
            <button class="bms-toggle-btn" data-trend="v" aria-pressed="true" aria-label="Voltage" title="Voltage"><svg class="bms-icon" viewBox="0 0 24 24" aria-hidden="true"><path fill="currentColor" stroke-width="1.6" d="M15 2.4 6.1 12.7l4.4.8-1.4 8.2 8.9-10.5-4.3-.8Z"/></svg></button>
            <button class="bms-toggle-btn" data-trend="i" aria-pressed="false" aria-label="Current" title="Current"><svg class="bms-icon" viewBox="0 0 24 24" aria-hidden="true"><path fill="currentColor" stroke-width="1" d="M7 3.2 10.6 8.2H8.4V20.5H5.6V8.2H3.4ZM17 20.8 13.4 15.8H15.6V3.5H18.4V15.8H20.6Z"/></svg></button>
            <button class="bms-toggle-btn" data-trend="t" aria-pressed="false" aria-label="Temperature" title="Temperature"><svg class="bms-icon" viewBox="0 0 24 24" aria-hidden="true"><path fill="currentColor" stroke="none" fill-rule="evenodd" d="M9.5 12.6V5a2.5 2.5 0 0 1 5 0v7.6a5.5 5.5 0 1 1-5 0ZM14.3 17.5a2.3 2.3 0 1 0-4.6 0a2.3 2.3 0 1 0 4.6 0Z"/></svg></button>
          </div>
          <button class="bms-roundbtn" id="pause-btn" aria-pressed="false" aria-label="Pause" title="Pause"><svg class="bms-icon" viewBox="0 0 24 24" aria-hidden="true"><path d="M8 5v14M16 5v14"/></svg></button>
        </div>
      </div>
      <div class="bms-chart">
        <div class="bms-legend" id="trend-legend"></div>
        <div class="bms-chart-plot" id="trend-plot" role="img"></div>
      </div>
    </article>
    <article class="bms-card bms-span-4 bms-o-balance" id="balance" data-mview="home"></article>

    <article class="bms-card bms-span-8 bms-wide bms-o-pulse" id="pulse" data-mview="pulse">
      <div class="bms-card-head">
        <h2 class="bms-card-title">Pulse test</h2>
        <div class="bms-card-tools" style="flex-direction:column;align-items:flex-end;gap:4px">
          <button class="bms-btn" data-variant="primary" id="pulse-btn" aria-describedby="pulse-reason"></button>
          <span class="bms-pulse-reason" id="pulse-reason"></span>
        </div>
      </div>
      <div id="pulse-progress"></div>
      <div class="bms-pulse-grid">
        <div class="bms-chart">
          <div class="bms-legend" id="sag-legend"></div>
          <div class="bms-chart-plot" id="sag-plot" role="img" aria-label="Cell voltage during the pulse test"></div>
        </div>
        <div>
          <div id="health"></div>
          <p class="bms-result-note" id="result-note"></p>
        </div>
      </div>
    </article>

    <div class="bms-col bms-span-4 bms-o-side">
      <article class="bms-card bms-o-side" id="fets" data-mview="home">
        <div class="bms-card-head"><h2 class="bms-card-title">Protection</h2><span id="fets-chip"></span></div>
        <div class="bms-lights" id="fets-lights"></div>
        <hr class="bms-divider">
        <div id="fets-active"></div>
      </article>
      <article class="bms-card bms-o-session" id="session" data-mview="trends">
        <div class="bms-card-head"><h2 class="bms-card-title">Session</h2></div>
        <div class="bms-session-status" id="sess-status"></div>
        <div class="bms-card-tools">
          <button class="bms-btn" data-variant="rec" id="rec-btn" aria-pressed="false"><span class="bms-rec-dot" aria-hidden="true"></span><span>Record</span></button>
          <button class="bms-btn" id="export-btn"><svg class="bms-icon" viewBox="0 0 24 24" aria-hidden="true"><path d="M12 4v11M7.5 10.5 12 15l4.5-4.5M5 19h14"/></svg>Export CSV</button>
        </div>
      </article>
    </div>
  </section>

</div>
<div class="bms-toasts" id="toasts" aria-live="polite"></div>

<script>
)rawliteral";

const char PAGE_SCRIPT[] PROGMEM = R"rawliteral((function () {
  'use strict';
  /* Limits */
  var LIM = Object.assign({ tCold: 0, vView: [2.9, 4.3], tView: [0, 55], rScale: 150, staleSecs: 3.5 }, window.CFG || {});
  LIM.balCheck = 2 * LIM.balStart;

  /* Link to the board */
  var LINK = { url: '/api/status', pathUrl: '/api/path', pulseUrl: '/api/pulse', stopUrl: '/api/pulse/stop',
               every: 1000, fast: 500, timeout: 2500, err: '', tries: 0, timer: 0, next: 0, ever: false, busy: false, again: false };

  /* Latest readings */
  var S = {
    fw: '—', rev: '—', up: null, lastAt: 0, packV: null, current: null,
    cells: [{ id: 1, pos: 'Top', v: null, t: null }, { id: 2, pos: 'Bottom', v: null, t: null }],
    fets: { CHG_EN: false, DIS_EN: false, TEST_EN: false, BAL1_EN: false, BAL2_EN: false },
    faults: {}, faultSince: {},
    manual: { CHG: true, DIS: true },
    chgDone: false, balCell: 0,
    rint: [{ r100: null, r1s: null }, { r100: null, r1s: null }], rintPrev: null
  };

  /* Fault table */
  function v2(n) { return n.toFixed(2); }
  var ALL = ['CHG', 'DIS', 'TEST', 'BAL'];
  var FAULTS = [];
  [1, 2].forEach(function (n) { FAULTS.push({ code: 'OVP_C' + n, cell: n, kind: 'ovp', name: 'Cell ' + n + ' over-voltage', trips: 'cell above ' + v2(LIM.ovpTrip) + ' V', clears: 'below ' + v2(LIM.ovpClear) + ' V', off: ['CHG', 'TEST'] }); });
  [1, 2].forEach(function (n) { FAULTS.push({ code: 'UVP_C' + n, cell: n, kind: 'uvp', name: 'Cell ' + n + ' under-voltage', trips: 'cell below ' + v2(LIM.uvpTrip) + ' V', clears: 'above ' + v2(LIM.uvpClear) + ' V', off: ['DIS', 'TEST', 'BAL'] }); });
  FAULTS.push({ code: 'OCP_CHG', kind: 'ocpc', name: 'Charge over-current', trips: 'charge current above +' + LIM.ocpChgTrip.toFixed(1) + ' A', clears: 'below +' + LIM.ocpChgClear.toFixed(1) + ' A', off: ['CHG', 'TEST', 'BAL'] });
  FAULTS.push({ code: 'OCP_DIS', kind: 'ocpd', name: 'Discharge over-current', trips: 'discharge current past −' + Math.abs(LIM.ocpDisTrip).toFixed(1) + ' A', clears: 'back within −' + Math.abs(LIM.ocpDisClear).toFixed(1) + ' A', off: ['DIS', 'TEST', 'BAL'] });
  [1, 2].forEach(function (n) { FAULTS.push({ code: 'OTP_C' + n, cell: n, kind: 'otp', name: 'Cell ' + n + ' over-temperature', trips: 'cell above ' + LIM.otpTrip + ' °C', clears: 'below ' + LIM.otpClear + ' °C', off: ALL }); });
  [1, 2].forEach(function (n) { FAULTS.push({ code: 'NTC' + n + '_FAULT', cell: n, kind: 'ntc', name: 'Cell ' + n + ' thermistor fault', trips: 'thermistor unplugged (pin below ' + LIM.ntcOpenMv + ' mV) or shorted (above ' + LIM.ntcShortMv + ' mV)', clears: 'pin back in range', off: ALL }); });
  FAULTS.push({ code: 'SENSOR', kind: 'sensor', name: 'Voltage sensing fault', trips: 'Vmid above Vpack, or a cell outside ' + LIM.sensorMinV + '–' + LIM.sensorMaxV + ' V', clears: 'reading back in range', off: ALL });
  FAULTS.push({ code: 'CHG_LEAK', kind: 'leak', level: 'warn', name: 'Charge leak', trips: 'CHG off for over 1 s but more than ' + v2(LIM.chgLeakA) + ' A still flows', clears: 'below ' + v2(LIM.chgLeakA / 2) + ' A', off: ['TEST'] });
  FAULTS.push({ code: 'TEST_TIMEOUT', kind: 'timeout', name: 'Test timeout', trips: 'test load on for more than ' + LIM.testMaxMs / 1000 + ' s', clears: 'load off', off: ['TEST', 'BAL'] });
  var FAULT = {}; FAULTS.forEach(function (x) { FAULT[x.code] = x; });

  /* Helpers */
  var ICON = {
    check: '<path d="M5 12.5l4.5 4.5L19 7.5"/>',
    warn: '<path d="M12 3.5 2.5 20h19z"/><path d="M12 10v4.5M12 17.5v.01"/>',
    fault: '<path d="M8 3h8l5 5v8l-5 5H8l-5-5V8z"/><path d="M9.5 9.5l5 5M14.5 9.5l-5 5"/>',
    info: '<circle cx="12" cy="12" r="9"/><path d="M12 11v5M12 8v.01"/>',
    stale: '<path d="M2 8.5a15 15 0 0 1 20 0M5.5 12.5a10 10 0 0 1 13 0M9 16.2a5 5 0 0 1 6 0M12 20h.01"/><path d="M3 3l18 18"/>',
    pulse: '<path d="M3 12h4l2.5-6 4 12 2.5-6H21"/>',
    stop: '<rect x="6" y="6" width="12" height="12" rx="2"/>'
  };
  function icon(n) { return '<svg class="bms-icon" viewBox="0 0 24 24" aria-hidden="true">' + ICON[n] + '</svg>'; }
  function $(id) { return document.getElementById(id); }
  function f(n, d) { var t = Math.abs(n).toFixed(d); return (n < 0 && +t !== 0 ? '−' : '') + t; }
  function sf(n, d) { var t = Math.abs(n).toFixed(d); return (+t === 0 ? '' : n < 0 ? '−' : '+') + t; }
  function chip(tone, text, dot) { return '<span class="bms-chip"' + (tone ? ' data-tone="' + tone + '"' : '') + '>' + (dot ? '<span class="bms-dot"' + (dot === 'pulse' ? ' data-pulse' : '') + '></span>' : '') + text + '</span>'; }
  function hhmmss(ms) { var d = new Date(ms); return [d.getHours(), d.getMinutes(), d.getSeconds()].map(function (x) { return (x < 10 ? '0' : '') + x; }).join(':'); }
  function ago(ms) { var s = Math.round((Date.now() - ms) / 1000); return s < 2 ? 'just now' : s < 60 ? s + ' s ago' : Math.floor(s / 60) + ' min ago'; }
  function rank(l) { return { ok: 0, warn: 1, fault: 2 }[l]; }
  function worse(a, b) { return rank(a) >= rank(b) ? a : b; }
  function okn(n) { return typeof n === 'number' && isFinite(n); }
  function fx(n, d) { return okn(n) ? f(n, d) : '—'; }
  function delta() { var a = S.cells[0].v, b = S.cells[1].v; return okn(a) && okn(b) ? Math.round((a - b) * 1000) : null; }
  function hasV(c) { return okn(c.v); }
  function uptime(sec) {
    if (!okn(sec)) return '—';
    sec = Math.floor(sec);
    var d = Math.floor(sec / 86400), h = Math.floor(sec % 86400 / 3600), m = Math.floor(sec % 3600 / 60), s2 = sec % 60;
    return d ? new Intl.NumberFormat('en').format(d) + ' d ' + h + ' h' : h ? h + ' h ' + m + ' min' : m >= 2 ? m + ' min ' + s2 + ' s' : sec + ' s';
  }
  function clock(sec) {
    if (!okn(sec)) return '--:--:--';
    sec = Math.floor(sec);
    var h = Math.floor(sec / 3600), m = Math.floor(sec % 3600 / 60), s2 = sec % 60;
    return (h < 10 ? '0' : '') + h + ':' + (m < 10 ? '0' : '') + m + ':' + (s2 < 10 ? '0' : '') + s2;
  }
  /* Uptime roller */
  var calmRoll = !!(window.matchMedia && matchMedia('(prefers-reduced-motion: reduce)').matches);
  function rollTo(box, text) {
    var cols = box.children;
    if (cols.length !== text.length) {
      box.innerHTML = text.split('').map(function (ch) { return '<span class="bms-roll-col" data-ch="' + ch + '"><span>' + ch + '</span></span>'; }).join('');
      return;
    }
    for (var i = 0; i < text.length; i++) {
      var col = cols[i], ch = text.charAt(i);
      if (col.getAttribute('data-ch') === ch) continue;
      col.setAttribute('data-ch', ch);
      while (col.children.length > 1) col.removeChild(col.firstChild);
      var next = document.createElement('span');
      next.textContent = ch;
      if (calmRoll) { col.replaceChildren(next); continue; }
      var old = col.firstChild;
      old.className = 'bms-roll-out';
      old.addEventListener('animationend', function () { this.remove(); });
      next.className = 'bms-roll-in';
      col.appendChild(next);
    }
  }
  function isStale() { return Date.now() - S.lastAt > LIM.staleSecs * 1000; }
  function hasT(c) { return c.t != null && isFinite(c.t); }

  /* Active faults */
  function activeFaults() {
    var known = FAULTS.filter(function (x) { return S.faults[x.code]; });
    var unknown = Object.keys(S.faults).filter(function (k) { return S.faults[k] && !FAULT[k]; }).map(function (k) {
      return { code: k, kind: 'unknown', name: 'Unrecognised fault', trips: 'reported by the board', clears: 'when the board clears it', off: [] };
    });
    return known.concat(unknown);
  }
  function heldMap() {
    var h = { CHG: [], DIS: [], TEST: [], BAL: [] };
    activeFaults().forEach(function (x) { x.off.forEach(function (k) { h[k].push(x.code); }); });
    return h;
  }
  var OFFWORD = { CHG: 'charging', DIS: 'discharging', TEST: 'pulse test', BAL: 'balancing' };
  function offWords(off) { return off.length === 4 ? 'everything' : off.map(function (k) { return OFFWORD[k]; }).join(', '); }
  function effectLine(h) {
    var c = h.CHG.length, d = h.DIS.length, t = h.TEST.length, b = h.BAL.length;
    if (c && d) return t && b ? 'Everything is off: no charging, discharging, pulse test or balancing.' : 'Charging and discharging are off.';
    if (d) return 'Discharge is off, so the pack can only be charged.';
    if (c) return 'Charging is off, so the pack can only be discharged.';
    if (t && b) return 'The pulse test and balancing are off.';
    if (t) return 'The pulse test is off.';
    return '';
  }
  function effectOf(x) { var h = { CHG: [], DIS: [], TEST: [], BAL: [] }; x.off.forEach(function (k) { h[k].push(x.code); }); return effectLine(h); }
  function faultMsg(x) {
    var c = x.cell ? S.cells[x.cell - 1] : null, n = x.cell ? 'Cell ' + x.cell : '';
    switch (x.kind) {
      case 'ovp': return n + ' over-voltage' + (hasV(c) ? ': ' + f(c.v, 3) + ' V' : '') + ' (trips above ' + LIM.ovpTrip.toFixed(2) + ' V).';
      case 'uvp': return n + ' under-voltage' + (hasV(c) ? ': ' + f(c.v, 3) + ' V' : '') + ' (trips below ' + LIM.uvpTrip.toFixed(2) + ' V).';
      case 'ocpc': return 'Charge over-current: ' + sf(S.current, 2) + ' A (trips above +' + LIM.ocpChgTrip.toFixed(1) + ' A).';
      case 'ocpd': return 'Discharge over-current: ' + f(S.current, 2) + ' A (trips past −' + Math.abs(LIM.ocpDisTrip).toFixed(1) + ' A).';
      case 'otp': return n + ' over-temperature: ' + (hasT(c) ? f(c.t, 1) : '—') + ' °C (trips above ' + LIM.otpTrip + ' °C).';
      case 'ntc': return n + ' thermistor is unplugged or shorted, so its temperature can’t be read.';
      case 'sensor': return 'Voltage sensing fault: Vmid reads above Vpack or a cell reads outside ' + LIM.sensorMinV + '–' + LIM.sensorMaxV + ' V (a wiring or sensor problem).';
      case 'leak': return 'Charge leak: ' + f(S.current, 2) + ' A still flows with CHG off, so the charge MOSFET isn’t blocking.';
      case 'timeout': return 'The pulse-test load stayed on for more than ' + LIM.testMaxMs / 1000 + ' s.';
      case 'unknown': return 'The board reports ' + x.code + ', which this dashboard doesn’t recognise.';
    }
  }
  var CLEARS = { ovp: 'Clears once the cell drops below ' + v2(LIM.ovpClear) + ' V.', uvp: 'Clears once the cell charges above ' + v2(LIM.uvpClear) + ' V.',
                 ocpc: 'Clears once charge current is below +' + LIM.ocpChgClear.toFixed(1) + ' A.', ocpd: 'Clears once discharge is back within −' + Math.abs(LIM.ocpDisClear).toFixed(1) + ' A.',
                 otp: 'Clears once it cools below ' + LIM.otpClear + ' °C.', ntc: 'Clears once the thermistor reads in range.', sensor: 'Clears once the readings are back in range.',
                 leak: 'Clears once leak current is below ' + v2(LIM.chgLeakA / 2) + ' A.', timeout: 'Clears once the load is off.', unknown: 'It clears when the board clears it.' };
  function nextOf(x) {
    return { ovp: 'Disconnect the charger.', uvp: 'Connect a charger.', ocpc: 'Lower the charger current.', ocpd: 'Reduce the load.',
             otp: 'Disconnect the charger and load and let the pack cool.', ntc: 'Check the Cell ' + x.cell + ' thermistor and its wiring.',
             sensor: 'Check the balance-lead wiring.', leak: 'Disconnect the charger and check the charge MOSFET.', timeout: 'Check the test-load circuit.',
             unknown: 'Check the firmware documentation for ' + x.code + '.' }[x.kind];
  }
  var CHIPNAME = { ovp: 'OVP · over-voltage', uvp: 'UVP · under-voltage', otp: 'OTP · over-temp', ntc: 'NTC fault' };

  /* Severity */
  function evaluate() {
    var issues = [], act = activeFaults(), h = heldMap();
    var cells = S.cells.map(function () { return { v: 'ok', t: 'ok', chips: [] }; });
    act.forEach(function (x) {
      issues.push({ level: x.level || 'fault', fault: x, cell: x.cell, chip: CHIPNAME[x.kind] || x.code, msg: faultMsg(x), next: nextOf(x) });
      if (x.cell) {
        var e = cells[x.cell - 1];
        if (x.kind === 'ovp' || x.kind === 'uvp') e.v = 'fault';
        if (x.kind === 'otp' || x.kind === 'ntc') e.t = 'fault';
      }
    });
    S.cells.forEach(function (c, i) {
      var e = cells[i], n = 'Cell ' + c.id;
      if (hasV(c) && !S.faults['OVP_C' + c.id] && c.v > LIM.ovpClear) { e.v = 'warn'; issues.push({ level: 'warn', cell: c.id, chip: 'Near full', msg: n + ' nearly full: ' + c.v.toFixed(3) + ' V. Charging stops above ' + LIM.ovpTrip.toFixed(2) + ' V (OVP).', next: 'Stop charging soon.' }); }
      if (hasV(c) && !S.faults['UVP_C' + c.id] && c.v < LIM.uvpClear) { e.v = 'warn'; issues.push({ level: 'warn', cell: c.id, chip: 'Voltage low', msg: n + ' low: ' + c.v.toFixed(3) + ' V. Discharge stops below ' + LIM.uvpTrip.toFixed(2) + ' V (UVP).', next: 'Connect a charger.' }); }
      if (hasT(c) && !S.faults['OTP_C' + c.id] && c.t > LIM.otpClear) { e.t = 'warn'; issues.push({ level: 'warn', cell: c.id, chip: 'Warm', msg: n + ' warm: ' + f(c.t, 1) + ' °C. Everything shuts off above ' + LIM.otpTrip + ' °C (OTP).', next: 'Reduce the load or charge current.' }); }
      if (hasT(c) && c.t < LIM.tCold) { e.t = 'warn'; issues.push({ level: 'warn', cell: c.id, chip: 'Below 0 °C', msg: n + ' below 0 °C: ' + f(c.t, 1) + ' °C. Don’t charge it; the board doesn’t block charging in the cold.' }); }
    });
    var pack = [];
    if (okn(S.current) && !S.faults.OCP_CHG && S.current > LIM.ocpChgClear) pack.push({ level: 'warn', pack: true, msg: 'Charge current high: ' + sf(S.current, 2) + ' A. Charging stops above +' + LIM.ocpChgTrip.toFixed(1) + ' A (OCP_CHG).', next: 'Lower the charger current.' });
    if (okn(S.current) && !S.faults.OCP_DIS && S.current < LIM.ocpDisClear) pack.push({ level: 'warn', pack: true, msg: 'Discharge current high: ' + f(S.current, 2) + ' A. Discharge stops past −' + Math.abs(LIM.ocpDisTrip).toFixed(1) + ' A (OCP_DIS).', next: 'Reduce the load.' });
    var dd = delta(), a = okn(dd) ? Math.abs(dd) : 0, dl = a > LIM.balStart ? 'warn' : 'ok';
    if (a > LIM.balCheck) pack.push({ level: 'warn', msg: 'Cells ' + a + ' mV apart.', next: 'Check the cell connections and sense wires.' });
    else if (a > LIM.balStart) pack.push({ level: 'warn', msg: 'Cells ' + a + ' mV apart (balancing starts past ' + LIM.balStart + ' mV).' + balWhy(h) });
    issues = issues.concat(pack);
    issues.forEach(function (x) { if (x.cell) cells[x.cell - 1].chips.push(x); });
    cells.forEach(function (e) { e.level = worse(e.v, e.t); });
    issues.sort(function (x, y) { return (rank(y.level) - rank(x.level)) || ((y.fault ? 1 : 0) - (x.fault ? 1 : 0)); });
    var packLevel = (h.CHG.length || h.DIS.length) ? 'fault' : pack.some(function (x) { return x.pack; }) ? 'warn' : 'ok';
    return { level: issues.length ? issues[0].level : 'ok', issues: issues, cells: cells, delta: dl, faults: act, held: h, pack: packLevel };
  }
  function balWhy(h) {
    var hi = Math.max(S.cells[0].v, S.cells[1].v);
    if (S.balCell) return S.fets.BAL1_EN || S.fets.BAL2_EN ? ' Bleeding Cell ' + S.balCell + '.' : ' Pausing to re-check before bleeding Cell ' + S.balCell + ' again.';
    if (h.BAL.length) return ' Balancing is off (' + h.BAL[0] + ').';
    if (P.state !== 'idle') return ' Balancing waits for the pulse test to finish.';
    if (hi < LIM.balMinV) return ' Balancing waits until a cell is above ' + v2(LIM.balMinV) + ' V.';
    return '';
  }
  function mode(ev) {
    var h = ev.held, cOff = h.CHG.length || !S.manual.CHG, dOff = h.DIS.length || !S.manual.DIS;
    if (P.state === 'load') return ['load', 'Pulse test · load on'];
    if (P.state === 'rest') return ['load', 'Pulse test · resting'];
    if (cOff && dOff) return [h.CHG.length || h.DIS.length ? 'fault' : 'outline', 'All paths off'];
    if (dOff) return [h.DIS.length ? 'warn' : 'outline', 'Charge only'];
    if (cOff) return [h.CHG.length ? 'warn' : 'outline', 'Discharge only'];
    if (!okn(S.current)) return ['outline', 'No reading'];
    return S.current > LIM.idleA ? ['primary', 'Charging'] : S.current < -LIM.idleA ? ['', 'Discharging'] : ['outline', 'Idle'];
  }

  /* Pieces */
  function pct(label, value) {
    var has = okn(value);
    return '<div class="bms-pct"><span class="bms-label">' + label + '</span><span class="bms-pct-value">' + (has ? Math.round(value) : '--') + '<span class="bms-unit">%</span></span>' +
      '<span class="bms-pct-note">' + (has ? '' : 'Not measured') + '</span></div>';
  }
  function range(label, value, unit, view, safe, trips, dec, state, status) {
    var d = unit === 'V' ? 2 : 0, ticks = '';
    trips.forEach(function (t) { if (t != null) ticks += '<span class="bms-range-trip" style="--at:' + t + '"></span>'; });
    var scale = '<span>' + (trips[0] != null ? trips[0] : view[0]).toFixed(d) + '</span><span>' + safe[0].toFixed(d) + '–' + safe[1].toFixed(d) + '</span><span>' + trips[1].toFixed(d) + ' ' + unit + '</span>';
    return '<div class="bms-range" data-state="' + state + '" style="--min:' + view[0] + ';--max:' + view[1] + ';--lo:' + safe[0] + ';--hi:' + safe[1] + ';--value:' + value + '"' +
      ' role="meter" aria-label="' + label + '" aria-valuemin="' + view[0] + '" aria-valuemax="' + view[1] + '" aria-valuenow="' + value + '" aria-valuetext="' + f(value, dec) + ' ' + unit + (status ? ', ' + status : '') + '">' +
      '<div class="bms-range-head"><span class="bms-label">' + label + '</span><span class="bms-range-status">' + status + '</span></div>' +
      '<div class="bms-range-track"><span class="bms-range-zone"></span>' + ticks + '<span class="bms-range-mark"></span></div>' +
      '<div class="bms-range-scale">' + scale + '</div></div>';
  }
  function light(name, on, tone, stateText) {
    return '<div class="bms-light" data-on="' + on + '"' + (tone ? ' data-tone="' + tone + '"' : '') + '><span class="bms-light-lamp" aria-hidden="true"></span>' +
      '<span class="bms-light-text"><span class="bms-light-name">' + name + '</span></span>' +
      '<span class="bms-light-state">' + (stateText || (on ? 'ON' : 'OFF')) + '</span></div>';
  }
  function heldLight(name, on, codes, onTone, manualOff) {
    if (codes.length) return light(name, false, 'fault', 'OFF · ' + codes[0] + (codes.length > 1 ? ' +' + (codes.length - 1) : ''));
    if (manualOff) return light(name, false, null, 'OFF · BY YOU');
    return light(name, on, on ? onTone : null);
  }
  function tile(label, value, unit, foot, tone) {
    return '<div class="bms-tile"' + (tone && tone !== 'ok' ? ' data-tone="' + tone + '"' : '') + '><span class="bms-label">' + label + '</span><span class="bms-tile-value">' + value + '<span class="bms-unit">' + unit + '</span></span><span class="bms-tile-foot">' + foot + '</span></div>';
  }

  /* Sections */
  var lastSr = '', lastLevel = 'ok';
  function renderTop(ev) {
    rollTo($('uptime'), clock(S.up));
    $('uptime-sr').textContent = uptime(S.up);
    $('loadchip').innerHTML = P.state === 'load' ? chip('load', 'Load on pack · ' + fx(-S.current, 2) + ' A', 'pulse') : P.state === 'rest' ? chip('load', 'Pulse test · resting', 'pulse') : '';
    var b = $('banner'), title, detail, more = '', tone;
    var waiting = !LINK.ever, stale = waiting || isStale();
    if (stale) {
      tone = 'stale';
      title = waiting ? 'Connecting to the board…' : 'No data since ' + hhmmss(S.lastAt);
      var why = LINK.err || (waiting ? 'Waiting for the first reading.' : 'The board stopped answering. Check that the Wokwi simulation is still running.');
      var wait = LINK.next ? Math.max(0, Math.ceil((LINK.next - Date.now()) / 1000)) : 0;
      detail = why + (waiting ? '' : ' The readings below are the last values received.') + (LINK.next && wait ? ' Retrying in ' + wait + ' s.' : '');
    } else if (ev.level === 'ok') {
      tone = 'ok'; title = 'Normal';
      var mc = !S.manual.CHG, md = !S.manual.DIS;
      detail = 'All readings within limits. ' + (mc && md ? 'Charging and discharging are switched off by you.' : mc ? 'Charging is switched off by you.' : md ? 'Discharging is switched off by you.' : 'Charging and discharging allowed.') +
        (S.chgDone && !mc ? ' The cells are full, so charging waits until they drop below ' + v2(LIM.rechargeV) + ' V.' : '');
    } else {
      var top = ev.issues[0], codes = ev.faults.filter(function (x) { return (x.level || 'fault') === ev.level; }).map(function (x) { return x.code; });
      tone = ev.level; title = (ev.level === 'fault' ? 'Fault' : 'Warning') + (codes.length ? ' · ' + codes.join(', ') : '');
      detail = top.msg + (top.fault ? ' ' + effectLine(ev.held) + ' ' + CLEARS[top.fault.kind] : '') + (top.next ? ' ' + top.next : '');
      if (ev.issues.length > 1) more = 'Also: ' + ev.issues.slice(1).map(function (i) { return (i.fault ? i.fault.code + ' – ' : '') + i.msg.replace(/\.$/, ''); }).join(' · ');
    }
    b.dataset.tone = tone;
    b.hidden = tone === 'ok';
    $('b-icon').innerHTML = icon(tone === 'ok' ? 'check' : tone);
    $('b-title').textContent = title; $('b-detail').textContent = detail; $('b-more').textContent = more; $('b-more').title = more;
    $('b-retry').hidden = !stale;
    var sr = title + '. ' + detail + (more ? ' ' + more : '');
    if (sr !== lastSr) { $('sr-status').textContent = sr; lastSr = sr; }
    var lvl = stale ? 'stale' : ev.level;
    if (lvl === 'fault' && lastLevel !== 'fault') $('sr-alert').textContent = sr;
    lastLevel = lvl;
    $('dash').classList.toggle('bms-stale', stale);
  }


  /* Charge / discharge switches */
  function renderPaths(ev) {
    ['CHG', 'DIS'].forEach(function (k) {
      var btn = $('sw-' + k), st = $('sw-' + k + '-state'), held = ev.held[k], want = S.manual[k];
      var pending = btn.getAttribute('aria-busy') === 'true', fetOn = k === 'CHG' ? S.fets.CHG_EN : S.fets.DIS_EN;
      var boardOff = want && !held.length && !fetOn, noLink = !LINK.ever || isStale();
      var boardWhy = k === 'CHG' && P.state !== 'idle' ? 'pulse test' : k === 'CHG' && S.chgDone ? 'cells full' : 'by the board';
      btn.setAttribute('aria-pressed', want);
      if (noLink) btn.setAttribute('aria-disabled', 'true'); else btn.removeAttribute('aria-disabled');
      btn.dataset.state = pending || !LINK.ever ? 'switching' : held.length || boardOff ? 'held' : want ? 'on' : 'off';
      st.textContent = pending ? 'Switching…' : !LINK.ever ? 'Unknown' : held.length ? 'Off · ' + held.join(', ') : boardOff ? 'Off · ' + boardWhy : want ? 'On' : 'Off';
      btn.title = pending ? '' : held.length ? 'Held off by ' + held.join(', ') + '. Press to ' + (want ? 'also switch it off yourself.' : 'switch it back on once the fault clears.') : 'Press to switch ' + (want ? 'off' : 'on');
    });
  }
  function renderPack(ev) {
    var m = mode(ev), withT = S.cells.filter(hasT), hot = withT.length ? withT.reduce(function (a, c) { return c.t > a.t ? c : a; }) : null;
    var rp = okn(S.rint[0].r1s) && okn(S.rint[1].r1s) ? S.rint[0].r1s + S.rint[1].r1s : null, el = $('pack');
    if (ev.pack === 'ok') el.removeAttribute('data-tone'); else el.dataset.tone = ev.pack;
    $('pack-top').innerHTML =
      '<div class="bms-card-head"><h2 class="bms-card-title">Pack</h2>' + chip(m[0], m[1], m[0] === 'outline' ? false : (m[0] === 'load' ? 'pulse' : 'dot')) + '</div>' +
      '<div class="bms-hero"><span class="bms-reading-xl">' + fx(S.packV, 2) + '<span class="bms-unit">V</span></span></div>' +
      '<div class="bms-pcts">' + pct('Charge', null) + '</div>';
    renderPaths(ev);
    $('pack-tiles').innerHTML =
        tile('Current', fx(S.current, 2), 'A', '+ = charging') +
        tile('Power', okn(S.packV) && okn(S.current) ? f(S.packV * S.current, 2) : '—', 'W', m[1].split(' · ')[0]) +
        (hot ? tile('Max temp', f(hot.t, 1), '°C', 'Cell ' + hot.id, ev.cells[hot.id - 1].t) : tile('Max temp', '—', '', 'no thermistor reading')) +
        tile('R<sub>int</sub> 1 s', fx(rp, 1), 'mΩ', !okn(rp) ? 'no test yet' : P.agoAt ? 'last test · ' + ago(P.agoAt) : 'last test');
  }

  function sendPath(kind, on) {
    return request(LINK.pathUrl + '?path=' + kind + '&on=' + (on ? 1 : 0), { method: 'POST' }, 5000)
      .then(function () { S.manual[kind] = on; }, function (e) { if (e && e.status === 404) e.path = 'charge / discharge switch'; throw e; });
  }
  function togglePath(kind) {
    var sw = $('sw-' + kind); if (sw.getAttribute('aria-busy') === 'true') return;
    var on = !S.manual[kind], name = kind === 'CHG' ? 'Charging' : 'Discharging';
    if (sw.getAttribute('aria-disabled') === 'true') { toast('warn', 'Can’t switch ' + name.toLowerCase(), 'There is no link to the board, so the command can’t be sent.'); return; }
    sw.setAttribute('aria-busy', 'true'); render();
    sendPath(kind, on).then(function () {
      sw.removeAttribute('aria-busy'); render(); poll();
      var held = heldMap()[kind];
      if (on && held.length) toast('warn', name + ' switched on', 'It stays off until ' + held.join(', ') + ' clears.');
    }).catch(function (e) {
      sw.removeAttribute('aria-busy'); render();
      toast('fault', 'Couldn’t switch ' + name.toLowerCase(), describe(e) + ' Nothing was switched.');
    });
  }

  function vStatus(c, e) {
    if (S.faults['OVP_C' + c.id]) return 'OVP tripped · clears below ' + LIM.ovpClear.toFixed(2) + ' V';
    if (S.faults['UVP_C' + c.id]) return 'UVP tripped · clears above ' + LIM.uvpClear.toFixed(2) + ' V';
    if (e.v === 'warn') return c.v > LIM.ovpClear ? 'near OVP trip ' + LIM.ovpTrip.toFixed(2) + ' V' : 'near UVP trip ' + LIM.uvpTrip.toFixed(2) + ' V';
    return '';
  }
  function tStatus(c, e) {
    if (S.faults['OTP_C' + c.id]) return 'OTP tripped · clears below ' + LIM.otpClear + ' °C';
    if (e.t === 'warn') return c.t < LIM.tCold ? 'below 0 °C' : 'near OTP trip ' + LIM.otpTrip + ' °C';
    return '';
  }
  function renderCell(i, ev) {
    var c = S.cells[i], e = ev.cells[i], el = $('cell' + c.id), bal = S.fets['BAL' + c.id + '_EN'];
    if (e.level === 'ok') el.removeAttribute('data-tone'); else el.dataset.tone = e.level;
    var chips = e.chips.map(function (x) { return chip(x.level, x.chip, 'dot'); }).join('') + (bal ? chip('primary', 'Balancing', 'pulse') : '');
    var temp = hasT(c)
      ? range('Temperature', c.t, '°C', LIM.tView, [0, LIM.otpClear], [null, LIM.otpTrip], 1, e.t, tStatus(c, e))
      : '<div class="bms-unknown-line" style="border-color:var(--fault-fill);color:var(--fault)"><span><b>Temperature</b> · no reading</span><span>NTC' + c.id + '_FAULT</span></div>';
    el.innerHTML =
      '<div class="bms-card-head"><h2 class="bms-card-title">Cell ' + c.id + '</h2><div class="bms-card-tools">' + chips + '</div></div>' +
      '<div class="bms-hero"><span class="bms-reading-xl"' + (e.v !== 'ok' ? ' data-tone="' + e.v + '"' : '') + '>' + fx(c.v, 3) + '<span class="bms-unit">V</span></span>' +
      '<span class="bms-hero-side"><span class="bms-label">Temp</span><span class="bms-reading-lg"' + (e.t !== 'ok' ? ' data-tone="' + e.t + '"' : '') + '>' + (hasT(c) ? f(c.t, 1) : '—') + '<span class="bms-unit">°C</span></span></span></div>' +
      '<div class="bms-stack">' +
        '<div class="bms-pcts">' + pct('Charge', null) + pct('Health', null) + '</div>' +
        '<hr class="bms-divider" style="margin:4px 0">' +
        (hasV(c) ? range('Voltage', c.v, 'V', LIM.vView, [LIM.uvpClear, LIM.ovpClear], [LIM.uvpTrip, LIM.ovpTrip], 3, e.v, vStatus(c, e))
                 : '<div class="bms-unknown-line"><span><b style="color:var(--ink)">Voltage</b> · no valid reading</span><span>check the sense lead</span></div>') +
        temp +
      '</div>';
  }

  function renderBalance(ev) {
    var d = delta(), has = okn(d), a = has ? Math.abs(d) : 0, st = ev.delta, hb = ev.held.BAL, bc = S.balCell, line; if (!has) d = 0;
    if (!has) line = 'Waiting for both cell voltages.';
    else if (bc) line = S.fets['BAL' + bc + '_EN'] ? 'Bleeding Cell ' + bc + ', ' + LIM.balOnMs / 1000 + ' s at a time. It stops once the gap is under ' + LIM.balStop + ' mV.' : 'Pausing for ' + LIM.balRestMs / 1000 + ' s to re-check the gap with the bleed off.';
    else if (a === 0) line = 'Cells are level.';
    else line = 'Cell ' + (d < 0 ? 1 : 2) + ' is ' + a + ' mV lower than Cell ' + (d < 0 ? 2 : 1) + '.';
    $('balance').innerHTML =
      '<div class="bms-card-head"><h2 class="bms-card-title">Cell balance</h2>' + (bc ? chip('primary', 'Balancing', 'pulse') : chip(st, st === 'ok' ? 'Balanced' : 'Imbalanced', 'dot')) + '</div>' +
      '<div class="bms-hero" style="margin-bottom:4px"><span><span class="bms-label" style="display:block">C1 − C2</span><span class="bms-reading-xl"' + (st !== 'ok' ? ' data-tone="' + st + '"' : '') + '>' + (has ? f(d, 0) : '—') + '<span class="bms-unit">mV</span></span></span></div>' +
      '<p class="bms-card-sub" style="margin:0 0 16px;font-size:13px;color:var(--ink)">' + line + '</p>' +
      '<div class="bms-balance" data-state="' + st + '" style="--mv:' + d + ';--range:' + LIM.balCheck + ';--thresh:' + LIM.balStart + '" role="meter" aria-label="Cell 1 minus Cell 2" aria-valuemin="-' + LIM.balCheck + '" aria-valuemax="' + LIM.balCheck + '" aria-valuenow="' + d + '" aria-valuetext="' + f(d, 0) + ' millivolts">' +
        '<div class="bms-balance-track"><span class="bms-balance-band"></span><span class="bms-balance-th lo"></span><span class="bms-balance-th hi"></span><span class="bms-balance-center"></span><span class="bms-balance-bar"></span></div>' +
        '<div class="bms-balance-scale"><span>C1 lower</span><span>0</span><span>C2 lower</span></div></div>' +
      '<hr class="bms-divider">' +
      '<div class="bms-lights">' + heldLight('BAL1_EN', S.fets.BAL1_EN, hb) + heldLight('BAL2_EN', S.fets.BAL2_EN, hb) + '</div>';
  }

  function renderFets(ev) {
    var h = ev.held, act = ev.faults, worst = act.some(function (x) { return (x.level || 'fault') === 'fault'; }) ? 'fault' : 'warn';
    $('fets-chip').innerHTML = act.length ? chip(worst, act.length + ' active', 'dot') : chip('ok', 'No faults', 'dot');
    $('fets-lights').innerHTML = heldLight('CHG_EN', S.fets.CHG_EN, h.CHG, null, !S.manual.CHG) + heldLight('DIS_EN', S.fets.DIS_EN, h.DIS, null, !S.manual.DIS) + heldLight('TEST_EN', S.fets.TEST_EN, h.TEST, 'load');
    $('fets-active').innerHTML = act.length
      ? '<ul class="bms-faults">' + act.map(function (x) {
          return '<li class="bms-fault" data-level="' + (x.level || 'fault') + '"><span class="bms-fault-top"><span class="bms-fault-code">' + x.code + '</span><span class="bms-fault-since">since ' + hhmmss(S.faultSince[x.code] || Date.now()) + '</span></span>' +
            '<span class="bms-fault-name">' + x.name + '</span><span class="bms-fault-meta">' + (x.off.length ? 'Turns off ' + offWords(x.off) + ' · clears ' : 'Not in this dashboard\u2019s fault table · clears ') + x.clears + '</span></li>';
        }).join('') + '</ul>'
      : '<p class="bms-faults-none">No active faults. All ' + FAULTS.length + ' checks are clear.</p>';
  }

  /* Charts */
  var domains = {};
  function niceStep(raw) { var p = Math.pow(10, Math.floor(Math.log10(raw))), q = raw / p; return (q <= 1 ? 1 : q <= 2 ? 2 : q <= 2.5 ? 2.5 : q <= 5 ? 5 : 10) * p; }
  function yDomain(key, vals, minSpan, zero) {
    var mn = Math.min.apply(null, vals), mx = Math.max.apply(null, vals);
    if (zero) { mn = Math.min(mn, 0); mx = Math.max(mx, 0); }
    var span = Math.max(mx - mn, minSpan), mid = (mn + mx) / 2, step = niceStep(span / 4);
    var d = { lo: Math.floor((mid - span / 2) / step) * step, hi: Math.ceil((mid + span / 2) / step) * step, step: step };
    var p = domains[key];
    if (p && mn >= p.lo && mx <= p.hi && (p.hi - p.lo) <= 2.2 * (d.hi - d.lo)) return p;
    domains[key] = d; return d;
  }
  function draw(host, cfg) {
    var r = host.getBoundingClientRect(), W = Math.max(240, Math.round(r.width)), H = Math.max(150, Math.round(r.height));
    var all = []; cfg.series.forEach(function (s) { s.vals.forEach(function (v) { if (v != null && isFinite(v)) all.push(v); }); });
    if (!all.length) { host.innerHTML = ''; return; }
    var L = 50, R = cfg.right || 62, T = cfg.top || 10, B = 24, pw = W - L - R, ph = H - T - B;
    var d = yDomain(cfg.key, all, cfg.minSpan, cfg.zero);
    function x(t) { return L + (t - cfg.x0) / (cfg.x1 - cfg.x0) * pw; }
    function y(v) { return T + (1 - (v - d.lo) / (d.hi - d.lo)) * ph; }
    var dec = (String(+d.step.toPrecision(6)).split('.')[1] || '').length, g = '';
    if (cfg.before) g += cfg.before(x, y, T, ph);
    for (var v = d.lo, k = 0; v <= d.hi + d.step / 2 && k < 12; v += d.step, k++) {
      var yy = y(v).toFixed(1);
      g += '<line class="grid" x1="' + L + '" x2="' + (W - R) + '" y1="' + yy + '" y2="' + yy + '"/><text class="axis" x="' + (L - 8) + '" y="' + (+yy + 4) + '" text-anchor="end">' + f(v, dec) + '</text>';
    }
    cfg.xticks.forEach(function (a) { g += '<text class="axis" x="' + x(a[0]).toFixed(1) + '" y="' + (H - 6) + '" text-anchor="' + a[2] + '">' + a[1] + '</text>'; });
    if (cfg.zero) g += '<line class="zero" x1="' + L + '" x2="' + (W - R) + '" y1="' + y(0).toFixed(1) + '" y2="' + y(0).toFixed(1) + '"/>';
    var ends = [];
    cfg.series.forEach(function (s, si) {
      var dpath = '', pen = false, li = -1, pts = [];
      s.vals.forEach(function (v, i) {
        if (v == null || !isFinite(v)) { pen = false; return; }
        var pt = x(s.ts[i]).toFixed(1) + ',' + y(v).toFixed(1); pts.push(pt);
        dpath += (pen ? ' L' : ' M') + pt; pen = true; li = i;
      });
      if (li < 0) return;
      if (si === 0 && cfg.area) g += '<path class="s1-area" d="M' + x(s.ts[0]).toFixed(1) + ',' + y(0).toFixed(1) + ' L' + pts.join(' L') + ' L' + x(s.ts[li]).toFixed(1) + ',' + y(0).toFixed(1) + 'Z"/>';
      g += '<path class="s' + (si + 1) + '" d="' + dpath.trim() + '"/>';
      ends.push({ x: x(s.ts[li]), y: y(s.vals[li]), v: s.vals[li], c: si ? ' s2c' : '' });
    });
    if (ends.length === 2 && Math.abs(ends[0].y - ends[1].y) < 14) { var m = (ends[0].y + ends[1].y) / 2, up = ends[0].y <= ends[1].y ? 0 : 1; ends[up].ty = m - 7; ends[1 - up].ty = m + 7; }
    ends.forEach(function (e) {
      g += '<circle class="head-dot' + e.c + '" cx="' + e.x.toFixed(1) + '" cy="' + e.y.toFixed(1) + '" r="4"/>';
      if (cfg.endLabels) g += '<text class="end-label' + e.c + '" x="' + (e.x + 9).toFixed(1) + '" y="' + ((e.ty || e.y) + 4).toFixed(1) + '">' + f(e.v, cfg.dec) + '</text>';
    });
    if (cfg.after) g += cfg.after(x, y, T, ph);
    host.innerHTML = '<svg width="' + W + '" height="' + H + '" viewBox="0 0 ' + W + ' ' + H + '" aria-hidden="true">' + g + '</svg>';
  }

  /* Trend */
  var hist = [], trend = 'v', win = 60, paused = false, frozen = null;
  var TR = {
    v: { names: ['Cell 1', 'Cell 2'], keys: ['v1', 'v2'], unit: 'V', dec: 3, minSpan: 0.02, title: 'Cell voltage' },
    i: { names: ['Pack current'], keys: ['i'], unit: 'A', dec: 2, minSpan: 0.5, zero: true, area: true, title: 'Pack current (+ = charging)' },
    t: { names: ['Cell 1', 'Cell 2'], keys: ['t1', 't2'], unit: '°C', dec: 1, minSpan: 4, title: 'Cell temperature' }
  };
  function sample() {
    hist.push({ t: S.lastAt, pv: S.packV, i: S.current, v1: S.cells[0].v, v2: S.cells[1].v, t1: S.cells[0].t, t2: S.cells[1].t,
      f: [S.fets.CHG_EN, S.fets.DIS_EN, S.fets.TEST_EN, S.fets.BAL1_EN, S.fets.BAL2_EN] });
    if (hist.length > 600) hist.shift();
    if (rec.on) {
      rec.rows.push(hist[hist.length - 1]);
      if (rec.rows.length >= REC_MAX) { rec.on = false; toast('warn', 'Recording stopped', 'It reached ' + new Intl.NumberFormat('en').format(REC_MAX) + ' rows (10 hours at one sample a second). Export it, then start a new one.'); }
    }
  }
  function renderTrend() {
    var cfg = TR[trend], data = paused ? frozen : hist, now = paused ? frozen.now : Date.now();
    var rows = data.filter(function (s) { return s.t >= now - win * 1000; });
    var ts = rows.map(function (s) { return (s.t - now) / 1000; });
    var series = cfg.keys.map(function (k) { return { ts: ts, vals: rows.map(function (s) { return s[k]; }) }; });
    $('trend-legend').innerHTML = cfg.names.map(function (n, i) { var v = series[i].vals; var last = v.length ? v[v.length - 1] : null; return '<span><i' + (i ? ' class="s2"' : '') + '></i>' + n + ' <b>' + (last != null ? f(last, cfg.dec) + ' ' + cfg.unit : '—') + '</b></span>'; }).join('');
    $('trend-plot').setAttribute('aria-label', cfg.title + ' over the last minute');
    var xt = [[-60, '−60 s', 'start'], [-30, '−30 s', 'middle'], [0, 'now', 'end']];
    draw($('trend-plot'), { key: 'trend-' + trend, series: series, x0: -win, x1: 0, xticks: xt, minSpan: cfg.minSpan, zero: cfg.zero, area: cfg.area, dec: cfg.dec, endLabels: true });
  }

  /* Pulse test */
  var P = { state: 'idle', msg: '', block: '', phaseMs: 0, seenAt: 0, runs: null, agoAt: 0, iLoad: null, trace: null, sending: false, timer: 0 };
  function cap(s) { return s ? s.charAt(0).toUpperCase() + s.slice(1) : s; }
  function blockReason() {
    if (!LINK.ever || isStale()) return 'No live data from the board.';
    if (P.block) return cap(P.block) + '.';
    return null;
  }
  function renderPulseControls() {
    var btn = $('pulse-btn'), reason = $('pulse-reason'), running = P.state !== 'idle';
    if (P.sending) btn.setAttribute('aria-busy', 'true'); else btn.removeAttribute('aria-busy');
    if (running) {
      btn.dataset.variant = 'stop'; btn.removeAttribute('aria-disabled');
      btn.innerHTML = icon('stop') + 'Stop test';
      reason.textContent = P.state === 'rest' ? 'Resting · charging and balancing paused' : 'Load on · ' + LIM.testOhm + ' Ω across the pack';
      reason.removeAttribute('data-tone');
    } else {
      var why = blockReason();
      btn.dataset.variant = 'primary'; btn.innerHTML = icon('pulse') + 'Run pulse test';
      if (why) { btn.setAttribute('aria-disabled', 'true'); reason.textContent = why; reason.dataset.tone = 'warn'; }
      else { btn.removeAttribute('aria-disabled'); reason.textContent = 'Rests ' + LIM.restMs / 1000 + ' s, then ' + LIM.testOhm + ' Ω for ' + LIM.t2Ms / 1000 + ' s'; reason.removeAttribute('data-tone'); }
    }
    if (running) $('pulse').dataset.tone = 'load'; else $('pulse').removeAttribute('data-tone');
    if (running && !P.timer) P.timer = setInterval(renderProgress, 100);
    if (!running && P.timer) { clearInterval(P.timer); P.timer = 0; }
  }
  function renderProgress() {
    if (P.state === 'idle') { $('pulse-progress').innerHTML = ''; return; }
    var el = P.phaseMs + (performance.now() - P.seenAt), rest = P.state === 'rest', total = LIM.restMs + LIM.t2Ms;
    var done = Math.min(total, rest ? Math.min(el, LIM.restMs) : LIM.restMs + el), p = done / total * 100;
    var left = Math.max(0, (rest ? LIM.restMs : LIM.t2Ms) - el) / 1000;
    var head = rest ? 'Resting · charging and balancing paused' : 'Load on pack · <span class="bms-num">' + fx(-S.current, 2) + ' A</span>';
    $('pulse-progress').innerHTML = '<div class="bms-pulse-bar" role="progressbar" aria-label="Pulse test" aria-valuemin="0" aria-valuemax="100" aria-valuenow="' + Math.round(p) + '">' +
      '<div class="bms-pulse-bar-head"><span>' + head + '</span><span class="bms-num">' + (left > 0 ? left.toFixed(1) + ' s ' + (rest ? 'until the load' : 'left') : 'finishing…') + '</span></div>' +
      '<div class="bms-progress"><span style="--p:' + p.toFixed(1) + '"></span></div></div>';
  }
  function renderSag() {
    var tr = P.trace;
    if (!tr || tr.t.length < 2) {
      $('sag-legend').innerHTML = '';
      $('sag-plot').innerHTML = '<div class="bms-empty" style="position:absolute;inset:0"><strong>No voltage trace yet</strong><span>Run a test to see how far each cell sags under load.</span></div>';
      return;
    }
    var n = tr.t.length - 1, ts = tr.t.map(function (ms) { return ms / 1000; }), tEnd = ts[n];
    var loadEnd = tr.off != null ? tr.off / 1000 : tEnd, x0 = Math.min(-0.6, ts[0]), x1 = Math.max(2.6, tEnd + 0.1), xt = [];
    for (var s = 0; s <= x1; s++) xt.push([s, s + ' s', 'middle']);
    $('sag-legend').innerHTML = '<span><i></i>Cell 1 <b>' + fx(tr.v1[n], 3) + ' V</b></span><span><i class="s2"></i>Cell 2 <b>' + fx(tr.v2[n], 3) + ' V</b></span>';
    draw($('sag-plot'), { key: 'sag', series: [{ ts: ts, vals: tr.v1 }, { ts: ts, vals: tr.v2 }], x0: x0, x1: x1, minSpan: 0.06, dec: 3, endLabels: true, top: 22, xticks: xt,
      before: function (x, y, T, ph) {
        if (!tr.load) return '<text class="load-label" x="' + (x(0) + 6).toFixed(1) + '" y="' + (T - 7) + '">Stopped before the load went on</text>';
        return '<rect class="load-win" x="' + x(0).toFixed(1) + '" y="' + T + '" width="' + Math.max(0, x(loadEnd) - x(0)).toFixed(1) + '" height="' + ph + '" rx="4"/>' +
          '<text class="load-label" x="' + (x(0) + 6).toFixed(1) + '" y="' + (T - 7) + '">Load ' + LIM.testOhm + ' Ω</text>';
      },
      after: function (x, y, T, ph) {
        return [[LIM.t1Ms / 1000, LIM.t1Ms + ' ms'], [LIM.t2Ms / 1000, LIM.t2Ms / 1000 + ' s']].map(function (p) { var xx = x(p[0]).toFixed(1); return '<line class="probe" x1="' + xx + '" x2="' + xx + '" y1="' + T + '" y2="' + (T + ph) + '"/><text class="probe-label" x="' + (+xx + 4) + '" y="' + (T + ph - 6) + '">' + p[1] + '</text>'; }).join('');
      } });
  }
  function renderHealth(flash) {
    function r(ci, k) {
      var v = S.rint[ci][k], p = S.rintPrev && S.rintPrev[ci][k], d = okn(p) && okn(v) && p ? v - p : null;
      if (!okn(v)) return '<span class="bms-cellval bms-na">Not measured</span>';
      var dir = d != null && d / p > 0.2 ? 'up' : '';
      return '<span class="bms-cellval"><span class="bms-num">' + v.toFixed(1) + '</span> <small>mΩ</small><span class="bms-minibar" style="--v:' + v + ';--max:' + LIM.rScale + '"></span>' +
        (d != null ? '<span class="bms-delta"' + (dir ? ' data-dir="up"' : '') + '>' + (Math.abs(d) < 0.05 ? 'same as' : sf(d, 1) + ' vs') + ' last</span>' : '') + '</span>';
    }
    function pack(k) { var a = S.rint[0][k], b = S.rint[1][k]; return okn(a) && okn(b) ? '<span class="bms-cellval"><span class="bms-num">' + (a + b).toFixed(1) + '</span> <small>mΩ</small></span>' : '<span class="bms-cellval bms-na">—</span>'; }
    var fl = flash ? ' class="bms-flash"' : '';
    $('health').innerHTML = '<table class="bms-table"><thead><tr><th scope="col">Resistance</th><th scope="col">Cell 1</th><th scope="col">Cell 2</th><th scope="col">Pack</th></tr></thead><tbody>' +
      '<tr><th scope="row">R<sub>int</sub> @ ' + LIM.t1Ms + ' ms<small>ohmic</small></th><td data-label="Cell 1"' + fl + '>' + r(0, 'r100') + '</td><td data-label="Cell 2"' + fl + '>' + r(1, 'r100') + '</td><td data-label="Pack"' + fl + '>' + pack('r100') + '</td></tr>' +
      '<tr><th scope="row">R<sub>int</sub> @ ' + LIM.t2Ms / 1000 + ' s<small>with polarisation</small></th><td data-label="Cell 1"' + fl + '>' + r(0, 'r1s') + '</td><td data-label="Cell 2"' + fl + '>' + r(1, 'r1s') + '</td><td data-label="Pack"' + fl + '>' + pack('r1s') + '</td></tr>' +
      '<tr><th scope="row">Health &amp; capacity</th>' + ['Cell 1', 'Cell 2', 'Pack'].map(function (n) { return '<td data-label="' + n + '"><span class="bms-cellval bms-na">Not measured</span></td>'; }).join('') + '</tr>' +
      '</tbody></table>';
    var note = $('result-note'), n = resultNote();
    note.textContent = n[0];
    if (n[1]) note.dataset.tone = n[1]; else note.removeAttribute('data-tone');
  }
  function resultNote() {
    var m = P.msg;
    if (/^stopped: by you/.test(m)) return ['Stopped by you. No new values saved.', ''];
    if (/^stopped:/.test(m)) return ['Stopped: ' + m.replace(/^stopped:\s*/, '') + '. No new values saved.', 'fault'];
    return ['', ''];
  }
  function startTest() {
    if (P.state !== 'idle' || P.sending) return;
    var why = blockReason();
    if (why) { toast('warn', 'Can’t start the pulse test', why); return; }
    P.sending = true; render();
    request(LINK.pulseUrl, { method: 'POST' }, 5000).then(function (r) { return r.text(); }).then(function (msg) {
      P.sending = false;
      if (/^not started/.test(msg)) toast('warn', 'Pulse test not started', cap(msg.replace(/^not started:\s*/, '')) + '.');
      else toast('info', 'Pulse test started', 'Charging and balancing pause for ' + LIM.restMs / 1000 + ' s, then the load goes on for ' + LIM.t2Ms / 1000 + ' s.');
      poll();
    }, function (e) { P.sending = false; render(); toast('fault', 'Couldn’t start the pulse test', describe(e)); });
  }
  function stopTest() {
    if (P.state === 'idle' || P.sending) return;
    P.sending = true; render();
    request(LINK.stopUrl, { method: 'POST' }, 5000).then(function () {
      P.sending = false; toast('info', 'Pulse test stopped', 'No new values saved.'); poll();
    }, function (e) { P.sending = false; render(); toast('fault', 'Couldn’t stop the pulse test', describe(e) + ' The board still ends the test by itself.'); });
  }

  /* Session */
  var rec = { on: false, rows: [], start: 0 }, REC_MAX = 36000;
  function renderSession() {
    var b = $('rec-btn');
    b.setAttribute('aria-pressed', rec.on); b.querySelector('span:not(.bms-rec-dot)').textContent = rec.on ? 'Stop recording' : 'Record';
    var s = Math.floor((Date.now() - rec.start) / 1000);
    $('sess-status').innerHTML = rec.on
      ? '<span class="bms-rec-dot" aria-hidden="true"></span><span><b>Recording</b> · <span class="bms-num">' + Math.floor(s / 60) + ':' + ('0' + s % 60).slice(-2) + '</span> · ' + rec.rows.length + ' rows</span>'
      : '<span class="bms-muted">' + (rec.rows.length ? 'Recording stopped · ' + rec.rows.length + ' rows ready to export.' : 'Not recording. Export saves the last ' + Math.round(hist.length / 60) + ' min (' + hist.length + ' rows).') + '</span>';
    $('recchip').innerHTML = rec.on ? chip('fault', 'REC ' + Math.floor(s / 60) + ':' + ('0' + s % 60).slice(-2), 'pulse') : '';
  }
  function toggleRec() { rec.on = !rec.on; if (rec.on) { rec.rows = []; rec.start = Date.now(); } renderSession(); }
  function cv(n, d) { return okn(n) ? n.toFixed(d) : ''; }
  function exportCsv() {
    var rows = rec.rows.length ? rec.rows : hist;
    var head = 'time,pack_v,current_a,cell1_v,cell2_v,cell1_c,cell2_c,chg_en,dis_en,test_en,bal1_en,bal2_en';
    var lines = rows.map(function (s) { return [new Date(s.t).toISOString(), cv(s.pv, 3), cv(s.i, 3), cv(s.v1, 3), cv(s.v2, 3), cv(s.t1, 1), cv(s.t2, 1)].concat(s.f.map(function (b) { return b ? 1 : 0; })).join(','); });
    try {
      var url = URL.createObjectURL(new Blob([head + '\n' + lines.join('\n') + '\n'], { type: 'text/csv' }));
      var a = document.createElement('a'); a.href = url; a.download = 'bms-profile-' + new Date().toISOString().slice(0, 19).replace(/[:T]/g, '-') + '.csv';
      document.body.appendChild(a); a.click(); a.remove(); setTimeout(function () { URL.revokeObjectURL(url); }, 2000);
      toast('info', 'CSV exported', rows.length + ' rows' + (rec.rows.length ? ' from your recording.' : ' from the last ' + Math.round(rows.length / 60) + ' min.'));
    } catch (e) { toast('warn', 'Export failed', 'This browser blocked the download.'); }
  }

  /* Toasts */
  function toast(tone, title, body) {
    var el = document.createElement('div');
    el.className = 'bms-toast'; el.dataset.tone = tone; el.setAttribute('data-enter', '');
    el.innerHTML = '<span class="bms-toast-icon">' + icon(tone === 'ok' ? 'check' : tone) + '</span><div class="bms-toast-text"><div class="bms-toast-title"></div><div class="bms-toast-body"></div></div><button class="bms-toast-action">Dismiss</button>';
    el.querySelector('.bms-toast-title').textContent = title; el.querySelector('.bms-toast-body').textContent = body;
    el.querySelector('button').onclick = function () { el.remove(); };
    var box = $('toasts'); box.appendChild(el);
    while (box.children.length > 3) box.removeChild(box.firstChild);
    setTimeout(function () { el.remove(); }, tone === 'fault' ? 12000 : 7000);
  }

  /* Render */
  function render(flash) {
    var ev = evaluate();
    [function () { renderTop(ev); }, function () { renderPack(ev); }, function () { renderCell(0, ev); }, function () { renderCell(1, ev); },
     function () { renderBalance(ev); }, function () { renderFets(ev); }, renderPulseControls, renderProgress,
     function () { renderHealth(flash); }, renderSession, function () { if (!paused) renderTrend(); }, renderSag]
      .forEach(function (fn) { try { fn(); } catch (e) { if (window.console) console.error('[bms] a section failed to render', e); } });
  }

  /* Fault transitions */
  var prevF = {};
  function trackFaults(quiet) {
    var seen = {};
    FAULTS.concat(activeFaults()).forEach(function (x) {
      if (seen[x.code]) return; seen[x.code] = 1;
      var on = !!S.faults[x.code], was = !!prevF[x.code];
      if (on && !was) { S.faultSince[x.code] = Date.now(); if (!quiet) toast(x.level || 'fault', x.code + ' tripped', faultMsg(x) + ' ' + effectOf(x)); }
      if (!on && was) { delete S.faultSince[x.code]; if (!quiet) toast('ok', x.code + ' cleared', (FAULT[x.code] ? x.name : x.code) + ' is back in range.'); }
      prevF[x.code] = on;
    });
    Object.keys(prevF).forEach(function (k) {
      if (prevF[k] && !seen[k] && !S.faults[k]) { delete S.faultSince[k]; prevF[k] = false; if (!quiet) toast('ok', k + ' cleared', 'The board cleared ' + k + '.'); }
    });
  }

  /* Theme */
  var mq = window.matchMedia ? matchMedia('(prefers-color-scheme: dark)') : null, themePref;
  function store(k, v) { try { if (v == null) localStorage.removeItem(k); else localStorage.setItem(k, v); } catch (e) {} }
  function stored(k) { try { return localStorage.getItem(k); } catch (e) { return null; } }
  var reduceMotion = window.matchMedia && matchMedia('(prefers-reduced-motion: reduce)').matches, themeTimer = 0;
  function applyTheme(pref, animate) {
    themePref = pref;
    var t = pref === 'auto' ? (mq && mq.matches ? 'dark' : 'light') : pref, root = document.documentElement;
    if (animate && !reduceMotion && root.getAttribute('data-theme') !== t) {
      root.classList.remove('bms-theming'); void root.offsetWidth;
      root.classList.add('bms-theming');
      clearTimeout(themeTimer);
      themeTimer = setTimeout(function () { root.classList.remove('bms-theming'); }, 320);
    }
    root.setAttribute('data-theme', t);
    document.querySelectorAll('[data-theme-btn]').forEach(function (b) { b.setAttribute('aria-pressed', b.dataset.themeBtn === pref); });
    $('theme-toggle').dataset.pref = pref;
    if (!paused) renderTrend(); renderSag();
  }
  var preset = document.documentElement.getAttribute('data-theme');
  themePref = stored('bms-theme') || (preset ? preset : 'auto');
  document.querySelectorAll('[data-theme-btn]').forEach(function (b) {
    b.addEventListener('click', function () { store('bms-theme', b.dataset.themeBtn); applyTheme(b.dataset.themeBtn, true); });
  });
  if (mq && mq.addEventListener) mq.addEventListener('change', function () { if (themePref === 'auto') applyTheme('auto', true); });

  /* Controls */
  function setTrend(k) { trend = k; $('trend-toggle').dataset.pref = k; document.querySelectorAll('[data-trend]').forEach(function (o) { o.setAttribute('aria-pressed', o.dataset.trend === k); }); renderTrend(); }
  function togglePause() {
    paused = !paused; frozen = paused ? hist.slice() : null; if (frozen) frozen.now = Date.now();
    var b = $('pause-btn'); b.setAttribute('aria-pressed', paused);
    b.setAttribute('aria-label', paused ? 'Resume' : 'Pause'); b.title = paused ? 'Resume' : 'Pause';
    b.querySelector('svg').innerHTML = paused ? '<path d="M9.3 7v10l8.2-5z" fill="currentColor" stroke-width="2.6"/>' : '<path d="M8 5v14M16 5v14"/>';
    renderTrend();
  }
  document.querySelectorAll('[data-trend]').forEach(function (b) { b.addEventListener('click', function () { setTrend(b.dataset.trend); }); });
  $('pause-btn').addEventListener('click', togglePause);
  $('pulse-btn').addEventListener('click', function () {
    if (P.state !== 'idle') return stopTest();
    if (this.getAttribute('aria-disabled') === 'true') { toast('warn', 'Can’t start the pulse test', $('pulse-reason').textContent); return; }
    startTest();
  });
  $('rec-btn').addEventListener('click', toggleRec);
  $('sw-CHG').addEventListener('click', function () { togglePath('CHG'); });
  $('sw-DIS').addEventListener('click', function () { togglePath('DIS'); });
  $('export-btn').addEventListener('click', exportCsv);

  /* Polling */
  function request(url, opts, ms) {
    opts = opts || {};
    var ctl = window.AbortController ? new AbortController() : null, t = 0;
    if (ctl) { opts.signal = ctl.signal; t = setTimeout(function () { ctl.abort(); }, ms || LINK.timeout); }
    opts.cache = 'no-store';
    return fetch(url, opts).then(function (r) {
      clearTimeout(t);
      if (!r.ok) { var e = new Error('HTTP ' + r.status); e.status = r.status; throw e; }
      return r;
    }, function (e) { clearTimeout(t); throw e; });
  }
  function describe(e) {
    if (!e) return 'Something went wrong.';
    if (e.offline || (navigator.onLine === false)) return 'This device is offline.';
    if (e.name === 'AbortError') return 'The board took too long to answer.';
    if (e.bad) return 'The board sent a reading this dashboard can’t use' + (e.why ? ' (' + e.why + ')' : '') + '.';
    if (e.name === 'SyntaxError') return 'The board’s answer wasn’t valid JSON.';
    if (e.status === 401 || e.status === 403) return 'The board refused the request (HTTP ' + e.status + ').';
    if (e.status === 404) return 'The board has no ' + (e.path || 'status') + ' endpoint (HTTP 404). Check the firmware version.';
    if (e.status === 429) return 'The board is busy (HTTP 429).';
    if (e.status >= 500) return 'The board hit an error (HTTP ' + e.status + ').';
    if (e.status) return 'The board answered HTTP ' + e.status + '.';
    return 'Can’t reach the board. Check that the Wokwi simulation is running.';
  }
  function num(x, lo, hi) { return typeof x === 'number' && isFinite(x) && x >= lo && x <= hi ? x : null; }
  function bad(why) { var e = new Error(why); e.bad = true; e.why = why; return e; }
  function mvToV(list) { return list.map(function (x) { var v = num(x, 0, 6000); return v == null ? null : v / 1000; }); }
  function applyStatus(j) {
    if (!j || typeof j !== 'object' || Array.isArray(j)) throw bad('not an object');
    if (!Array.isArray(j.cells) || j.cells.length < 2) throw bad('needs two cells');
    S.cells.forEach(function (c, i) { var r = j.cells[i] || {}; c.v = num(r.v, 0, 6); c.t = num(r.t, -40, 150); });
    S.current = num(j.current, -50, 50);
    S.packV = num(j.packV, 0, 12);
    if (S.packV == null && okn(S.cells[0].v) && okn(S.cells[1].v)) S.packV = S.cells[0].v + S.cells[1].v;
    var up = num(j.up, 0, 1e10); S.up = up == null ? null : Math.floor(up);
    if (typeof j.fw === 'string') S.fw = j.fw.slice(0, 32);
    if (typeof j.rev === 'string') S.rev = j.rev.slice(0, 16);
    if (j.fets && typeof j.fets === 'object') Object.keys(S.fets).forEach(function (k) { S.fets[k] = j.fets[k] === true; });
    if (j.manual && typeof j.manual === 'object') ['CHG', 'DIS'].forEach(function (k) { if (typeof j.manual[k] === 'boolean') S.manual[k] = j.manual[k]; });
    S.chgDone = j.chgDone === true; S.balCell = num(j.balCell, 0, 2) || 0;
    S.faults = {};
    (Array.isArray(j.faults) ? j.faults : []).slice(0, 32).forEach(function (k) { if (typeof k === 'string' && /^[A-Z0-9_]{1,32}$/.test(k)) S.faults[k] = true; });
    var oldRint = S.rint;
    if (Array.isArray(j.rint)) S.rint = [0, 1].map(function (i) { var r = j.rint[i] || {}; return { r100: num(r.r100, 0, 10000), r1s: num(r.r1s, 0, 10000) }; });

    /* Pulse test */
    var p = j.pulse && typeof j.pulse === 'object' ? j.pulse : {}, runs = num(p.runs, 0, 1e9), agoS = num(p.ago, 0, 1e9), fresh = false;
    if (P.runs != null && runs > P.runs) { S.rintPrev = oldRint; fresh = true; }
    P.runs = runs;
    P.state = p.state === 'rest' || p.state === 'load' ? p.state : 'idle';
    P.msg = typeof p.msg === 'string' ? p.msg.slice(0, 120) : '';
    P.block = typeof p.block === 'string' ? p.block.slice(0, 120) : '';
    P.phaseMs = num(p.phaseMs, 0, 1e7) || 0; P.seenAt = performance.now();
    P.iLoad = num(p.iLoad, 0, 50);
    if (agoS == null) P.agoAt = 0;
    else { var at = Date.now() - agoS * 1000; if (!P.agoAt || Math.abs(at - P.agoAt) > 2000) P.agoAt = at; }
    var tr = p.trace;
    P.trace = tr && Array.isArray(tr.t) && Array.isArray(tr.v1) && Array.isArray(tr.v2)
      ? { load: tr.load === true, off: num(tr.off, -1e6, 1e6), t: tr.t.map(function (x) { return num(x, -1e6, 1e6); }), v1: mvToV(tr.v1), v2: mvToV(tr.v2) }
      : null;
    return fresh;
  }
  function pulseNews(was, fresh, first) {
    if (first) return;
    if (fresh) toast('ok', 'Pulse test complete', 'R @ ' + LIM.t2Ms / 1000 + ' s: Cell 1 ' + fx(S.rint[0].r1s, 1) + ' mΩ · Cell 2 ' + fx(S.rint[1].r1s, 1) + ' mΩ');
    else if (was !== 'idle' && P.state === 'idle' && /^stopped:/.test(P.msg) && !/by you/.test(P.msg)) toast('fault', 'Pulse test stopped', cap(P.msg.replace(/^stopped:\s*/, '')) + '. No new values saved.');
  }
  function schedule(ms) { clearTimeout(LINK.timer); LINK.next = Date.now() + ms; LINK.timer = setTimeout(poll, ms); }
  function fail(e) {
    LINK.err = describe(e); LINK.tries++;
    var ms = Math.min(30000, LINK.every * Math.pow(2, Math.min(LINK.tries, 5)));
    schedule(ms); render();
  }
  function poll() {
    if (LINK.busy) { LINK.again = true; return; }
    clearTimeout(LINK.timer); LINK.next = 0;
    if (document.hidden) return;
    if (navigator.onLine === false) return fail({ offline: true });
    LINK.busy = true; LINK.again = false;
    request(LINK.url, { headers: { Accept: 'application/json' } })
      .then(function (r) { return r.json(); })
      .then(function (j) {
        LINK.busy = false;
        var was = P.state, first = !LINK.ever, fresh = applyStatus(j);
        LINK.ever = true; LINK.err = ''; LINK.tries = 0; S.lastAt = Date.now();
        sample(); trackFaults(first); pulseNews(was, fresh, first); render(fresh);
        schedule(LINK.again ? 0 : P.state !== 'idle' ? LINK.fast : LINK.every); LINK.next = 0;
      })
      .catch(function (e) { LINK.busy = false; if (window.console) console.warn('[bms] status poll failed', e); fail(e); });
  }
  $('b-retry').addEventListener('click', function () { LINK.tries = 0; LINK.err = ''; poll(); render(); });
  document.addEventListener('visibilitychange', function () { if (!document.hidden) poll(); });
  window.addEventListener('online', function () { LINK.tries = 0; poll(); });
  window.addEventListener('offline', function () { LINK.err = describe({ offline: true }); render(); });

  /* Phone menu */
  var VIEWS = { home: 'Home', trends: 'Trends', pulse: 'Pulse test' };
  var menuBtn = $('menu-btn'), menu = $('nav-menu'), items = [].slice.call(menu.querySelectorAll('[data-view]'));
  function setView(v) {
    if (!VIEWS[v]) v = 'home';
    $('dash').dataset.view = v; $('menu-label').textContent = VIEWS[v];
    items.forEach(function (it) { if (it.dataset.view === v) it.setAttribute('aria-current', 'page'); else it.removeAttribute('aria-current'); });
    store('bms-view', v);
    try { if (location.hash !== '#/' + v) history.replaceState(null, '', '#/' + v); } catch (e) {}
    if (!paused) renderTrend(); renderSag();
  }
  function openMenu(open) {
    menu.hidden = !open; menuBtn.setAttribute('aria-expanded', open);
    if (open) (menu.querySelector('[aria-current]') || items[0]).focus();
  }
  menuBtn.addEventListener('click', function () { openMenu(menu.hidden); });
  items.forEach(function (it) { it.addEventListener('click', function () { setView(it.dataset.view); openMenu(false); menuBtn.focus(); window.scrollTo(0, 0); }); });
  menu.addEventListener('keydown', function (e) {
    var i = items.indexOf(document.activeElement);
    if (e.key === 'ArrowDown') { items[(i + 1) % items.length].focus(); e.preventDefault(); }
    else if (e.key === 'ArrowUp') { items[(i + items.length - 1) % items.length].focus(); e.preventDefault(); }
    else if (e.key === 'Escape') { openMenu(false); menuBtn.focus(); }
  });
  document.addEventListener('click', function (e) { if (!menu.hidden && !menu.contains(e.target) && !menuBtn.contains(e.target)) openMenu(false); });
  window.addEventListener('hashchange', function () { setView(location.hash.replace(/^#\/?/, '')); });
  setView(location.hash.replace(/^#\/?/, '') || stored('bms-view') || 'home');


  /* Chart resize */
  if (window.ResizeObserver) {
    var ro = new ResizeObserver(function () { renderTrend(); renderSag(); });
    ro.observe($('trend-plot')); ro.observe($('sag-plot'));
  }


  /* Background (based on Grainient, reactbits.dev/c/backgrounds/grainient) */
  function grainient(canvas) {
    var BG = { angle: 55, bands: 1, speed: 1, flow: 0.8, scale: 1, softness: 1, silk: 0.35, grainAmount: 0.08, grainSize: 1.2,
               contrast: 1, saturation: 1, variation: 0, stir: 1 };
    var MAX_STIRS = 24, MAX_TWIRLS = 4, STIR_LIFE = 1.3, STIR_STEP = 0.06, TWIRL_LIFE = 2.6, INTRO_SECONDS = 1.6;
    var gl = canvas.getContext('webgl2', { alpha: false, antialias: false, depth: false, stencil: false });
    if (!gl) { canvas.remove(); return; }

    var VERTEX = `#version 300 es
out vec2 vUv;
void main() {
  vec2 p = vec2(float((gl_VertexID << 1) & 2), float(gl_VertexID & 2));
  vUv = p;
  gl_Position = vec4(p * 2.0 - 1.0, 0.0, 1.0);
}`;

    /* Pass 1: colour field */
    var FIELD = `#version 300 es
precision highp float;
precision highp int;
uniform float uAspect;
uniform float uTime;
uniform vec3 uRamp[8];
uniform int uCount;
uniform int uType;
uniform vec2 uDir;
uniform float uExtent;
uniform float uBands;
uniform float uSoftness;
uniform float uFlow;
uniform float uScale;
uniform float uSilk;
uniform vec4 uStir[24];
uniform float uStirWeight[24];
uniform vec4 uTwirl[4];
uniform vec2 uSeed;
uniform float uContrast;
uniform float uSaturation;
uniform float uSettle;
uniform float uReveal;
in vec2 vUv;
out vec4 outColor;

vec2 hash2(vec2 p) {
  vec3 q = fract(vec3(p.xyx) * vec3(0.1031, 0.103, 0.0973));
  q += dot(q, q.yzx + 33.33);
  return fract((q.xx + q.yz) * q.zy) * 2.0 - 1.0;
}

float noise(vec2 p) {
  vec2 i = floor(p);
  vec2 f = fract(p);
  vec2 u = f * f * f * (f * (f * 6.0 - 15.0) + 10.0);
  float a = dot(hash2(i), f);
  float b = dot(hash2(i + vec2(1.0, 0.0)), f - vec2(1.0, 0.0));
  float c = dot(hash2(i + vec2(0.0, 1.0)), f - vec2(0.0, 1.0));
  float d = dot(hash2(i + vec2(1.0, 1.0)), f - vec2(1.0, 1.0));
  return 0.5 + 0.5 * mix(mix(a, b, u.x), mix(c, d, u.x), u.y);
}

vec2 drift(vec2 p, float t) {
  vec2 w1 = vec2(
    noise(p * 0.85 + vec2(t * 0.11, t * 0.07)),
    noise(p * 0.85 + vec2(4.1, 1.7) - vec2(t * 0.08, t * 0.12))
  );
  vec2 w2 = vec2(
    noise(p * 1.55 + w1 * 1.8 + vec2(1.3, 7.1) + t * 0.05),
    noise(p * 1.55 + w1 * 1.8 + vec2(6.4, 2.2) - t * 0.06)
  );
  return (w1 - 0.5) * 1.1 + (w2 - 0.5) * 0.55;
}

vec2 warp(vec2 p) {
  vec2 q = p / uScale;
  if (uType == 1) {
    float turn = uTime * 0.35;
    q = mat2(cos(turn), sin(turn), -sin(turn), cos(turn)) * q;
  } else {
    q += vec2(-uDir.y, uDir.x) * uTime * 0.45;
  }
  return p + drift(q + uSeed, uTime) * uFlow * uScale * uSettle;
}

float coord(vec2 p) {
  vec2 w = warp(p);
  return uType == 1 ? 1.0 - length(w) * 1.1 : dot(w, uDir) / uExtent + 0.5;
}

vec3 labToRgb(vec3 lab) {
  float l = lab.x + 0.3963377774 * lab.y + 0.2158037573 * lab.z;
  float m = lab.x - 0.1055613458 * lab.y - 0.0638541728 * lab.z;
  float s = lab.x - 0.0894841775 * lab.y - 1.2914855480 * lab.z;
  l = l * l * l;
  m = m * m * m;
  s = s * s * s;
  return vec3(
    4.0767416621 * l - 3.3077115913 * m + 0.2309699292 * s,
    -1.2684380046 * l + 2.6097574011 * m - 0.3413193965 * s,
    -0.0041960863 * l - 0.7034186147 * m + 1.7076147010 * s
  );
}

vec3 encode(vec3 c) {
  c = clamp(c, 0.0, 1.0);
  return mix(c * 12.92, 1.055 * pow(c, vec3(1.0 / 2.4)) - 0.055, step(0.0031308, c));
}

void main() {
  vec2 p = (vUv - 0.5) * vec2(uAspect, 1.0);
  for (int i = 0; i < 24; i++) {
    float w = uStirWeight[i];
    if (w <= 0.0) continue;
    vec2 d = p - uStir[i].xy;
    p -= uStir[i].zw * w * exp(-dot(d, d) / 0.045);
  }
  for (int i = 0; i < 4; i++) {
    float angle = uTwirl[i].z;
    if (angle == 0.0) continue;
    vec2 d = p - uTwirl[i].xy;
    float a = angle * exp(-dot(d, d) / (uTwirl[i].w * uTwirl[i].w));
    float c = cos(a);
    float s = sin(a);
    p = uTwirl[i].xy + mat2(c, -s, s, c) * d;
  }
  float raw = coord(p);
  float s = raw;
  if (uBands > 1.0) {
    s *= uBands;
    float cycle = floor(s);
    s = fract(s);
    if (mod(cycle, 2.0) > 0.5) s = 1.0 - s;
  }
  s = clamp(s, 0.0, 1.0);
  float scaled = s * float(uCount - 1);
  int index = int(min(floor(scaled), float(uCount - 2)));
  float f = scaled - float(index);
  float edge = max(uSoftness * 0.5, fwidth(scaled) * 0.75);
  float shaped = smoothstep(0.5 - edge, 0.5 + edge, f);
  vec3 from = uRamp[0];
  vec3 to = uRamp[1];
  for (int i = 0; i < 7; i++) {
    if (i == index) {
      from = uRamp[i];
      to = uRamp[i + 1];
    }
  }
  vec3 lab = mix(from, to, shaped);
  if (uSilk > 0.0) {
    vec2 grad = vec2(coord(p + vec2(0.004, 0.0)) - raw, coord(p + vec2(0.0, 0.004)) - raw) / 0.004;
    vec2 slope = grad * sin(3.14159265 * clamp(raw, 0.0, 1.0) * uBands) * uSilk * 4.0;
    vec3 normal = normalize(vec3(-slope, 1.0));
    vec3 light = normalize(vec3(-uDir.y, uDir.x, 1.2));
    float diffuse = dot(normal, light) - light.z;
    lab = uRamp[0] + (lab - uRamp[0]) * (1.0 + (diffuse * 0.35 + max(diffuse, 0.0) * diffuse * 0.6) * uSilk);
  }
  lab = mix(uRamp[0], lab, smoothstep(0.0, 1.0, uReveal * 1.5 - length(vUv - 0.5) * 0.6));
  lab.x = (lab.x - 0.55) * uContrast + 0.55;
  lab.yz *= uSaturation;
  outColor = vec4(encode(labToRgb(lab)), 1.0);
}`;

    /* Pass 2: film grain */
    var COMPOSITE = `#version 300 es
precision highp float;
uniform sampler2D uField;
uniform float uGrain;
uniform float uGrainSize;
uniform float uFrame;
in vec2 vUv;
out vec4 outColor;

float hash(vec2 p) {
  vec3 q = fract(vec3(p.xyx) * 0.1031);
  q += dot(q, q.yzx + 33.33);
  return fract((q.x + q.y) * q.z);
}

float clump(vec2 p) {
  vec2 i = floor(p);
  vec2 f = fract(p);
  vec2 u = f * f * (3.0 - 2.0 * f);
  return mix(mix(hash(i), hash(i + vec2(1.0, 0.0)), u.x), mix(hash(i + vec2(0.0, 1.0)), hash(i + vec2(1.0, 1.0)), u.x), u.y);
}

void main() {
  vec3 color = texture(uField, vUv).rgb;
  vec2 pixel = gl_FragCoord.xy + uFrame * vec2(17.0, 59.0);
  float fine = hash(pixel) + hash(pixel + 7.13) - 1.0;
  float coarse = (clump(pixel / max(uGrainSize, 1.0)) - 0.5) * 2.0;
  float grain = mix(fine, coarse, clamp(uGrainSize - 1.0, 0.0, 1.0) * 0.8);
  float luma = dot(color, vec3(0.2126, 0.7152, 0.0722));
  color += grain * uGrain * (0.45 + 2.2 * luma * (1.0 - luma));
  outColor = vec4(clamp(color, 0.0, 1.0), 1.0);
}`;

    function compile(type, src) {
      var sh = gl.createShader(type); if (!sh) return null;
      gl.shaderSource(sh, src); gl.compileShader(sh);
      if (gl.getShaderParameter(sh, gl.COMPILE_STATUS)) return sh;
      gl.deleteShader(sh); return null;
    }
    function link(src) {
      var vs = compile(gl.VERTEX_SHADER, VERTEX), fs = compile(gl.FRAGMENT_SHADER, src), prog = gl.createProgram();
      if (!vs || !fs || !prog) return null;
      gl.attachShader(prog, vs); gl.attachShader(prog, fs); gl.linkProgram(prog);
      gl.deleteShader(vs); gl.deleteShader(fs);
      if (!gl.getProgramParameter(prog, gl.LINK_STATUS)) { gl.deleteProgram(prog); return null; }
      var u = {}, count = gl.getProgramParameter(prog, gl.ACTIVE_UNIFORMS);
      for (var i = 0; i < count; i++) {
        var info = gl.getActiveUniform(prog, i); if (!info) continue;
        var name = info.name.replace(/\[0\]$/, '');
        u[name] = gl.getUniformLocation(prog, name);
      }
      return { program: prog, u: u };
    }
    var field = link(FIELD), comp = link(COMPOSITE);
    if (!field || !comp) { canvas.remove(); return; }
    var fu = field.u, cu = comp.u, vao = gl.createVertexArray(), target = gl.createTexture(), fbo = gl.createFramebuffer(), fieldW = 0, fieldH = 0;
    gl.bindTexture(gl.TEXTURE_2D, target);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MIN_FILTER, gl.LINEAR);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_MAG_FILTER, gl.LINEAR);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_S, gl.CLAMP_TO_EDGE);
    gl.texParameteri(gl.TEXTURE_2D, gl.TEXTURE_WRAP_T, gl.CLAMP_TO_EDGE);

    /* Theme colours */
    function toLinear(c) { return c <= 0.04045 ? c / 12.92 : Math.pow((c + 0.055) / 1.055, 2.4); }
    function toLab(rgb) {
      var r = toLinear(rgb[0]), g = toLinear(rgb[1]), b = toLinear(rgb[2]);
      var l = Math.cbrt(0.4122214708 * r + 0.5363325363 * g + 0.0514459929 * b);
      var m = Math.cbrt(0.2119034982 * r + 0.6806995451 * g + 0.1073969566 * b);
      var s = Math.cbrt(0.0883024619 * r + 0.2817188376 * g + 0.6299787005 * b);
      return [0.2104542553 * l + 0.793617785 * m - 0.0040720468 * s, 1.9779984951 * l - 2.428592205 * m + 0.4505937099 * s, 0.0259040371 * l + 0.7827717662 * m - 0.808675766 * s];
    }
    function hex(name) {
      var h = getComputedStyle(document.documentElement).getPropertyValue(name).trim().replace('#', '');
      if (h.length === 3) h = h.replace(/./g, '$&$&');
      return h.length === 6 ? [0, 2, 4].map(function (i) { return parseInt(h.slice(i, i + 2), 16) / 255; }) : [0, 0, 0];
    }
    function themeRamp() { return [].concat(toLab(hex('--grain-1')), toLab(hex('--grain-2')), toLab(hex('--grain-3'))); }
    var COUNT = 3, ramp = new Float32Array(8 * 3), rampFrom = null, rampTo = themeRamp(), fadeStart = 0;
    ramp.set(rampTo);

    var reduce = !!(window.matchMedia && matchMedia('(prefers-reduced-motion: reduce)').matches);
    var view = { w: 1, h: 1, ratio: 1 };
    var stirs = new Float32Array(MAX_STIRS * 4), stirWeights = new Float32Array(MAX_STIRS), twirls = new Float32Array(MAX_TWIRLS * 4);
    var trail = [], spins = [], pointer = { x: 0.5, y: 0.5, sx: 0.5, sy: 0.5, vx: 0, inside: false, fresh: true };
    var time = 0, intro = reduce ? 1 : 0, frameSeed = 0, grainClock = 0, raf = 0, last = 0, dead = false;

    function draw() {
      if (dead) return;
      var aspect = view.w / view.h, rad = BG.angle * Math.PI / 180;
      if (rampFrom) {
        var k = reduce ? 1 : Math.min(1, (performance.now() - fadeStart) / 300), e = k * k * (3 - 2 * k);
        for (var i = 0; i < COUNT * 3; i++) ramp[i] = rampFrom[i] + (rampTo[i] - rampFrom[i]) * e;
        if (k >= 1) rampFrom = null;
      }
      gl.bindVertexArray(vao);
      gl.disable(gl.BLEND);
      gl.bindFramebuffer(gl.FRAMEBUFFER, fbo);
      gl.viewport(0, 0, fieldW, fieldH);
      gl.useProgram(field.program);
      gl.uniform1f(fu.uAspect, aspect);
      gl.uniform1f(fu.uTime, time);
      gl.uniform3fv(fu.uRamp, ramp);
      gl.uniform1i(fu.uCount, COUNT);
      gl.uniform1i(fu.uType, 0);
      gl.uniform2f(fu.uDir, Math.sin(rad), Math.cos(rad));
      gl.uniform1f(fu.uExtent, aspect * Math.abs(Math.sin(rad)) + Math.abs(Math.cos(rad)));
      gl.uniform1f(fu.uBands, BG.bands);
      gl.uniform1f(fu.uSoftness, BG.softness);
      gl.uniform1f(fu.uFlow, BG.flow);
      gl.uniform1f(fu.uScale, BG.scale);
      gl.uniform1f(fu.uSilk, BG.silk);
      gl.uniform4fv(fu.uStir, stirs);
      gl.uniform1fv(fu.uStirWeight, stirWeights);
      gl.uniform4fv(fu.uTwirl, twirls);
      gl.uniform2f(fu.uSeed, BG.variation * 3.17, BG.variation * 1.91);
      gl.uniform1f(fu.uContrast, BG.contrast);
      gl.uniform1f(fu.uSaturation, BG.saturation);
      gl.uniform1f(fu.uSettle, intro * intro * (3 - 2 * intro));
      gl.uniform1f(fu.uReveal, intro);
      gl.drawArrays(gl.TRIANGLES, 0, 3);
      gl.bindFramebuffer(gl.FRAMEBUFFER, null);
      gl.viewport(0, 0, canvas.width, canvas.height);
      gl.useProgram(comp.program);
      gl.activeTexture(gl.TEXTURE0);
      gl.bindTexture(gl.TEXTURE_2D, target);
      gl.uniform1i(cu.uField, 0);
      gl.uniform1f(cu.uGrain, BG.grainAmount);
      gl.uniform1f(cu.uGrainSize, BG.grainSize * view.ratio);
      gl.uniform1f(cu.uFrame, frameSeed);
      gl.drawArrays(gl.TRIANGLES, 0, 3);
    }

    function resize() {
      if (dead) return;
      view.w = Math.max(1, innerWidth); view.h = Math.max(1, innerHeight);
      view.ratio = Math.min(window.devicePixelRatio || 1, 2);
      canvas.width = Math.max(1, Math.round(view.w * view.ratio));
      canvas.height = Math.max(1, Math.round(view.h * view.ratio));
      var w = Math.max(1, Math.round(canvas.width / 2)), h = Math.max(1, Math.round(canvas.height / 2));
      if (w !== fieldW || h !== fieldH) {
        fieldW = w; fieldH = h;
        gl.bindTexture(gl.TEXTURE_2D, target);
        gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA8, w, h, 0, gl.RGBA, gl.UNSIGNED_BYTE, null);
        gl.bindFramebuffer(gl.FRAMEBUFFER, fbo);
        gl.framebufferTexture2D(gl.FRAMEBUFFER, gl.COLOR_ATTACHMENT0, gl.TEXTURE_2D, target, 0);
        gl.bindFramebuffer(gl.FRAMEBUFFER, null);
      }
      draw();
      wake();
    }

    /* Mouse and click effects */
    function updateTouches(dt, aspect) {
      var follow = 1 - Math.exp(-dt / 0.06), px = pointer.sx, py = pointer.sy;
      pointer.sx += (pointer.x - pointer.sx) * follow;
      pointer.sy += (pointer.y - pointer.sy) * follow;
      var vx = (pointer.sx - px) / dt * aspect, vy = (pointer.sy - py) / dt, head = trail[0], i, k;
      pointer.vx = vx;
      trail.forEach(function (p) { if (p.done) p.age += dt; });
      if (pointer.inside && Math.hypot(vx, vy) > 0.02 && !reduce) {
        if (!head || head.done) {
          trail.unshift({ x: 0, y: 0, vx: 0, vy: 0, age: 0, grow: 0, done: false });
          if (trail.length > MAX_STIRS) trail.pop();
        }
        var live = trail[0];
        live.x = (pointer.sx - 0.5) * aspect; live.y = pointer.sy - 0.5; live.vx = vx; live.vy = vy;
        live.grow = Math.min(1, live.grow + dt / STIR_STEP);
        live.done = live.grow >= 1;
      } else if (head) head.done = true;
      while (trail.length && trail[trail.length - 1].age > STIR_LIFE) trail.pop();
      for (i = 0; i < MAX_STIRS; i++) {
        var p = trail[i];
        if (!p) { stirWeights[i] = 0; continue; }
        var fade = 1 - p.age / STIR_LIFE, cap = Math.min(1, 2.2 / Math.max(Math.hypot(p.vx, p.vy), 0.001));
        stirs.set([p.x, p.y, p.vx * cap, p.vy * cap], i * 4);
        stirWeights[i] = fade * fade * p.grow * BG.stir * 0.05;
      }
      spins.forEach(function (s) { s.age += dt; });
      while (spins.length && spins[spins.length - 1].age > TWIRL_LIFE) spins.pop();
      for (i = 0; i < MAX_TWIRLS; i++) {
        var sp = spins[i];
        if (!sp) { twirls[i * 4 + 2] = 0; continue; }
        k = sp.age / TWIRL_LIFE;
        var envelope = Math.min(1, sp.age / 0.18) * (1 - k) * (1 - k);
        twirls.set([sp.x, sp.y, sp.direction * 2.4 * envelope, 0.16 + 0.1 * Math.min(1, sp.age / 0.5)], i * 4);
      }
    }

    function frame(now) {
      raf = 0;
      if (dead || document.hidden) return;
      var dt = last ? Math.min(0.05, Math.max(0.001, (now - last) / 1000)) : 1 / 60;
      last = now;
      if (!reduce) time += dt * BG.speed * 0.16;
      if (intro < 1) intro = Math.min(1, intro + dt / INTRO_SECONDS);
      grainClock += dt;
      if (!reduce && grainClock > 1 / 24) { grainClock = 0; frameSeed = (frameSeed + 1) % 97; }
      updateTouches(dt, view.w / view.h);
      draw();
      if (!reduce || intro < 1 || trail.length || spins.length || rampFrom) raf = requestAnimationFrame(frame);
      else last = 0;
    }
    function wake() { if (!raf && !dead && !document.hidden) raf = requestAnimationFrame(frame); }

    function locate(e) {
      var x = e.clientX / Math.max(1, innerWidth), y = 1 - e.clientY / Math.max(1, innerHeight);
      pointer.inside = x >= 0 && x <= 1 && y >= 0 && y <= 1;
      pointer.x = x; pointer.y = y;
      if (pointer.fresh || !pointer.inside) { pointer.sx = x; pointer.sy = y; pointer.fresh = false; }
    }
    window.addEventListener('pointermove', function (e) { locate(e); if (pointer.inside || trail.length) wake(); }, { passive: true });
    window.addEventListener('pointerdown', function (e) {
      locate(e);
      if (!pointer.inside || reduce) return;
      spins.unshift({ x: (pointer.x - 0.5) * (view.w / view.h), y: pointer.y - 0.5, age: 0, direction: pointer.vx < 0 ? 1 : -1 });
      if (spins.length > MAX_TWIRLS) spins.pop();
      wake();
    }, { passive: true });
    document.documentElement.addEventListener('pointerleave', function () { pointer.inside = false; });
    document.addEventListener('visibilitychange', function () { last = 0; wake(); });
    window.addEventListener('resize', resize);
    new MutationObserver(function () {
      rampFrom = Array.prototype.slice.call(ramp, 0, COUNT * 3); rampTo = themeRamp(); fadeStart = performance.now(); wake();
    }).observe(document.documentElement, { attributes: true, attributeFilter: ['data-theme'] });
    canvas.addEventListener('webglcontextlost', function () { dead = true; canvas.remove(); });
    resize();
  }

  /* Start */
  /* Title letter swap */
  (function letterSwap(h) {
    var text = h.textContent, n = 0;
    h.innerHTML = '<span class="bms-sr">' + text + '</span><span class="bms-swap" aria-hidden="true">' +
      text.split(' ').map(function (word) {
        return '<span class="bms-swap-word">' + word.split('').map(function (ch) {
          return '<span class="bms-swap-box" style="--i:' + (n++) + '"><span class="bms-swap-face">' + ch + '</span><span class="bms-swap-face bms-swap-back">' + ch + '</span></span>';
        }).join('') + '</span>';
      }).join(' ') + '</span>';
  })($('title'));
  applyTheme(themePref);
  grainient($('grainient'));
  render();
  poll();
  setInterval(function () { var was = $('dash').classList.contains('bms-stale'), now = !LINK.ever || isStale(); if (was !== now || (now && LINK.next)) render(); }, 500);
})();
</script>
</body>
</html>
)rawliteral";

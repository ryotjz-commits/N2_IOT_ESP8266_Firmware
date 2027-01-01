#pragma once
// NOVIA HOME V4.5 — Dashboard Sync R9
// Single-file mobile-first UI adapted to the native ESP32 API.
const char INDEX_HTML[] PROGMEM = R"NOVIA_R9_HTML(
<!DOCTYPE html>
<html lang="id">

<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
  <meta name="theme-color" content="#f2f5f8">
  <meta name="description" content="NOVIA HOME Smart Home Control untuk mengontrol dan memantau perangkat rumah berbasis ESP8266 dan MQTT EMQX TLS.">
  <meta name="application-name" content="NOVIA HOME">

  <!-- PWA / Mobile App -->
  <meta name="mobile-web-app-capable" content="yes">
  <meta name="apple-mobile-web-app-capable" content="yes">
  <meta name="apple-mobile-web-app-status-bar-style" content="black-translucent">
  <meta name="apple-mobile-web-app-title" content="NOVIA HOME">

  <title>NOVIA HOME | Smart Living</title>

  <!-- Theme: Apply before rendering -->
  <script>
    (() => {
      try {
        const theme = localStorage.getItem("novia-home-theme") || "light";
        if (theme === "light" || theme === "dark") {
          document.documentElement.setAttribute("data-theme", theme);
          const themeColor = document.querySelector('meta[name="theme-color"]');
          if (themeColor) {
            themeColor.setAttribute("content", theme === "light" ? "#f2f5f8" : "#070b12");
          }
        }
      } catch (_) {}
    })();
  </script>

  <style>
    /* =========================================================
       01. PREMIUM DESIGN TOKENS (LIGHT & DARK THEME)
    ========================================================= */
    :root {
      color-scheme: light;
      --bg: #f2f5f8;
      --bg-gradient:
        radial-gradient(circle at 12% 4%, rgba(36, 179, 134, 0.08), transparent 36%),
        radial-gradient(circle at 92% 18%, rgba(56, 128, 224, 0.07), transparent 40%),
        linear-gradient(180deg, #f7f9fc 0%, #edf1f6 100%);
      --surface: rgba(255, 255, 255, 0.88);
      --surface-solid: #ffffff;
      --surface-soft: #f1f4f9;
      --surface-elevated: #ffffff;
      --border: rgba(15, 23, 42, 0.07);
      --border-strong: rgba(15, 23, 42, 0.14);
      --inner-highlight: inset 0 1px 0 rgba(255, 255, 255, 0.9);

      --text: #0f172a;
      --muted: #5b677a;
      --subtle: #8b96a8;

      --accent: #1ea87a;
      --accent-strong: #158f67;
      --accent-dark: #0e6f4f;
      --accent-soft: rgba(30, 168, 122, 0.12);
      --accent-glow: rgba(30, 168, 122, 0.24);

      --warning: #d99326;
      --warning-soft: rgba(217, 147, 38, 0.13);
      --danger: #dc4c5e;
      --danger-soft: rgba(220, 76, 94, 0.12);
      --success: #1ea87a;
      --success-soft: rgba(30, 168, 122, 0.13);

      --shadow-xs: 0 2px 6px rgba(15, 23, 42, 0.03);
      --shadow-sm: 0 4px 14px rgba(15, 23, 42, 0.045);
      --shadow-md: 0 12px 32px rgba(15, 23, 42, 0.065), 0 2px 6px rgba(15, 23, 42, 0.03);
      --shadow-lg: 0 20px 44px rgba(12, 22, 38, 0.16);

      --radius-sm: 12px;
      --radius-md: 18px;
      --radius-lg: 24px;
      --ease: 240ms cubic-bezier(0.22, 1, 0.36, 1);
      --spring: 360ms cubic-bezier(0.34, 1.56, 0.64, 1);
    }

    html[data-theme="dark"] {
      color-scheme: dark;
      --bg: #070b12;
      --bg-gradient:
        radial-gradient(ellipse at 85% 2%, rgba(56, 204, 152, 0.13), transparent 42%),
        radial-gradient(ellipse at 8% 35%, rgba(68, 118, 208, 0.11), transparent 45%),
        linear-gradient(170deg, #070b12 0%, #0d1522 52%, #080d16 100%);
      --surface: rgba(19, 28, 42, 0.78);
      --surface-solid: #131c2a;
      --surface-soft: rgba(27, 39, 58, 0.85);
      --surface-elevated: #192436;
      --border: rgba(168, 194, 228, 0.1);
      --border-strong: rgba(168, 194, 228, 0.2);
      --inner-highlight: inset 0 1px 0 rgba(255, 255, 255, 0.06);

      --text: #f1f6fd;
      --muted: #98a7bd;
      --subtle: #6b7a90;

      --accent: #3ed19e;
      --accent-strong: #5ce0b2;
      --accent-dark: #1d966d;
      --accent-soft: rgba(62, 209, 158, 0.15);
      --accent-glow: rgba(62, 209, 158, 0.26);

      --warning: #ebb964;
      --warning-soft: rgba(235, 185, 100, 0.15);
      --danger: #f07b88;
      --danger-soft: rgba(240, 123, 136, 0.15);
      --success: #4cd9a6;
      --success-soft: rgba(76, 217, 166, 0.15);

      --shadow-xs: 0 2px 8px rgba(0, 0, 0, 0.24);
      --shadow-sm: 0 6px 18px rgba(0, 0, 0, 0.28);
      --shadow-md: 0 14px 36px rgba(0, 0, 0, 0.36), 0 2px 8px rgba(0, 0, 0, 0.2);
      --shadow-lg: 0 22px 48px rgba(0, 0, 0, 0.52);
    }

    /* =========================================================
       02. RESET & BASE LAYOUT
    ========================================================= */
    *, *::before, *::after {
      box-sizing: border-box;
    }

    html {
      min-height: 100%;
      background: var(--bg);
      color: var(--text);
      scroll-behavior: smooth;
    }

    body {
      min-height: 100vh;
      margin: 0;
      padding-bottom: calc(106px + env(safe-area-inset-bottom, 0px));
      background: var(--bg-gradient);
      background-attachment: fixed;
      color: var(--text);
      font-family: "Plus Jakarta Sans", Inter, ui-sans-serif, system-ui, -apple-system, "Segoe UI", sans-serif;
      letter-spacing: -0.018em;
      -webkit-font-smoothing: antialiased;
      -moz-osx-font-smoothing: grayscale;
    }

    button, select, input {
      font: inherit;
      -webkit-tap-highlight-color: transparent;
    }

    button:disabled {
      cursor: not-allowed;
      opacity: 0.52;
    }

    button:focus-visible,
    select:focus-visible,
    input:focus-visible,
    summary:focus-visible {
      outline: 2px solid var(--accent);
      outline-offset: 2px;
    }

    .app-shell {
      width: min(100% - 28px, 760px);
      margin-inline: auto;
    }

    /* =========================================================
       03. STICKY GLASS TOPBAR HEADER
    ========================================================= */
    .topbar {
      position: sticky;
      top: 0;
      z-index: 900;
      min-height: 66px;
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 10px;
      margin-inline: -14px;
      padding: 8px 14px;
      background: color-mix(in srgb, var(--bg) 78%, transparent);
      backdrop-filter: blur(18px);
      -webkit-backdrop-filter: blur(18px);
      border-bottom: 1px solid transparent;
      transition: border-color var(--ease), background var(--ease);
    }

    .topbar.is-scrolled {
      border-bottom-color: var(--border);
    }

    .brand {
      min-width: 0;
      display: flex;
      align-items: center;
      gap: 11px;
      color: var(--text);
      text-decoration: none;
    }

    .brand-mark {
      position: relative;
      flex: 0 0 40px;
      width: 40px;
      height: 40px;
      display: grid;
      place-items: center;
      border-radius: 14px;
      color: #fff;
      background: linear-gradient(145deg, var(--accent-strong), var(--accent-dark));
      box-shadow: 0 6px 16px var(--accent-glow), inset 0 1px 1px rgba(255, 255, 255, 0.35);
      font-weight: 800;
      font-size: 16px;
    }

    .brand strong,
    .brand small {
      display: block;
    }

    .brand strong {
      font-size: 13px;
      font-weight: 800;
      letter-spacing: 0.04em;
    }

    .brand small {
      margin-top: 2px;
      color: var(--muted);
      font-size: 8.5px;
      font-weight: 750;
      letter-spacing: 0.14em;
    }

    .topbar-actions {
      display: flex;
      align-items: center;
      gap: 8px;
      min-width: 0;
    }

    /* API STATUS PILL */
    .demo-pill {
      min-height: 36px;
      display: inline-flex;
      align-items: center;
      gap: 7px;
      padding: 6px 12px;
      border: 1px solid var(--border);
      border-radius: 999px;
      background: var(--surface);
      backdrop-filter: blur(12px);
      -webkit-backdrop-filter: blur(12px);
      box-shadow: var(--shadow-xs), var(--inner-highlight);
      color: var(--muted);
      font-size: 9.5px;
      font-weight: 800;
      letter-spacing: 0.04em;
      white-space: nowrap;
      overflow: hidden;
      text-overflow: ellipsis;
    }

    .pulse {
      flex: 0 0 7px;
      width: 7px;
      height: 7px;
      border-radius: 50%;
      background: var(--warning);
    }

    .demo-pill.is-online {
      color: var(--success);
      border-color: color-mix(in srgb, var(--success) 30%, var(--border));
    }

    .demo-pill.is-online .pulse {
      background: var(--success);
      box-shadow: 0 0 0 4px var(--success-soft);
      animation: pulseGlow 2.4s infinite;
    }

    .demo-pill.is-offline {
      color: var(--danger);
      border-color: color-mix(in srgb, var(--danger) 30%, var(--border));
    }

    .demo-pill.is-offline .pulse {
      background: var(--danger);
      box-shadow: 0 0 0 4px var(--danger-soft);
    }

    @keyframes pulseGlow {
      0%, 100% { box-shadow: 0 0 0 3px var(--success-soft); }
      50% { box-shadow: 0 0 0 6px transparent; }
    }

    /* THEME SWITCHER */
    .theme-toggle {
      min-height: 36px;
      display: inline-flex;
      align-items: center;
      justify-content: center;
      gap: 5px;
      padding: 6px 12px;
      border: 1px solid var(--border);
      border-radius: 999px;
      background: var(--surface);
      backdrop-filter: blur(12px);
      -webkit-backdrop-filter: blur(12px);
      box-shadow: var(--shadow-xs), var(--inner-highlight);
      color: var(--text);
      font-size: 9.5px;
      font-weight: 800;
      letter-spacing: 0.04em;
      cursor: pointer;
      transition: transform var(--ease), border-color var(--ease);
    }

    .theme-toggle:hover {
      border-color: var(--border-strong);
    }

    .theme-toggle:active {
      transform: scale(0.95);
    }

    .theme-toggle-icon {
      color: var(--accent);
      font-size: 13px;
      line-height: 1;
    }

    /* =========================================================
       04. CINEMATIC HERO BANNER
    ========================================================= */
    .welcome {
      position: relative;
      display: flex;
      align-items: flex-end;
      min-height: 248px;
      margin: 6px 0 24px;
      padding: 24px;
      overflow: hidden;
      border-radius: 28px;
      border: 1px solid rgba(255, 255, 255, 0.26);
      box-shadow: var(--shadow-lg);
      background:
        linear-gradient(105deg, rgba(11, 24, 34, 0.72) 0%, rgba(14, 30, 42, 0.34) 56%, rgba(16, 33, 42, 0.08) 100%),
        url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='1600' height='900' viewBox='0 0 1600 900' fill='none'%3E%3Cdefs%3E%3ClinearGradient id='sky' x1='800' y1='0' x2='800' y2='900' gradientUnits='userSpaceOnUse'%3E%3Cstop stop-color='%2388BBD8'/%3E%3Cstop offset='.55' stop-color='%23D2E6F0'/%3E%3Cstop offset='1' stop-color='%23F5DFBE'/%3E%3C/linearGradient%3E%3ClinearGradient id='glass' x1='0' y1='0' x2='1' y2='1'%3E%3Cstop stop-color='%23C7E6EB' stop-opacity='.85'/%3E%3Cstop offset='1' stop-color='%235B8292' stop-opacity='.95'/%3E%3C/linearGradient%3E%3ClinearGradient id='wall' x1='580' y1='280' x2='1080' y2='720' gradientUnits='userSpaceOnUse'%3E%3Cstop stop-color='%23FFFBF2'/%3E%3Cstop offset='1' stop-color='%23DDD5C7'/%3E%3C/linearGradient%3E%3ClinearGradient id='wood' x1='0' y1='0' x2='1' y2='1'%3E%3Cstop stop-color='%239C7555'/%3E%3Cstop offset='1' stop-color='%234D4036'/%3E%3C/linearGradient%3E%3ClinearGradient id='lawn' x1='800' y1='600' x2='800' y2='900' gradientUnits='userSpaceOnUse'%3E%3Cstop stop-color='%23639168'/%3E%3Cstop offset='1' stop-color='%23365E4B'/%3E%3C/linearGradient%3E%3C/defs%3E%3Cpath fill='url(%23sky)' d='M0 0h1600v900H0z'/%3E%3Ccircle cx='1260' cy='170' r='58' fill='%23FFF4D2' fill-opacity='.82'/%3E%3Cpath d='M0 515 180 420l150 74 190-150 190 145 160-105 190 130 170-150 170 120 200-95v310H0z' fill='%237897A2' fill-opacity='.5'/%3E%3Cpath d='M0 600 230 500l190 90 190-120 210 120 180-90 210 105 210-125 180 90v330H0z' fill='%235D8278' fill-opacity='.72'/%3E%3Cpath d='M0 690c220-42 370-18 560 24 220 48 430 35 620-5 170-36 290-31 420-2v193H0z' fill='url(%23lawn)'/%3E%3Cpath d='M440 420 785 230l395 190v300H440z' fill='url(%23wall)'/%3E%3Cpath d='M390 430 785 205l435 225-26 40-409-211-370 211z' fill='%23435E69'/%3E%3Cpath d='M785 265 1135 445v275H785z' fill='%23EFE7D8'/%3E%3Cpath d='M500 465h230v255H500z' fill='%234D6B77'/%3E%3Cpath d='M514 479h202v227H514z' fill='url(%23glass)'/%3E%3Cpath d='M614 479v227M514 590h202' stroke='%23E3DFD3' stroke-width='7'/%3E%3Cpath d='M524 493h82v87h-82z' fill='%23F9DDA4' fill-opacity='.65'/%3E%3Cpath d='M820 475h260v245H820z' fill='%234D6B77'/%3E%3Cpath d='M837 492h226v211H837z' fill='url(%23glass)'/%3E%3Cpath d='M950 492v211M837 596h226' stroke='%23E3DFD3' stroke-width='7'/%3E%3Cpath d='M849 505h88v78h-88zM963 505h88v78h-88z' fill='%23F9DDA4' fill-opacity='.48'/%3E%3Cpath d='M738 540h90v180h-90z' fill='url(%23wood)'/%3E%3Cpath d='M445 720h705l68 38H390z' fill='%23C9BEB0'/%3E%3Cpath d='M390 758h828l48 28H350z' fill='%23999184'/%3E%3Cg fill='%236B886C'%3E%3Ccircle cx='170' cy='770' r='36'/%3E%3Ccircle cx='220' cy='790' r='44'/%3E%3Ccircle cx='1350' cy='790' r='48'/%3E%3Ccircle cx='1420' cy='765' r='36'/%3E%3C/g%3E%3C/svg%3E") center 54% / cover no-repeat;
    }

    html[data-theme="dark"] .welcome {
      border-color: rgba(168, 194, 228, 0.14);
      background:
        linear-gradient(105deg, rgba(5, 11, 20, 0.88) 0%, rgba(7, 15, 26, 0.5) 58%, rgba(8, 16, 28, 0.18) 100%),
        url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='1600' height='900' viewBox='0 0 1600 900' fill='none'%3E%3Cdefs%3E%3ClinearGradient id='sky' x1='800' y1='0' x2='800' y2='900' gradientUnits='userSpaceOnUse'%3E%3Cstop stop-color='%23112636'/%3E%3Cstop offset='.55' stop-color='%232B485A'/%3E%3Cstop offset='1' stop-color='%238C6B4E'/%3E%3C/linearGradient%3E%3ClinearGradient id='glass' x1='0' y1='0' x2='1' y2='1'%3E%3Cstop stop-color='%237AA3AB' stop-opacity='.82'/%3E%3Cstop offset='1' stop-color='%231E3642' stop-opacity='.95'/%3E%3C/linearGradient%3E%3ClinearGradient id='wall' x1='580' y1='280' x2='1080' y2='720' gradientUnits='userSpaceOnUse'%3E%3Cstop stop-color='%23DDD5C5'/%3E%3Cstop offset='1' stop-color='%23A39B8D'/%3E%3C/linearGradient%3E%3ClinearGradient id='lawn' x1='800' y1='600' x2='800' y2='900' gradientUnits='userSpaceOnUse'%3E%3Cstop stop-color='%23334D43'/%3E%3Cstop offset='1' stop-color='%23132824'/%3E%3C/linearGradient%3E%3C/defs%3E%3Cpath fill='url(%23sky)' d='M0 0h1600v900H0z'/%3E%3Ccircle cx='1260' cy='170' r='54' fill='%23F4DDB6' fill-opacity='.65'/%3E%3Cpath d='M0 600 230 500l190 90 190-120 210 120 180-90 210 105 210-125 180 90v330H0z' fill='%231B3235' fill-opacity='.78'/%3E%3Cpath d='M0 690c220-42 370-18 560 24 220 48 430 35 620-5 170-36 290-31 420-2v193H0z' fill='url(%23lawn)'/%3E%3Cpath d='M440 420 785 230l395 190v300H440z' fill='url(%23wall)'/%3E%3Cpath d='M390 430 785 205l435 225-26 40-409-211-370 211z' fill='%231E333C'/%3E%3Cpath d='M500 465h230v255H500z' fill='%231E333C'/%3E%3Cpath d='M514 479h202v227H514z' fill='url(%23glass)'/%3E%3Cpath d='M524 493h82v87h-82zM624 493h82v87h-82z' fill='%23F4C987' fill-opacity='.65'/%3E%3Cpath d='M820 475h260v245H820z' fill='%231E333C'/%3E%3Cpath d='M837 492h226v211H837z' fill='url(%23glass)'/%3E%3Cpath d='M849 505h88v78h-88zM963 505h88v78h-88z' fill='%23F4C987' fill-opacity='.52'/%3E%3C/svg%3E") center 54% / cover no-repeat;
    }

    .welcome-text {
      position: relative;
      z-index: 2;
      max-width: 78%;
    }

    .welcome .eyebrow {
      margin: 0 0 6px;
      color: #8cf2cc;
      font-size: 9.5px;
      font-weight: 800;
      letter-spacing: 0.18em;
    }

    .welcome h1 {
      margin: 0;
      color: #ffffff;
      font-size: clamp(34px, 8.8vw, 46px);
      font-weight: 800;
      line-height: 1.02;
      letter-spacing: -0.045em;
      text-shadow: 0 4px 18px rgba(0, 0, 0, 0.32);
    }

    .welcome-copy {
      margin: 8px 0 0;
      color: rgba(255, 255, 255, 0.9);
      font-size: 13px;
      font-weight: 500;
      line-height: 1.45;
      text-shadow: 0 2px 10px rgba(0, 0, 0, 0.25);
    }

    /* LOCATION PILL & HERO CHIP */
    .hero-location {
      position: absolute;
      top: 16px;
      left: 16px;
      z-index: 3;
      display: inline-flex;
      align-items: center;
      gap: 6px;
      max-width: calc(100% - 140px);
      padding: 6px 12px;
      border: 1px solid rgba(255, 255, 255, 0.24);
      border-radius: 999px;
      background: rgba(11, 22, 32, 0.52);
      backdrop-filter: blur(12px);
      -webkit-backdrop-filter: blur(12px);
      color: #ffffff;
      font-size: 10px;
      font-weight: 650;
      white-space: nowrap;
      overflow: hidden;
      text-overflow: ellipsis;
    }

    .hero-location .location-pin {
      color: #67e6bc;
      font-size: 12px;
      flex: 0 0 auto;
    }

    .hero-chip {
      position: absolute;
      top: 16px;
      right: 16px;
      z-index: 3;
      display: flex;
      align-items: center;
      gap: 9px;
      padding: 8px 12px;
      border: 1px solid rgba(255, 255, 255, 0.42);
      border-radius: 16px;
      background: rgba(255, 255, 255, 0.88);
      backdrop-filter: blur(12px);
      -webkit-backdrop-filter: blur(12px);
      box-shadow: var(--shadow-sm);
    }

    html[data-theme="dark"] .hero-chip {
      background: rgba(16, 25, 38, 0.84);
      border-color: rgba(168, 194, 228, 0.2);
    }

    .chip-icon {
      width: 28px;
      height: 28px;
      display: grid;
      place-items: center;
      border-radius: 9px;
      background: var(--accent-soft);
      color: var(--accent);
      font-size: 16px;
      line-height: 1;
    }

    .hero-chip b,
    .hero-chip small {
      display: block;
    }

    .hero-chip b {
      color: var(--text);
      font-size: 11px;
      font-weight: 800;
      letter-spacing: 0.02em;
    }

    .hero-chip small {
      margin-top: 1px;
      color: var(--muted);
      font-size: 7.5px;
      font-weight: 750;
      letter-spacing: 0.09em;
    }

    /* =========================================================
       05. FLOATING DOCK NAVIGATION
    ========================================================= */
    .main-tabs {
      position: fixed;
      left: 50%;
      bottom: calc(12px + env(safe-area-inset-bottom, 0px));
      z-index: 1000;
      width: min(520px, calc(100% - 26px));
      display: grid;
      grid-template-columns: repeat(4, minmax(0, 1fr));
      gap: 5px;
      padding: 6px;
      transform: translateX(-50%);
      border: 1px solid var(--border);
      border-radius: 24px;
      background: color-mix(in srgb, var(--surface-solid) 86%, transparent);
      box-shadow: 0 14px 36px rgba(10, 18, 30, 0.18), var(--inner-highlight);
      backdrop-filter: blur(20px);
      -webkit-backdrop-filter: blur(20px);
    }

    .main-tab {
      position: relative;
      min-width: 0;
      min-height: 56px;
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: center;
      gap: 4px;
      padding: 6px 2px;
      border: 1px solid transparent;
      border-radius: 18px;
      color: var(--muted);
      background: transparent;
      font-size: clamp(9.5px, 2.5vw, 11px);
      font-weight: 750;
      white-space: nowrap;
      cursor: pointer;
      transition: background var(--ease), color var(--ease), transform var(--ease), border-color var(--ease);
    }

    .main-tab:active {
      transform: scale(0.95);
    }

    .main-tab svg {
      width: 21px;
      height: 21px;
      stroke: currentColor;
      fill: none;
      stroke-width: 2;
      stroke-linecap: round;
      stroke-linejoin: round;
      transition: transform var(--spring);
    }

    .main-tab.is-active {
      color: var(--accent-strong);
      background: var(--accent-soft);
      border-color: color-mix(in srgb, var(--accent) 24%, transparent);
    }

    .main-tab.is-active svg {
      transform: translateY(-1px) scale(1.06);
    }

    .tab-panel {
      min-width: 0;
      animation: tabFade 0.24s cubic-bezier(0.22, 1, 0.36, 1);
    }

    .tab-panel[hidden] {
      display: none;
    }

    @keyframes tabFade {
      from { opacity: 0.4; transform: translateY(6px); }
      to { opacity: 1; transform: translateY(0); }
    }

    /* =========================================================
       06. SECTION HEADINGS & QUICK SCENE BAR
    ========================================================= */
    .section-block {
      min-width: 0;
      margin: 22px 0 26px;
    }

    .section-heading {
      display: flex;
      align-items: flex-end;
      justify-content: space-between;
      gap: 10px;
      margin-bottom: 15px;
    }

    .eyebrow {
      margin: 0 0 4px;
      color: var(--accent);
      font-size: 9.5px;
      font-weight: 800;
      letter-spacing: 0.16em;
    }

    .section-heading h2 {
      margin: 0;
      color: var(--text);
      font-size: clamp(22px, 5.5vw, 27px);
      font-weight: 800;
      line-height: 1.12;
      letter-spacing: -0.04em;
    }

    .count-label {
      padding: 6px 12px;
      border-radius: 999px;
      background: var(--surface);
      backdrop-filter: blur(10px);
      -webkit-backdrop-filter: blur(10px);
      border: 1px solid var(--border);
      box-shadow: var(--shadow-xs), var(--inner-highlight);
      color: var(--muted);
      font-size: 9.5px;
      font-weight: 800;
      letter-spacing: 0.06em;
      white-space: nowrap;
      transition: color var(--ease), border-color var(--ease), background var(--ease);
    }

    .count-label.has-active {
      color: var(--accent-strong);
      background: var(--accent-soft);
      border-color: color-mix(in srgb, var(--accent) 26%, transparent);
    }

    /* QUICK SCENE CHIPS */
    .quick-scenes {
      display: flex;
      gap: 9px;
      margin-bottom: 16px;
      overflow-x: auto;
      padding-bottom: 2px;
      scrollbar-width: none;
    }

    .quick-scenes::-webkit-scrollbar {
      display: none;
    }

    .scene-chip {
      flex: 0 0 auto;
      display: inline-flex;
      align-items: center;
      gap: 7px;
      min-height: 38px;
      padding: 8px 14px;
      border: 1px solid var(--border);
      border-radius: 999px;
      background: var(--surface);
      backdrop-filter: blur(10px);
      -webkit-backdrop-filter: blur(10px);
      box-shadow: var(--shadow-xs), var(--inner-highlight);
      color: var(--text);
      font-size: 11.5px;
      font-weight: 700;
      cursor: pointer;
      transition: transform var(--ease), border-color var(--ease), background var(--ease), box-shadow var(--ease);
    }

    .scene-chip:hover {
      border-color: var(--accent);
      box-shadow: var(--shadow-sm);
    }

    .scene-chip:active {
      transform: scale(0.95);
    }

    .scene-chip .dot {
      width: 7px;
      height: 7px;
      border-radius: 50%;
      background: var(--accent);
      box-shadow: 0 0 8px var(--accent-glow);
    }

    .scene-chip.off .dot {
      background: var(--muted);
      box-shadow: none;
    }

    /* =========================================================
       07. PREMIUM DEVICE CARDS & TACTILE SWITCH
    ========================================================= */
    .device-grid {
      display: grid;
      grid-template-columns: repeat(2, minmax(0, 1fr));
      gap: 14px;
    }

    .device-card {
      position: relative;
      min-width: 0;
      min-height: 192px;
      display: flex;
      flex-direction: column;
      padding: 18px;
      border: 1px solid var(--border);
      border-radius: var(--radius-lg);
      background: var(--surface);
      backdrop-filter: blur(14px);
      -webkit-backdrop-filter: blur(14px);
      box-shadow: var(--shadow-md), var(--inner-highlight);
      overflow: hidden;
      transition: transform var(--ease), border-color var(--ease), box-shadow var(--ease), background var(--ease);
    }

    .device-card::before {
      content: "";
      position: absolute;
      inset: 0;
      background: radial-gradient(circle at 20% 15%, var(--card-glow, var(--accent-soft)), transparent 65%);
      opacity: 0;
      transition: opacity var(--ease);
      pointer-events: none;
    }

    .device-card.is-on::before {
      opacity: 1;
    }

    .device-card:nth-child(1) { --card-glow: rgba(235, 178, 52, 0.16); }
    .device-card:nth-child(2) { --card-glow: rgba(78, 134, 224, 0.16); }
    .device-card:nth-child(3) { --card-glow: rgba(142, 102, 230, 0.16); }
    .device-card:nth-child(4) { --card-glow: rgba(34, 178, 174, 0.16); }

    .device-card.is-on {
      border-color: color-mix(in srgb, var(--accent) 44%, var(--border));
      box-shadow: 0 14px 34px color-mix(in srgb, var(--accent) 14%, rgba(0, 0, 0, 0.08)), var(--inner-highlight);
    }

    .device-card-head {
      position: relative;
      z-index: 1;
      display: flex;
      align-items: flex-start;
      justify-content: space-between;
      margin-bottom: 18px;
    }

    .device-icon {
      width: 62px;
      height: 62px;
      display: grid;
      place-items: center;
      border-radius: 19px;
      background: #fff2cf;
      color: #c28e23;
      box-shadow: inset 0 1px 1px rgba(255, 255, 255, 0.65);
      transition: transform var(--spring), box-shadow var(--ease);
    }

    .device-card.is-on .device-icon {
      transform: scale(1.05);
      box-shadow: 0 8px 22px rgba(212, 165, 58, 0.28), inset 0 1px 1px rgba(255, 255, 255, 0.75);
    }

    .device-icon svg {
      width: 33px;
      height: 33px;
      fill: none;
      stroke: currentColor;
      stroke-width: 2.1;
      stroke-linecap: round;
      stroke-linejoin: round;
    }

    .device-card:nth-child(2) .device-icon { background: #dfecff; color: #4472bc; }
    .device-card:nth-child(2).is-on .device-icon { box-shadow: 0 8px 22px rgba(78, 120, 184, 0.28); }

    .device-card:nth-child(3) .device-icon { background: #ebe1ff; color: #785bc4; }
    .device-card:nth-child(3).is-on .device-icon { box-shadow: 0 8px 22px rgba(126, 99, 191, 0.28); }

    .device-card:nth-child(4) .device-icon { background: #d6f5f3; color: #1e9694; }
    .device-card:nth-child(4).is-on .device-icon { box-shadow: 0 8px 22px rgba(36, 153, 151, 0.28); }

    html[data-theme="dark"] .device-card:nth-child(1) .device-icon { background: rgba(242, 203, 110, 0.16); color: #f5cf76; box-shadow: none; }
    html[data-theme="dark"] .device-card:nth-child(2) .device-icon { background: rgba(150, 185, 255, 0.16); color: #9bc0ff; box-shadow: none; }
    html[data-theme="dark"] .device-card:nth-child(3) .device-icon { background: rgba(193, 170, 255, 0.16); color: #c7b2ff; box-shadow: none; }
    html[data-theme="dark"] .device-card:nth-child(4) .device-icon { background: rgba(114, 212, 208, 0.16); color: #7ae0dc; box-shadow: none; }

    .device-card h3 {
      position: relative;
      z-index: 1;
      margin: auto 0 7px;
      padding-right: 48px;
      color: var(--text);
      font-size: clamp(15.5px, 4vw, 18px);
      font-weight: 750;
      line-height: 1.22;
      letter-spacing: -0.03em;
    }

    .pin-meta {
      position: relative;
      z-index: 1;
      display: flex;
      flex-wrap: wrap;
      gap: 5px;
      padding-right: 48px;
    }

    .pin-tag {
      padding: 3px 7px;
      border-radius: 7px;
      border: 1px solid var(--border);
      background: var(--surface-soft);
      color: var(--muted);
      font-size: 8.5px;
      font-weight: 750;
      letter-spacing: 0.04em;
    }

    /* TACTILE TOGGLE SWITCH */
    .toggle-button {
      position: absolute;
      top: 18px;
      right: 18px;
      z-index: 2;
      width: 54px;
      height: 31px;
      padding: 0;
      border: 0;
      border-radius: 999px;
      background: #cbd2dc;
      box-shadow: inset 0 2px 4px rgba(15, 23, 42, 0.16);
      cursor: pointer;
      transition: background-color 0.25s ease, box-shadow 0.25s ease;
    }

    html[data-theme="dark"] .toggle-button {
      background: #2f3b4e;
      box-shadow: inset 0 2px 5px rgba(0, 0, 0, 0.35);
    }

    .toggle-knob {
      position: absolute;
      top: 3px;
      left: 3px;
      width: 25px;
      height: 25px;
      border-radius: 50%;
      background: #ffffff;
      box-shadow: 0 2px 6px rgba(15, 23, 42, 0.26);
      transition: transform var(--spring);
    }

    .toggle-label {
      position: absolute;
      width: 1px;
      height: 1px;
      overflow: hidden;
      clip: rect(0, 0, 0, 0);
    }

    .device-card.is-on .toggle-button {
      background: linear-gradient(135deg, var(--accent), var(--accent-strong));
      box-shadow: 0 4px 12px var(--accent-glow), inset 0 1px 1px rgba(255, 255, 255, 0.25);
    }

    .device-card.is-on .toggle-knob {
      transform: translateX(23px);
    }

    /* BOTTOM-RIGHT STATE BADGE */
    .state-badge {
      position: absolute;
      top: 32px;
      right: 18px;
      z-index: 1;
      display: inline-flex;
      align-items: center;
      justify-content: center;
      min-width: 40px;
      height: 23px;
      padding: 0 8px;
      border: 0.5px solid var(--border);
      border-radius: 999px;
      background: var(--surface-soft);
      color: var(--muted);
      font-size: 9.5px;
      font-weight: 800;
      letter-spacing: 0.05em;
      transition: background var(--ease), color var(--ease), border-color var(--ease);
    }

    .device-card.is-on .state-badge {
      background: var(--success-soft);
      border-color: color-mix(in srgb, var(--success) 28%, transparent);
      color: var(--success);
    }

    .demo-note {
      margin: 15px 4px 0;
      color: var(--muted);
      font-size: 11.5px;
      line-height: 1.5;
    }

    /* =========================================================
       08. LOCAL CONNECTION SELECTOR (PERANGKAT TAB)
    ========================================================= */
    .connection-mode {
      padding: 20px;
      border: 1px solid var(--border);
      border-radius: var(--radius-lg);
      background: var(--surface);
      backdrop-filter: blur(14px);
      -webkit-backdrop-filter: blur(14px);
      box-shadow: var(--shadow-md), var(--inner-highlight);
    }

    .connection-mode-heading h2 {
      margin: 0 0 6px;
      font-size: 21px;
      font-weight: 800;
      letter-spacing: -0.03em;
    }

    .connection-mode-heading p:not(.eyebrow) {
      margin: 0;
      color: var(--muted);
      font-size: 12.5px;
      line-height: 1.55;
    }

    .connection-mode-actions {
      display: grid;
      grid-template-columns: repeat(2, minmax(0, 1fr));
      gap: 13px;
      margin-top: 18px;
    }

    .connection-mode-card {
      display: flex;
      flex-direction: column;
      align-items: center;
      justify-content: space-between;
      gap: 9px;
      min-width: 0;
      padding: 20px 14px;
      border: 1px solid var(--border);
      border-radius: 20px;
      background: var(--surface-soft);
      color: var(--text);
      text-align: center;
      cursor: pointer;
      transition: transform var(--ease), border-color var(--ease), box-shadow var(--ease);
    }

    #openApMode:hover {
      border-color: var(--accent);
      box-shadow: var(--shadow-sm);
    }

    #openApMode:active {
      transform: scale(0.97);
    }

    .connection-mode-icon {
      width: 48px;
      height: 48px;
      display: grid;
      place-items: center;
      border-radius: 15px;
      background: var(--accent-soft);
      color: var(--accent);
      font-size: 24px;
    }

    .connection-mode-card strong {
      font-size: 13.5px;
      font-weight: 800;
      letter-spacing: 0.04em;
    }

    .connection-mode-card span:not(.connection-mode-icon) {
      color: var(--muted);
      font-size: 11.5px;
      line-height: 1.4;
    }

    .connection-mode-card small {
      padding: 4px 10px;
      border-radius: 999px;
      background: var(--accent-soft);
      color: var(--accent-strong);
      font-size: 11px;
      font-weight: 750;
    }

    .router-card {
      cursor: default;
    }

    .router-card label {
      align-self: stretch;
      text-align: left;
      color: var(--muted);
      font-size: 10.5px;
      font-weight: 700;
    }

    .router-card input {
      width: 100%;
      min-height: 42px;
      padding: 8px 10px;
      border: 1px solid var(--border-strong);
      border-radius: 11px;
      background: var(--surface-solid);
      color: var(--text);
      font-size: 12.5px;
      text-align: center;
    }

    .connection-open-router {
      width: 100%;
      min-height: 42px;
      border: 0;
      border-radius: 11px;
      background: linear-gradient(135deg, var(--accent), var(--accent-dark));
      color: #fff;
      font-size: 10.5px;
      font-weight: 800;
      letter-spacing: 0.05em;
      cursor: pointer;
      box-shadow: 0 5px 14px var(--accent-glow);
    }

    .connection-mode-note {
      margin: 15px 0 0;
      color: var(--muted);
      font-size: 11.5px;
      line-height: 1.55;
    }

    /* =========================================================
       09. AUTOMATION (TIMER & JADWAL TAB)
    ========================================================= */
    .automation-card {
      margin-bottom: 15px;
      padding: 20px;
      border: 1px solid var(--border);
      border-radius: var(--radius-lg);
      background: var(--surface);
      backdrop-filter: blur(14px);
      -webkit-backdrop-filter: blur(14px);
      box-shadow: var(--shadow-md), var(--inner-highlight);
    }

    .automation-heading {
      display: flex;
      align-items: center;
      gap: 13px;
      margin-bottom: 15px;
    }

    .automation-icon {
      flex: 0 0 44px;
      width: 44px;
      height: 44px;
      display: grid;
      place-items: center;
      border-radius: 14px;
      background: var(--accent-soft);
      color: var(--accent);
      font-size: 20px;
    }

    .automation-heading h3 {
      margin: 0 0 3px;
      font-size: 15.5px;
      font-weight: 750;
    }

    .automation-heading p {
      margin: 0;
      color: var(--muted);
      font-size: 11.5px;
    }

    .automation-card > label,
    .schedule-time-grid label {
      display: block;
      margin: 13px 0 6px;
      color: var(--muted);
      font-size: 11px;
      font-weight: 700;
    }

    .automation-card select,
    .automation-card input[type="time"] {
      width: 100%;
      min-height: 45px;
      padding: 10px 13px;
      border: 1px solid var(--border-strong);
      border-radius: var(--radius-sm);
      background: var(--surface-soft);
      color: var(--text);
      font-size: 13.5px;
    }

    /* TIMER PRESET PILLS */
    .timer-presets {
      display: flex;
      flex-wrap: wrap;
      gap: 7px;
      margin-top: 10px;
    }

    .preset-pill {
      padding: 7px 13px;
      border: 1px solid var(--border);
      border-radius: 999px;
      background: var(--surface-soft);
      color: var(--text);
      font-size: 11.5px;
      font-weight: 700;
      cursor: pointer;
      transition: all var(--ease);
    }

    .preset-pill:hover,
    .preset-pill.is-selected {
      border-color: var(--accent);
      background: var(--accent-soft);
      color: var(--accent-strong);
    }

    .automation-button {
      width: 100%;
      min-height: 46px;
      margin-top: 14px;
      padding: 11px 14px;
      border: 0;
      border-radius: 13px;
      background: linear-gradient(135deg, var(--accent), var(--accent-dark));
      color: #fff;
      font-size: 11.5px;
      font-weight: 800;
      letter-spacing: 0.05em;
      cursor: pointer;
      box-shadow: 0 6px 16px var(--accent-glow);
      transition: transform var(--ease);
    }

    .automation-button:active {
      transform: scale(0.98);
    }

    .automation-button.secondary {
      background: var(--surface-soft);
      color: var(--text);
      border: 1px solid var(--border);
      box-shadow: none;
    }

    .automation-status {
      min-height: 18px;
      margin: 11px 0 0;
      color: var(--muted);
      font-size: 11.5px;
    }

    .automation-status.success { color: var(--success); font-weight: 650; }
    .automation-status.error { color: var(--danger); font-weight: 650; }

    /* COUNTDOWN BOX */
    .timer-countdown {
      margin-top: 16px;
      padding: 18px;
      border: 1px solid var(--border);
      border-radius: 18px;
      background: var(--surface-soft);
    }

    .timer-countdown[hidden] { display: none; }

    .timer-countdown-header,
    .timer-countdown-footer {
      display: flex;
      justify-content: space-between;
      align-items: center;
      font-size: 11px;
      font-weight: 750;
      color: var(--muted);
    }

    #timerCountdownBadge { color: var(--success); }

    .timer-countdown-value {
      margin: 12px 0;
      text-align: center;
      font-size: clamp(40px, 11vw, 56px);
      font-weight: 800;
      font-variant-numeric: tabular-nums;
      letter-spacing: 0.04em;
      color: var(--accent-strong);
    }

    .timer-progress-track {
      height: 8px;
      overflow: hidden;
      border-radius: 999px;
      background: var(--border);
    }

    .timer-progress-bar {
      width: 100%;
      height: 100%;
      background: linear-gradient(90deg, var(--accent), var(--accent-strong));
      transition: width 0.6s linear;
    }

    .timer-countdown-footer { margin-top: 11px; }

    .schedule-time-grid {
      display: grid;
      grid-template-columns: repeat(2, minmax(0, 1fr));
      gap: 11px;
    }

    .schedule-enable {
      display: flex !important;
      align-items: center;
      gap: 9px;
      margin-top: 15px !important;
      color: var(--text) !important;
    }

    .schedule-list {
      display: grid;
      gap: 9px;
    }

    .schedule-empty {
      padding: 13px;
      border: 1px dashed var(--border-strong);
      border-radius: 12px;
      color: var(--muted);
      font-size: 12px;
      text-align: center;
    }

    /* =========================================================
       10. SYSTEM & MONITORING TAB
    ========================================================= */
    .summary-grid,
    .health-grid,
    .health-meta,
    .system-live-grid,
    .cloud-config-meta,
    .wifi-current-card {
      display: grid;
      grid-template-columns: repeat(2, minmax(0, 1fr));
      gap: 11px;
    }

    .summary-card,
    .reliability-panel,
    .reliability-history,
    .system-panel,
    .sys-accordion {
      margin-bottom: 15px;
      padding: 18px;
      border: 1px solid var(--border);
      border-radius: var(--radius-lg);
      background: var(--surface);
      backdrop-filter: blur(14px);
      -webkit-backdrop-filter: blur(14px);
      box-shadow: var(--shadow-md), var(--inner-highlight);
    }

    .summary-card {
      margin-bottom: 0;
      display: flex;
      align-items: center;
      gap: 11px;
    }

    .summary-icon {
      width: 40px;
      height: 40px;
      display: grid;
      place-items: center;
      border-radius: 12px;
      background: var(--accent-soft);
      color: var(--accent);
      font-size: 18px;
      flex: 0 0 auto;
    }

    .summary-card div,
    .health-item > div,
    .health-meta > div,
    .system-live-grid div,
    .cloud-config-meta div,
    .wifi-current-card div {
      min-width: 0;
      display: grid;
      gap: 3px;
    }

    .summary-card small,
    .health-item small,
    .health-meta span,
    .system-live-grid span,
    .cloud-config-meta span,
    .wifi-current-card span {
      color: var(--muted);
      font-size: 9px;
      font-weight: 800;
      letter-spacing: 0.06em;
    }

    .summary-card strong,
    .health-item strong,
    .health-meta strong,
    .system-live-grid strong,
    .cloud-config-meta strong,
    .wifi-current-card strong {
      color: var(--text);
      font-size: 12.5px;
      overflow-wrap: anywhere;
    }

    .summary-note {
      color: var(--muted);
      font-size: 10px;
    }

    .health-item {
      display: flex;
      align-items: center;
      gap: 10px;
      padding: 13px;
      border: 1px solid var(--border);
      border-radius: 14px;
      background: var(--surface-soft);
    }

    .health-dot {
      flex: 0 0 9px;
      width: 9px;
      height: 9px;
      border-radius: 50%;
      background: var(--warning);
    }

    .health-item[data-health="online"] .health-dot { background: var(--success); box-shadow: 0 0 8px var(--accent-glow); }
    .health-item[data-health="offline"] .health-dot { background: var(--danger); }

    .health-meta {
      margin-top: 11px;
    }

    .health-meta > div,
    .system-live-grid div,
    .cloud-config-meta div,
    .wifi-current-card div {
      padding: 11px;
      border: 1px solid var(--border);
      border-radius: 12px;
      background: var(--surface-soft);
    }

    .health-footnote,
    .wifi-config-hint {
      margin: 11px 0 0;
      color: var(--muted);
      font-size: 11.5px;
      line-height: 1.55;
    }

    /* COLLAPSIBLE SETTINGS SECTIONS */
    .sys-accordion summary {
      list-style: none;
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 10px;
      cursor: pointer;
    }

    .sys-accordion summary::-webkit-details-marker {
      display: none;
    }

    .sys-accordion summary::after {
      content: "▾";
      font-size: 15px;
      color: var(--muted);
      transition: transform var(--ease);
    }

    .sys-accordion[open] summary::after {
      transform: rotate(180deg);
    }

    .sys-accordion-body {
      margin-top: 15px;
      padding-top: 15px;
      border-top: 1px solid var(--border);
    }

    /* FORMS IN SYSTEM TAB */
    .wifi-state-pill {
      padding: 5px 11px;
      border-radius: 999px;
      background: var(--surface-soft);
      color: var(--muted);
      font-size: 9px;
      font-weight: 800;
      letter-spacing: 0.05em;
    }

    .wifi-state-pill[data-state="connected"] {
      color: var(--success);
      background: var(--success-soft);
    }

    .wifi-state-pill[data-state="offline"] {
      color: var(--warning);
      background: var(--warning-soft);
    }

    .wifi-config-form,
    .cloud-config-form {
      display: grid;
      gap: 9px;
      margin-top: 13px;
    }

    .wifi-config-form label,
    .cloud-config-form label {
      color: var(--muted);
      font-size: 11px;
      font-weight: 700;
    }

    .wifi-config-form input,
    .cloud-config-form input {
      width: 100%;
      min-height: 44px;
      padding: 10px 13px;
      border: 1px solid var(--border-strong);
      border-radius: var(--radius-sm);
      background: var(--surface-soft);
      color: var(--text);
      font-size: 13.5px;
    }

    .wifi-ssid-row {
      display: grid;
      grid-template-columns: minmax(0, 1fr) auto;
      gap: 8px;
    }

    .wifi-action-button,
    .wifi-save-button,
    .monitor-refresh,
    .history-clear {
      min-height: 42px;
      padding: 0 14px;
      border: 1px solid var(--border);
      border-radius: var(--radius-sm);
      background: var(--surface-soft);
      color: var(--text);
      font-size: 11px;
      font-weight: 800;
      cursor: pointer;
    }

    .wifi-save-button {
      border: 0;
      background: linear-gradient(135deg, var(--accent), var(--accent-dark));
      color: #fff;
      box-shadow: 0 5px 14px var(--accent-glow);
    }

    .monitor-refresh,
    .history-clear {
      min-height: 34px;
      font-size: 10px;
    }

    .wifi-form-status {
      min-height: 16px;
      margin: 2px 0;
      color: var(--muted);
      font-size: 11px;
    }

    .wifi-form-status.success { color: var(--success); }
    .wifi-form-status.error { color: var(--danger); }

    .wifi-scan-results {
      margin-top: 13px;
      padding-top: 13px;
      border-top: 1px solid var(--border);
    }

    .wifi-scan-heading {
      display: flex;
      justify-content: space-between;
      margin-bottom: 9px;
      font-size: 11.5px;
    }

    .wifi-network-list {
      display: grid;
      gap: 7px;
    }

    .wifi-network-item {
      display: flex;
      justify-content: space-between;
      align-items: center;
      padding: 11px;
      border: 1px solid var(--border);
      border-radius: 11px;
      background: var(--surface-soft);
      color: var(--text);
      cursor: pointer;
    }

    /* HISTORY */
    .history-summary {
      display: flex;
      justify-content: space-between;
      align-items: center;
      padding: 10px 13px;
      border: 1px solid var(--border);
      border-radius: 11px;
      background: var(--surface-soft);
      color: var(--muted);
      font-size: 10.5px;
    }

    .connection-history-list {
      margin: 11px 0 0;
      padding: 0;
      list-style: none;
    }

    .history-entry {
      display: grid;
      grid-template-columns: 12px minmax(0, 1fr);
      gap: 10px;
      padding: 11px 4px;
      border-bottom: 1px solid var(--border);
    }

    .history-marker {
      width: 8px;
      height: 8px;
      margin-top: 4px;
      border-radius: 50%;
      background: var(--warning);
    }

    .history-online .history-marker { background: var(--success); }
    .history-offline .history-marker { background: var(--danger); }

    .history-content {
      display: grid;
      gap: 3px;
    }

    .history-content strong { font-size: 12px; }
    .history-content span,
    .history-content time { color: var(--muted); font-size: 10.5px; }

    .history-empty {
      padding: 18px;
      text-align: center;
      color: var(--muted);
      font-size: 11.5px;
    }

    footer {
      display: flex;
      justify-content: space-between;
      margin-top: 18px;
      padding: 18px 4px 26px;
      border-top: 1px solid var(--border);
      color: var(--muted);
      font-size: 10px;
      font-weight: 750;
      letter-spacing: 0.06em;
    }

    /* =========================================================
       11. RESPONSIVE BREAKPOINTS
    ========================================================= */
    @media (max-width: 520px) {
      .welcome { min-height: 225px; padding: 20px; border-radius: 24px; }
      .hero-chip { transform: scale(0.92); transform-origin: top right; }
      .device-grid { gap: 12px; }
      .device-card { min-height: 180px; padding: 15px; border-radius: 22px; }
      .device-icon { width: 56px; height: 56px; border-radius: 17px; }
      .toggle-button { top: 15px; right: 15px; width: 50px; height: 29px; }
      .toggle-knob { width: 23px; height: 23px; }
      .device-card.is-on .toggle-knob { transform: translateX(21px); }
      .state-badge { right: 15px; bottom: 15px; }
      .health-grid { grid-template-columns: 1fr; }
    }

    @media (max-width: 360px) {
      .app-shell { width: calc(100% - 22px); }
      .connection-mode-actions { grid-template-columns: 1fr; }
      .device-card h3 { font-size: 14.5px; padding-right: 0; }
      .pin-meta { padding-right: 42px; }
    }
  </style>
</head>

<body>
  <div class="app-shell">

    <!-- =====================================
         TOPBAR
    ====================================== -->
    <header class="topbar" id="topbar">
      <a class="brand" href="./" aria-label="NOVIA HOME Dashboard">
        <span class="brand-mark" aria-hidden="true">N</span>
        <span>
          <strong>NOVIA HOME</strong>
          <small>SMART LIVING</small>
        </span>
      </a>

      <div class="topbar-actions">
        <div class="demo-pill" role="status" aria-live="polite">
          <span class="pulse" aria-hidden="true"></span>
          <span id="connectionStatus">MENGHUBUNGKAN...</span>
        </div>
      </div>
    </header>

    <!-- =====================================
         MAIN CONTENT
    ====================================== -->
    <main id="main-content">

      <!-- HERO SECTION -->
      <section class="welcome">
        <small class="hero-location" id="deviceLocation" role="status" aria-live="polite">
          <span class="location-pin" aria-hidden="true">⌖</span> Mencari lokasi...
        </small>

        <div class="welcome-text">
          <p class="eyebrow" id="greetingEyebrow">NOVIA HOME • SMART LIVING</p>
          <h1>Rumahku</h1>
          <p class="welcome-copy">Semua perangkat rumah dalam satu kendali.</p>
        </div>

        <div class="hero-chip">
          <span class="chip-icon" aria-hidden="true">⌂</span>
          <span>
            <b>ESP32</b>
            <small>CONTROLLER</small>
          </span>
        </div>
      </section>

      <!-- =====================================
           BOTTOM FLOATING DOCK NAVIGATION
      ====================================== -->
      <nav class="main-tabs" role="tablist" aria-label="Navigasi dashboard">
        <button class="main-tab is-active" id="tabControl" type="button" role="tab" aria-selected="true" aria-controls="panelControl" data-tab="panelControl">
          <svg viewBox="0 0 24 24" aria-hidden="true"><path d="M3 10.5 12 3l9 7.5"/><path d="M5 9.5V19a1 1 0 0 0 1 1h12a1 1 0 0 0 1-1V9.5"/></svg>
          Beranda
        </button>
        <button class="main-tab" id="tabDevices" type="button" role="tab" aria-selected="false" aria-controls="panelDevices" data-tab="panelDevices">
          <svg viewBox="0 0 24 24" aria-hidden="true"><rect x="3" y="3" width="7" height="7" rx="1.5"/><rect x="14" y="3" width="7" height="7" rx="1.5"/><rect x="14" y="14" width="7" height="7" rx="1.5"/><rect x="3" y="14" width="7" height="7" rx="1.5"/></svg>
          Perangkat
        </button>
        <button class="main-tab" id="tabAutomation" type="button" role="tab" aria-selected="false" aria-controls="panelAutomation" data-tab="panelAutomation">
          <svg viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="9"/><path d="M12 7v5l3 2"/></svg>
          Jadwal
        </button>
        <button class="main-tab" id="tabMonitor" type="button" role="tab" aria-selected="false" aria-controls="panelMonitor" data-tab="panelMonitor">
          <svg viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="3"/><path d="M19.4 15a1.65 1.65 0 0 0 .33 1.82l.06.06a2 2 0 1 1-2.83 2.83l-.06-.06a1.65 1.65 0 0 0-1.82-.33 1.65 1.65 0 0 0-1 1.51V21a2 2 0 0 1-4 0v-.09A1.65 1.65 0 0 0 9 19.4a1.65 1.65 0 0 0-1.82.33l-.06.06a2 2 0 1 1-2.83-2.83l.06-.06a1.65 1.65 0 0 0 .33-1.82 1.65 1.65 0 0 0-1.51-1H3a2 2 0 0 1 0-4h.09A1.65 1.65 0 0 0 4.6 9a1.65 1.65 0 0 0-.33-1.82l-.06-.06a2 2 0 1 1 2.83-2.83l.06.06a1.65 1.65 0 0 0 1.82.33H9a1.65 1.65 0 0 0 1-1.51V3a2 2 0 0 1 4 0v.09a1.65 1.65 0 0 0 1 1.51 1.65 1.65 0 0 0 1.82-.33l.06-.06a2 2 0 1 1 2.83 2.83l-.06.06a1.65 1.65 0 0 0-.33 1.82V9a1.65 1.65 0 0 0 1.51 1H21a2 2 0 0 1 0 4h-.09a1.65 1.65 0 0 0-1.51 1z"/></svg>
          Sistem
        </button>
      </nav>

      <!-- =====================================
           TAB 1: CONTROL PANEL (BERANDA)
      ====================================== -->
      <div class="tab-panel is-active" id="panelControl" role="tabpanel" aria-labelledby="tabControl">
        <section class="section-block">
          <div class="section-heading">
            <div>
              <p class="eyebrow">KONTROL RUANGAN</p>
              <h2>Perangkat</h2>
            </div>
            <span class="count-label" id="activeDeviceCount">0 / 4 AKTIF</span>
          </div>

          <!-- QUICK SCENE CONTROLS -->
          <div class="quick-scenes" aria-label="Kontrol cepat semua perangkat">
            <button type="button" class="scene-chip" id="sceneAllOn">
              <span class="dot" aria-hidden="true"></span> Nyalakan Semua
            </button>
            <button type="button" class="scene-chip off" id="sceneAllOff">
              <span class="dot" aria-hidden="true"></span> Matikan Semua
            </button>
          </div>

          <div class="device-grid">
            <!-- CHANNEL 0 -->
            <article class="device-card" data-channel="0">
              <div class="device-card-head">
                <span class="device-icon" aria-hidden="true">
                  <svg viewBox="0 0 48 48"><path d="M14 8h20l7 17H7L14 8Z"/><path d="M18 25v5m12-5v5M20 30h8v8a4 4 0 0 1-8 0v-8Z"/><path d="M21 35h6"/></svg>
                </span>
                <span class="state-badge">OFF</span>
              </div>
              <h3>Lampu Depan</h3>
              <div class="pin-meta">
                <span class="pin-tag">V0</span>
                <span class="pin-tag">GPIO 23</span>
              </div>
              <button type="button" class="toggle-button" aria-pressed="false" aria-label="Kontrol Lampu Depan">
                <span class="toggle-knob" aria-hidden="true"></span>
                <span class="toggle-label">NYALAKAN</span>
              </button>
            </article>

            <!-- CHANNEL 1 -->
            <article class="device-card" data-channel="1">
              <div class="device-card-head">
                <span class="device-icon" aria-hidden="true">
                  <svg viewBox="0 0 48 48"><path d="M15 23a9 9 0 1 1 18 0c0 5-4 7-5 11H20c-1-4-5-6-5-11Z"/><path d="M20 38h8m-7 4h6M24 8v3M10 23h3m22 0h3"/></svg>
                </span>
                <span class="state-badge">OFF</span>
              </div>
              <h3>Lampu Tengah</h3>
              <div class="pin-meta">
                <span class="pin-tag">V1</span>
                <span class="pin-tag">GPIO 22</span>
              </div>
              <button type="button" class="toggle-button" aria-pressed="false" aria-label="Kontrol Lampu Tengah">
                <span class="toggle-knob" aria-hidden="true"></span>
                <span class="toggle-label">NYALAKAN</span>
              </button>
            </article>

            <!-- CHANNEL 2 -->
            <article class="device-card" data-channel="2">
              <div class="device-card-head">
                <span class="device-icon" aria-hidden="true">
                  <svg viewBox="0 0 48 48"><path d="M13 9h22l7 20H6l7-20Z"/><path d="M24 29v7m-8 4h16m-13-4h10"/></svg>
                </span>
                <span class="state-badge">OFF</span>
              </div>
              <h3>Lampu Kamar</h3>
              <div class="pin-meta">
                <span class="pin-tag">V2</span>
                <span class="pin-tag">GPIO 21</span>
              </div>
              <button type="button" class="toggle-button" aria-pressed="false" aria-label="Kontrol Lampu Kamar">
                <span class="toggle-knob" aria-hidden="true"></span>
                <span class="toggle-label">NYALAKAN</span>
              </button>
            </article>

            <!-- CHANNEL 3 -->
            <article class="device-card" data-channel="3">
              <div class="device-card-head">
                <span class="device-icon" aria-hidden="true">
                  <svg viewBox="0 0 48 48"><circle cx="24" cy="24" r="19"/><circle cx="24" cy="24" r="3"/><path d="M24 21c-5-9-2-13 3-12 5 1 4 7-3 12Zm3 3c10-2 13 2 10 6-3 4-8 1-10-6Zm-5 2c-5 9-10 9-12 4-2-5 4-8 12-4Z"/></svg>
                </span>
                <span class="state-badge">OFF</span>
              </div>
              <h3>Kipas Angin</h3>
              <div class="pin-meta">
                <span class="pin-tag">V3</span>
                <span class="pin-tag">GPIO 19</span>
              </div>
              <button type="button" class="toggle-button" aria-pressed="false" aria-label="Kontrol Kipas Angin">
                <span class="toggle-knob" aria-hidden="true"></span>
                <span class="toggle-label">NYALAKAN</span>
              </button>
            </article>
          </div>

          <p class="demo-note" role="status" aria-live="polite">
            Menghubungkan dashboard dengan ESP32...
          </p>
        </section>
      </div>

      <!-- =====================================
           TAB 2: DEVICE ACCESS PANEL (PERANGKAT)
      ====================================== -->
      <div class="tab-panel" id="panelDevices" role="tabpanel" aria-labelledby="tabDevices" hidden>
        <section class="section-block">
          <div class="connection-mode" aria-labelledby="connectionModeTitle">
            <div class="connection-mode-heading">
              <p class="eyebrow">KONEKSI LOKAL</p>
              <h2 id="connectionModeTitle">Pilih akses perangkat</h2>
              <p>
                Mode AP dipakai saat HP terhubung langsung ke Wi-Fi ESP32;
                Mode Router dipakai saat HP dan ESP32 berada di jaringan Wi-Fi rumah yang sama.
              </p>
            </div>

            <div class="connection-mode-actions">
              <button type="button" class="connection-mode-card" id="openApMode">
                <span class="connection-mode-icon" aria-hidden="true">⌁</span>
                <strong>MODE AP</strong>
                <span>HP terhubung ke Wi-Fi NOVIA HOME</span>
                <small>192.168.4.1</small>
              </button>

              <div class="connection-mode-card router-card">
                <span class="connection-mode-icon" aria-hidden="true">⌘</span>
                <strong>MODE ROUTER</strong>
                <span>HP dan ESP32 di router yang sama</span>
                <label for="routerDeviceIp">Alamat IP ESP32</label>
                <input id="routerDeviceIp" type="text" inputmode="decimal" autocomplete="off" placeholder="192.168.1.25" maxlength="15">
                <button type="button" class="connection-open-router" id="openRouterMode">BUKA DASHBOARD</button>
              </div>
            </div>

            <p class="connection-mode-note" id="connectionModeNote" role="status">
              Tips: Mode AP tidak membutuhkan koneksi internet maupun router rumah untuk mengontrol perangkat secara lokal.
            </p>
          </div>
        </section>
      </div>

      <!-- =====================================
           TAB 3: AUTOMATION PANEL (JADWAL)
      ====================================== -->
      <div class="tab-panel" id="panelAutomation" role="tabpanel" aria-labelledby="tabAutomation" hidden>
        <section class="section-block automation-panel" id="automation">
          <div class="section-heading">
            <div>
              <p class="eyebrow">OTOMASI</p>
              <h2>Pengaturan otomatis</h2>
            </div>
          </div>

          <!-- TIMER AUTOMATIC -->
          <article class="automation-card">
            <div class="automation-heading">
              <span class="automation-icon">◷</span>
              <div>
                <h3>Timer otomatis</h3>
                <p>Matikan perangkat secara otomatis setelah durasi selesai</p>
              </div>
            </div>

            <label for="timerChannel">Pilih perangkat</label>
            <select id="timerChannel">
              <option value="0">Lampu Depan · V0</option>
              <option value="1">Lampu Tengah · V1</option>
              <option value="2">Lampu Kamar · V2</option>
              <option value="3">Kipas Angin · V3</option>
            </select>

            <label for="timerMinutes">Durasi timer</label>
            <select id="timerMinutes">
              <option value="15">15 menit</option>
              <option value="30">30 menit</option>
              <option value="60" selected>1 jam</option>
              <option value="120">2 jam</option>
              <option value="180">3 jam</option>
              <option value="240">4 jam</option>
              <option value="480">8 jam</option>
            </select>

            <div class="timer-presets" aria-label="Durasi cepat">
              <button type="button" class="preset-pill" data-mins="15">15m</button>
              <button type="button" class="preset-pill" data-mins="30">30m</button>
              <button type="button" class="preset-pill is-selected" data-mins="60">1j</button>
              <button type="button" class="preset-pill" data-mins="120">2j</button>
              <button type="button" class="preset-pill" data-mins="240">4j</button>
            </div>

            <button type="button" id="startTimer" class="automation-button">AKTIFKAN TIMER</button>
            <button type="button" id="cancelTimer" class="automation-button secondary">BATALKAN TIMER</button>

            <div id="timerCountdown" class="timer-countdown" hidden>
              <div class="timer-countdown-header">
                <span>SISA WAKTU</span>
                <span id="timerCountdownBadge">AKTIF</span>
              </div>
              <div id="timerCountdownValue" class="timer-countdown-value">00:00</div>
              <div class="timer-progress-track">
                <div id="timerProgressBar" class="timer-progress-bar"></div>
              </div>
              <div class="timer-countdown-footer">
                <span id="timerDeviceName">Perangkat</span>
                <span id="timerRemainingLabel">Timer berjalan</span>
              </div>
            </div>

            <p id="timerStatus" class="automation-status" role="status">Belum ada timer yang diatur.</p>
          </article>

          <!-- DAILY SCHEDULE -->
          <article class="automation-card">
            <div class="automation-heading">
              <span class="automation-icon">▦</span>
              <div>
                <h3>Jadwal harian</h3>
                <p>Atur jam menyala (ON) dan mati (OFF) otomatis setiap hari</p>
              </div>
            </div>

            <label for="scheduleChannel">Pilih perangkat</label>
            <select id="scheduleChannel">
              <option value="0">Lampu Depan · V0</option>
              <option value="1">Lampu Tengah · V1</option>
              <option value="2">Lampu Kamar · V2</option>
              <option value="3">Kipas Angin · V3</option>
            </select>

            <div class="schedule-time-grid">
              <div>
                <label for="scheduleOn">Waktu ON</label>
                <input type="time" id="scheduleOn" value="18:00">
              </div>
              <div>
                <label for="scheduleOff">Waktu OFF</label>
                <input type="time" id="scheduleOff" value="22:00">
              </div>
            </div>

            <label class="schedule-enable">
              <input type="checkbox" id="scheduleEnabled" checked>
              Aktifkan jadwal harian ini
            </label>

            <button type="button" id="saveSchedule" class="automation-button">SIMPAN JADWAL</button>
            <p id="scheduleStatus" class="automation-status" role="status">Jadwal belum disimpan.</p>
          </article>

          <!-- SAVED SCHEDULES -->
          <article class="automation-card">
            <div class="automation-heading">
              <span class="automation-icon">▤</span>
              <div>
                <h3>Jadwal tersimpan</h3>
                <p>Status jadwal aktif pada memori ESP32</p>
              </div>
            </div>
            <div id="scheduleList" class="schedule-list">Memuat daftar jadwal...</div>
          </article>
        </section>
      </div>

      <!-- =====================================
           TAB 4: SYSTEM & MONITORING (SISTEM)
      ====================================== -->
      <div class="tab-panel" id="panelMonitor" role="tabpanel" aria-labelledby="tabMonitor" hidden>
        <section class="section-block">
          <div class="section-heading">
            <div>
              <p class="eyebrow">DIAGNOSTIK & PENGATURAN</p>
              <h2>Sistem & Koneksi</h2>
            </div>
            <button type="button" class="monitor-refresh" id="refreshSystemLive">↻ PERBARUI</button>
          </div>

          <!-- SUMMARY CARDS -->
          <div class="summary-grid" style="margin-bottom: 15px;">
            <article class="summary-card">
              <span class="summary-icon" aria-hidden="true">⌁</span>
              <div>
                <small>JARINGAN</small>
                <strong>Memeriksa koneksi...</strong>
                <span class="summary-note">Menunggu respons API</span>
              </div>
            </article>
            <article class="summary-card">
              <span class="summary-icon" aria-hidden="true">▣</span>
              <div>
                <small>PERANGKAT</small>
                <strong>4 channel terdaftar</strong>
                <span class="summary-note">ESP32 · 4 channel</span>
              </div>
            </article>
          </div>

          <!-- LIVE TELEMETRY -->
          <article class="reliability-panel">
            <div class="section-heading" style="margin-bottom: 11px;">
              <div>
                <p class="eyebrow">TELEMETRI LOKAL</p>
                <h2 style="font-size: 17px;">Kesehatan ESP32</h2>
              </div>
              <button type="button" class="monitor-refresh" id="refreshStatus">↻ CEK API</button>
            </div>

            <div class="health-grid">
              <article class="health-item" id="browserHealth" data-health="checking">
                <span class="health-dot"></span>
                <div>
                  <small>BROWSER / HP</small>
                  <strong id="browserHealthText">Memeriksa...</strong>
                </div>
              </article>
              <article class="health-item" id="deviceHealth" data-health="checking">
                <span class="health-dot"></span>
                <div>
                  <small>ESP32 LOKAL</small>
                  <strong id="deviceHealthText">Memeriksa...</strong>
                </div>
              </article>
              <article class="health-item" id="apiHealth" data-health="checking">
                <span class="health-dot"></span>
                <div>
                  <small>API / CLOUD</small>
                  <strong id="apiHealthText">Memeriksa...</strong>
                </div>
              </article>
            </div>

            <div class="system-live-grid">
              <div><span>Alamat IP aktif</span><strong id="liveIP">--</strong></div>
              <div><span>Sinyal WiFi</span><strong id="liveRSSI">--</strong></div>
              <div><span>Kanal / Klien AP</span><strong><span id="liveChannel">--</span> · <span id="liveClients">--</span></strong></div>
              <div><span>Memori bebas</span><strong id="liveHeap">--</strong></div>
              <div><span>Waktu aktif</span><strong id="liveUptime">--</strong></div>
              <div><span>Status modul</span><strong id="liveCloudState">--</strong></div>
              <div><span>Sinkronisasi</span><strong id="lastSyncText">Belum tersedia</strong></div>
              <div><span>Latensi</span><strong id="latencyText">--</strong></div>
            </div>
            <p class="wifi-config-hint" id="liveMonitorStatus">Data diambil langsung dari ESP32 pada jaringan lokal.</p>
          </article>

          <!-- ACCORDION 1: KONFIGURASI WIFI ROUTER -->
          <details class="sys-accordion">
            <summary>
              <div>
                <p class="eyebrow">JARINGAN RUMAH</p>
                <strong style="font-size: 15px;">Konfigurasi WiFi Router</strong>
              </div>
              <span class="wifi-state-pill" id="wifiStatePill" data-state="checking">MEMERIKSA</span>
            </summary>
            <div class="sys-accordion-body">
              <div class="wifi-current-card">
                <div><span>Status</span><strong id="wifiConnectionText">Memeriksa...</strong></div>
                <div><span>SSID tersimpan</span><strong id="wifiCurrentSSID">Belum diatur</strong></div>
                <div><span>IP Router</span><strong id="wifiCurrentIP">--</strong></div>
                <div><span>Sinyal</span><strong id="wifiCurrentRSSI">--</strong></div>
              </div>
              <form id="wifiConfigForm" class="wifi-config-form" autocomplete="off">
                <label for="wifiSSID">Nama jaringan (SSID)</label>
                <div class="wifi-ssid-row">
                  <input id="wifiSSID" name="ssid" type="text" maxlength="32" placeholder="Pilih atau ketik nama WiFi" required>
                  <button type="button" class="wifi-action-button" id="wifiScanButton">Pindai</button>
                </div>
                <label for="wifiPassword">Password WiFi</label>
                <input id="wifiPassword" name="pass" type="password" maxlength="63" placeholder="Kosongkan jika jaringan terbuka" autocomplete="new-password">
                <button class="wifi-save-button" id="wifiSaveButton" type="submit">Simpan &amp; Hubungkan</button>
                <p class="wifi-form-status" id="wifiFormStatus" role="status">Konfigurasi disimpan di LittleFS ESP8266. Hotspot N2 IOT tetap aktif sebagai akses lokal.</p>
                <button type="button" class="wifi-action-button" id="wifiForgetButton">Hapus konfigurasi router</button>
              </form>
              <div class="wifi-scan-results" id="wifiScanResults" hidden>
                <div class="wifi-scan-heading"><strong>Jaringan ditemukan</strong><span id="wifiScanCount"></span></div>
                <div id="wifiNetworkList" class="wifi-network-list"></div>
              </div>
            </div>
          </details>

          <!-- ACCORDION 2: MQTT EMQX TLS -->
          <details class="sys-accordion">
            <summary><div><p class="eyebrow">REMOTE CLOUD</p><strong style="font-size:15px;">Koneksi MQTT EMQX TLS</strong></div><span class="wifi-state-pill" id="mqttStatePill" data-state="checking">MEMERIKSA</span></summary>
            <div class="sys-accordion-body">
              <div class="cloud-config-meta"><div><span>Status MQTT</span><strong id="mqttConnectionText">Memeriksa...</strong></div><div><span>Device ID</span><strong>esp2</strong></div><div><span>Broker</span><strong id="mqttBrokerText">EMQX TLS :8883</strong></div></div>
              <form id="mqttConfigForm" class="cloud-config-form" autocomplete="off">
                <label for="mqttHostInput">Broker Host</label><input id="mqttHostInput" name="host" type="text" value="zfff819f.aka.ap-southeast-1.emqxsl.com" maxlength="253" required>
                <label for="mqttPortInput">Port TLS</label><input id="mqttPortInput" name="port" type="number" value="8883" min="8883" max="8883" required>
                <label for="mqttUserInput">Username EMQX</label><input id="mqttUserInput" name="user" type="text" maxlength="128" required>
                <label for="mqttPasswordInput">Password EMQX</label><input id="mqttPasswordInput" name="password" type="password" maxlength="256" autocomplete="new-password" required>
                <button class="wifi-save-button" type="submit">Simpan &amp; Hubungkan MQTT</button><p class="wifi-form-status" id="mqttFormStatus" role="status">TLS memakai CA certificate yang dibundel dalam firmware.</p>
              </form>
            </div>
          </details>

          <!-- ACCORDION 3: IDENTITAS PERANGKAT -->
          <details class="sys-accordion">
            <summary>
              <div>
                <p class="eyebrow">HARDWARE</p>
                <strong style="font-size: 15px;">Profil &amp; Identitas ESP32</strong>
              </div>
            </summary>
            <div class="sys-accordion-body">
              <div class="cloud-config-meta">
                <div><span>MAC Address</span><strong id="deviceMac">Memeriksa...</strong></div>
                <div><span>Chip Model</span><strong id="liveChip">ESP32</strong></div>
              </div>
              <form id="deviceIdentityForm" class="cloud-config-form" autocomplete="off">
                <label for="deviceNameInput">Nama unit perangkat</label>
                <input id="deviceNameInput" name="name" type="text" maxlength="24" placeholder="Contoh: NOVIA LIVING" required>
                <button class="wifi-save-button" id="deviceNameSave" type="submit">Simpan nama perangkat</button>
                <p class="wifi-form-status" id="deviceIdentityStatus" role="status"></p>
              </form>
            </div>
          </details>

          <!-- ACCORDION 4: RIWAYAT KONEKSI -->
          <details class="sys-accordion">
            <summary>
              <div>
                <p class="eyebrow">LOG AKTIVITAS</p>
                <strong style="font-size: 15px;">Riwayat Koneksi</strong>
              </div>
            </summary>
            <div class="sys-accordion-body">
              <div class="history-summary">
                <span id="historyCount">0 kejadian tersimpan</span>
                <button type="button" class="history-clear" id="clearConnectionHistory">HAPUS LOG</button>
              </div>
              <ol class="connection-history-list" id="connectionHistoryList">
                <li class="history-empty">Belum ada riwayat koneksi.</li>
              </ol>
            </div>
          </details>

        </section>
      </div>

    </main>

    <footer>
      <span>NOVIA HOME</span>
      <span>ESP8266 · MQTT EMQX TLS</span>
    </footer>
  </div>

  <!-- =========================================
       APPLICATION JAVASCRIPT
  ========================================== -->
  <script>
    document.addEventListener("DOMContentLoaded", () => {
      const API_URL = "";

      // ==========================================
      // 0. STICKY TOPBAR & CONTEXTUAL GREETING
      // ==========================================
      const topbar = document.getElementById("topbar");
      window.addEventListener("scroll", () => {
        topbar?.classList.toggle("is-scrolled", window.scrollY > 10);
      }, { passive: true });

      const greetingEyebrow = document.getElementById("greetingEyebrow");
      if (greetingEyebrow) {
        const hr = new Date().getHours();
        const greet = hr < 11 ? "SELAMAT PAGI" : hr < 15 ? "SELAMAT SIANG" : hr < 18 ? "SELAMAT SORE" : "SELAMAT MALAM";
        greetingEyebrow.textContent = `${greet} • NOVIA HOME`;
      }

      // ==========================================
      // 1. THEME SWITCHER
      // ==========================================
      const themeButton = document.createElement("button");
      themeButton.type = "button";
      themeButton.className = "theme-toggle";

      const savedTheme = (() => {
        try { return localStorage.getItem("novia-home-theme"); } catch (_) { return null; }
      })();

      let currentTheme = savedTheme === "dark" ? "dark" : "light";

      function applyTheme(theme) {
        currentTheme = theme;
        document.documentElement.setAttribute("data-theme", theme);
        const themeColor = document.querySelector('meta[name="theme-color"]');
        if (themeColor) {
          themeColor.setAttribute("content", theme === "light" ? "#f2f5f8" : "#070b12");
        }
        const isLight = theme === "light";
        themeButton.innerHTML = `<span class="theme-toggle-icon">${isLight ? "☀" : "☾"}</span><span>${isLight ? "LIGHT" : "DARK"}</span>`;
        themeButton.setAttribute("aria-label", isLight ? "Aktifkan Dark Mode" : "Aktifkan Light Mode");
        try { localStorage.setItem("novia-home-theme", theme); } catch (_) {}
      }

      const topbarActions = document.querySelector(".topbar-actions");
      if (topbarActions) topbarActions.appendChild(themeButton);

      themeButton.addEventListener("click", () => {
        applyTheme(currentTheme === "dark" ? "light" : "dark");
      });
      applyTheme(currentTheme);

      // ==========================================
      // 2. DEVICE LOCATION (GPS + REVERSE GEOCODE)
      // ==========================================
      const locationElement = document.getElementById("deviceLocation");
      function setLocationLabel(message, isError = false) {
        if (!locationElement) return;
        locationElement.classList.toggle("is-error", isError);
        locationElement.innerHTML = `<span class="location-pin" aria-hidden="true">⌖</span> ${message}`;
      }

      if (locationElement) {
        if (!window.isSecureContext || !navigator.geolocation) {
          setLocationLabel("Mode Kontrol Lokal", false);
        } else {
          navigator.geolocation.getCurrentPosition(async pos => {
            const { latitude, longitude } = pos.coords;
            try {
              const url = `https://nominatim.openstreetmap.org/reverse?format=jsonv2&lat=${encodeURIComponent(latitude)}&lon=${encodeURIComponent(longitude)}&zoom=18&addressdetails=1`;
              const res = await fetch(url, { headers: { Accept: "application/json" }, cache: "no-store" });
              if (!res.ok) throw new Error();
              const data = await res.json();
              const a = data.address || {};
              const area = a.suburb || a.neighbourhood || a.village || a.town || "";
              const city = a.city || a.town || a.city_district || a.county || "";
              const label = [...new Set([area, city].filter(Boolean))].join(", ") || `${latitude.toFixed(4)}, ${longitude.toFixed(4)}`;
              setLocationLabel(label);
            } catch (_) {
              setLocationLabel(`${latitude.toFixed(4)}, ${longitude.toFixed(4)}`);
            }
          }, () => {
            setLocationLabel("Rumah · Jaringan Lokal");
          }, { enableHighAccuracy: false, timeout: 10000, maximumAge: 600000 });
        }
      }

      // ==========================================
      // 3. REAL-TIME DEVICE CONTROL & STATUS
      // ==========================================
      const API_CHECK_INTERVAL = 5000;
      const API_TIMEOUT = 3000;
      const CONTROL_TIMEOUT = 8000;

      const statusElement = document.getElementById("connectionStatus");
      const statusPill = statusElement?.closest(".demo-pill");
      const cards = [...document.querySelectorAll(".device-card")];
      const note = document.querySelector(".demo-note");
      const activeCountLabel = document.getElementById("activeDeviceCount");
      const summaryCards = [...document.querySelectorAll(".summary-card")];
      const channelNames = ["Lampu Depan", "Lampu Tengah", "Lampu Kamar", "Kipas Angin"];

      let refreshing = false;
      let lastSuccessfulCheck = null;
      let lastLatency = null;
      let consecutiveFailures = 0;
      let nextCheckTimer = null;
      let controlInFlight = false;
      let esp32Online = null;
      let previousApiState = null;

      const HISTORY_KEY = "novia-home-connection-history-v1";
      let connectionHistory = [];
      try {
        connectionHistory = JSON.parse(localStorage.getItem(HISTORY_KEY) || "[]");
      } catch (_) {}

      function renderHistory() {
        const list = document.getElementById("connectionHistoryList");
        const count = document.getElementById("historyCount");
        if (count) count.textContent = `${connectionHistory.length} kejadian tersimpan`;
        if (!list) return;
        list.replaceChildren();
        if (!connectionHistory.length) {
          list.innerHTML = `<li class="history-empty">Belum ada riwayat koneksi.</li>`;
          return;
        }
        connectionHistory.slice(0, 30).forEach(item => {
          const li = document.createElement("li");
          li.className = `history-entry history-${item.state || "info"}`;
          li.innerHTML = `<span class="history-marker"></span><div class="history-content"><strong>${item.title}</strong><span>${item.detail}</span><time>${new Date(item.time).toLocaleTimeString("id-ID")}</time></div>`;
          list.appendChild(li);
        });
      }
      renderHistory();

      function logEvent(state, title, detail) {
        connectionHistory.unshift({ time: new Date().toISOString(), state, title, detail });
        connectionHistory = connectionHistory.slice(0, 40);
        try { localStorage.setItem(HISTORY_KEY, JSON.stringify(connectionHistory)); } catch (_) {}
        renderHistory();
      }

      document.getElementById("clearConnectionHistory")?.addEventListener("click", () => {
        connectionHistory = [];
        try { localStorage.removeItem(HISTORY_KEY); } catch (_) {}
        renderHistory();
      });

      function updateActiveCounter() {
        const activeCount = cards.filter(c => c.classList.contains("is-on")).length;
        if (activeCountLabel) {
          activeCountLabel.textContent = `${activeCount} / 4 AKTIF`;
          activeCountLabel.classList.toggle("has-active", activeCount > 0);
        }
      }

      function updateCard(channel, value) {
        const card = cards.find(c => Number(c.dataset.channel) === channel);
        if (!card) return;
        const btn = card.querySelector(".toggle-button");
        const badge = card.querySelector(".state-badge");
        const isOn = value === 1;
        card.classList.toggle("is-on", isOn);
        if (btn) btn.setAttribute("aria-pressed", String(isOn));
        if (badge) badge.textContent = isOn ? "ON" : "OFF";
        updateActiveCounter();
      }

      function setConnectionUI(state, latency = null) {
        const online = state === "online";
        if (state !== "checking" && state !== previousApiState) {
          logEvent(online ? "online" : "offline", online ? "Koneksi terhubung" : "Koneksi terputus", online ? `Respon ${latency} ms` : "ESP32 tidak merespons");
          previousApiState = state;
        }

        if (online) {
          lastSuccessfulCheck = new Date();
          lastLatency = latency;
        }

        if (statusElement) {
          statusElement.textContent = online ? `ONLINE · ${latency} ms` : state === "checking" ? "MENGHUBUNGKAN..." : "OFFLINE";
        }
        if (statusPill) {
          statusPill.classList.toggle("is-online", online);
          statusPill.classList.toggle("is-offline", state === "offline");
        }

        const browserEl = document.getElementById("browserHealth");
        const browserTxt = document.getElementById("browserHealthText");
        if (browserEl && browserTxt) {
          browserEl.dataset.health = navigator.onLine ? "online" : "offline";
          browserTxt.textContent = navigator.onLine ? "Online" : "Offline";
        }

        const apiEl = document.getElementById("apiHealth");
        const apiTxt = document.getElementById("apiHealthText");
        if (apiEl && apiTxt) {
          apiEl.dataset.health = state;
          apiTxt.textContent = online ? "Terhubung" : state === "checking" ? "Memeriksa..." : "Terputus";
        }

        if (summaryCards[0]) {
          summaryCards[0].querySelector("strong").textContent = online ? "Terhubung" : "Terputus";
          summaryCards[0].querySelector(".summary-note").textContent = online ? `Latensi ${latency} ms` : "Mencoba kembali...";
        }

        const syncTxt = document.getElementById("lastSyncText");
        const latTxt = document.getElementById("latencyText");
        if (syncTxt && lastSuccessfulCheck) syncTxt.textContent = lastSuccessfulCheck.toLocaleTimeString("id-ID");
        if (latTxt) latTxt.textContent = lastLatency !== null ? `${lastLatency} ms` : "--";
      }

      async function loadStatus() {
        if (refreshing || document.visibilityState === "hidden") return;
        refreshing = true;
        const controller = new AbortController();
        const tid = setTimeout(() => controller.abort(), API_TIMEOUT);
        const t0 = performance.now();

        try {
          const res = await fetch(`${API_URL}/api/state`, { cache: "no-store", signal: controller.signal });
          if (!res.ok) throw new Error(`HTTP ${res.status}`);
          const data = await res.json();
          if (!Array.isArray(data.channels) || data.channels.length !== 4) throw new Error("Format tidak valid");

          const latency = Math.max(1, Math.round(performance.now() - t0));
          data.channels.forEach((v, i) => updateCard(i, Number(v)));

          esp32Online = true;
          consecutiveFailures = 0;
          setConnectionUI("online", latency);

          const devEl = document.getElementById("deviceHealth");
          const devTxt = document.getElementById("deviceHealthText");
          if (devEl && devTxt) {
            devEl.dataset.health = "online";
            devTxt.textContent = data.mqtt ? "Online · MQTT" : "Online · Lokal";
          }

          cards.forEach(c => {
            const b = c.querySelector(".toggle-button");
            if (b) b.disabled = controlInFlight;
          });

          if (note) note.textContent = `Tersinkronisasi dengan ESP32 (${latency} ms).`;
        } catch (_) {
          consecutiveFailures++;
          esp32Online = false;
          setConnectionUI("offline");
          const devEl = document.getElementById("deviceHealth");
          const devTxt = document.getElementById("deviceHealthText");
          if (devEl && devTxt) {
            devEl.dataset.health = "offline";
            devTxt.textContent = "Tidak terjangkau";
          }
          cards.forEach(c => {
            const b = c.querySelector(".toggle-button");
            if (b) b.disabled = true;
          });
          if (note) note.textContent = "Menunggu koneksi ke ESP32...";
        } finally {
          clearTimeout(tid);
          refreshing = false;
          const delay = consecutiveFailures === 0 ? API_CHECK_INTERVAL : Math.min(API_CHECK_INTERVAL * 2, 15000);
          clearTimeout(nextCheckTimer);
          nextCheckTimer = setTimeout(loadStatus, delay);
        }
      }

      async function controlDevice(channel, value) {
        if (controlInFlight) return;
        controlInFlight = true;
        if (navigator.vibrate) try { navigator.vibrate(14); } catch (_) {}
        cards.forEach(c => { const b = c.querySelector(".toggle-button"); if (b) b.disabled = true; });
        if (note) note.textContent = `Mengirim perintah ${value ? "ON" : "OFF"} ke ${channelNames[channel]}...`;

        const controller = new AbortController();
        const tid = setTimeout(() => controller.abort(), CONTROL_TIMEOUT);
        try {
          const res = await fetch(`${API_URL}/api/set`, {
            method: "POST",
            cache: "no-store",
            signal: controller.signal,
            headers: { "Content-Type": "application/x-www-form-urlencoded;charset=UTF-8" },
            body: new URLSearchParams({ ch: String(channel + 1), state: String(value) }).toString()
          });
          const data = await res.json().catch(() => ({}));
          if (!res.ok || data.ok !== true) throw new Error(data.error || "Gagal");
          updateCard(channel, value);
        } catch (err) {
          if (note) note.textContent = `Gagal mengontrol ${channelNames[channel]}: ${err.message}`;
        } finally {
          clearTimeout(tid);
          controlInFlight = false;
          cards.forEach(c => { const b = c.querySelector(".toggle-button"); if (b) b.disabled = esp32Online !== true; });
          loadStatus();
        }
      }

      cards.forEach(card => {
        const ch = Number(card.dataset.channel);
        const btn = card.querySelector(".toggle-button");
        btn?.addEventListener("click", () => {
          const isOn = btn.getAttribute("aria-pressed") === "true";
          controlDevice(ch, isOn ? 0 : 1);
        });
      });

      // QUICK SCENES (ALL ON / ALL OFF)
      async function triggerScene(targetState) {
        if (controlInFlight || esp32Online !== true) return;
        for (let ch = 0; ch < 4; ch++) {
          const card = cards[ch];
          const currentlyOn = card?.classList.contains("is-on");
          if ((targetState === 1 && !currentlyOn) || (targetState === 0 && currentlyOn)) {
            await controlDevice(ch, targetState);
          }
        }
      }

      document.getElementById("sceneAllOn")?.addEventListener("click", () => triggerScene(1));
      document.getElementById("sceneAllOff")?.addEventListener("click", () => triggerScene(0));
      document.getElementById("refreshStatus")?.addEventListener("click", loadStatus);

      loadStatus();

      // ==========================================
      // 4. BOTTOM TAB NAVIGATION
      // ==========================================
      const tabs = [...document.querySelectorAll(".main-tab[data-tab]")];
      const panels = [...document.querySelectorAll(".tab-panel")];

      tabs.forEach(tab => {
        tab.addEventListener("click", () => {
          const target = tab.dataset.tab;
          tabs.forEach(t => {
            const active = t === tab;
            t.classList.toggle("is-active", active);
            t.setAttribute("aria-selected", String(active));
          });
          panels.forEach(p => {
            const active = p.id === target;
            p.hidden = !active;
            p.classList.toggle("is-active", active);
          });
        });
      });

      // ==========================================
      // 5. AUTOMATION (TIMER & JADWAL)
      // ==========================================
      const $ = id => document.getElementById(id);
      const postForm = async (path, params) => {
        const res = await fetch(path, {
          method: "POST",
          cache: "no-store",
          headers: { "Content-Type": "application/x-www-form-urlencoded;charset=UTF-8" },
          body: new URLSearchParams(params)
        });
        const data = await res.json().catch(() => ({}));
        if (!res.ok || data.ok !== true) throw new Error(data.error || `HTTP ${res.status}`);
        return data;
      };

      // Preset timer chips
      document.querySelectorAll(".preset-pill").forEach(pill => {
        pill.addEventListener("click", () => {
          document.querySelectorAll(".preset-pill").forEach(p => p.classList.remove("is-selected"));
          pill.classList.add("is-selected");
          if ($("timerMinutes")) $("timerMinutes").value = pill.dataset.mins;
        });
      });

      async function syncAutomation() {
        try {
          const res = await fetch("/api/state", { cache: "no-store" });
          if (!res.ok) return;
          const s = await res.json();
          const ch = Number($("timerChannel")?.value || 0);
          const rem = Number(s.timers?.[ch] || 0);
          const panel = $("timerCountdown");
          if (panel) panel.hidden = rem <= 0;
          if ($("timerCountdownValue")) {
            $("timerCountdownValue").textContent = `${String(Math.floor(rem / 60)).padStart(2, "0")}:${String(rem % 60).padStart(2, "0")}`;
          }
          if ($("timerDeviceName")) $("timerDeviceName").textContent = channelNames[ch];

          const list = $("scheduleList");
          if (list) {
            list.replaceChildren();
            for (let i = 0; i < 4; i++) {
              if (s.scheduleEnabled?.[i] === undefined) continue;
              const div = document.createElement("div");
              div.className = "schedule-empty";
              div.style.textAlign = "left";
              div.innerHTML = `<strong>${channelNames[i]}</strong> · ${s.scheduleEnabled[i] ? "Aktif" : "Nonaktif"} (ON ${s.scheduleOn?.[i] || "--:--"} → OFF ${s.scheduleOff?.[i] || "--:--"})`;
              list.appendChild(div);
            }
            if (!list.children.length) list.textContent = "Belum ada jadwal tersimpan.";
          }
        } catch (_) {}
      }

      $("startTimer")?.addEventListener("click", async () => {
        const ch = Number($("timerChannel")?.value);
        const minutes = Number($("timerMinutes")?.value);
        const st = $("timerStatus");
        try {
          await postForm("/api/timer", { ch: String(ch + 1), minutes: String(minutes) });
          if (st) { st.textContent = `Timer ${channelNames[ch]} aktif selama ${minutes} menit.`; st.className = "automation-status success"; }
          syncAutomation();
        } catch (e) {
          if (st) { st.textContent = "Gagal: " + e.message; st.className = "automation-status error"; }
        }
      });

      $("cancelTimer")?.addEventListener("click", async () => {
        const ch = Number($("timerChannel")?.value);
        const st = $("timerStatus");
        try {
          await postForm("/api/timer", { ch: String(ch + 1), minutes: "0" });
          if (st) { st.textContent = "Timer dibatalkan."; st.className = "automation-status success"; }
          syncAutomation();
        } catch (e) {
          if (st) { st.textContent = e.message; st.className = "automation-status error"; }
        }
      });

      $("saveSchedule")?.addEventListener("click", async () => {
        const ch = Number($("scheduleChannel")?.value);
        const on = $("scheduleOn")?.value;
        const off = $("scheduleOff")?.value;
        const enabled = $("scheduleEnabled")?.checked ? 1 : 0;
        const st = $("scheduleStatus");
        if (!on || !off || on === off) {
          if (st) { st.textContent = "Waktu ON dan OFF tidak boleh sama."; st.className = "automation-status error"; }
          return;
        }
        try {
          await postForm("/api/schedule", { ch: String(ch + 1), enabled: String(enabled), on, off });
          if (st) { st.textContent = `Jadwal ${channelNames[ch]} tersimpan.`; st.className = "automation-status success"; }
          syncAutomation();
        } catch (e) {
          if (st) { st.textContent = "Gagal: " + e.message; st.className = "automation-status error"; }
        }
      });

      $("timerChannel")?.addEventListener("change", syncAutomation);
      syncAutomation();
      setInterval(syncAutomation, 5000);

      // ==========================================
      // 6. SYSTEM & LOCAL CONNECTION
      // ==========================================
      $("openApMode")?.addEventListener("click", () => {
        window.location.assign("http://192.168.4.1/");
      });

      $("openRouterMode")?.addEventListener("click", () => {
        const ip = ($("routerDeviceIp")?.value || "").trim().replace(/^https?:\/\//i, "").split("/")[0];
        if (!/^(?:(?:25[0-5]|2[0-4]\d|1?\d?\d)\.){3}(?:25[0-5]|2[0-4]\d|1?\d?\d)$/.test(ip)) {
          if ($("connectionModeNote")) $("connectionModeNote").textContent = "Masukkan format IPv4 yang valid, contoh: 192.168.1.25";
          return;
        }
        try { localStorage.setItem("novia-home-router-ip-v1", ip); } catch (_) {}
        window.location.assign(`http://${ip}/`);
      });

      try {
        const savedIp = localStorage.getItem("novia-home-router-ip-v1");
        if (savedIp && $("routerDeviceIp")) $("routerDeviceIp").value = savedIp;
      } catch (_) {}

      // WiFi router setup: wire the visible controls to the ESP8266 API.
      const wifiForm = $("wifiConfigForm");
      const wifiStatus = $("wifiFormStatus");
      const wifiScanButton = $("wifiScanButton");
      const wifiNetworkList = $("wifiNetworkList");
      const wifiScanResults = $("wifiScanResults");
      const setWifiStatus = (message, kind = "") => {
        if (!wifiStatus) return;
        wifiStatus.textContent = message;
        wifiStatus.className = "wifi-form-status" + (kind ? " " + kind : "");
      };

      if (wifiForm) wifiForm.addEventListener("submit", async (ev) => {
        ev.preventDefault();
        const ssid = ($("wifiSSID")?.value || "").trim();
        const pass = $("wifiPassword")?.value || "";
        const saveButton = $("wifiSaveButton");
        if (!ssid || ssid.length > 32 || (pass.length > 0 && pass.length < 8) || pass.length > 63) {
          setWifiStatus("SSID wajib 1–32 karakter. Password kosong untuk WiFi terbuka atau 8–63 karakter.", "error");
          return;
        }
        if (saveButton) saveButton.disabled = true;
        setWifiStatus("Menyimpan WiFi dan memulai koneksi ke router...");
        try {
          const body = new URLSearchParams({ssid, pass});
          const response = await fetch("/savewifi", {
            method: "POST",
            headers: {"Content-Type": "application/x-www-form-urlencoded"},
            body,
            cache: "no-store"
          });
          const data = await response.json();
          if (!response.ok || !data.ok) throw new Error(data.error || data.message || "Gagal menyimpan konfigurasi WiFi.");
          $("wifiPassword").value = "";
          setWifiStatus("Tersimpan. ESP8266 sedang mencoba terhubung ke " + ssid + ". Hotspot N2 IOT tetap aktif; periksa status koneksi di atas.", "success");
          setTimeout(refreshSystemDiagnostics, 1800);
          setTimeout(refreshSystemDiagnostics, 6000);
          setTimeout(refreshSystemDiagnostics, 12000);
        } catch (error) {
          setWifiStatus(error.message || "Tidak dapat menyimpan konfigurasi WiFi.", "error");
        } finally {
          if (saveButton) saveButton.disabled = false;
        }
      });

      if (wifiScanButton) wifiScanButton.addEventListener("click", async () => {
        wifiScanButton.disabled = true;
        wifiScanButton.textContent = "Memindai...";
        if (wifiScanResults) wifiScanResults.hidden = false;
        if (wifiNetworkList) wifiNetworkList.textContent = "Memindai jaringan 2.4 GHz...";
        try {
          const start = await fetch("/api/scan", {cache: "no-store"});
          const startData = await start.json();
          if (!start.ok || !startData.ok) throw new Error(startData.message || "Pemindaian gagal dimulai.");
          let result = null;
          const deadline = Date.now() + 35000;
          while (Date.now() < deadline) {
            await new Promise(resolve => setTimeout(resolve, 1200));
            try {
              const response = await fetch("/api/scan/status", {cache: "no-store"});
              if (!response.ok) continue;
              const data = await response.json();
              if (!data.scanning) { result = data; break; }
            } catch (_) {}
          }
          if (!result) throw new Error("Pemindaian timeout. Coba lagi dari hotspot N2 IOT.");
          const networks = Array.isArray(result.networks) ? result.networks : [];
          if (!networks.length) {
            if (wifiNetworkList) wifiNetworkList.textContent = result.error || "Tidak ada jaringan WiFi 2.4 GHz ditemukan.";
          } else {
            networks.sort((a, b) => Number(b.rssi || -100) - Number(a.rssi || -100));
            if (wifiNetworkList) {
              wifiNetworkList.replaceChildren();
              networks.forEach(network => {
                if (!network.ssid) return;
                const button = document.createElement("button");
                button.type = "button";
                button.className = "wifi-network-item";
                const name = document.createElement("strong");
                name.textContent = network.ssid;
                const detail = document.createElement("span");
                detail.textContent = `${network.rssi} dBm · CH ${network.channel}${network.secure ? " · Terkunci" : " · Terbuka"}`;
                button.append(name, detail);
                button.addEventListener("click", () => {
                  $("wifiSSID").value = network.ssid;
                  $("wifiPassword").focus();
                  setWifiStatus("SSID dipilih. Masukkan password WiFi lalu tekan Simpan & Hubungkan.");
                });
                wifiNetworkList.append(button);
              });
            }
          }
          const count = $("wifiScanCount");
          if (count) count.textContent = `${networks.length} jaringan`;
        } catch (error) {
          if (wifiNetworkList) wifiNetworkList.textContent = error.message || "Pemindaian WiFi gagal.";
        } finally {
          wifiScanButton.disabled = false;
          wifiScanButton.textContent = "Pindai";
        }
      });

      $("wifiForgetButton")?.addEventListener("click", async () => {
        if (!confirm("Hapus SSID dan password router yang tersimpan? Hotspot N2 IOT tetap aktif.")) return;
        const button = $("wifiForgetButton");
        button.disabled = true;
        setWifiStatus("Menghapus konfigurasi WiFi router...");
        try {
          const response = await fetch("/api/wifi/forget", {method: "POST", cache: "no-store"});
          const data = await response.json();
          if (!response.ok || !data.ok) throw new Error(data.error || "Gagal menghapus konfigurasi.");
          $("wifiSSID").value = "";
          $("wifiPassword").value = "";
          setWifiStatus(data.message || "Konfigurasi router dihapus.", "success");
          refreshSystemDiagnostics();
        } catch (error) {
          setWifiStatus(error.message || "Gagal menghapus konfigurasi WiFi.", "error");
        } finally {
          button.disabled = false;
        }
      });

      const mqttForm = $("mqttConfigForm");
      if (mqttForm) mqttForm.addEventListener("submit", async (ev) => {
        ev.preventDefault(); const status = $("mqttFormStatus");
        const body = new URLSearchParams({host: $("mqttHostInput").value, port: $("mqttPortInput").value, user: $("mqttUserInput").value, password: $("mqttPasswordInput").value});
        status.textContent = "Menyimpan konfigurasi MQTT...";
        try { const r = await fetch("/api/mqtt/config", {method:"POST", headers:{"Content-Type":"application/x-www-form-urlencoded"}, body}); const data=await r.json(); status.textContent=data.message || data.error || (r.ok?"Tersimpan":"Gagal menyimpan"); if(r.ok) { $("mqttPasswordInput").value=""; setTimeout(refreshSystemDiagnostics,1200); } }
        catch (_) { status.textContent="Tidak dapat menghubungi ESP8266."; }
      });

      // Telemetry, WiFi & MQTT fetchers
      async function refreshSystemDiagnostics() {
        try {
          const [health, wifi, mqtt, dev] = await Promise.all([
            fetch("/api/system/health", { cache: "no-store" }).then(r => r.ok ? r.json() : null).catch(() => null),
            fetch("/api/wifi/config", { cache: "no-store" }).then(r => r.ok ? r.json() : null).catch(() => null),
            fetch("/api/mqtt/config", { cache: "no-store" }).then(r => r.ok ? r.json() : null).catch(() => null),
            fetch("/api/device/config", { cache: "no-store" }).then(r => r.ok ? r.json() : null).catch(() => null)
          ]);

          if (health) {
            $("liveIP").textContent = health.ip || "--";
            $("liveRSSI").textContent = health.wifiConnected ? `${health.rssi} dBm` : "Offline";
            $("liveChannel").textContent = health.wifiConnected ? `CH ${health.wifiChannel}` : "--";
            $("liveClients").textContent = `${health.apClients ?? 0} klien`;
            $("liveHeap").textContent = health.freeHeap ? `${(health.freeHeap / 1024).toFixed(1)} KB` : "--";
            const sec = Number(health.uptimeSeconds) || 0;
            $("liveUptime").textContent = `${Math.floor(sec / 3600)}j ${Math.floor((sec % 3600) / 60)}m`;
            $("liveChip").textContent = health.chipModel || "ESP8266";
            $("liveCloudState").textContent = `WiFi ${health.wifiConnected ? "OK" : "OFF"} · MQTT ${health.mqttConnected ? "OK" : "OFF"}`;
          }

          if (wifi) {
            $("wifiConnectionText").textContent = wifi.connected ? "Terhubung" : "Offline";
            $("wifiCurrentSSID").textContent = wifi.ssid || "Belum diatur";
            $("wifiCurrentIP").textContent = wifi.ip || "--";
            $("wifiCurrentRSSI").textContent = wifi.connected ? `${wifi.rssi} dBm` : "--";
            const pill = $("wifiStatePill");
            if (pill) { pill.dataset.state = wifi.connected ? "connected" : "offline"; pill.textContent = wifi.connected ? "TERHUBUNG" : "OFFLINE"; }
          }

          if (mqtt) {
            $("mqttConnectionText").textContent = mqtt.connected ? "Terhubung" : "Offline";
            $("mqttBrokerText").textContent = `${mqtt.host || "EMQX"}:${mqtt.port || 8883}`;
            if (mqtt.host) $("mqttHostInput").value = mqtt.host;
            if (mqtt.user) $("mqttUserInput").value = mqtt.user;
            const pill = $("mqttStatePill");
            if (pill) { pill.dataset.state = mqtt.connected ? "connected" : "offline"; pill.textContent = mqtt.connected ? "TERHUBUNG" : "OFFLINE"; }
          }

          if (dev) {
            $("deviceMac").textContent = dev.mac || "--";
            if (!$("deviceNameInput").value) $("deviceNameInput").value = dev.name || "";
          }
        } catch (_) {}
      }

      $("refreshSystemLive")?.addEventListener("click", refreshSystemDiagnostics);
      $("tabMonitor")?.addEventListener("click", refreshSystemDiagnostics);
      refreshSystemDiagnostics();
    });
  </script>
</body>
</html>

)NOVIA_R9_HTML";
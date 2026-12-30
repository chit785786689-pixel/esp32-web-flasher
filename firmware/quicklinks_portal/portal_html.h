#pragma once
#include <Arduino.h>

// MYM Quick-Links ESP32 Portal UI v2.0.0 (100% self-contained offline HTML/CSS/SVG/JS)
const char PORTAL_HTML[] PROGMEM = R"QL_PORTAL(
<!DOCTYPE html>
<html lang="my">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0, viewport-fit=cover" />
  <title>Quick Links - အမြန်ဖွင့်ရန်</title>
  <style>
    :root {
      --bg: #f3f5f9;
      --surface: #ffffff;
      --surface-hover: #f9fbff;
      --pill-bg: #f1f5f9;
      --pill-hover: #e2e8f0;
      --text: #111827;
      --muted: #6b7280;
      --border: #e5e7eb;
      --shadow: 0 2px 8px rgba(15, 23, 42, 0.06);
      --icon-bg: #f3f4f6;
      --accent: #2563eb;
      --accent-fg: #ffffff;
      --ok: #16a34a;
      --warn: #d97706;
      --err: #dc2626;
      --warn-bg: #fffbeb;
      --warn-border: #fde68a;
      --warn-text: #92400e;
      --toast-bg: #111827;
      --toast-text: #ffffff;
    }

    @media (prefers-color-scheme: dark) {
      :root:not([data-theme="light"]) {
        --bg: #0f172a;
        --surface: #1e293b;
        --surface-hover: #273549;
        --pill-bg: #0f172a;
        --pill-hover: #334155;
        --text: #f8fafc;
        --muted: #94a3b8;
        --border: #334155;
        --shadow: 0 2px 8px rgba(0, 0, 0, 0.28);
        --icon-bg: #0f172a;
        --accent: #3b82f6;
        --accent-fg: #ffffff;
        --ok: #22c55e;
        --warn: #f59e0b;
        --err: #f87171;
        --warn-bg: #292111;
        --warn-border: #78350f;
        --warn-text: #fde68a;
        --toast-bg: #f8fafc;
        --toast-text: #0f172a;
      }
    }

    :root[data-theme="dark"] {
      --bg: #0f172a;
      --surface: #1e293b;
      --surface-hover: #273549;
      --pill-bg: #0f172a;
      --pill-hover: #334155;
      --text: #f8fafc;
      --muted: #94a3b8;
      --border: #334155;
      --shadow: 0 2px 8px rgba(0, 0, 0, 0.28);
      --icon-bg: #0f172a;
      --accent: #3b82f6;
      --accent-fg: #ffffff;
      --ok: #22c55e;
      --warn: #f59e0b;
      --err: #f87171;
      --warn-bg: #292111;
      --warn-border: #78350f;
      --warn-text: #fde68a;
      --toast-bg: #f8fafc;
      --toast-text: #0f172a;
    }

    * { box-sizing: border-box; margin: 0; padding: 0; -webkit-tap-highlight-color: transparent; }

    body {
      background: var(--bg);
      color: var(--text);
      font-family: system-ui, -apple-system, "Segoe UI", Roboto, "Noto Sans Myanmar", sans-serif;
      min-height: 100dvh;
      padding: 16px 14px 48px;
      line-height: 1.5;
      transition: background-color 0.2s ease, color 0.2s ease;
    }

    .wrapper { max-width: 600px; margin: 0 auto; display: flex; flex-direction: column; gap: 12px; }

    header {
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 10px;
      padding: 4px 2px;
    }

    .header-title { min-width: 0; }
    .header-title h1 { font-size: 1.3rem; font-weight: 700; white-space: nowrap; }
    .header-title p { font-size: 0.78rem; color: var(--muted); margin-top: 2px; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }

    .header-actions { display: flex; align-items: center; gap: 8px; flex-shrink: 0; }

    .btn-pill {
      display: inline-flex;
      align-items: center;
      gap: 6px;
      padding: 8px 12px;
      border-radius: 12px;
      border: 1px solid var(--border);
      background: var(--surface);
      color: var(--text);
      font-size: 0.78rem;
      font-weight: 600;
      cursor: pointer;
      box-shadow: var(--shadow);
      max-width: 150px;
    }
    .btn-pill span.lbl { overflow: hidden; text-overflow: ellipsis; white-space: nowrap; }
    .btn-pill:active, .theme-btn:active, .btn-small:active { transform: scale(0.95); }

    .dot { width: 8px; height: 8px; border-radius: 50%; flex-shrink: 0; background: var(--warn); }
    .dot.ok { background: var(--ok); }

    .theme-btn {
      width: 36px;
      height: 36px;
      border-radius: 12px;
      border: 1px solid var(--border);
      background: var(--surface);
      color: var(--text);
      display: inline-flex;
      align-items: center;
      justify-content: center;
      cursor: pointer;
      box-shadow: var(--shadow);
      flex-shrink: 0;
    }

    .wifi-card {
      background: var(--surface);
      border: 1px solid var(--border);
      border-radius: 16px;
      padding: 13px 14px;
      box-shadow: var(--shadow);
      display: flex;
      flex-wrap: wrap;
      align-items: center;
      justify-content: space-between;
      gap: 10px;
    }
    .wifi-left { display: flex; align-items: center; gap: 11px; min-width: 0; flex: 1; }
    .wifi-icon-box {
      width: 40px;
      height: 40px;
      border-radius: 12px;
      border: 1px solid var(--border);
      background: var(--bg);
      display: flex;
      align-items: center;
      justify-content: center;
      flex-shrink: 0;
      color: var(--warn);
    }
    .wifi-icon-box.ok { color: var(--ok); }
    .wifi-meta { min-width: 0; }
    .wifi-title { font-size: 0.88rem; font-weight: 700; }
    .wifi-sub { font-size: 0.76rem; color: var(--muted); margin-top: 2px; word-break: break-word; }

    .btn-small {
      padding: 7px 12px;
      border-radius: 10px;
      border: 1px solid var(--border);
      background: var(--bg);
      color: var(--text);
      font-size: 0.76rem;
      font-weight: 600;
      cursor: pointer;
      flex-shrink: 0;
    }

    .search-wrap { position: relative; }
    .search-wrap svg {
      position: absolute;
      left: 13px;
      top: 50%;
      transform: translateY(-50%);
      color: var(--muted);
      pointer-events: none;
    }
    .search-input {
      width: 100%;
      padding: 10px 14px 10px 38px;
      border-radius: 14px;
      border: 1px solid var(--border);
      background: var(--surface);
      color: var(--text);
      font-size: 0.88rem;
      outline: none;
    }
    .search-input:focus { border-color: var(--accent); }

    .container { display: flex; flex-direction: column; gap: 11px; }

    .card-group {
      background: var(--surface);
      border-radius: 16px;
      box-shadow: var(--shadow);
      border: 1px solid var(--border);
      overflow: hidden;
    }

    .link-card {
      display: flex;
      align-items: center;
      gap: 14px;
      padding: 13px 15px;
      text-decoration: none;
      color: var(--text);
    }
    .link-card:hover { background: var(--surface-hover); }
    .link-card:active { background: var(--pill-bg); }

    .icon-box {
      width: 48px;
      height: 48px;
      flex-shrink: 0;
      display: flex;
      align-items: center;
      justify-content: center;
      border-radius: 13px;
      overflow: hidden;
      background: var(--icon-bg);
      border: 1px solid var(--border);
    }
    .icon-box svg { width: 34px; height: 34px; display: block; }

    .card-text { flex: 1; min-width: 0; }
    .label { font-size: 0.98rem; font-weight: 600; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }
    .sublabel { font-size: 0.78rem; color: var(--muted); margin-top: 2px; white-space: nowrap; overflow: hidden; text-overflow: ellipsis; }

    .chevron { width: 18px; height: 18px; color: var(--muted); flex-shrink: 0; opacity: 0.75; }

    .alt-links { display: flex; flex-wrap: wrap; gap: 7px; padding: 0 14px 13px 14px; }
    @media (min-width: 520px) { .alt-links { padding-left: 76px; } }

    .alt-pill {
      display: inline-flex;
      align-items: center;
      padding: 5px 11px;
      border-radius: 999px;
      background: var(--pill-bg);
      color: var(--text);
      border: 1px solid var(--border);
      text-decoration: none;
      font-size: 0.75rem;
      font-weight: 500;
    }
    .alt-pill:hover { background: var(--pill-hover); }

    .device-note {
      padding: 13px 15px;
      border-radius: 14px;
      background: var(--surface);
      border: 1px solid var(--border);
      font-size: 0.8rem;
      color: var(--muted);
      line-height: 1.65;
    }
    .device-note.warn { background: var(--warn-bg); border-color: var(--warn-border); color: var(--warn-text); }
    .device-note strong { color: var(--text); }
    .device-note.warn strong { color: var(--warn-text); }
    code { font-family: ui-monospace, SFMono-Regular, Menlo, monospace; }

    /* Modal */
    .modal-bg {
      position: fixed;
      inset: 0;
      z-index: 50;
      background: rgba(0, 0, 0, 0.58);
      display: none;
      align-items: center;
      justify-content: center;
      padding: 16px;
    }
    .modal-bg.open { display: flex; }
    .modal {
      width: 100%;
      max-width: 440px;
      max-height: 90dvh;
      background: var(--surface);
      border: 1px solid var(--border);
      border-radius: 18px;
      overflow: hidden;
      display: flex;
      flex-direction: column;
      box-shadow: 0 20px 40px rgba(0, 0, 0, 0.35);
    }
    .modal-head {
      display: flex;
      align-items: center;
      justify-content: space-between;
      padding: 14px 16px;
      border-bottom: 1px solid var(--border);
    }
    .modal-head h2 { font-size: 0.98rem; font-weight: 700; }
    .modal-head p { font-size: 0.75rem; color: var(--muted); margin-top: 2px; }
    .close-btn {
      background: transparent;
      border: none;
      color: var(--text);
      padding: 6px;
      cursor: pointer;
      border-radius: 8px;
    }
    .modal-body { padding: 14px 16px; overflow-y: auto; display: flex; flex-direction: column; gap: 12px; }

    .scan-row { display: flex; align-items: center; justify-content: space-between; font-size: 0.78rem; color: var(--muted); }
    .scan-btn { background: none; border: none; color: var(--accent); font-weight: 600; font-size: 0.78rem; cursor: pointer; }

    .net-list { display: flex; flex-direction: column; gap: 6px; max-height: 190px; overflow-y: auto; }
    .net-item {
      width: 100%;
      display: flex;
      align-items: center;
      justify-content: space-between;
      gap: 8px;
      padding: 9px 12px;
      border-radius: 11px;
      border: 1px solid var(--border);
      background: var(--bg);
      color: var(--text);
      font-size: 0.82rem;
      text-align: left;
      cursor: pointer;
    }
    .net-item:hover { border-color: var(--accent); }
    .net-name { font-weight: 600; overflow: hidden; text-overflow: ellipsis; white-space: nowrap; }
    .net-meta { font-size: 0.72rem; color: var(--muted); flex-shrink: 0; font-family: ui-monospace, monospace; }

    .form-group { display: flex; flex-direction: column; gap: 5px; }
    .form-group label { font-size: 0.76rem; font-weight: 600; }
    .input {
      width: 100%;
      padding: 9px 12px;
      border-radius: 11px;
      border: 1px solid var(--border);
      background: var(--bg);
      color: var(--text);
      font-size: 0.86rem;
      outline: none;
    }
    .input:focus { border-color: var(--accent); }
    .pass-wrap { position: relative; }
    .pass-wrap .input { padding-right: 64px; }
    .pass-toggle {
      position: absolute;
      right: 10px;
      top: 50%;
      transform: translateY(-50%);
      background: none;
      border: none;
      color: var(--muted);
      font-size: 0.74rem;
      cursor: pointer;
    }

    .btn-row { display: flex; gap: 8px; margin-top: 4px; }
    .btn-primary {
      flex: 1;
      padding: 10px 14px;
      border-radius: 11px;
      border: none;
      background: var(--accent);
      color: var(--accent-fg);
      font-size: 0.82rem;
      font-weight: 700;
      cursor: pointer;
    }
    .btn-primary:disabled { opacity: 0.6; cursor: not-allowed; }
    .btn-danger {
      padding: 10px 13px;
      border-radius: 11px;
      border: 1px solid var(--border);
      background: var(--bg);
      color: var(--err);
      font-size: 0.8rem;
      font-weight: 600;
      cursor: pointer;
    }
    .hidden { display: none !important; }

    .toast {
      position: fixed;
      left: 50%;
      bottom: 20px;
      transform: translateX(-50%) translateY(18px);
      background: var(--toast-bg);
      color: var(--toast-text);
      padding: 10px 16px;
      border-radius: 999px;
      font-size: 0.8rem;
      box-shadow: 0 8px 24px rgba(0, 0, 0, 0.28);
      opacity: 0;
      pointer-events: none;
      transition: opacity 0.2s ease, transform 0.2s ease;
      max-width: calc(100% - 28px);
      text-align: center;
      z-index: 99;
    }
    .toast.show { opacity: 1; transform: translateX(-50%) translateY(0); }
  </style>
</head>
<body>
  <div class="wrapper">
    <header>
      <div class="header-title">
        <h1>Quick Links</h1>
        <p>အက်ပ်နှင့် ဝဘ်ဆိုက်များ အမြန်ဖွင့်ရန်</p>
      </div>
      <div class="header-actions">
        <button type="button" class="btn-pill" id="open-wifi-btn">
          <span class="dot" id="wifi-dot"></span>
          <span class="lbl" id="wifi-btn-label">Wi-Fi ချိတ်ရန်</span>
        </button>
        <button type="button" class="theme-btn" id="theme-toggle" aria-label="အလင်း / အမှောင် ပြောင်းရန်" title="အလင်း / အမှောင် ပြောင်းရန်">
          <svg id="theme-icon" width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
            <path d="M21 12.79A9 9 0 1 1 11.21 3 7 7 0 0 0 21 12.79z"></path>
          </svg>
        </button>
      </div>
    </header>

    <section class="wifi-card">
      <div class="wifi-left">
        <div class="wifi-icon-box" id="wifi-icon-box">
          <svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round" stroke-linejoin="round">
            <path d="M5 12.55a11 11 0 0 1 14.08 0"></path>
            <path d="M1.42 9a16 16 0 0 1 21.16 0"></path>
            <path d="M8.53 16.11a6 6 0 0 1 6.95 0"></path>
            <circle cx="12" cy="20" r="1"></circle>
          </svg>
        </div>
        <div class="wifi-meta">
          <div class="wifi-title" id="wifi-status-title">Offline Mode (အင်တာနက် မချိတ်ရသေးပါ)</div>
          <div class="wifi-sub" id="wifi-status-sub">အိမ်/ဆိုင် 2.4GHz Wi-Fi ချိတ်လိုက်ရင် MYM-QuickLinks ကနေ အင်တာနက်ပါ သုံးနိုင်ပါမယ်</div>
        </div>
      </div>
      <button type="button" class="btn-small" id="status-wifi-action">Wi-Fi ချိန်မည်</button>
    </section>

    <div class="device-note" id="device-note"></div>

    <div class="search-wrap">
      <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
        <circle cx="11" cy="11" r="8"></circle>
        <line x1="21" y1="21" x2="16.65" y2="16.65"></line>
      </svg>
      <input id="search-input" class="search-input" type="search" placeholder="App ရှာရန် (ဥပမာ EasyShare, Gmail, Settings)..." />
    </div>

    <main class="container" id="link-list"></main>

    <div class="device-note">
      <strong>Wi-Fi Internet Sharing (NAPT):</strong> ESP32 ကို 2.4GHz Router Wi-Fi တစ်ခုနဲ့ ချိတ်ထားရင် <code>MYM-QuickLinks</code> Wi-Fi ကနေ အင်တာနက် တိုက်ရိုက်သုံးနိုင်ပြီး၊ Portal ကို <code>http://192.168.4.1/</code> မှ အချိန်မရွေး ပြန်ဖွင့်နိုင်ပါသည်။ (5GHz Wi-Fi မရပါ — 2.4GHz သာ ရပါသည်။)
    </div>
  </div>

  <!-- Wi-Fi Setup Modal -->
  <div class="modal-bg" id="wifi-modal">
    <div class="modal">
      <div class="modal-head">
        <div>
          <h2>Wi-Fi ချိတ်ဆက်ရန် (Internet Sharing)</h2>
          <p>2.4GHz Wi-Fi ရွေးပြီး Password ထည့်ပါ</p>
        </div>
        <button type="button" class="close-btn" id="close-wifi-modal" aria-label="Close">
          <svg width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
            <line x1="18" y1="6" x2="6" y2="18"></line><line x1="6" y1="6" x2="18" y2="18"></line>
          </svg>
        </button>
      </div>
      <div class="modal-body">
        <div class="scan-row">
          <span>အနီးအနားရှိ 2.4GHz Wi-Fi များ</span>
          <button type="button" class="scan-btn" id="scan-wifi-btn">ပြန်ရှာမည် (Scan)</button>
        </div>
        <div class="net-list" id="wifi-networks">
          <div style="font-size:0.78rem;color:var(--muted);padding:8px 2px;">Scan နှိပ်ပြီး 2.4GHz Wi-Fi ရှာနိုင်ပါတယ်</div>
        </div>
        <form id="wifi-form" style="display:flex;flex-direction:column;gap:10px;padding-top:8px;border-top:1px solid var(--border);">
          <div class="form-group">
            <label for="wifi-ssid">Wi-Fi နာမည် (SSID)</label>
            <input id="wifi-ssid" class="input" type="text" maxlength="32" required placeholder="ဥပမာ Shop-WiFi-2.4G" />
          </div>
          <div class="form-group">
            <label for="wifi-pass">Wi-Fi Password</label>
            <div class="pass-wrap">
              <input id="wifi-pass" class="input" type="password" maxlength="64" placeholder="Open Wi-Fi ဆို ဗလာထားပါ" />
              <button type="button" class="pass-toggle" id="toggle-pass-btn">ပြရန်</button>
            </div>
          </div>
          <div class="btn-row">
            <button type="submit" class="btn-primary" id="connect-wifi-submit">ချိတ်ဆက်ပြီး Internet မျှဝေမည်</button>
            <button type="button" class="btn-danger hidden" id="disconnect-wifi-btn">ဖြုတ်မည်</button>
          </div>
        </form>
      </div>
    </div>
  </div>

  <div class="toast" id="toast" role="status" aria-live="polite"></div>

  <script>
    const ua = navigator.userAgent || "";
    const isAndroid = /Android/i.test(ua);
    const isWebView = /; wv\)|CaptiveNetworkSupport|FBAN|FBAV|Instagram|Line\/|Viber|Telegram/i.test(ua);

    const icons = {
      activitylauncher: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><rect width="48" height="48" rx="12" fill="#2563EB"/><path d="M33.5 14.5c-4.8.5-9.5 3.2-13.2 7.8l-5.3.9 3.6 3.6-2.6 5.2 5.2-2.6 3.6 3.6.9-5.3c4.6-3.7 7.3-8.4 7.8-13.2z" fill="#FFFFFF"/><circle cx="27.5" cy="20.5" r="2.3" fill="#2563EB"/></svg>`,
      galaxystore: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><rect width="48" height="48" rx="12" fill="#E11D48"/><path d="M16 19v-2a8 8 0 0 1 16 0v2" fill="none" stroke="#FFFFFF" stroke-width="3" stroke-linecap="round"/><rect x="11" y="19" width="26" height="19" rx="5" fill="#FFFFFF"/><path d="M24 23.5l1.6 3.4 3.6.5-2.6 2.5.6 3.6-3.2-1.7-3.2 1.7.6-3.6-2.6-2.5 3.6-.5z" fill="#E11D48"/></svg>`,
      easyshare: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><rect width="48" height="48" rx="12" fill="#00C853"/><path d="M13 21l8-8v5h12v6H21v5l-8-8z" fill="#FFFFFF"/><path d="M35 27l-8 8v-5H15v-6h12v-5l8 8z" fill="#E8F5E9" opacity="0.92"/></svg>`,
      oppoclone: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><rect width="48" height="48" rx="12" fill="#10B981"/><rect x="10" y="12" width="13" height="22" rx="3" fill="#FFFFFF" opacity="0.88"/><rect x="25" y="14" width="13" height="22" rx="3" fill="#FFFFFF"/><path d="M20 23h8m0 0-3-3m3 3-3 3" fill="none" stroke="#059669" stroke-width="2.8" stroke-linecap="round" stroke-linejoin="round"/></svg>`,
      mifiles: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><rect width="48" height="48" rx="12" fill="#FF9800"/><path d="M10 15c0-2.2 1.8-4 4-4h7l3 4h10c2.2 0 4 1.8 4 4v14c0 2.2-1.8 4-4 4H14c-2.2 0-4-1.8-4-4V15z" fill="#FFFFFF"/><rect x="15" y="21" width="18" height="3.2" rx="1.6" fill="#FF9800"/><rect x="15" y="27" width="12" height="3.2" rx="1.6" fill="#FFB74D"/></svg>`,
      samsungfiles: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><rect width="48" height="48" rx="12" fill="#F59E0B"/><path d="M9 16c0-2.2 1.8-4 4-4h8l3 3.5h11c2.2 0 4 1.8 4 4V33c0 2.2-1.8 4-4 4H13c-2.2 0-4-1.8-4-4V16z" fill="#FEF3C7"/><path d="M9 21h30v12c0 2.2-1.8 4-4 4H13c-2.2 0-4-1.8-4-4V21z" fill="#FFFFFF"/><circle cx="24" cy="29" r="3.5" fill="#F59E0B"/></svg>`,
      gmail: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><rect width="48" height="48" rx="12" fill="#FFFFFF"/><path d="M10 35V17l14 10.5L38 17v18a2 2 0 0 1-2 2h-5V24.5L24 30l-7-5.5V37h-5a2 2 0 0 1-2-2z" fill="#EA4335"/><path d="M10 17v18a2 2 0 0 0 2 2h5V24.5L10 17z" fill="#4285F4"/><path d="M38 17v18a2 2 0 0 1-2 2h-5V24.5L38 17z" fill="#34A853"/><path d="M10 16.5A3.5 3.5 0 0 1 15.6 13.7L24 20l8.4-6.3A3.5 3.5 0 0 1 38 16.5v1.2L24 28.2 10 17.7v-1.2z" fill="#EA4335"/></svg>`,
      shareme: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><rect width="48" height="48" rx="12" fill="#0099FF"/><path d="M16.5 30.5c-3.6 0-6.5-2.9-6.5-6.5s2.9-6.5 6.5-6.5c2.5 0 4.8 1.5 6.2 3.8l2.6 4.4c1.4 2.3 3.7 3.8 6.2 3.8 3.6 0 6.5-2.9 6.5-6.5s-2.9-6.5-6.5-6.5c-1.8 0-3.4.7-4.6 1.9" fill="none" stroke="#FFFFFF" stroke-width="3.6" stroke-linecap="round"/><path d="M21.1 28.6c-1.2 1.2-2.8 1.9-4.6 1.9" fill="none" stroke="#FFFFFF" stroke-width="3.6" stroke-linecap="round"/></svg>`,
      getapps: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><rect width="48" height="48" rx="12" fill="#FFFFFF"/><path d="M10 22c0-7.7 6.3-14 14-14v7c-3.9 0-7 3.1-7 7h-7z" fill="#EF5350"/><path d="M24 8c7.7 0 14 6.3 14 14h-7c0-3.9-3.1-7-7-7V8z" fill="#29B6F6"/><path d="M38 26c0 7.7-6.3 14-14 14v-7c3.9 0 7-3.1 7-7h7z" fill="#7E57C2"/><path d="M24 40c-7.7 0-14-6.3-14-14h7c0 3.9 3.1 7 7 7v7z" fill="#26A69A"/><path d="M24 16v12m0 0-5-5m5 5 5-5" fill="none" stroke="#00BFA5" stroke-width="3.2" stroke-linecap="round" stroke-linejoin="round"/></svg>`,
      poco: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><rect width="48" height="48" rx="12" fill="#FFD400"/><rect x="11" y="11" width="11" height="11" rx="3" fill="#18181B"/><rect x="26" y="11" width="11" height="11" rx="3" fill="#18181B"/><rect x="11" y="26" width="11" height="11" rx="3" fill="#18181B"/><circle cx="31.5" cy="31.5" r="5.5" fill="#18181B"/></svg>`,
      settings: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><rect width="48" height="48" rx="12" fill="#475569"/><path d="M24 16.5a7.5 7.5 0 1 0 0 15 7.5 7.5 0 0 0 0-15zm0 11a3.5 3.5 0 1 1 0-7 3.5 3.5 0 0 1 0 7z" fill="#F8FAFC"/><path d="M36.3 25.7c.1-.6.2-1.1.2-1.7s-.1-1.1-.2-1.7l3-2.3a.7.7 0 0 0 .2-.9l-2.8-4.9a.7.7 0 0 0-.9-.3l-3.5 1.4a12.6 12.6 0 0 0-2.9-1.7l-.5-3.7a.7.7 0 0 0-.7-.6h-5.6a.7.7 0 0 0-.7.6l-.5 3.7a12.6 12.6 0 0 0-2.9 1.7l-3.5-1.4a.7.7 0 0 0-.9.3l-2.8 4.9a.7.7 0 0 0 .2.9l3 2.3c-.1.6-.2 1.1-.2 1.7s.1 1.1.2 1.7l-3 2.3a.7.7 0 0 0-.2.9l2.8 4.9c.2.3.6.4.9.3l3.5-1.4c.9.7 1.9 1.3 2.9 1.7l.5 3.7c.1.3.4.6.7.6h5.6c.4 0 .7-.3.7-.6l.5-3.7c1-.4 2-1 2.9-1.7l3.5 1.4c.3.1.7 0 .9-.3l2.8-4.9a.7.7 0 0 0-.2-.9l-3-2.3zM24 31a7 7 0 1 1 0-14 7 7 0 0 1 0 14z" fill="#E2E8F0"/></svg>`,
      security: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><path d="M24 4l16 6v12c0 10-6.5 18-16 22C14.5 40 8 32 8 22V10z" fill="#2563EB"/><path d="M16 24l6 6 11-12" fill="none" stroke="#FFFFFF" stroke-width="4" stroke-linecap="round" stroke-linejoin="round"/></svg>`,
      secondspace: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><rect x="6" y="5" width="24" height="31" rx="5" fill="#A5B4FC"/><rect x="18" y="13" width="24" height="31" rx="5" fill="#4F46E5"/><circle cx="30" cy="24" r="4.5" fill="#FFFFFF"/><path d="M22.5 37c0-10 15-10 15 0z" fill="#FFFFFF"/></svg>`,
      google: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><path fill="#EA4335" d="M24 9.5c3.54 0 6.71 1.22 9.21 3.6l6.85-6.85C35.9 2.38 30.47 0 24 0 14.62 0 6.51 5.38 2.56 13.22l7.98 6.19C12.43 13.72 17.74 9.5 24 9.5z"/><path fill="#4285F4" d="M46.98 24.55c0-1.57-.15-3.09-.38-4.55H24v9.02h12.94c-.58 2.96-2.26 5.48-4.78 7.18l7.73 6c4.51-4.18 7.09-10.36 7.09-17.65z"/><path fill="#FBBC05" d="M10.53 28.59c-.48-1.45-.76-2.99-.76-4.59s.27-3.14.76-4.59l-7.98-6.19C.92 16.46 0 20.12 0 24c0 3.88.92 7.54 2.56 10.78l7.97-6.19z"/><path fill="#34A853" d="M24 48c6.48 0 11.93-2.13 15.89-5.81l-7.73-6c-2.15 1.45-4.92 2.3-8.16 2.3-6.26 0-11.57-4.22-13.47-9.91l-7.98 6.19C6.51 42.62 14.62 48 24 48z"/></svg>`,
      chrome: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><circle cx="24" cy="24" r="22" fill="#FFFFFF"/><path fill="#EA4335" d="M24 2C15.9 2 8.8 6.4 5 13l9.5 16.4L24 13h19.1C39.4 6.4 32.2 2 24 2z"/><path fill="#34A853" d="M5 13C3.1 16.2 2 20 2 24c0 11.4 8.7 20.8 19.8 21.9l9.5-16.4L24 35 14.5 29.4 5 13z"/><path fill="#FBBC05" d="M24 13l9.5 5.5v11L21.8 45.9c.7.1 1.5.1 2.2.1 12.2 0 22-9.8 22-22 0-4-1.1-7.8-2.9-11H24z"/><circle cx="24" cy="24" r="10" fill="#FFFFFF"/><circle cx="24" cy="24" r="7.5" fill="#4285F4"/></svg>`,
      maps: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><path fill="#34A853" d="M24 4C15.7 4 9 10.7 9 19c0 10.7 12.9 22.8 14.2 24 .5.5 1.2.5 1.7 0C26.1 41.8 39 29.7 39 19c0-8.3-6.7-15-15-15z"/><path fill="#4285F4" d="M24 4c-4.7 0-8.9 2.2-11.6 5.5l7.2 6C20.7 14 22.3 13 24 13c3.3 0 6 2.7 6 6 0 1.4-.5 2.7-1.3 3.7l7.1 6C37.8 25.8 39 22.5 39 19c0-8.3-6.7-15-15-15z"/><path fill="#EA4335" d="M12.4 9.5C10.3 12.1 9 15.4 9 19c0 3.7 1.5 7.4 3.7 10.7l6.9-5.8c-.9-1.1-1.6-2.5-1.6-4.9 0-1.3.4-2.5 1.1-3.5l-6.7-6z"/><path fill="#FBBC05" d="M12.7 29.7c3.6 5.5 8.5 10.5 10.5 13.3.5.5 1.2.5 1.7 0 2.5-3.4 7.7-8.7 10.9-14.3l-7.1-6C27.6 24.1 25.9 25 24 25c-1.8 0-3.4-.8-4.4-2.1l-6.9 6.8z"/><circle cx="24" cy="19" r="5.5" fill="#FFFFFF"/></svg>`,
      youtube: `<svg viewBox="0 0 48 48" xmlns="http://www.w3.org/2000/svg"><rect x="4" y="10" width="40" height="28" rx="8" fill="#FF0000"/><polygon points="20,17 32,24 20,31" fill="#FFFFFF"/></svg>`
    };

    const ACT_PKG = "de.szalkowski.activitylauncher";
    const ACT_PLAY_FALLBACK = encodeURIComponent("https://play.google.com/store/apps/details?id=" + ACT_PKG);

    const storeIntents = {
      vivo: `intent://details?id=${ACT_PKG}#Intent;scheme=market;package=com.vivo.appstore;S.browser_fallback_url=${ACT_PLAY_FALLBACK};end`,
      vivoBbk: `intent://details?id=${ACT_PKG}#Intent;scheme=market;package=com.bbk.appstore;S.browser_fallback_url=${ACT_PLAY_FALLBACK};end`,
      oppo: `intent://details?id=${ACT_PKG}#Intent;scheme=market;package=com.heytap.market;S.browser_fallback_url=${ACT_PLAY_FALLBACK};end`,
      oppoOld: `intent://details?id=${ACT_PKG}#Intent;scheme=market;package=com.oppo.market;S.browser_fallback_url=${ACT_PLAY_FALLBACK};end`,
      xiaomi: `intent://details?id=${ACT_PKG}#Intent;scheme=mimarket;action=android.intent.action.VIEW;package=com.xiaomi.mipicks;S.browser_fallback_url=${ACT_PLAY_FALLBACK};end`,
      samsung: `intent://ProductDetail/${ACT_PKG}#Intent;scheme=samsungapps;package=com.sec.android.app.samsungapps;S.browser_fallback_url=${ACT_PLAY_FALLBACK};end`,
      market: `market://details?id=${ACT_PKG}`,
      openApp: `intent://${ACT_PKG}/#Intent;scheme=android-app;package=${ACT_PKG};S.browser_fallback_url=${ACT_PLAY_FALLBACK};end`
    };

    function detectActivityLauncherTarget() {
      if (/vivo|iqoo|\bV\d{4}[A-Z]?\b/i.test(ua)) return { label: "vivo V-Appstore တန်းဖွင့်မည်", url: storeIntents.vivo };
      if (/oppo|cph\d+|realme|rmx\d+|oneplus/i.test(ua)) return { label: "OPPO App Market တန်းဖွင့်မည်", url: storeIntents.oppo };
      if (/xiaomi|redmi|poco|miui|\b2\d{3}\d+[a-z]\b|\bM2\d{3}/i.test(ua)) return { label: "Xiaomi GetApps တန်းဖွင့်မည်", url: storeIntents.xiaomi };
      if (/samsung|sm-[a-z0-9]+/i.test(ua)) return { label: "Galaxy Store တန်းဖွင့်မည်", url: storeIntents.samsung };
      return { label: "vivo / OPPO / Xiaomi / Samsung Store တန်းဖွင့်မည်", url: storeIntents.market };
    }
    const actTarget = detectActivityLauncherTarget();

    const links = [
      {
        title: "Activity Launcher",
        subtitle: `${actTarget.label} (${ACT_PKG})`,
        url: actTarget.url,
        icon: icons.activitylauncher,
        alternatives: [
          { label: "android-app", url: `android-app://${ACT_PKG}` },
          { label: "vivo Store", url: storeIntents.vivo },
          { label: "vivo (BBK)", url: storeIntents.vivoBbk },
          { label: "OPPO Market", url: storeIntents.oppo },
          { label: "OPPO (Old)", url: storeIntents.oppoOld },
          { label: "Xiaomi GetApps", url: storeIntents.xiaomi },
          { label: "Galaxy Store", url: storeIntents.samsung },
          { label: "Package", url: `intent:#Intent;package=${ACT_PKG};end` }
        ]
      },
      {
        title: "Galaxy Store",
        subtitle: "Samsung Galaxy Store ဖွင့်ရန် (com.sec.android.app.samsungapps)",
        url: "intent://MainPage#Intent;scheme=samsungapps;package=com.sec.android.app.samsungapps;S.browser_fallback_url=https%3A%2F%2Fgalaxystore.samsung.com%2F;end",
        icon: icons.galaxystore,
        alternatives: [
          { label: "android-app", url: "android-app://com.sec.android.app.samsungapps" },
          { label: "samsungapps://", url: "samsungapps://MainPage" },
          { label: "Package", url: "intent:#Intent;package=com.sec.android.app.samsungapps;end" },
          { label: "Galaxy Store Web", url: "https://galaxystore.samsung.com/" }
        ]
      },
      {
        title: "EasyShare",
        subtitle: "vivo EasyShare ဖွင့်ရန် (com.vivo.easyshare)",
        url: "intent://com.vivo.easyshare/#Intent;scheme=android-app;package=com.vivo.easyshare;S.browser_fallback_url=https%3A%2F%2Fplay.google.com%2Fstore%2Fapps%2Fdetails%3Fid%3Dcom.vivo.easyshare;end",
        icon: icons.easyshare,
        alternatives: [
          { label: "android-app", url: "android-app://com.vivo.easyshare" },
          { label: "Package", url: "intent:#Intent;package=com.vivo.easyshare;end" },
          { label: "Play Store", url: "https://play.google.com/store/apps/details?id=com.vivo.easyshare" }
        ]
      },
      {
        title: "OPPO Clone Phone",
        subtitle: "OPPO / Realme Clone Phone ဖွင့်ရန် (com.coloros.backuprestore)",
        url: "intent://com.coloros.backuprestore/#Intent;scheme=android-app;package=com.coloros.backuprestore;S.browser_fallback_url=https%3A%2F%2Fplay.google.com%2Fstore%2Fapps%2Fdetails%3Fid%3Dcom.coloros.backuprestore;end",
        icon: icons.oppoclone,
        alternatives: [
          { label: "android-app", url: "android-app://com.coloros.backuprestore" },
          { label: "Package", url: "intent:#Intent;package=com.coloros.backuprestore;end" },
          { label: "OnePlus (android-app)", url: "android-app://com.oneplus.backuprestore" },
          { label: "Play Store", url: "https://play.google.com/store/apps/details?id=com.coloros.backuprestore" }
        ]
      },
      {
        title: "Mi File Manager",
        subtitle: "Xiaomi File Manager ဖွင့်ရန် (com.mi.android.globalFileexplorer)",
        url: "intent://com.mi.android.globalFileexplorer/#Intent;scheme=android-app;package=com.mi.android.globalFileexplorer;S.browser_fallback_url=https%3A%2F%2Fplay.google.com%2Fstore%2Fapps%2Fdetails%3Fid%3Dcom.mi.android.globalFileexplorer;end",
        icon: icons.mifiles,
        alternatives: [
          { label: "android-app", url: "android-app://com.mi.android.globalFileexplorer" },
          { label: "Package", url: "intent:#Intent;package=com.mi.android.globalFileexplorer;end" },
          { label: "Play Store", url: "https://play.google.com/store/apps/details?id=com.mi.android.globalFileexplorer" }
        ]
      },
      {
        title: "Samsung My Files",
        subtitle: "Samsung My Files ဖွင့်ရန် (com.sec.android.app.myfiles)",
        url: "intent://com.sec.android.app.myfiles/#Intent;scheme=android-app;package=com.sec.android.app.myfiles;end",
        icon: icons.samsungfiles,
        alternatives: [
          { label: "android-app", url: "android-app://com.sec.android.app.myfiles" },
          { label: "Package", url: "intent:#Intent;package=com.sec.android.app.myfiles;end" }
        ]
      },
      {
        title: "Open Gmail",
        subtitle: "Gmail App / Mail ဖွင့်ရန် (com.google.android.gm)",
        url: "intent://com.google.android.gm/#Intent;scheme=android-app;package=com.google.android.gm;S.browser_fallback_url=https%3A%2F%2Fmail.google.com%2F;end",
        icon: icons.gmail,
        alternatives: [
          { label: "android-app", url: "android-app://com.google.android.gm" },
          { label: "Package", url: "intent:#Intent;package=com.google.android.gm;end" },
          { label: "Gmail Web", url: "https://mail.google.com/" }
        ]
      },
      {
        title: "ShareMe",
        subtitle: "Xiaomi ShareMe ဖွင့်ရန် (com.xiaomi.midrop)",
        url: "intent://com.xiaomi.midrop/#Intent;scheme=android-app;package=com.xiaomi.midrop;S.browser_fallback_url=https%3A%2F%2Fplay.google.com%2Fstore%2Fapps%2Fdetails%3Fid%3Dcom.xiaomi.midrop;end",
        icon: icons.shareme,
        alternatives: [
          { label: "android-app", url: "android-app://com.xiaomi.midrop" },
          { label: "Package", url: "intent:#Intent;package=com.xiaomi.midrop;end" },
          { label: "Play Store", url: "https://play.google.com/store/apps/details?id=com.xiaomi.midrop" }
        ]
      },
      {
        title: "GetApps",
        subtitle: "Xiaomi GetApps ဖွင့်ရန် (mimarket)",
        url: "intent://details?id=com.xiaomi.mipicks#Intent;scheme=mimarket;action=android.intent.action.VIEW;package=com.xiaomi.mipicks;S.browser_fallback_url=https%3A%2F%2Fglobal.app.mi.com%2F;end",
        icon: icons.getapps,
        alternatives: [
          { label: "android-app", url: "android-app://com.xiaomi.mipicks" },
          { label: "mimarket://", url: "mimarket://details?id=com.xiaomi.mipicks" },
          { label: "CN Market", url: "android-app://com.xiaomi.market" },
          { label: "GetApps Web", url: "https://global.app.mi.com/" }
        ]
      },
      {
        title: "POCO Launcher",
        subtitle: "POCO ပင်မစခရင် ဖွင့်ရန်",
        url: "intent://com.mi.android.globallauncher/#Intent;scheme=android-app;end",
        icon: icons.poco,
        alternatives: [
          { label: "android-app", url: "android-app://com.mi.android.globallauncher" },
          { label: "Package", url: "intent:#Intent;package=com.mi.android.globallauncher;end" },
          { label: "Play Store", url: "https://play.google.com/store/apps/details?id=com.mi.android.globallauncher" }
        ]
      },
      {
        title: "Open Settings",
        subtitle: "ဖုန်း Setting ဖွင့်ရန် (မပွင့်ပါက အောက်ပါ နည်းလမ်းများ စမ်းပါ)",
        url: "intent://com.android.settings/#Intent;scheme=android-app;end",
        icon: icons.settings,
        alternatives: [
          { label: "android-app", url: "android-app://com.android.settings" },
          { label: "ACTION_SETTINGS", url: "intent:#Intent;action=android.settings.SETTINGS;end" },
          { label: "Package", url: "intent:#Intent;package=com.android.settings;end" }
        ]
      },
      {
        title: "Security",
        subtitle: "Xiaomi Security ဖွင့်ရန် (com.miui.securitycenter)",
        url: "intent://com.miui.securitycenter/#Intent;scheme=android-app;package=com.miui.securitycenter;end",
        icon: icons.security,
        alternatives: [
          { label: "android-app", url: "android-app://com.miui.securitycenter" },
          { label: "Package", url: "intent:#Intent;package=com.miui.securitycenter;end" }
        ]
      },
      {
        title: "Second space",
        subtitle: "Xiaomi Second space ဖွင့်ရန် (com.miui.securitycore)",
        url: "intent://com.miui.securitycore/#Intent;scheme=android-app;package=com.miui.securitycore;end",
        icon: icons.secondspace,
        alternatives: [
          { label: "android-app", url: "android-app://com.miui.securitycore" },
          { label: "Package", url: "intent:#Intent;package=com.miui.securitycore;end" }
        ]
      },
      {
        title: "Google Search",
        subtitle: "ဖုန်းထဲက Google App တန်းဖွင့်ရန် (com.google.android.googlequicksearchbox)",
        url: "intent://com.google.android.googlequicksearchbox/#Intent;scheme=android-app;package=com.google.android.googlequicksearchbox;S.browser_fallback_url=https%3A%2F%2Fwww.google.com%2F;end",
        icon: icons.google,
        alternatives: [
          { label: "android-app", url: "android-app://com.google.android.googlequicksearchbox" },
          { label: "Search Box", url: "intent:#Intent;action=android.intent.action.WEB_SEARCH;package=com.google.android.googlequicksearchbox;end" },
          { label: "Voice Search", url: "intent:#Intent;action=android.speech.action.WEB_SEARCH;package=com.google.android.googlequicksearchbox;end" },
          { label: "Package", url: "intent:#Intent;package=com.google.android.googlequicksearchbox;end" },
          { label: "Google Web", url: "https://www.google.com" }
        ]
      },
      {
        title: "Open Chrome",
        subtitle: "Chrome Browser ဖွင့်ရန် (com.android.chrome)",
        url: isAndroid
          ? "intent://com.android.chrome/#Intent;scheme=android-app;package=com.android.chrome;S.browser_fallback_url=https%3A%2F%2Fwww.google.com%2Fchrome%2F;end"
          : "https://www.google.com/chrome/",
        icon: icons.chrome,
        alternatives: [
          { label: "android-app", url: "android-app://com.android.chrome" },
          { label: "Package", url: "intent:#Intent;package=com.android.chrome;end" },
          { label: "Chrome Web", url: "https://www.google.com/chrome/" }
        ]
      },
      {
        title: "Open Maps",
        subtitle: "Google Maps မြေပုံဖွင့်ရန် (com.google.android.apps.maps)",
        url: isAndroid
          ? "intent://com.google.android.apps.maps/#Intent;scheme=android-app;package=com.google.android.apps.maps;S.browser_fallback_url=https%3A%2F%2Fmaps.google.com%2F;end"
          : "https://maps.google.com",
        icon: icons.maps,
        alternatives: [
          { label: "android-app", url: "android-app://com.google.android.apps.maps" },
          { label: "Package", url: "intent:#Intent;package=com.google.android.apps.maps;end" },
          { label: "Maps Web", url: "https://maps.google.com" }
        ]
      },
      {
        title: "YouTube",
        subtitle: "YouTube ဖွင့်ရန် (com.google.android.youtube)",
        url: isAndroid
          ? "intent://com.google.android.youtube/#Intent;scheme=android-app;package=com.google.android.youtube;S.browser_fallback_url=https%3A%2F%2Fwww.youtube.com%2F;end"
          : "https://www.youtube.com",
        icon: icons.youtube,
        alternatives: [
          { label: "android-app", url: "android-app://com.google.android.youtube" },
          { label: "Package", url: "intent:#Intent;package=com.google.android.youtube;end" },
          { label: "YouTube Web", url: "https://www.youtube.com" }
        ]
      }
    ];

    const listEl = document.getElementById("link-list");
    const searchEl = document.getElementById("search-input");
    const toastEl = document.getElementById("toast");
    let toastTimer = null;

    function showToast(msg) {
      toastEl.textContent = msg;
      toastEl.classList.add("show");
      clearTimeout(toastTimer);
      toastTimer = setTimeout(() => toastEl.classList.remove("show"), 3500);
    }

    function escapeHtml(str) {
      return String(str).replace(/[&<>"']/g, m => ({ "&":"&amp;","<":"&lt;",">":"&gt;","\"":"&quot;","'":"&#39;" }[m]));
    }

    function renderLinks() {
      const q = (searchEl.value || "").trim().toLowerCase();
      const filtered = links.filter(item =>
        !q ||
        item.title.toLowerCase().includes(q) ||
        (item.subtitle || "").toLowerCase().includes(q)
      );
      listEl.innerHTML = "";
      if (!filtered.length) {
        listEl.innerHTML = `<div class="device-note" style="text-align:center;">ရှာဖွေထားသော App မတွေ့ပါ</div>`;
        return;
      }
      filtered.forEach(item => {
        const group = document.createElement("div");
        group.className = "card-group";

        const a = document.createElement("a");
        a.className = "link-card";
        a.href = item.url;
        if (/^https?:\/\//i.test(item.url)) {
          a.target = "_blank";
          a.rel = "noopener noreferrer";
        }
        a.innerHTML = `
          <div class="icon-box">${item.icon}</div>
          <div class="card-text">
            <div class="label">${escapeHtml(item.title)}</div>
            <div class="sublabel">${escapeHtml(item.subtitle)}</div>
          </div>
          <svg class="chevron" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.2" stroke-linecap="round"><polyline points="9 18 15 12 9 6"></polyline></svg>
        `;
        group.appendChild(a);

        if (item.alternatives && item.alternatives.length) {
          const wrap = document.createElement("div");
          wrap.className = "alt-links";
          item.alternatives.forEach(alt => {
            const p = document.createElement("a");
            p.className = "alt-pill";
            p.href = alt.url;
            if (/^https?:\/\//i.test(alt.url)) {
              p.target = "_blank";
              p.rel = "noopener noreferrer";
            }
            p.textContent = alt.label;
            wrap.appendChild(p);
          });
          group.appendChild(wrap);
        }
        listEl.appendChild(group);
      });
    }

    // Device / Captive Portal Notice
    const noteEl = document.getElementById("device-note");
    if (isAndroid && isWebView) {
      noteEl.classList.add("warn");
      noteEl.innerHTML =
        "<strong>သတိပြုရန်:</strong> လက်ရှိ <strong>Sign in / In-App WebView</strong> ထဲမှာ ဖွင့်ထားလို့ App Shortcut များ ပွင့်မည်မဟုတ်ပါ။ ညာဘက်အပေါ် <strong>⋮ → Use this network as is</strong> နှိပ်ပြီး <strong>Google Chrome</strong> မှ <code>http://192.168.4.1/</code> ကို ဖွင့်ပါ။";
    } else if (isAndroid) {
      noteEl.innerHTML =
        "<strong>မှတ်ချက်:</strong> App Shortcut များ မပွင့်ပါက card အောက်ရှိ <strong>android-app / Store</strong> ခလုတ်လေးများကို စမ်းနှိပ်ကြည့်ပါ။";
    } else {
      noteEl.innerHTML =
        "Android ဖုန်း <strong>Chrome Browser</strong> မှ <code>http://192.168.4.1/</code> ကို ဖွင့်ပြီး အသုံးပြုပါ။";
    }

    // Light / Dark Theme Toggle
    const root = document.documentElement;
    const themeToggle = document.getElementById("theme-toggle");
    const themeIcon = document.getElementById("theme-icon");

    function isDarkNow() {
      const explicit = root.getAttribute("data-theme");
      if (explicit) return explicit === "dark";
      return window.matchMedia && window.matchMedia("(prefers-color-scheme: dark)").matches;
    }

    function updateThemeIcon() {
      if (isDarkNow()) {
        themeIcon.innerHTML = `<circle cx="12" cy="12" r="5"></circle><line x1="12" y1="1" x2="12" y2="3"></line><line x1="12" y1="21" x2="12" y2="23"></line><line x1="4.22" y1="4.22" x2="5.64" y2="5.64"></line><line x1="18.36" y1="18.36" x2="19.78" y2="19.78"></line><line x1="1" y1="12" x2="3" y2="12"></line><line x1="21" y1="12" x2="23" y2="12"></line><line x1="4.22" y1="19.78" x2="5.64" y2="18.36"></line><line x1="18.36" y1="5.64" x2="19.78" y2="4.22"></line>`;
      } else {
        themeIcon.innerHTML = `<path d="M21 12.79A9 9 0 1 1 11.21 3 7 7 0 0 0 21 12.79z"></path>`;
      }
    }

    try {
      const saved = localStorage.getItem("ql-theme");
      if (saved === "dark" || saved === "light") root.setAttribute("data-theme", saved);
    } catch (_) {}
    updateThemeIcon();

    themeToggle.addEventListener("click", () => {
      const next = isDarkNow() ? "light" : "dark";
      root.setAttribute("data-theme", next);
      try { localStorage.setItem("ql-theme", next); } catch (_) {}
      updateThemeIcon();
      showToast(next === "dark" ? "အမှောင်ပုံစံ (Dark Mode)" : "အလင်းပုံစံ (Light Mode)");
    });

    // Real ESP32 Wi-Fi API Integration
    const wifiModal = document.getElementById("wifi-modal");
    const wifiNetworksEl = document.getElementById("wifi-networks");
    const wifiSsidEl = document.getElementById("wifi-ssid");
    const wifiPassEl = document.getElementById("wifi-pass");
    const scanBtn = document.getElementById("scan-wifi-btn");
    const connectBtn = document.getElementById("connect-wifi-submit");
    const disconnectBtn = document.getElementById("disconnect-wifi-btn");

    function updateWifiUi(st) {
      const dot = document.getElementById("wifi-dot");
      const btnLbl = document.getElementById("wifi-btn-label");
      const iconBox = document.getElementById("wifi-icon-box");
      const title = document.getElementById("wifi-status-title");
      const sub = document.getElementById("wifi-status-sub");
      const actionBtn = document.getElementById("status-wifi-action");

      if (st.connected) {
        dot.classList.add("ok");
        iconBox.classList.add("ok");
        btnLbl.textContent = st.ssid || "Online";
        title.textContent = `Online — ${st.ssid} ချိတ်ဆက်ပြီး (Internet ရပြီ)`;
        sub.textContent = `Router IP: ${st.staIp} • Signal: ${st.rssi} dBm • NAPT: ${st.napt ? "ON" : "Starting"}`;
        actionBtn.textContent = "ပြောင်း / ဖြုတ်";
        disconnectBtn.classList.remove("hidden");
      } else if (st.configured) {
        dot.classList.remove("ok");
        iconBox.classList.remove("ok");
        btnLbl.textContent = "ချိတ်နေသည်...";
        title.textContent = `${st.ssid} ကို ချိတ်ဆက်နေပါသည်...`;
        sub.textContent = "မချိတ်မိပါက Password ပြန်စစ်ပါ သို့မဟုတ် 2.4GHz Wi-Fi ရွေးပါ";
        actionBtn.textContent = "ပြန်ချိန်မည်";
        disconnectBtn.classList.remove("hidden");
      } else {
        dot.classList.remove("ok");
        iconBox.classList.remove("ok");
        btnLbl.textContent = "Wi-Fi ချိတ်ရန်";
        title.textContent = "Offline Mode (အင်တာနက် မချိတ်ရသေးပါ)";
        sub.textContent = "အိမ်/ဆိုင် 2.4GHz Wi-Fi ချိတ်လိုက်ရင် MYM-QuickLinks ကနေ အင်တာနက်ပါ သုံးနိုင်ပါမယ်";
        actionBtn.textContent = "Wi-Fi ချိန်မည်";
        disconnectBtn.classList.add("hidden");
      }
    }

    async function fetchWifiStatus() {
      try {
        const res = await fetch("/api/wifi/status", { cache: "no-store" });
        if (!res.ok) return;
        const data = await res.json();
        updateWifiUi(data);
        if (data.ssid && !wifiSsidEl.value) wifiSsidEl.value = data.ssid;
      } catch (_) {}
    }

    async function scanWifiNetworks() {
      scanBtn.textContent = "ရှာနေပါတယ်...";
      scanBtn.disabled = true;
      wifiNetworksEl.innerHTML = `<div style="font-size:0.78rem;color:var(--muted);padding:8px 2px;">2.4GHz Wi-Fi များ ရှာနေပါတယ်...</div>`;
      try {
        const res = await fetch("/api/wifi/scan", { cache: "no-store" });
        const data = await res.json();
        const nets = data.networks || [];
        wifiNetworksEl.innerHTML = "";
        if (!nets.length) {
          wifiNetworksEl.innerHTML = `<div style="font-size:0.78rem;color:var(--muted);padding:8px 2px;">2.4GHz Wi-Fi မတွေ့ပါ — ပြန်ရှာကြည့်ပါ</div>`;
        } else {
          nets.forEach(n => {
            const btn = document.createElement("button");
            btn.type = "button";
            btn.className = "net-item";
            btn.innerHTML = `<span class="net-name">${escapeHtml(n.ssid)}</span><span class="net-meta">${n.secured ? "🔒 " : "Open "}${n.rssi} dBm</span>`;
            btn.addEventListener("click", () => {
              wifiSsidEl.value = n.ssid;
              wifiPassEl.focus();
              showToast(`"${n.ssid}" ကို ရွေးပြီးပါပြီ — Password ထည့်ပါ`);
            });
            wifiNetworksEl.appendChild(btn);
          });
        }
      } catch (_) {
        wifiNetworksEl.innerHTML = `<div style="font-size:0.78rem;color:var(--err);padding:8px 2px;">Scan မအောင်မြင်ပါ — ပြန်စမ်းကြည့်ပါ</div>`;
      } finally {
        scanBtn.textContent = "ပြန်ရှာမည် (Scan)";
        scanBtn.disabled = false;
      }
    }

    function openWifiModal() {
      wifiModal.classList.add("open");
      scanWifiNetworks();
    }
    function closeWifiModal() {
      wifiModal.classList.remove("open");
    }

    document.getElementById("open-wifi-btn").addEventListener("click", openWifiModal);
    document.getElementById("status-wifi-action").addEventListener("click", openWifiModal);
    document.getElementById("close-wifi-modal").addEventListener("click", closeWifiModal);
    wifiModal.addEventListener("click", e => { if (e.target === wifiModal) closeWifiModal(); });
    scanBtn.addEventListener("click", scanWifiNetworks);

    document.getElementById("toggle-pass-btn").addEventListener("click", e => {
      const isPass = wifiPassEl.type === "password";
      wifiPassEl.type = isPass ? "text" : "password";
      e.target.textContent = isPass ? "ဖျောက်ရန်" : "ပြရန်";
    });

    document.getElementById("wifi-form").addEventListener("submit", async e => {
      e.preventDefault();
      const ssid = wifiSsidEl.value.trim();
      const pass = wifiPassEl.value;
      if (!ssid) return;
      connectBtn.disabled = true;
      connectBtn.textContent = "သိမ်းဆည်းနေပါတယ်...";
      try {
        const body = `ssid=${encodeURIComponent(ssid)}&pass=${encodeURIComponent(pass)}`;
        const res = await fetch("/api/wifi/connect", {
          method: "POST",
          headers: { "Content-Type": "application/x-www-form-urlencoded" },
          body
        });
        const data = await res.json();
        if (data.ok) {
          closeWifiModal();
          showToast(`${ssid} သိမ်းပြီးပါပြီ — ESP32 ပြန်တက်နေပါတယ် (၅ စက္ကန့်အတွင်း MYM-QuickLinks ပြန်ချိတ်ပါ)`);
          setTimeout(fetchWifiStatus, 6000);
        } else {
          showToast("Wi-Fi သိမ်းဆည်းမှု မအောင်မြင်ပါ");
        }
      } catch (_) {
        showToast("ချိတ်ဆက်မှု error ဖြစ်နေပါသည်");
      } finally {
        connectBtn.disabled = false;
        connectBtn.textContent = "ချိတ်ဆက်ပြီး Internet မျှဝေမည်";
      }
    });

    disconnectBtn.addEventListener("click", async () => {
      disconnectBtn.disabled = true;
      try {
        await fetch("/api/wifi/disconnect", { method: "POST" });
        closeWifiModal();
        showToast("Router Wi-Fi ဖြုတ်ပြီးပါပြီ — ESP32 Offline Mode ပြန်တက်နေပါတယ်");
        setTimeout(fetchWifiStatus, 5000);
      } catch (_) {
        showToast("ဖြုတ်မရဖြစ်နေပါသည်");
      } finally {
        disconnectBtn.disabled = false;
      }
    });

    searchEl.addEventListener("input", renderLinks);
    renderLinks();
    fetchWifiStatus();
    setInterval(fetchWifiStatus, 5000);
  </script>
</body>
</html>
)QL_PORTAL";

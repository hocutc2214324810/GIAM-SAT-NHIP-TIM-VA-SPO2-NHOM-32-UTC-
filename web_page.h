#pragma once
// =====================================================================
//  TRANG WEB do ESP32 phát ra (http://192.168.4.1)
//  Nội dung giống hệt file web/index.html.
//  Muốn sửa giao diện: sửa web/index.html (mở bằng trình duyệt để xem trước),
//  rồi copy TOÀN BỘ nội dung dán đè vào giữa 2 dòng đánh dấu BẮT ĐẦU / KẾT THÚC bên dưới.
// =====================================================================
#include <pgmspace.h>

const char index_html[] PROGMEM = R"rawliteral(
<!-- ===== BẮT ĐẦU TRANG WEB ===== -->
<!DOCTYPE html>
<html lang="vi">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Health Monitor With MAX30102 | Điện tử y sinh – UTC</title>
<link rel="icon" href="data:image/png;base64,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">
<style>
  /* ================= GIAO DIỆN (CSS) – đổi màu, cỡ chữ ở đây ================= */
  :root {
    --bg: #e9ecef; --page: #f5f6f8; --card: #fff; --text: #222; --muted: #6b7280;
    --border: #e6e8eb; --grid: #e9ecef;
    --ir: #16a34a; --red: #e11d48; --accent: #2563eb; --navy: #27195a;
    --danger: #ff3b30; --success: #2fbf55; --orange: #ff9500; --blue: #007aff;
  }
  * { box-sizing: border-box; }
  body { margin: 0; background: var(--bg); color: var(--text); font-family: "Roboto", "Segoe UI", system-ui, -apple-system, sans-serif; }
  .page { max-width: 1300px; margin: 0 auto; padding: 26px 28px 40px; background: var(--page); min-height: 100vh; }
  h1 { text-align: center; font-size: 40px; font-weight: 700; margin: 6px 0 30px; letter-spacing: -.01em; }

  /* ---- Logo + thông tin nhóm ---- */
  .top { display: grid; grid-template-columns: 1fr 1fr; gap: 24px; align-items: center; margin-bottom: 14px; }
  .logo-box { text-align: center; }
  .logo-box img { width: 124px; height: 124px; display: block; margin: 0 auto; }
  .logo-box .uni { font-size: 13px; font-weight: 700; color: var(--navy); margin-top: 6px; text-transform: uppercase; letter-spacing: .03em; }
  .team { background: var(--card); border-radius: 14px; padding: 16px 20px; box-shadow: 0 6px 20px rgba(0,0,0,.08); max-width: 560px; width: 100%; justify-self: center; }
  .team .group { font-weight: 700; font-size: 18px; margin-bottom: 8px; }
  .team .member { display: flex; justify-content: space-between; padding: 7px 0; font-weight: 700; font-size: 18px; }
  .team .member span:last-child { color: var(--muted); font-weight: 400; font-variant-numeric: tabular-nums; }
  .team .major { color: var(--muted); font-size: 16px; margin-top: 8px; }
  .team .dept { color: var(--navy); font-size: 16px; font-weight: 600; margin-top: 12px; padding-top: 12px; border-top: 1px solid var(--border); }
  .team .gvhd { display: flex; justify-content: space-between; gap: 12px; flex-wrap: wrap; margin-top: 8px; font-size: 17px; font-weight: 700; }
  .team .gvhd span:first-child { color: var(--muted); font-weight: 500; }

  /* ---- Dòng kết nối (nhỏ, kín đáo) ---- */
  .conn { display: flex; flex-wrap: wrap; align-items: center; justify-content: flex-end; gap: 6px; margin: 0 0 14px; }
  .chip { border-radius: 999px; padding: 4px 10px; font-size: 12px; font-weight: 600; background: #eceef1; color: #555; white-space: nowrap; }
  .chip.ok { background: #e3f6ea; color: #137a3b; } .chip.err { background: #fde8e7; color: #b42318; } .chip.warn { background: #fff4d6; color: #8a5a00; }
  .sbtn { background: #fff; border: 1px solid var(--border); border-radius: 8px; padding: 6px 11px; font-size: 13px; cursor: pointer; color: var(--text); }
  .sbtn:hover { border-color: var(--accent); color: var(--accent); }
  .sbtn.primary { background: var(--accent); color: #fff; border-color: var(--accent); }
  .sbtn.on { background: #e3f6ea; border-color: #22a35a; color: #137a3b; }
  .settings { background: var(--card); border-radius: 12px; padding: 14px 18px; margin-bottom: 18px; box-shadow: 0 2px 10px rgba(0,0,0,.06); display: none; }
  .settings.open { display: block; }
  .settings .hint { font-size: 13px; color: var(--muted); line-height: 1.55; margin-top: 8px; }

  /* ---- Báo động (chỉ hiện khi có cảnh báo) ---- */
  .alarm { display: none; align-items: center; gap: 14px; background: var(--danger); color: #fff; border-radius: 12px;
           padding: 16px 22px; margin-bottom: 18px; font-size: 21px; font-weight: 800; animation: blink 1s infinite; }
  .alarm.show { display: flex; }
  .alarm .why { flex: 1; } .alarm .why small { display: block; font-size: 15px; font-weight: 500; }
  .alarm button { background: #fff; color: var(--danger); border: 0; border-radius: 8px; padding: 10px 16px; font-weight: 800; font-size: 15px; cursor: pointer; }
  .alarm.muted { animation: none; background: #c0392b; }
  @keyframes blink { 50% { background: #b3150b; } }

  /* ---- NO FINGER + TRẠNG THÁI ---- */
  .statusbar { display: grid; grid-template-columns: 1fr 1.83fr; gap: 16px; margin-bottom: 28px; }
  .finger { border-radius: 12px; color: #fff; font-weight: 700; font-size: 22px; display: flex; align-items: center; justify-content: center;
            min-height: 88px; background: var(--danger); box-shadow: 0 3px 10px rgba(255,59,48,.25); transition: background .3s; }
  .finger.on { background: var(--success); box-shadow: 0 3px 10px rgba(47,191,85,.25); }
  .status { border: 2px solid #4a90e2; background: #e8f4fd; color: #1565c0; border-radius: 12px; display: flex; align-items: center;
            justify-content: center; gap: 8px; padding: 14px 18px; font-size: 19px; text-align: center; flex-wrap: wrap; min-height: 88px; }
  .status b { font-weight: 700; }
  .status.ok { border-color: #2fbf55; background: #e9f8ef; color: #15803d; }
  .status.warn { border-color: #e0a800; background: #fff8e1; color: #9a6b00; }
  .status.err { border-color: #e53935; background: #fdecea; color: #c62828; }

  /* ---- Thẻ ---- */
  .grid2 { display: grid; grid-template-columns: 1fr 1fr; gap: 30px; margin-bottom: 30px; }
  .card { background: var(--card); border-radius: 14px; padding: 18px 28px 22px; box-shadow: 0 2px 12px rgba(0,0,0,.07); margin-bottom: 30px; }
  .grid2 .card { margin-bottom: 0; }
  .card.readings { background: linear-gradient(135deg, #fff 0%, #f3f8fc 100%); }
  .card.wave { background: linear-gradient(135deg, #f7f7f7 0%, #ececec 100%); }
  .card h2 { font-size: 24px; margin: 8px 0 16px; padding-bottom: 14px; border-bottom: 1px solid var(--border); display: flex; align-items: center; gap: 10px; }
  .card h2 .right { margin-left: auto; font-size: 13px; font-weight: 400; display: flex; gap: 6px; align-items: center; }
  .reading { display: flex; align-items: center; gap: 16px; padding: 30px 0; border-bottom: 1px solid var(--border); }
  .reading:last-of-type { border-bottom: 0; }
  .reading .ico { font-size: 28px; width: 36px; text-align: center; }
  .reading .name { font-size: 21px; font-weight: 600; color: #333; }
  .reading .name small { display: block; font-size: 12px; color: var(--muted); font-weight: 400; margin-top: 2px; }
  .reading .val { margin-left: auto; font-size: 46px; font-weight: 800; font-variant-numeric: tabular-nums; }
  .reading .val.bad { color: var(--danger); }
  .reading .unit { font-size: 21px; color: #444; font-weight: 700; min-width: 54px; align-self: flex-end; padding-bottom: 6px; }
  .extra { font-size: 13px; color: var(--muted); display: flex; gap: 14px; flex-wrap: wrap; margin-top: 6px; }
  canvas { width: 100%; display: block; }
  #cWave { height: 290px; } #cTrend { height: 260px; }
  select, input[type=number], input[type=text] { font-size: 14px; padding: 7px 10px; border-radius: 8px; border: 1px solid var(--border); background: #fff; }
  input[type=number] { width: 100px; }
  .row { display: flex; flex-wrap: wrap; gap: 10px; align-items: end; margin-bottom: 10px; }
  .row label { font-size: 12px; color: var(--muted); display: flex; flex-direction: column; gap: 4px; }
  .row label.chk { flex-direction: row; align-items: center; gap: 6px; font-size: 14px; color: var(--text); padding-bottom: 8px; }
  .hctl { display: flex; align-items: center; gap: 6px; font-size: 13px; color: var(--muted); font-weight: 500; }
  input[type=date] { font-size: 14px; padding: 6px 8px; border-radius: 8px; border: 1px solid var(--border); background: #fff; font-family: inherit; }
  .histbar { display: flex; justify-content: space-between; align-items: center; flex-wrap: wrap; gap: 8px; margin: -4px 0 8px; font-size: 14px; }
  #histInfo { font-weight: 600; color: var(--navy); font-variant-numeric: tabular-nums; }
  .card h2 { flex-wrap: wrap; }
  #cTrend { cursor: crosshair; touch-action: pan-y; }
  .daychips { display: flex; flex-wrap: wrap; gap: 6px; align-items: center; margin-top: 10px; font-size: 13px; color: var(--muted); }
  .daychips button { border: 1px solid var(--border); background: #fff; border-radius: 999px; padding: 3px 10px; font-size: 12px; cursor: pointer; }
  .daychips button.on { background: var(--navy); color: #fff; border-color: var(--navy); }
  .legend { display: flex; gap: 16px; font-size: 13px; color: var(--muted); }
  .legend i { display: inline-block; width: 18px; height: 3px; vertical-align: middle; margin-right: 5px; }

  /* ---- Nút lớn ---- */
  .btns { display: grid; grid-template-columns: 1fr 1fr; gap: 18px; margin-bottom: 30px; }
  .btn { border: 0; border-radius: 12px; color: #fff; font-weight: 800; font-size: 21px; padding: 20px; cursor: pointer;
         box-shadow: 0 3px 8px rgba(0,0,0,.14); font-family: "Arial Rounded MT Bold", "Segoe UI", Roboto, sans-serif; letter-spacing: .02em; }
  .btn:hover { filter: brightness(1.06); } .btn:active { transform: translateY(1px); }
  .btn.orange { background: var(--orange); } .btn.blue { background: var(--blue); } .btn.green { background: #2fbf55; }
  textarea { width: 100%; height: 200px; resize: vertical; border: 1px solid var(--border); border-radius: 12px; padding: 14px 18px;
             font: 17px/1.55 Consolas, "Courier New", monospace; color: #333; background: #fcfcfd; }
  .card .btns { margin: 18px 0 0; }
  .section-title { font-size: 20px; font-weight: 700; color: var(--muted); margin: 10px 0 16px; text-transform: uppercase; letter-spacing: .04em; }
  .demo { display: none; } .demo.show { display: block; }
  .sub { font-size: 14px; color: var(--muted); margin-bottom: 12px; line-height: 1.5; }
  .eq { font-size: 22px; font-weight: 800; color: var(--navy); font-variant-numeric: tabular-nums; }
  .metrics { font-size: 14px; color: var(--muted); margin: 4px 0 14px; }
  table { width: 100%; border-collapse: collapse; font-size: 14px; font-variant-numeric: tabular-nums; }
  th, td { padding: 6px 8px; text-align: right; border-bottom: 1px solid var(--border); }
  th { color: var(--muted); font-weight: 500; }
  td button { padding: 1px 8px; font-size: 12px; border: 1px solid var(--border); background: #fff; border-radius: 6px; cursor: pointer; }
  .tablewrap { max-height: 260px; overflow-y: auto; }
  footer { text-align: center; color: var(--muted); font-size: 13px; margin-top: 10px; }

  @media (max-width: 820px) {
    .page { padding: 18px 14px 30px; }
    h1 { font-size: 26px; margin-bottom: 18px; }
    .top, .statusbar, .grid2, .btns { grid-template-columns: 1fr; gap: 14px; }
    .logo-box img { width: 90px; height: 90px; }
    .reading { padding: 18px 0; } .reading .val { font-size: 36px; }
    .btn { font-size: 18px; padding: 16px; }
    .alarm { font-size: 17px; flex-wrap: wrap; } .alarm .why { min-width: 200px; } .alarm button { width: 100%; }
    .conn { justify-content: center; }
  }

  /* ================= MÀN HÌNH ĐĂNG NHẬP ================= */
  body.locked { overflow: hidden; }
  .login { position: fixed; inset: 0; z-index: 100; display: none; align-items: center; justify-content: center; padding: 20px;
           background: linear-gradient(135deg, #27195a 0%, #1e3a8a 55%, #881337 100%); overflow-y: auto; }
  .login.show { display: flex; }
  .lcard { width: 100%; max-width: 860px; display: grid; grid-template-columns: 1fr 1fr; background: #fff; border-radius: 18px;
           overflow: hidden; box-shadow: 0 25px 60px rgba(0,0,0,.35); }
  .lintro { background: linear-gradient(160deg, #0f172a, #27195a); color: #fff; padding: 36px 30px; display: flex; flex-direction: column;
            align-items: center; justify-content: center; text-align: center; gap: 8px; }
  .lintro img { width: 96px; height: 96px; background: #fff; border-radius: 50%; padding: 4px; }
  .lintro .uni { font-size: 13px; font-weight: 700; text-transform: uppercase; letter-spacing: .03em; margin-top: 4px; }
  .lintro .maj { font-size: 13px; opacity: .8; line-height: 1.45; }
  .lheart { width: 64px; height: 64px; margin-top: 18px; animation: lbeat 1s infinite; }
  @keyframes lbeat { 0%,100% { transform: scale(1); } 15% { transform: scale(1.18); } 30% { transform: scale(1); } 45% { transform: scale(1.1); } }
  .lecg { width: 100%; height: 50px; }
  .lecg path { fill: none; stroke: #f43f5e; stroke-width: 2.5; stroke-dasharray: 600; stroke-dashoffset: 600; animation: ldraw 2.2s linear infinite; }
  @keyframes ldraw { to { stroke-dashoffset: 0; } }
  .lintro h2 { font-size: 20px; margin: 6px 0 2px; }
  .lintro p { font-size: 13px; opacity: .8; line-height: 1.5; margin: 0; }
  .lform { padding: 40px 34px; display: flex; flex-direction: column; justify-content: center; }
  .lform h1 { font-size: 28px; color: var(--navy); margin: 0 0 6px; text-align: left; }
  .lform .lsub { color: var(--muted); font-size: 14px; margin-bottom: 24px; }
  .lfield { margin-bottom: 16px; }
  .lfield label { display: block; font-size: 14px; font-weight: 600; margin-bottom: 6px; }
  .lfield input { width: 100%; padding: 12px 14px; font-size: 15px; border: 1.5px solid #d1d5db; border-radius: 10px; outline: none; font-family: inherit; }
  .lfield input:focus { border-color: var(--accent); box-shadow: 0 0 0 3px rgba(37,99,235,.15); }
  .lfield.bad input { border-color: var(--red); }
  .lerr { color: var(--red); font-size: 12.5px; margin-top: 5px; min-height: 16px; }
  .lrem { display: flex; align-items: center; gap: 8px; font-size: 14px; color: var(--muted); margin: 2px 0 20px; cursor: pointer; }
  .lbtn { width: 100%; padding: 14px; font-size: 17px; font-weight: 700; color: #fff; background: var(--red); border: 0; border-radius: 10px; cursor: pointer; }
  .lbtn:hover { background: #be123c; } .lbtn:active { transform: scale(.98); }
  .lfoot { margin-top: 22px; font-size: 12px; color: var(--muted); text-align: center; }
  .chip.user { background: #ede9fe; color: var(--navy); }
  @media (max-width: 720px) {
    .lcard { grid-template-columns: 1fr; }
    .lintro { padding: 24px 20px; } .lintro img { width: 70px; height: 70px; } .lheart { width: 46px; height: 46px; margin-top: 8px; }
    .lform { padding: 28px 22px; }
  }
</style>
</head>
<body class="locked">

<!-- ============ MÀN HÌNH ĐĂNG NHẬP (hiện trước khi vào trang đo) ============ -->
<div class="login show" id="login">
  <div class="lcard">
    <div class="lintro">
      <img id="loginLogo" alt="Logo UTC">
      <div class="uni">Trường Đại học Giao thông Vận tải</div>
      <div class="maj">Kỹ thuật điện tử và Tin học công nghiệp</div>
      <svg class="lheart" viewBox="0 0 24 24" fill="#f43f5e"><path d="M12 21.35l-1.45-1.32C5.4 15.36 2 12.28 2 8.5 2 5.42 4.42 3 7.5 3c1.74 0 3.41.81 4.5 2.09C13.09 3.81 14.76 3 16.5 3 19.58 3 22 5.42 22 8.5c0 3.78-3.4 6.86-8.55 11.54L12 21.35z"/></svg>
      <svg class="lecg" viewBox="0 0 300 50" preserveAspectRatio="none"><path d="M0 25 H70 L80 25 L88 10 L96 40 L104 4 L112 46 L120 25 H170 L180 25 L188 15 L196 35 L204 25 H300"/></svg>
      <h2>Health Monitor With MAX30102</h2>
      <p>Đo nhịp tim và SpO2 theo thời gian thực qua ESP32</p>
    </div>
    <form class="lform" id="loginForm" novalidate>
      <h1>Đăng nhập</h1>
      <div class="lsub">Nhập thông tin người đo để bắt đầu.</div>
      <div class="lfield" id="lfName">
        <label for="inName">Họ và tên</label>
        <input type="text" id="inName" placeholder="VD: Nguyễn Văn A" autocomplete="name">
        <div class="lerr" id="leName"></div>
      </div>
      <div class="lfield" id="lfEmail">
        <label for="inEmail">Email</label>
        <input type="email" id="inEmail" placeholder="VD: nguyenvana@gmail.com" autocomplete="email">
        <div class="lerr" id="leEmail"></div>
      </div>
      <label class="lrem"><input type="checkbox" id="chkRemember" checked> Ghi nhớ cho lần sau</label>
      <button type="submit" class="lbtn">❤️ Bắt đầu đo</button>
      <div class="lfoot">Nhóm 32 · Môn Điện tử y sinh</div>
    </form>
  </div>
</div>

<div class="page">

<h1>Health Monitor With MAX30102</h1>

<!-- ============ LOGO + THÔNG TIN NHÓM – sửa tên, MSSV ở đây ============ -->
<div class="top">
  <div class="logo-box">
    <img alt="Logo Trường Đại học Giao thông Vận tải" src="data:image/png;base64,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">
    <div class="uni">Trường Đại học Giao thông Vận tải</div>
  </div>
  <div class="team">
    <div class="group">Nhóm 32 – Điện tử y sinh</div>
    <div class="member"><span>ĐỖ TRUNG HỌC </span><span>221432481</span></div>
    <div class="member"><span>HOÀNG VĂN PHÚC </span><span>221432567</span></div>
    <div class="major">Kỹ thuật điện tử và Tin học công nghiệp 01 – K63</div>
    <div class="dept">Bộ môn Kỹ thuật điện tử và Máy tính</div>
    <div class="gvhd"><span>GVHD:</span><span>PGS.TS. ĐÀO THANH TOẢN</span></div>
  </div>
</div>

<!-- ============ DÒNG KẾT NỐI ============ -->
<div class="conn">
  <span class="chip user" id="chipUser">👤 —</span>
  <button class="sbtn" id="btnLogout">Đăng xuất</button>
  <span class="chip" id="chipMode">—</span>
  <span class="chip" id="chipDev">Thiết bị: —</span>
  <span class="chip" id="chipAge">Chưa có dữ liệu</span>
  <button class="sbtn" id="btnSound">🔇 Âm thanh: TẮT</button>
  <button class="sbtn" id="btnSettings">⚙ Kết nối</button>
</div>
<div class="settings" id="settings">
  <div class="row">
    <label>Chế độ kết nối
      <select id="selMode">
        <option value="auto">Tự động</option>
        <option value="local">Trực tiếp ESP32 (mạng local)</option>
        <option value="cloud">Qua server trung gian (Internet)</option>
        <option value="demo">Demo (dữ liệu giả lập)</option>
      </select></label>
    <label>Mã thiết bị (DEVICE_ID)<input type="text" id="inDev" size="18"></label>
    <label>Địa chỉ ESP32 (local)<input type="text" id="inAddr" size="14" placeholder="192.168.4.1"></label>
    <label>Server MQTT (WebSocket)<input type="text" id="inBroker" size="30" list="brokers"></label>
    <datalist id="brokers"><option value="wss://broker.emqx.io:8084/mqtt"><option value="wss://broker.hivemq.com:8884/mqtt"></datalist>
    <button class="sbtn primary" id="btnConnect">Kết nối</button>
  </div>
  <div class="hint" id="devInfo"></div>
  <div class="hint">
    <b>Mạng local:</b> vào WiFi <b>UTC-HeartMonitor</b> (mật khẩu 12345678) rồi mở <b>http://192.168.4.1</b>. Không cần Internet.<br>
    <b>Qua server:</b> ESP32 có WiFi Internet sẽ đẩy dữ liệu lên server MQTT. Mở trang này ở bất kỳ đâu có Internet và nhập đúng mã thiết bị.
  </div>
</div>

<!-- ============ BÁO ĐỘNG (chỉ hiện khi vượt ngưỡng) ============ -->
<div class="alarm" id="alarm">
  <span style="font-size:34px">⚠️</span>
  <div class="why"><span id="alarmTitle">CẢNH BÁO</span><small id="alarmDetail"></small></div>
  <button id="btnMute">🔕 Tắt còi 60 s</button>
</div>

<!-- ============ NO FINGER + TRẠNG THÁI ============ -->
<div class="statusbar">
  <div class="finger" id="finger">NO FINGER</div>
  <div class="status" id="status">ℹ️ <b>TRẠNG THÁI:</b> <span id="statusText">Đang khởi động…</span></div>
</div>

<!-- ============ SENSOR READINGS + PPG WAVEFORM ============ -->
<div class="grid2">
  <div class="card readings">
    <h2>📊 Sensor Readings</h2>
    <div class="reading"><span class="ico">❤️</span><span class="name">Heart Rate<small id="bpmRange"></small></span><span class="val" id="bpm">--</span><span class="unit">BPM</span></div>
    <div class="reading"><span class="ico">🩸</span><span class="name">SpO<sub>2</sub><small id="spo2Range"></small></span><span class="val" id="spo2">--</span><span class="unit">%</span></div>
    <div class="extra"><span>Tỉ số R: <b id="rNow">--</b></span><span>Tốc độ mẫu: <b id="rate">--</b> mẫu/s</span><span>IR thô: <b id="irRaw">--</b></span></div>
  </div>
  <div class="card wave">
    <h2>📈 Real-time PPG Waveform
      <span class="right"><select id="selCh">
        <option value="ir">IR</option><option value="red">Red</option><option value="both">IR + Red</option>
      </select></span></h2>
    <canvas id="cWave"></canvas>
  </div>
</div>

<div class="btns">
  <button class="btn orange" id="btnPause">Pause / Resume</button>
  <button class="btn blue" id="btnRestart">Restart</button>
</div>

<!-- ============ DATA LOG ============ -->
<div class="card">
  <h2>📄 Data Log</h2>
  <textarea id="log" readonly></textarea>
  <div class="btns">
    <button class="btn green" id="btnLog">Download Data Log (CSV)</button>
    <button class="btn blue" id="btnCsv">Download PPG Raw (CSV)</button>
  </div>
</div>

<!-- ============ PHẦN CÀI ĐẶT & PHÂN TÍCH ============ -->
<div class="section-title">Cài đặt &amp; phân tích</div>

<div class="card">
  <h2>🚨 Cài đặt cảnh báo</h2>
  <div class="sub">Còi trên ESP32 và âm thanh trên web kêu khi chỉ số vượt ngưỡng liên tục 3 giây. Ngưỡng được lưu trong ESP32.</div>
  <div class="row">
    <label>Nhịp tim thấp hơn (BPM)<input type="number" id="inBpmLo" min="20" max="200"></label>
    <label>Nhịp tim cao hơn (BPM)<input type="number" id="inBpmHi" min="40" max="250"></label>
    <label>SpO2 thấp hơn (%)<input type="number" id="inSpo2Lo" min="50" max="100"></label>
    <label class="chk"><input type="checkbox" id="chkBuzz"> Bật còi trên ESP32</label>
    <label class="chk"><input type="checkbox" id="chkBeep"> Bíp theo nhịp tim</label>
  </div>
  <div class="row">
    <button class="sbtn primary" id="btnSaveCfg">💾 Lưu &amp; gửi xuống ESP32</button>
    <button class="sbtn" id="btnTest">📢 Thử còi</button>
  </div>
  <div class="demo" id="demoBox">
    <div class="sub" style="margin:14px 0 8px"><b>Chế độ demo</b>: giả lập các tình huống để trình bày chức năng cảnh báo:</div>
    <div class="row">
      <button class="sbtn" data-sc="normal">😊 Bình thường</button>
      <button class="sbtn" data-sc="fast">🏃 Nhịp tim nhanh</button>
      <button class="sbtn" data-sc="slow">🐢 Nhịp tim chậm</button>
      <button class="sbtn" data-sc="hypoxia">🫁 SpO2 thấp</button>
      <button class="sbtn" data-sc="nofinger">✋ Bỏ tay ra</button>
    </div>
  </div>
</div>

<div class="card">
  <h2>⏱ Lịch sử đo
    <span class="right">
      <label class="hctl">Ngày <input type="date" id="histDate"></label>
      <label class="hctl">Xem <select id="histRange">
        <option value="300">5 phút</option><option value="900">15 phút</option><option value="3600">1 giờ</option>
        <option value="21600">6 giờ</option><option value="86400">Cả ngày</option>
      </select></label>
      <button class="sbtn" id="btnHistReload" title="Tải lại lịch sử từ thiết bị">↻</button>
      <button class="sbtn" id="btnHistCsv" title="Tải lịch sử của ngày đang xem">⬇ CSV</button>
      <button class="sbtn" id="btnHistClear" title="Xóa lịch sử của ngày đang xem">🗑</button>
    </span></h2>
  <div class="histbar">
    <span id="histInfo">—</span>
    <span class="legend"><span><i style="background:var(--red)"></i>Nhịp tim (BPM, trục trái)</span><span><i style="background:var(--accent)"></i>SpO2 (%, trục phải)</span></span>
  </div>
  <canvas id="cTrend"></canvas>
  <div class="daychips" id="histDays"></div>
  <div class="sub" style="margin:8px 0 0">Rê chuột (hoặc chạm) lên đồ thị để xem giờ đo và chỉ số tại thời điểm đó.
    Lịch sử được <b>lưu trong bộ nhớ của ESP32</b> (mỗi 2 giây 1 điểm khi đang đo, giữ 30 ngày) nên mọi máy – xem tại chỗ hay từ xa – đều thấy chung.
    Giờ đo lấy từ Internet khi ESP32 có mạng, hoặc từ đồng hồ của máy mở web.</div>
</div>

<footer>Trường Đại học Giao thông Vận tải · Môn Điện tử y sinh · Health Monitor With MAX30102 + ESP32</footer>
</div>

<script>
// =====================================================================
//  CẤU HÌNH MẶC ĐỊNH
// =====================================================================
const FS = 100, WINDOW_S = 5, N = FS * WINDOW_S;
const DEFAULTS = {
  mode: 'auto',
  dev: 'utc-dtys-nhom32',                       // phải trùng DEVICE_ID trong src/config.h
  addr: '192.168.4.1',
  broker: 'wss://broker.emqx.io:8084/mqtt',
};
const MQTT_JS = ['https://unpkg.com/mqtt@5.10.1/dist/mqtt.min.js',
                 'https://cdn.jsdelivr.net/npm/mqtt@5.10.1/dist/mqtt.min.js'];
const WHY_TEXT = { 1: 'Nhịp tim thấp', 2: 'Nhịp tim cao', 4: 'SpO2 thấp' };

const $ = id => document.getElementById(id);
const fmtSpo2 = v => String(Math.round(v * 10) / 10);   // 97 -> "97", 97.46 -> "97.5"
const cssVar = n => getComputedStyle(document.documentElement).getPropertyValue(n).trim();
const store = {
  get(k, d) { try { const v = localStorage.getItem('hm_' + k); return v === null ? d : JSON.parse(v); } catch (e) { return d; } },
  set(k, v) { try { localStorage.setItem('hm_' + k, JSON.stringify(v)); } catch (e) {} }
};
const settings = Object.assign({}, DEFAULTS, store.get('settings', {}));

// =====================================================================
//  TRẠNG THÁI
// =====================================================================
const S = {
  mode: '', linkUp: false, devOnline: null, lastMsg: 0, paused: false,
  finger: false, bpm: 0, spo2: -1, r: -1, al: 0, why: 0, mu: 0,
  cfg: null, sampleCount: 0, sampleIndex: 0,
};
let localMuteUntil = 0, soundOn = false;

// =====================================================================
//  ĐỒ THỊ SÓNG PPG
// =====================================================================
// Bộ lọc sóng PPG (giống hệt firmware ppg_filter.h):
//  trung vị 5 mẫu (bỏ gai) -> thông cao Butterworth bậc 2 fc 0.5 Hz (bỏ DC, trôi nền do thở)
//  -> thông thấp Butterworth bậc 4 fc 4 Hz (bỏ nhiễu cao tần). Dải thông 0.5–4 Hz = 30–240 BPM.
function biquad(hp, fc, fs, Q) {
  const w = 2 * Math.PI * fc / fs, c = Math.cos(w), al = Math.sin(w) / (2 * Q), a0 = 1 + al;
  const b0 = (hp ? (1 + c) / 2 : (1 - c) / 2) / a0, b1 = (hp ? -(1 + c) : (1 - c)) / a0, b2 = b0;
  const a1 = -2 * c / a0, a2 = (1 - al) / a0;
  let s1 = 0, s2 = 0;
  return {
    prime(u, y) { s2 = b2 * u - a2 * y; s1 = b1 * u - a1 * y + s2; },
    step(x) { const y = b0 * x + s1; s1 = b1 * x - a1 * y + s2; s2 = b2 * x - a2 * y; return y; }
  };
}
function makeFilter() {
  const hp = biquad(true, 0.5, FS, 0.7071), lp1 = biquad(false, 4, FS, 0.5412), lp2 = biquad(false, 4, FS, 1.3066);
  const med = []; let n = 0;
  return x => {
    med.push(x); if (med.length > 5) med.shift();
    const m = [...med].sort((p, q) => p - q)[med.length >> 1];
    if (n === 0) hp.prime(m, 0);
    const y = -lp2.step(lp1.step(hp.step(m)));      // đảo dấu: máu dồn tới -> sóng nhô LÊN
    return ++n > FS ? y : null;                     // bỏ 1 giây đầu (bộ lọc đang ổn định)
  };
}
function makeRing(size) {
  const buf = new Float32Array(size); let head = 0, count = 0;
  return { push(v) { buf[head] = v; head = (head + 1) % size; if (count < size) count++; },
           get(i) { return buf[(head - count + i + size) % size]; },
           get count() { return count; }, clear() { head = count = 0; } };
}
let fIR = makeFilter(), fRed = makeFilter();
const waveScale = {};                      // thang đo sóng (co giãn mượt) cho từng kênh
const ringIR = makeRing(N), ringRed = makeRing(N);

function prepCanvas(cv) {
  const ctx = cv.getContext('2d'), dpr = window.devicePixelRatio || 1, w = cv.clientWidth, h = cv.clientHeight;
  if (cv.width !== Math.round(w * dpr) || cv.height !== Math.round(h * dpr)) { cv.width = Math.round(w * dpr); cv.height = Math.round(h * dpr); }
  ctx.setTransform(dpr, 0, 0, dpr, 0, 0); ctx.clearRect(0, 0, w, h);
  ctx.font = '12px Roboto, system-ui, sans-serif';
  return { ctx, w, h };
}

function drawWave() {
  const { ctx, w, h } = prepCanvas($('cWave'));
  const L = 52, R = 8, T = 8, B = 8, pw = w - L - R, ph = h - T - B;
  ctx.textAlign = 'right'; ctx.fillStyle = cssVar('--muted'); ctx.strokeStyle = cssVar('--grid'); ctx.lineWidth = 1; ctx.beginPath();
  for (let k = 0; k <= 10; k++) { const y = Math.round(T + ph * (1 - k / 10)) + .5; ctx.moveTo(L, y); ctx.lineTo(w - R, y); ctx.fillText((k / 10).toFixed(2), L - 8, y + 4); }
  for (let s = 1; s < WINDOW_S; s++) { const x = Math.round(L + pw * s / WINDOW_S) + .5; ctx.moveTo(x, T); ctx.lineTo(x, h - B); }
  ctx.stroke();
  const ch = $('selCh').value;
  const traces = ch === 'both' ? [[ringIR, '--ir'], [ringRed, '--red']] : ch === 'red' ? [[ringRed, '--red']] : [[ringIR, '--ir']];
  for (const [ring, color] of traces) {
    const n = ring.count; if (n < 2) continue;
    const vals = new Float32Array(n);
    for (let i = 0; i < n; i++) vals[i] = ring.get(i);
    let mn = Infinity, mx = -Infinity; for (const v of vals) { if (v < mn) mn = v; if (v > mx) mx = v; }
    // thang đo co giãn từ từ: mở rộng ngay, thu hẹp chậm -> sóng không bị "nhảy" biên độ
    const sc = waveScale[color] || (waveScale[color] = { lo: mn, hi: mx });
    sc.lo = mn < sc.lo ? mn : sc.lo + 0.03 * (mn - sc.lo);
    sc.hi = mx > sc.hi ? mx : sc.hi + 0.03 * (mx - sc.hi);
    mn = sc.lo; mx = sc.hi;
    const span = (mx - mn) || 1;
    ctx.strokeStyle = cssVar(color); ctx.lineWidth = 2; ctx.lineJoin = 'round'; ctx.beginPath();
    for (let i = 0; i < n; i++) {
      const x = L + (N - n + i) / (N - 1) * pw, y = T + ph * (1 - (0.08 + 0.84 * (vals[i] - mn) / span));
      i ? ctx.lineTo(x, y) : ctx.moveTo(x, y);
    }
    ctx.stroke();
  }
}

// =====================================================================
//  LỊCH SỬ ĐO – lưu trong flash của ESP32, web tải về theo từng ngày
//  (cùng một nguồn dữ liệu cho mọi máy: xem tại chỗ qua WiFi local hay từ xa qua server)
// =====================================================================
const HIST_STEP_MS = 2000, HIST_GAP_MS = 15000;
const pad2 = n => String(n).padStart(2, '0');
const dayKey = d => `${d.getFullYear()}-${pad2(d.getMonth() + 1)}-${pad2(d.getDate())}`;
const fmtDate = k => { const [y, m, d] = k.split('-'); return `${d}/${m}/${y}`; };
const fmtHM = (t, sec) => { const d = new Date(t); return pad2(d.getHours()) + ':' + pad2(d.getMinutes()) + (sec ? ':' + pad2(d.getSeconds()) : ''); };
const hist = { today: dayKey(new Date()), day: null, data: [], demoData: [], loading: false, q: '', parts: [], got: 0, total: 0, lastRec: 0, hoverX: null };

// Yêu cầu ESP32 gửi lịch sử của 1 ngày
function histRequest(day) {
  hist.day = day; hist.parts = []; hist.got = hist.total = 0;
  if (S.mode === 'demo') { hist.loading = false; hist.data = day === hist.today ? hist.demoData : []; drawTrend(); return; }
  hist.data = []; hist.q = Math.random().toString(36).slice(2, 8);
  hist.loading = sendCmdQuiet({ cmd: 'hist', d: day, q: hist.q });
  drawTrend();
}

// Nhận 1 gói lịch sử: base64 của các bản ghi 7 byte (giây epoch, BPM, SpO2×10)
function onHistChunk(m) {
  if (m.q !== hist.q || m.d !== hist.day) return;          // gói của máy khác yêu cầu
  const bin = atob(m.b || '');
  for (let i = 0; i + 7 <= bin.length; i += 7) {
    const u = k => bin.charCodeAt(i + k);
    const t = (u(0) | u(1) << 8 | u(2) << 16 | u(3) << 24) >>> 0;
    hist.parts.push([t * 1000, u(4), (u(5) | u(6) << 8) / 10]);
  }
  hist.got = m.o + bin.length; hist.total = m.n;
  if (hist.got >= hist.total) {                            // nhận đủ
    const live = hist.data;                                // các điểm ghi thêm trong lúc đang tải
    hist.data = hist.parts; hist.parts = []; hist.loading = false;
    const lastT = hist.data.length ? hist.data[hist.data.length - 1][0] : 0;
    for (const p of live) if (p[0] > lastT + 1000) hist.data.push(p);
  }
  drawTrend();
}

// Ghi thêm điểm đang đo vào đồ thị của hôm nay (ESP32 cũng tự lưu điểm này)
function histRecord() {
  const now = Date.now();
  if (now - hist.lastRec < HIST_STEP_MS) return;
  hist.lastRec = now;
  const k = dayKey(new Date(now));
  if (k !== hist.today) {                                  // qua ngày mới
    const wasToday = $('histDate').value === hist.today;
    hist.today = k; hist.demoData = []; $('histDate').max = k;
    if (wasToday) { $('histDate').value = k; histRequest(k); }
  }
  const p = [now, S.bpm, Math.round(S.spo2 * 10) / 10];
  if (S.mode === 'demo') hist.demoData.push(p);
  if (hist.day === hist.today && hist.data !== hist.demoData) hist.data.push(p);
}

function renderDays(c) {
  const box = $('histDays');
  const days = (c && c.days) ? c.days.split(',').filter(Boolean) : [];
  const cur = $('histDate').value;
  box.innerHTML = (days.length ? 'Ngày có dữ liệu: ' : '') +
    days.slice().reverse().map(d => `<button data-d="${d}" class="${d === cur ? 'on' : ''}">${fmtDate(d).slice(0, 5)}</button>`).join('');
  box.querySelectorAll('button').forEach(b => b.onclick = () => {
    $('histDate').value = b.dataset.d;
    if (b.dataset.d !== hist.today) $('histRange').value = '86400';
    histRequest(b.dataset.d); renderDays(S.cfg);
  });
}

// Lấy dữ liệu của ngày đang chọn + khoảng thời gian cần vẽ
function histView() {
  const dk = $('histDate').value || hist.today;
  const data = hist.day === dk ? hist.data : [];
  const span = +$('histRange').value * 1000, dayStart = new Date(dk + 'T00:00:00').getTime();
  let t0, t1;
  if (span >= 864e5) { t0 = dayStart; t1 = dayStart + 864e5; }
  else { t1 = dk === hist.today ? Date.now() : (data.length ? data[data.length - 1][0] : dayStart + 864e5); t0 = t1 - span; }
  return { dk, data, t0, t1 };
}

function drawTrend() {
  const { ctx, w, h } = prepCanvas($('cTrend'));
  const { dk, data, t0, t1 } = histView();
  const L = 44, R = 40, T = 10, B = 24, pw = w - L - R, ph = h - T - B;
  const X = t => L + pw * (t - t0) / (t1 - t0);
  const Yb = v => T + ph * (1 - (v - 30) / (180 - 30));     // BPM 30–180
  const Ys = v => T + ph * (1 - (v - 80) / (100 - 80));     // SpO2 80–100
  ctx.strokeStyle = cssVar('--grid'); ctx.lineWidth = 1; ctx.fillStyle = cssVar('--muted'); ctx.beginPath();
  for (let k = 0; k <= 5; k++) {
    const y = Math.round(T + ph * k / 5) + .5; ctx.moveTo(L, y); ctx.lineTo(w - R, y);
    ctx.textAlign = 'right'; ctx.fillText(Math.round(180 - k * 30), L - 6, y + 4);
    ctx.textAlign = 'left';  ctx.fillText(100 - k * 4, w - R + 6, y + 4);
  }
  // Vạch thời gian theo giờ thật, bước tự chọn theo độ dài khoảng xem
  const spanS = (t1 - t0) / 1000, maxTicks = Math.max(3, Math.floor(pw / 80));
  const stepS = [60, 120, 300, 600, 900, 1800, 3600, 7200, 10800, 21600].find(s => spanS / s <= maxTicks) || 21600;
  const base = new Date(t0); base.setHours(0, 0, 0, 0);
  ctx.textAlign = 'center';
  for (let t = base.getTime() + Math.ceil((t0 - base.getTime()) / (stepS * 1000)) * stepS * 1000; t <= t1; t += stepS * 1000) {
    const x = Math.round(X(t)) + .5; ctx.moveTo(x, T); ctx.lineTo(x, h - B);
    ctx.fillText(fmtHM(t, false), x, h - 6);
  }
  ctx.stroke();
  // Ngưỡng cảnh báo
  const c = S.cfg || {};
  ctx.setLineDash([5, 5]); ctx.lineWidth = 1;
  if (c.bpmLo) { ctx.strokeStyle = cssVar('--red'); ctx.globalAlpha = .5; ctx.beginPath(); [c.bpmLo, c.bpmHi].forEach(v => { ctx.moveTo(L, Yb(v)); ctx.lineTo(w - R, Yb(v)); }); ctx.stroke(); }
  if (c.spo2Lo) { ctx.strokeStyle = cssVar('--accent'); ctx.beginPath(); ctx.moveTo(L, Ys(c.spo2Lo)); ctx.lineTo(w - R, Ys(c.spo2Lo)); ctx.stroke(); }
  ctx.setLineDash([]); ctx.globalAlpha = 1;
  // Các điểm trong khoảng xem
  const pts = data.filter(p => p[0] >= t0 && p[0] <= t1);
  const line = (idx, Y, color) => {
    ctx.strokeStyle = cssVar(color); ctx.lineWidth = 2; ctx.lineJoin = 'round'; ctx.beginPath();
    let prevT = -Infinity;
    for (const p of pts) {
      const x = X(p[0]), y = Math.max(T, Math.min(h - B, Y(p[idx])));
      p[0] - prevT > HIST_GAP_MS ? ctx.moveTo(x, y) : ctx.lineTo(x, y);   // ngắt nét khi không đo
      prevT = p[0];
    }
    ctx.stroke();
  };
  line(1, Yb, '--red'); line(2, Ys, '--accent');

  // Rê chuột: hiện giờ đo + chỉ số tại điểm gần nhất
  let info = '';
  if (hist.hoverX != null && pts.length) {
    const tm = t0 + (hist.hoverX - L) / pw * (t1 - t0);
    let best = pts[0];
    for (const p of pts) if (Math.abs(p[0] - tm) < Math.abs(best[0] - tm)) best = p;
    const x = X(best[0]);
    ctx.strokeStyle = '#999'; ctx.lineWidth = 1; ctx.setLineDash([3, 3]);
    ctx.beginPath(); ctx.moveTo(x, T); ctx.lineTo(x, h - B); ctx.stroke(); ctx.setLineDash([]);
    ctx.fillStyle = cssVar('--red');    ctx.beginPath(); ctx.arc(x, Yb(best[1]), 4, 0, 7); ctx.fill();
    ctx.fillStyle = cssVar('--accent'); ctx.beginPath(); ctx.arc(x, Ys(best[2]), 4, 0, 7); ctx.fill();
    info = `🕒 ${fmtDate(dayKey(new Date(best[0])))} ${fmtHM(best[0], true)}  ·  ❤️ ${best[1]} BPM  ·  🩸 SpO2 ${fmtSpo2(best[2])} %`;
  } else if (pts.length) {
    const avg = i => pts.reduce((a, p) => a + p[i], 0) / pts.length;
    const bs = pts.map(p => p[1]), ss = pts.map(p => p[2]);
    info = `📅 ${fmtDate(dk)}  ·  ${fmtHM(pts[0][0])} – ${fmtHM(pts[pts.length - 1][0])}  ·  ` +
           `Nhịp tim TB ${Math.round(avg(1))} (${Math.min(...bs)}–${Math.max(...bs)})  ·  SpO2 TB ${avg(2).toFixed(1)} % (thấp nhất ${Math.min(...ss)} %)`;
  } else {
    info = `📅 ${fmtDate(dk)}  ·  ${fmtHM(t0)} – ${fmtHM(t1)}  ·  Chưa có dữ liệu đo trong khoảng này`;
  }
  if (hist.loading) info = `⏳ Đang tải lịch sử ngày ${fmtDate(dk)} từ thiết bị… ` + (hist.total ? Math.round(100 * hist.got / hist.total) + '%' : '');
  else if (S.mode !== 'demo' && c.fs === 0) info += '  ·  ⚠️ ESP32 không lưu được lịch sử (lỗi bộ nhớ flash)';
  else if (S.mode !== 'demo' && c.clk === 0) info += '  ·  ⚠️ ESP32 chưa có giờ – đang chờ đồng bộ';
  $('histInfo').textContent = info;
}

// =====================================================================
//  TÍNH TỈ SỐ R (dùng cho chế độ demo – trên ESP32 có hàm y hệt)
// =====================================================================
const mean = a => a.reduce((s, v) => s + v, 0) / a.length;
function acRms(a) {
  const h = FS / 2, cs = [0]; for (const v of a) cs.push(cs[cs.length - 1] + v);
  let ss = 0, n = 0;
  for (let i = h; i < a.length - h; i++) { const base = (cs[i + h] - cs[i - h]) / (2 * h); ss += (a[i] - base) ** 2; n++; }
  return Math.sqrt(ss / n);
}
function computeR(ir, red) {
  if (ir.length < FS * 4) return -1;
  const dcI = mean(ir), dcR = mean(red), acI = acRms(ir), acR = acRms(red);
  return acI > 1e-6 ? (acR / dcR) / (acI / dcI) : -1;
}

// =====================================================================
//  KẾT NỐI: LOCAL (WebSocket tới ESP32) / SERVER (MQTT) / DEMO
// =====================================================================
const link = { ws: null, mq: null, demo: null, gen: 0 };
const base = () => `utc-heart/${settings.dev}/`;

function closeLink() {
  link.gen++;
  if (link.ws) { link.ws.onclose = null; try { link.ws.close(); } catch (e) {} link.ws = null; }
  if (link.mq) { try { link.mq.end(true); } catch (e) {} link.mq = null; }
  if (link.demo) { link.demo.stop(); link.demo = null; }
  S.linkUp = false; S.devOnline = null; S.cfg = null; S.lastMsg = 0;
}

function pickMode() {
  if (settings.mode !== 'auto') return settings.mode;
  const h = location.hostname;
  // Trang do ESP32 phát ra (IP nội bộ hoặc .local) -> kết nối thẳng; còn lại -> qua server
  if (location.protocol === 'http:' && (/^(192\.168|10\.|172\.(1[6-9]|2\d|3[01])\.)/.test(h) || h.endsWith('.local'))) return 'local';
  return 'cloud';
}

function connect() {
  closeLink();
  S.mode = pickMode();
  S.histAsked = false; hist.data = []; hist.day = null; hist.loading = false;
  if (S.mode === 'demo') histRequest($('histDate').value || hist.today);
  const gen = link.gen;
  if (S.mode === 'local') startLocal(gen);
  else if (S.mode === 'cloud') startCloud(gen);
  else startDemo();
  $('demoBox').classList.toggle('show', S.mode === 'demo');
  refreshUI();
}

function startLocal(gen) {
  const addr = (settings.mode === 'auto' && location.protocol === 'http:') ? location.hostname : (settings.addr || '192.168.4.1');
  if (location.protocol === 'https:') { setStatus('Trang đang mở qua https nên trình duyệt chặn kết nối local. Hãy mở http://' + addr, 'err'); return; }
  const ws = new WebSocket(`ws://${addr}:81/`);
  link.ws = ws;
  ws.onopen = () => { if (gen === link.gen) { S.linkUp = true; S.devOnline = true; refreshUI(); } };
  ws.onmessage = e => { if (gen === link.gen) onText(e.data); };
  ws.onclose = () => { if (gen !== link.gen) return; S.linkUp = false; S.devOnline = false; refreshUI(); setTimeout(() => gen === link.gen && startLocal(gen), 2000); };
}

function loadScript(src) {
  return new Promise((ok, fail) => { const s = document.createElement('script'); s.src = src; s.onload = ok; s.onerror = fail; document.head.appendChild(s); });
}
async function startCloud(gen) {
  if (!window.mqtt) {
    for (const u of MQTT_JS) { try { await loadScript(u); break; } catch (e) {} }
    if (!window.mqtt) { setStatus('Không tải được thư viện MQTT – thiết bị này cần có Internet.', 'err'); return; }
  }
  if (gen !== link.gen) return;
  const c = window.mqtt.connect(settings.broker, { clientId: 'web-' + Math.random().toString(16).slice(2, 10), keepalive: 30, reconnectPeriod: 3000, connectTimeout: 8000 });
  link.mq = c;
  c.on('connect', () => { if (gen !== link.gen) return; S.linkUp = true; c.subscribe([base() + 'data', base() + 'cfg', base() + 'status', base() + 'hist']); refreshUI(); });
  c.on('close', () => { if (gen === link.gen) { S.linkUp = false; refreshUI(); } });
  c.on('message', (topic, payload) => {
    if (gen !== link.gen) return;
    const txt = new TextDecoder().decode(payload);
    if (topic.endsWith('/status')) { S.devOnline = txt === 'online'; refreshUI(); }
    else onText(txt);
  });
}

function sendCmdQuiet(obj) {                 // gửi lệnh, không báo lỗi nếu chưa kết nối
  const txt = JSON.stringify(obj);
  if (S.mode === 'local' && link.ws && link.ws.readyState === 1) { link.ws.send(txt); return true; }
  if (S.mode === 'cloud' && link.mq && S.linkUp) { link.mq.publish(base() + 'cmd', txt); return true; }
  return false;
}
function sendCmd(obj) {
  const txt = JSON.stringify(obj);
  if (S.mode === 'local' && link.ws && link.ws.readyState === 1) { link.ws.send(txt); return true; }
  if (S.mode === 'cloud' && link.mq && S.linkUp) { link.mq.publish(base() + 'cmd', txt); return true; }
  if (S.mode === 'demo' && link.demo) { link.demo.command(obj); return true; }
  alert('Chưa kết nối được tới thiết bị nên chưa gửi được lệnh.');
  return false;
}

// =====================================================================
//  NHẬN DỮ LIỆU TỪ ESP32
// =====================================================================
const record = [];                 // sóng thô 60 s gần nhất
const logLines = [];
const LOG_HEAD = 'Date;Time;BPM;SpO2;Alarm';

function onText(txt) {
  let m; try { m = JSON.parse(txt); } catch (e) { return; }
  if (m.t === 'cfg') return onConfig(m);
  if (m.t === 'h') return onHistChunk(m);
  if (m.t !== 'd') return;
  S.lastMsg = Date.now(); S.devOnline = true;
  const wasAlarm = S.al;
  if (S.finger && !m.f) { ringIR.clear(); ringRed.clear(); fIR = makeFilter(); fRed = makeFilter(); for (const k in waveScale) delete waveScale[k]; }   // bỏ tay -> xóa sóng
  Object.assign(S, { finger: !!m.f, bpm: m.bpm, spo2: m.spo2, sl: m.sl, r: m.r, al: m.al, why: m.why, mu: m.mu });
  if (m.al && !wasAlarm) addLog(true);
  if (S.paused) return;
  for (let i = 0; i < m.ir.length; i++) {
    if (m.f) {                                     // chỉ vẽ sóng khi có ngón tay
      const vi = fIR(m.ir[i]), vr = fRed(m.red[i]);
      if (vi !== null) { ringIR.push(vi); ringRed.push(vr); }
    }
    record.push([S.sampleIndex++ * 1000 / FS, m.ir[i], m.red[i]]);
    S.sampleCount++;
  }
  if (record.length > FS * 60) record.splice(0, record.length - FS * 60);
  $('irRaw').textContent = m.ir[m.ir.length - 1];
}

function onConfig(c) {
  S.cfg = c;
  if (!S.histAsked && S.mode !== 'demo') {
    S.histAsked = true;
    sendCmdQuiet({ cmd: 'time', t: Math.floor(Date.now() / 1000) });   // cho ESP32 biết giờ nếu chưa có Internet
    histRequest($('histDate').value || hist.today);
  }
  renderDays(c);
  const active = document.activeElement;
  [['inBpmLo', 'bpmLo'], ['inBpmHi', 'bpmHi'], ['inSpo2Lo', 'spo2Lo']].forEach(([id, k]) => { if (active !== $(id)) $(id).value = c[k]; });
  $('chkBuzz').checked = !!c.buzz; $('chkBeep').checked = !!c.beep;
  $('bpmRange').textContent = `Ngưỡng ${c.bpmLo} – ${c.bpmHi} BPM`;
  $('spo2Range').textContent = `Cảnh báo khi < ${c.spo2Lo} %`;
  $('devInfo').innerHTML = `Thiết bị <b>${c.id}</b> · WiFi local: <b>${c.ap}</b>` +
    (c.sta ? ` · Mạng Internet: <b>${c.ssid}</b> (IP ${c.sta})` : ' · Chưa có WiFi Internet') +
    ` · Server MQTT: <b>${c.mq ? 'đã kết nối' : 'chưa kết nối'}</b> · Cảm biến: <b>${c.sen ? 'OK' : 'LỖI'}</b>`;
  refreshUI();
}

// =====================================================================
//  CẬP NHẬT GIAO DIỆN
// =====================================================================
function setStatus(text, cls = '') { $('statusText').textContent = text; $('status').className = 'status ' + cls; }
const chip = (id, text, cls = '') => { const e = $(id); e.textContent = text; e.className = 'chip ' + cls; };
const valid = () => S.lastMsg && Date.now() - S.lastMsg < 3000;

function refreshUI() {
  const modeName = { local: '📡 Mạng local (trực tiếp ESP32)', cloud: '☁️ Qua server trung gian', demo: '🧪 Demo' }[S.mode] || '—';
  chip('chipMode', modeName, S.linkUp || S.mode === 'demo' ? 'ok' : 'err');
  const live = valid();
    chip('chipDev', `ESP32 nhóm 32: ` + (live ? 'đang đo' : S.devOnline === false ? 'mất kết nối' : 'chờ…'), live ? 'ok' : S.devOnline === false ? 'err' : 'warn');
  chip('chipAge', S.lastMsg ? `Cập nhật ${((Date.now() - S.lastMsg) / 1000).toFixed(1)} s trước` : 'Chưa có dữ liệu', live ? '' : 'warn');

  const f = $('finger'); const fingerOn = live && S.finger;
  f.textContent = fingerOn ? 'FINGER DETECTED' : 'NO FINGER'; f.classList.toggle('on', fingerOn);

  // báo động
  const muted = S.mu || Date.now() < localMuteUntil;
  const alarmOn = live && S.al;
  $('alarm').classList.toggle('show', !!alarmOn);
  $('alarm').classList.toggle('muted', !!muted);
  if (alarmOn) {
    const reasons = [1, 2, 4].filter(b => S.why & b).map(b => WHY_TEXT[b]);
    $('alarmTitle').textContent = 'CẢNH BÁO: ' + reasons.join(' + ').toUpperCase();
    $('alarmDetail').textContent = `Nhịp tim ${S.bpm || '--'} BPM · SpO2 ${S.spo2 >= 0 ? fmtSpo2(S.spo2) : '--'} %` + (muted ? ' · Còi đã tạm tắt' : '');
  }
  document.title = alarmOn ? '⚠️ CẢNH BÁO – Giám sát nhịp tim' : 'Giám sát nhịp tim & SpO2 | Điện tử y sinh – UTC';
  const c = S.cfg;
  $('bpm').classList.toggle('bad', !!(alarmOn && (S.why & 3)));
  $('spo2').classList.toggle('bad', !!(alarmOn && (S.why & 4)));

  // dòng trạng thái
  if (S.mode === 'cloud' && !S.linkUp) return setStatus(`Đang kết nối tới server ${settings.broker.replace(/^wss?:\/\//, '')}…`, 'warn');
  if (S.mode === 'local' && !S.linkUp) return setStatus('Mất kết nối ESP32 – đang thử lại… (kiểm tra đã vào WiFi UTC-HeartMonitor chưa)', 'err');
  if (c && !c.sen) return setStatus('Không tìm thấy cảm biến MAX30102 – kiểm tra dây SDA/SCL.', 'err');
  if (!live) return setStatus(S.mode === 'cloud' ? `Đã kết nối server. Đang chờ dữ liệu từ thiết bị "${settings.dev}"…` : 'Đang chờ dữ liệu…', 'warn');
  if (S.paused) return setStatus('Tạm dừng hiển thị. Bấm Pause / Resume để tiếp tục.', 'warn');
  if (!S.finger) return setStatus('Chờ đo... Vui lòng đặt ngón tay lên cảm biến.', '');
  if (alarmOn) return setStatus('CẢNH BÁO – chỉ số vượt ngưỡng!', 'err');
  if (!S.bpm || S.spo2 < 0) return setStatus('Đang đo... Giữ yên ngón tay khoảng 5 giây.', 'warn');
  setStatus('Đang đo – các chỉ số trong ngưỡng bình thường.', 'ok');
}

// Mỗi giây: cập nhật số liệu, xu hướng, nhật ký
function addLog(alarmEvent) {
  const now = Date.now(), t = fmtDate(dayKey(new Date(now))) + ';' + fmtHM(now, true);
  const why = [1, 2, 4].filter(b => S.why & b).map(b => WHY_TEXT[b]).join(' + ');
  logLines.push(`${t};${S.bpm || '--'};${S.spo2 >= 0 ? fmtSpo2(S.spo2) : '--'};${S.al ? (alarmEvent ? '!!! ' : '') + why : ''}`);
  if (logLines.length > 3600) logLines.shift();
  const ta = $('log'); ta.value = LOG_HEAD + '\n' + logLines.join('\n'); ta.scrollTop = ta.scrollHeight;
}

setInterval(() => {
  const live = valid();
  $('rate').textContent = S.paused ? 0 : S.sampleCount; S.sampleCount = 0;
  const fingerOn = live && S.finger;
  $('bpm').textContent = fingerOn && S.bpm > 0 ? S.bpm : '--';
  $('spo2').textContent = fingerOn && S.spo2 >= 0 ? fmtSpo2(S.spo2) : '--';
  $('rNow').textContent = fingerOn && S.r > 0 ? S.r.toFixed(3) : '--';
  if (!S.paused) {
    if (fingerOn && S.bpm > 0 && S.spo2 >= 0) { addLog(false); histRecord(); }
  }
  refreshUI(); drawTrend();
}, 1000);

// =====================================================================
//  ÂM THANH CẢNH BÁO TRÊN WEB
//  (trình duyệt chỉ cho phát âm thanh sau khi người dùng bấm nút 1 lần)
// =====================================================================
let audioCtx = null;
function beep(freq = 880, ms = 220) {
  if (!audioCtx) return;
  const o = audioCtx.createOscillator(), g = audioCtx.createGain();
  o.type = 'square'; o.frequency.value = freq; g.gain.value = 0.12;
  o.connect(g); g.connect(audioCtx.destination); o.start(); o.stop(audioCtx.currentTime + ms / 1000);
}
function setSound(on) {
  soundOn = on; store.set('sound', on);
  if (on) { try { audioCtx = audioCtx || new (window.AudioContext || window.webkitAudioContext)(); audioCtx.resume(); } catch (e) {} }
  $('btnSound').textContent = on ? '🔔 Âm thanh: BẬT' : '🔇 Âm thanh: TẮT';
  $('btnSound').classList.toggle('on', on);
}
let beepToggle = false;
setInterval(() => {
  const alarmOn = valid() && S.al, muted = S.mu || Date.now() < localMuteUntil;
  if (alarmOn && !muted && soundOn) {
    beepToggle = !beepToggle;
    if (beepToggle) { beep(beepToggle ? 960 : 720); if (navigator.vibrate) navigator.vibrate(200); }
  }
}, 250);

// =====================================================================
//  CHẾ ĐỘ DEMO – giả lập một ESP32 (cùng thuật toán và logic cảnh báo)
// =====================================================================
const SCENARIOS = {
  normal:   { bpm: 75,  spo2: 98, finger: true },
  fast:     { bpm: 138, spo2: 97, finger: true },
  slow:     { bpm: 44,  spo2: 97, finger: true },
  hypoxia:  { bpm: 92,  spo2: 89, finger: true },
  nofinger: { bpm: 75,  spo2: 98, finger: false },
};
function startDemo() {
  const cfg = Object.assign({ t: 'cfg', a: 110, b: -25, bpmLo: 50, bpmHi: 120, spo2Lo: 94, buzz: 1, beep: 0, id: settings.dev,
                              ap: '192.168.4.1', sta: '', ssid: '', mq: 0, sen: 1 }, store.get('demoCfg', {}));
  let sc = SCENARIOS.normal, t = 0, phase = 0, cur = { ...sc }, startT = 0, over = 0, ok = 0, al = 0, why = 0, muteUntil = 0;
  const wI = [], wR = [];
  let rNow = -1, spo2Now = -1, bpmShown = 0, lastFinger = true, sec = 0;
  const pulse = ph => Math.exp(-((ph - 0.15) ** 2) / 0.004) + 0.35 * Math.exp(-((ph - 0.42) ** 2) / 0.006);
  onText(JSON.stringify(cfg)); S.linkUp = true;
  const timer = setInterval(() => {
    cur.bpm += (sc.bpm - cur.bpm) * 0.02; cur.spo2 += (sc.spo2 - cur.spo2) * 0.02;   // thay đổi từ từ
    const ir = [], red = [];
    const Rt = (cfg.a - cur.spo2) / -cfg.b;                         // R tương ứng SpO2 mong muốn
    for (let i = 0; i < 10; i++) {
      if (cur.bpm > 1) phase = (phase + cur.bpm / 60 / FS) % 1;
      const drift = 1500 * Math.sin(2 * Math.PI * 0.1 * t), p = sc.finger ? pulse(phase) : 0;
      const dcI = sc.finger ? 115000 : 3000, dcR = sc.finger ? 98000 : 2500;
      const aI = 900, aR = Rt * (aI / 115000) * 98000;
      ir.push(Math.round(dcI + (sc.finger ? drift : 0) - aI * p + (Math.random() - .5) * 60));
      red.push(Math.round(dcR + (sc.finger ? drift * .8 : 0) - aR * p + (Math.random() - .5) * 60));
      t += 1 / FS;
    }
    if (sc.finger !== lastFinger) { lastFinger = sc.finger; wI.length = wR.length = 0; startT = t; rNow = spo2Now = -1; bpmShown = 0; }
    if (sc.finger) { wI.push(...ir); wR.push(...red); if (wI.length > FS * 4) { wI.splice(0, wI.length - FS * 4); wR.splice(0, wR.length - FS * 4); } }
    if (t - sec >= 1) {                                             // mỗi giây: giống everySecond() trên ESP32
      sec = t;
      rNow = sc.finger ? computeR(wI, wR) : -1;
      spo2Now = rNow > 0.2 && rNow < 2 ? Math.min(100, cfg.a + cfg.b * rNow) : -1;
      bpmShown = sc.finger && t - startT > 4 ? Math.round(cur.bpm + (Math.random() - .5) * 2) : 0;
      let w = 0;
      if (sc.finger) { if (bpmShown && bpmShown < cfg.bpmLo) w |= 1; if (bpmShown && bpmShown > cfg.bpmHi) w |= 2; if (spo2Now >= 0 && spo2Now < cfg.spo2Lo) w |= 4; }
      if (w) { ok = 0; if (++over >= 3) { al = 1; why = w; } } else { over = 0; if (al && ++ok >= 3) { al = 0; why = 0; muteUntil = 0; } }
    }
    onText(JSON.stringify({ t: 'd', ir, red, bpm: bpmShown, spo2: spo2Now >= 0 ? Math.round(spo2Now) : -1, sl: spo2Now, r: rNow, f: sc.finger ? 1 : 0, al, why, mu: Date.now() < muteUntil ? 1 : 0 }));
  }, 100);
  link.demo = {
    stop() { clearInterval(timer); },
    scenario(name) { sc = SCENARIOS[name]; },
    command(o) {
      if (o.cmd === 'cfg') { for (const k of ['a', 'b', 'bpmLo', 'bpmHi', 'spo2Lo', 'buzz', 'beep']) if (k in o) cfg[k] = o[k]; store.set('demoCfg', cfg); onText(JSON.stringify(cfg)); }
      if (o.cmd === 'mute') muteUntil = Date.now() + 60000;
      if (o.cmd === 'test') { setSound(true); beep(880, 600); }
    }
  };
}

// =====================================================================
//  NÚT BẤM
// =====================================================================
function download(name, text) {
  const a = document.createElement('a');
  a.href = URL.createObjectURL(new Blob(['﻿' + text], { type: 'text/csv;charset=utf-8' }));
  a.download = name; a.click();
}
$('btnSettings').onclick = () => $('settings').classList.toggle('open');
$('btnSound').onclick = () => setSound(!soundOn);
$('btnConnect').onclick = () => {
  Object.assign(settings, { mode: $('selMode').value, dev: $('inDev').value.trim() || DEFAULTS.dev,
                            addr: $('inAddr').value.trim() || DEFAULTS.addr, broker: $('inBroker').value.trim() || DEFAULTS.broker });
  store.set('settings', settings); connect();
};
$('btnMute').onclick = () => { localMuteUntil = Date.now() + 60000; sendCmd({ cmd: 'mute' }); refreshUI(); };
$('btnSaveCfg').onclick = () => {
  const lo = +$('inBpmLo').value, hi = +$('inBpmHi').value, sp = +$('inSpo2Lo').value;
  if (!(lo > 0 && hi > lo && sp >= 50 && sp <= 100)) { alert('Kiểm tra lại ngưỡng: BPM thấp < BPM cao, SpO2 trong 50–100 %.'); return; }
  if (sendCmd({ cmd: 'cfg', bpmLo: lo, bpmHi: hi, spo2Lo: sp, buzz: $('chkBuzz').checked ? 1 : 0, beep: $('chkBeep').checked ? 1 : 0 })) alert('Đã gửi cài đặt xuống ESP32.');
};
$('btnTest').onclick = () => sendCmd({ cmd: 'test' });
document.querySelectorAll('[data-sc]').forEach(b => b.onclick = () => link.demo && link.demo.scenario(b.dataset.sc));
$('btnPause').onclick = () => { S.paused = !S.paused; refreshUI(); };
$('btnRestart').onclick = () => {
  fIR = makeFilter(); fRed = makeFilter(); ringIR.clear(); ringRed.clear(); for (const k in waveScale) delete waveScale[k];
  record.length = 0; logLines.length = 0; S.sampleIndex = 0; S.paused = false;
  $('log').value = LOG_HEAD; refreshUI();
};
$('histDate').value = hist.today; $('histDate').max = hist.today;
$('histDate').onchange = () => {
  const d = $('histDate').value || hist.today;
  if (d !== hist.today) $('histRange').value = '86400';
  histRequest(d); renderDays(S.cfg);
};
$('btnHistReload').onclick = () => histRequest($('histDate').value || hist.today);
$('histRange').onchange = drawTrend;
const cvT = $('cTrend');
cvT.addEventListener('mousemove', e => { hist.hoverX = e.offsetX; drawTrend(); });
cvT.addEventListener('mouseleave', () => { hist.hoverX = null; drawTrend(); });
cvT.addEventListener('touchmove', e => { const r = cvT.getBoundingClientRect(); hist.hoverX = e.touches[0].clientX - r.left; drawTrend(); }, { passive: true });
cvT.addEventListener('touchend', () => setTimeout(() => { hist.hoverX = null; drawTrend(); }, 2500));
$('btnHistCsv').onclick = () => {
  const { dk, data } = histView();
  if (!data.length) { alert('Ngày ' + fmtDate(dk) + ' chưa có dữ liệu đo.'); return; }
  download(`lich_su_do_${dk}.csv`, whoLine(';') + 'Date;Time;BPM;SpO2\n' + data.map(p => `${fmtDate(dk)};${fmtHM(p[0], true)};${p[1]};${p[2]}`).join('\n'));
};
$('btnHistClear').onclick = () => {
  const dk = $('histDate').value || hist.today;
  if (!confirm('Xóa toàn bộ lịch sử đo của ngày ' + fmtDate(dk) + ' trên ESP32?')) return;
  if (S.mode === 'demo') { hist.demoData = []; histRequest(dk); return; }
  if (sendCmd({ cmd: 'histdel', d: dk })) setTimeout(() => histRequest(dk), 500);
};
$('btnLog').onclick = () => download('data_log.csv', whoLine(';') + LOG_HEAD + '\n' + logLines.join('\n'));
$('btnCsv').onclick = () => { const t0 = record.length ? record[0][0] : 0; download('song_tho_ir_red.csv', whoLine(',') + 'time_ms,ir,red\n' + record.map(r => `${(r[0] - t0).toFixed(0)},${r[1]},${r[2]}`).join('\n')); };

// =====================================================================
//  ĐĂNG NHẬP – họ tên + email người đo
//  Lưu trên trình duyệt: sessionStorage (phiên hiện tại), localStorage (ghi nhớ)
// =====================================================================
let user = null;
function whoLine(sep) { return user ? `Người đo${sep}${user.name}${sep}${user.email}\n` : ''; }
function showUser() {
  $('chipUser').textContent = '👤 ' + (user ? user.name : '—');
  $('chipUser').title = user ? user.email : '';
}
function setLoginErr(f, e, text) { $(f).classList.toggle('bad', !!text); $(e).textContent = text; }
function openLogin() {
  const saved = store.get('user', null);
  if (saved) { $('inName').value = saved.name; $('inEmail').value = saved.email; }
  $('login').classList.add('show'); document.body.classList.add('locked');
  setTimeout(() => $('inName').focus(), 50);
}
$('loginForm').onsubmit = e => {
  e.preventDefault();
  const name = $('inName').value.trim().replace(/\s+/g, ' ');
  const email = $('inEmail').value.trim().toLowerCase();
  let ok = true;
  if (!name) { setLoginErr('lfName', 'leName', 'Vui lòng nhập họ và tên.'); ok = false; }
  else if (!/^[\p{L}\s]+$/u.test(name)) { setLoginErr('lfName', 'leName', 'Họ tên chỉ gồm chữ cái.'); ok = false; }
  else if (name.split(' ').length < 2) { setLoginErr('lfName', 'leName', 'Vui lòng nhập đầy đủ họ và tên.'); ok = false; }
  else setLoginErr('lfName', 'leName', '');
  if (!email) { setLoginErr('lfEmail', 'leEmail', 'Vui lòng nhập email.'); ok = false; }
  else if (!/^[^\s@]+@[^\s@]+\.[^\s@]{2,}$/.test(email)) { setLoginErr('lfEmail', 'leEmail', 'Email không hợp lệ.'); ok = false; }
  else setLoginErr('lfEmail', 'leEmail', '');
  if (!ok) return;
  user = { name, email };
  try { sessionStorage.setItem('hm_session', JSON.stringify(user)); } catch (err) {}
  if ($('chkRemember').checked) store.set('user', user); else try { localStorage.removeItem('hm_user'); } catch (err) {}
  showUser();
  $('login').classList.remove('show'); document.body.classList.remove('locked');
};
$('inName').oninput = () => $('lfName').classList.remove('bad');
$('inEmail').oninput = () => $('lfEmail').classList.remove('bad');
$('btnLogout').onclick = () => {
  if (!confirm('Đăng xuất người đo ' + (user ? user.name : '') + '?')) return;
  user = null; try { sessionStorage.removeItem('hm_session'); } catch (err) {}
  showUser(); $('btnRestart').click(); openLogin();
};
$('loginLogo').src = document.querySelector('.logo-box img').src;   // dùng lại logo sẵn có, không nhân đôi base64
try { user = JSON.parse(sessionStorage.getItem('hm_session') || 'null'); } catch (err) {}
if (user) { $('login').classList.remove('show'); document.body.classList.remove('locked'); } else openLogin();
showUser();

// =====================================================================
//  KHỞI ĐỘNG
// =====================================================================
$('selMode').value = settings.mode; $('inDev').value = settings.dev; $('inAddr').value = settings.addr; $('inBroker').value = settings.broker;
$('log').value = LOG_HEAD;
setSound(false);
if (store.get('sound', false)) $('btnSound').textContent = '🔇 Âm thanh: TẮT (bấm để bật)';
(function frame() { drawWave(); requestAnimationFrame(frame); })();
window.addEventListener('resize', drawTrend);
connect();
</script>
</body>
</html>
<!-- ===== KẾT THÚC TRANG WEB ===== -->
)rawliteral";

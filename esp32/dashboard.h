#pragma once

static const char PAGE[] PROGMEM = R"raw(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>Pool water</title>
<style>
  :root {
    --ink: #f4fbfa;
    --muted: #9ec4c4;
    --line: rgba(255,255,255,0.12);
    --card: rgba(10, 32, 40, 0.78);
    --good: #3dcc8e;
    --warn: #e6b450;
    --bad: #ef6b6b;
    --aqua: #8ef0e2;
  }
  * { box-sizing: border-box; }
  body {
    margin: 0;
    min-height: 100vh;
    color: var(--ink);
    font-family: "Segoe UI", system-ui, sans-serif;
    background:
      radial-gradient(900px 420px at 8% -10%, rgba(142, 240, 226, 0.16), transparent 55%),
      radial-gradient(700px 420px at 100% 0%, rgba(56, 150, 190, 0.22), transparent 50%),
      #07181f;
  }
  .wrap { max-width: 1040px; margin: 0 auto; padding: 28px 18px 48px; }
  header { display: flex; justify-content: space-between; gap: 16px; align-items: flex-end; }
  .brand { margin: 0; font-size: 13px; letter-spacing: 0.16em; text-transform: uppercase; color: var(--aqua); }
  h1 { margin: 6px 0 0; font-size: 40px; letter-spacing: -0.04em; font-weight: 600; }
  .live { display: flex; align-items: center; gap: 8px; color: var(--muted); font-size: 14px; }
  .dot { width: 9px; height: 9px; border-radius: 50%; background: #567; }
  .dot.on { background: var(--good); box-shadow: 0 0 10px var(--good); }
  .hero, .card {
    background: var(--card);
    border: 1px solid var(--line);
    border-radius: 22px;
    backdrop-filter: blur(8px);
  }
  .hero { margin-top: 22px; padding: 26px 26px 22px; }
  .eyebrow { margin: 0; color: var(--muted); font-size: 13px; letter-spacing: 0.08em; text-transform: uppercase; }
  #verdict { margin: 8px 0 0; font-size: 48px; letter-spacing: -0.045em; line-height: 1; }
  #verdict.good { color: var(--good); }
  #verdict.warn { color: var(--warn); }
  #verdict.bad { color: var(--bad); }
  #reason { margin: 14px 0 0; max-width: 640px; color: #d5ecec; font-size: 17px; line-height: 1.45; }
  .score-head { display: flex; justify-content: space-between; margin-top: 22px; color: var(--muted); font-size: 13px; }
  .score-head b { color: var(--ink); font-size: 18px; }
  .score { height: 14px; border-radius: 99px; background: rgba(255,255,255,0.08); overflow: hidden; margin-top: 8px; }
  #score-fill { display: block; height: 100%; width: 0; border-radius: 99px; background: var(--good); transition: width 0.4s ease; }
  #score-fill.warn { background: var(--warn); }
  #score-fill.bad { background: var(--bad); }
  .legend { display: flex; gap: 16px; margin-top: 14px; color: var(--muted); font-size: 12px; }
  .legend i { display: inline-block; width: 18px; height: 8px; border-radius: 99px; margin-right: 6px; vertical-align: middle; }
  .legend .g { background: var(--good); }
  .legend .a { background: var(--warn); }
  .legend .n { background: #fff; width: 3px; height: 12px; }
  .grid { display: grid; grid-template-columns: 1fr 1fr; gap: 14px; margin-top: 14px; }
  .card { padding: 18px 18px 16px; box-shadow: inset 0 3px 0 transparent; }
  .card.good { box-shadow: inset 0 3px 0 var(--good); }
  .card.warn { box-shadow: inset 0 3px 0 var(--warn); }
  .card.bad { box-shadow: inset 0 3px 0 var(--bad); }
  .card-top { display: flex; justify-content: space-between; gap: 12px; align-items: flex-start; }
  .about { margin: 4px 0 0; color: var(--muted); font-size: 13px; }
  .pill { font-size: 12px; padding: 5px 10px; border-radius: 99px; background: rgba(255,255,255,0.08); color: var(--muted); white-space: nowrap; }
  .pill.good { color: var(--good); background: rgba(61, 204, 142, 0.14); }
  .pill.warn { color: var(--warn); background: rgba(230, 180, 80, 0.14); }
  .pill.bad { color: var(--bad); background: rgba(239, 107, 107, 0.14); }
  .caption { margin: 16px 0 0; color: var(--muted); font-size: 12px; letter-spacing: 0.08em; text-transform: uppercase; }
  .value { margin: 2px 0 0; font-size: 52px; letter-spacing: -0.05em; font-variant-numeric: tabular-nums; line-height: 1; }
  .value span { font-size: 18px; margin-left: 4px; color: var(--muted); letter-spacing: 0; }
  .should { margin: 10px 0 14px; color: var(--muted); font-size: 14px; }
  .should b { color: var(--ink); font-weight: 600; }
  .track { position: relative; height: 12px; border-radius: 99px; background: rgba(255,255,255,0.08); }
  .zone { position: absolute; top: 0; bottom: 0; border-radius: 99px; }
  .zone.ok { background: rgba(230, 180, 80, 0.45); }
  .zone.ideal { background: rgba(61, 204, 142, 0.9); }
  .mark {
    display: none;
    position: absolute; top: -5px; width: 4px; height: 22px; margin-left: -2px;
    border-radius: 4px; background: #fff; box-shadow: 0 0 0 3px rgba(7, 24, 31, 0.55);
  }
  .scale { display: flex; justify-content: space-between; margin-top: 6px; color: var(--muted); font-size: 11px; }
  footer { margin-top: 18px; color: var(--muted); font-size: 12px; line-height: 1.5; }
  @media (max-width: 760px) {
    h1 { font-size: 32px; }
    #verdict { font-size: 36px; }
    .value { font-size: 42px; }
    .grid { grid-template-columns: 1fr; }
    header { align-items: flex-start; flex-direction: column; }
  }
</style>
</head>
<body>
  <div class="wrap">
    <header>
      <div>
        <p class="brand">Pool monitor</p>
        <h1>Water right now</h1>
      </div>
      <div class="live"><i class="dot" id="dot"></i><span id="live">Waiting for the Nano</span></div>
    </header>

    <section class="hero">
      <p class="eyebrow">Can you swim</p>
      <h2 id="verdict">Waiting for sensors</h2>
      <p id="reason">The page is ready. Readings appear after the Nano finishes its short ORP startup.</p>
      <div class="score-head"><span>Swim readiness</span><b id="score">—</b></div>
      <div class="score"><i id="score-fill"></i></div>
      <div class="legend"><span><i class="g"></i>Where it should be</span><span><i class="a"></i>Still acceptable</span><span><i class="n"></i>Right now</span></div>
    </section>

    <section class="grid" id="grid"></section>
    <footer>Pool guide used here: pH 7.2–7.6, sanitizer ORP 650–750 mV, clear water under 1 NTU, and 26–28 °C. This is a live reading from your sensors, not a lab certificate.</footer>
  </div>
<script>
const specs = [
  { key: "ph", name: "pH", about: "Acid and alkali balance", unit: "", digits: 2, min: 6, max: 8.8,
    ideal: [7.2, 7.6], ok: [7.2, 7.8], should: "7.2 – 7.6",
    warnText: "pH is acceptable, and it is better closer to 7.4.",
    lowText: "pH is too low for a pool. It should be 7.2 to 7.6.",
    highText: "pH is too high. It should be 7.2 to 7.6." },
  { key: "orp", name: "ORP", about: "Sanitizer strength", unit: "mV", digits: 0, min: 400, max: 900,
    ideal: [650, 750], ok: [650, 800], should: "650 – 750 mV",
    warnText: "Sanitizer is a little strong, but still in a workable range.",
    lowText: "The sanitizer is weak. ORP should be 650 to 750 mV before a swim.",
    highText: "The sanitizer is harsher than a pool needs." },
  { key: "turb", name: "Turbidity", about: "How clear the water is", unit: "NTU", digits: 1, min: 0, max: 20,
    ideal: [0, 1], ok: [0, 5], should: "Under 1 NTU",
    warnText: "The water is a little hazy. Clear pool water is under 1 NTU.",
    lowText: "The water is clear.",
    highText: "The water is too cloudy to see through safely." },
  { key: "temp", name: "Temperature", about: "Comfort of the water", unit: "°C", digits: 1, min: 18, max: 36,
    ideal: [26, 28], ok: [24, 30], should: "26 – 28 °C",
    warnText: "Temperature is swimmable, and 26 to 28 °C is the comfortable spot.",
    lowText: "The water is cooler than a comfortable swim.",
    highText: "The water is warmer than a comfortable swim." }
];

const grid = document.getElementById("grid");
specs.forEach(function (spec) {
  const card = document.createElement("article");
  card.className = "card";
  card.id = "card-" + spec.key;
  card.innerHTML =
    '<div class="card-top"><div><p class="eyebrow">' + spec.name + '</p><p class="about">' + spec.about + '</p></div>' +
    '<span class="pill" id="pill-' + spec.key + '">—</span></div>' +
    '<p class="caption">Right now</p>' +
    '<p class="value" id="val-' + spec.key + '">—</p>' +
    '<p class="should">Should be <b>' + spec.should + '</b></p>' +
    '<div class="track"><i class="zone ok" id="ok-' + spec.key + '"></i><i class="zone ideal" id="ideal-' + spec.key + '"></i><i class="mark" id="mark-' + spec.key + '"></i></div>' +
    '<div class="scale"><span>' + spec.min + '</span><span>' + spec.max + (spec.unit ? " " + spec.unit : "") + '</span></div>';
  grid.appendChild(card);
  place(document.getElementById("ok-" + spec.key), spec, spec.ok[0], spec.ok[1]);
  place(document.getElementById("ideal-" + spec.key), spec, spec.ideal[0], spec.ideal[1]);
});

function place(el, spec, a, b) {
  const span = spec.max - spec.min;
  el.style.left = ((a - spec.min) / span * 100) + "%";
  el.style.width = ((b - a) / span * 100) + "%";
}

function judge(spec, value) {
  if (value >= spec.ideal[0] && value <= spec.ideal[1]) {
    return { pts: 25, tone: "good", label: "On target", text: null };
  }
  if (value >= spec.ok[0] && value <= spec.ok[1]) {
    return { pts: 16, tone: "warn", label: "Acceptable", text: spec.warnText };
  }
  const below = value < spec.ok[0];
  return { pts: 0, tone: "bad", label: below ? "Low" : "High", text: below ? spec.lowText : spec.highText };
}

function render(data) {
  const live = data && data.ok;
  document.getElementById("dot").className = live ? "dot on" : "dot";
  document.getElementById("live").textContent = live ? "Live · " + data.age + "s ago" : "No live reading";

  if (!live) {
    document.getElementById("verdict").className = "";
    document.getElementById("verdict").textContent = "Waiting for sensors";
    document.getElementById("reason").textContent = "The Nano has not sent a fresh reading. Check power, the serial wires, and that both sketches are running.";
    document.getElementById("score").textContent = "—";
    const fill = document.getElementById("score-fill");
    fill.style.width = "0";
    fill.className = "";
    return;
  }

  let total = 0;
  let possible = 0;
  const notes = [];
  specs.forEach(function (spec) {
    const raw = data[spec.key];
    const card = document.getElementById("card-" + spec.key);
    const pill = document.getElementById("pill-" + spec.key);
    const val = document.getElementById("val-" + spec.key);
    const mark = document.getElementById("mark-" + spec.key);
    if (raw === null || raw === undefined || Number.isNaN(raw)) {
      card.className = "card";
      pill.className = "pill";
      pill.textContent = "No probe";
      val.innerHTML = "—";
      mark.style.display = "none";
      return;
    }
    const result = judge(spec, raw);
    total += result.pts;
    possible += 25;
    if (result.text) notes.push(result.text);
    card.className = "card " + result.tone;
    pill.className = "pill " + result.tone;
    pill.textContent = result.label;
    const shown = raw.toFixed(spec.digits);
    val.innerHTML = shown + (spec.unit ? '<span>' + spec.unit + '</span>' : '');
    const pct = Math.max(0, Math.min(100, (raw - spec.min) / (spec.max - spec.min) * 100));
    mark.style.display = "block";
    mark.style.left = pct + "%";
  });

  const score = possible ? Math.round(total / possible * 100) : 0;
  const critical = data.ph < 6.8 || data.ph > 8.2 || data.orp < 650 || data.turb > 5;
  let tone = "good";
  let title = "Good to swim";
  if (critical || score < 60) {
    tone = "bad";
    title = "Stay out for now";
  } else if (score < 85) {
    tone = "warn";
    title = "Swim with care";
  }
  if (data.temp === null) notes.push("Temperature is not included because the probe is not connected.");
  const verdict = document.getElementById("verdict");
  verdict.className = tone;
  verdict.textContent = title;
  document.getElementById("reason").textContent = notes.length
    ? notes.join(" ")
    : "pH, sanitizer, clarity, and temperature are where pool water should be.";
  document.getElementById("score").textContent = score + " / 100";
  const fill = document.getElementById("score-fill");
  fill.style.width = score + "%";
  fill.className = tone === "good" ? "" : tone;
}

async function tick() {
  try {
    const res = await fetch("/data", { cache: "no-store" });
    render(await res.json());
  } catch (err) {
    render({ ok: false });
  }
}
tick();
setInterval(tick, 2000);
</script>
</body>
</html>
)raw";

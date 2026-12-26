// Our own people. A character is plain data: torso cut, clothes (a small drawing), hair grown on the head ball, glasses.
#include <stdexcept>
#include "people_int.h"

namespace rk::people {
// ------------------------------------------------------------------ clothes. Origin at the neck, x = 0 the middle of the torso, everything outside the torso is cut away
static double front(double yaw) { return clamp(yaw, -1.1, 1.1) * 46; }   // where the middle of the chest is after a turn
static void fold(Canvas& c, vec2 a, vec2 b, vec2 e, double w, Rgba col) { taper(c, a, b, e, 0.6, w, 0.4, col); }
static void trousers(Canvas& c, double y, const char* col) { c.fillStyle(Rgba(col)); c.fillRect(-150, y, 300, 200); penStroke(c, {{-90, y - 1}, {0, y + 1.5}, {90, y}}, Rgba(INK), 4.2, 0.7); }

/** Teal zip jacket, collar open over a cream tee. */
static void tealJacket(Canvas& c, const Body& b, double yaw) {
  const Rgba seam("#0c5458"), dark("#127a7c"), deep("#0e6468"), light("#3cc0b8"), ink(INK); const double h = b.h, x = front(yaw), hem = h * 0.8, end = h * 0.9;
  weave(c, b, deep, light, 3); trousers(c, end, "#2c3148");
  c.fillStyle(dark); c.fillRect(-150, hem, 300, end - hem); for (int i = -14; i < 15; i++) { double u = i * 8 + x * 0.6; line(c, {{u, hem + 3}, {u * 0.98, end - 2}}, rgba(seam, 0.5), 1.5, false); } penStroke(c, {{-80, hem - 1}, {0, hem + 2}, {80, hem - 1}}, seam, 2.4, 0.8);
  // raglan seams, from the collar to under the arms
  penStroke(c, {{x - 30, 4}, {x * 0.5 - 40, 36}, {-b.wm - 2, 74}}, rgba(seam, 0.85), 2.1); penStroke(c, {{x + 30, 4}, {x * 0.5 + 40, 36}, {b.wm + 2, 74}}, rgba(seam, 0.85), 2.1);
  // folds: where the elbow pushes and above the band
  fold(c, {-b.wm - 2, 88}, {-b.wm + 16, 96}, {-b.wm + 34, 94}, 3.6, rgba(deep, 0.8)); fold(c, {-b.wm - 2, 98}, {-b.wm + 10, 108}, {-b.wm + 22, 108}, 3, rgba(deep, 0.7)); fold(c, {b.wm + 2, 92}, {b.wm - 14, 101}, {b.wm - 32, 99}, 3.6, rgba(deep, 0.8)); fold(c, {b.wm + 2, 103}, {b.wm - 9, 112}, {b.wm - 20, 112}, 3, rgba(deep, 0.7));
  fold(c, {x * 0.9 - 7, hem - 3}, {x * 0.9 - 12, hem - 14}, {x * 0.9 - 9, hem - 28}, 3, rgba(deep, 0.7)); fold(c, {x * 0.9 + 9, hem - 3}, {x * 0.9 + 15, hem - 11}, {x * 0.9 + 13, hem - 22}, 3, rgba(deep, 0.7));
  // pockets: slanted openings low, a zipped one on the chest
  for (int s : {-1, 1}) { double px = x * 0.8 + s * 34; penStroke(c, {{px - s * 5, hem - 46}, {px + s * 1.5, hem - 30}, {px + s * 6, hem - 13}}, seam, 4.4, 0.35); penStroke(c, {{px - s * 7.4, hem - 44}, {px + s * 3.4, hem - 13}}, rgba(light, 0.75), 1.3, 0.2); }
  { double px = x * 0.85 + 31; penStroke(c, {{px - 12, 66.6}, {px + 11, 61.6}}, seam, 4.6, 0.6); line(c, {{px - 10, 65.2}, {px + 9, 61}}, Rgba("#d7dde0"), 1.3, false); line(c, {{px + 10, 62}, {px + 11, 72}}, Rgba("#f08a3c"), 3.4, false); }
  // zip down the front
  double zx = x * 0.9; penStroke(c, {{x, 52}, {zx, hem}, {zx, end}}, seam, 5.8, 0.8); c.setLineDash({2.6, 2.6}); line(c, {{x, 54}, {zx, hem}, {zx, end}}, Rgba("#dfe4e6"), 3); c.setLineDash({});
  // tee in the open collar, then the two collar flaps
  piece(c, [&] { poly(c, {{x - 27, -20}, {x + 27, -20}, {x + 1, 58}, {x - 1, 58}}); }, Rgba("#f7efdd"), ink, 1, 1); penStroke(c, {{x - 22, 6}, {x, 23}, {x + 22, 6}}, Rgba("#cdbf9f"), 2.6);
  for (int s : {-1, 1}) { Pts f{{x + s * 24, -20, 1}, {x + s * 42, -16, 1}, {x + s * 40, 14}, {x + s * 28, 44, 1}, {x + s * 2.5, 59, 1}, {x + s * 13, 24}}; piece(c, [&] { curve(c, f); }, Rgba("#1c9b99"), Rgba("#123a40"), 1.1, 2.6); penStroke(c, {{x + s * 36, -8}, {x + s * 34, 14}, {x + s * 25, 36}}, rgba(light, 0.6), 1.7, 0.1); }
  line(c, {{zx - 1, 60}, {zx - 2, 74}}, ink, 6, false); line(c, {{zx - 1, 61}, {zx - 2, 73}}, Rgba("#f08a3c"), 3.2, false);                                          // orange pull
}
/** Long coral coat with a wide scarf. */
static void coralCoat(Canvas& c, const Body& b, double yaw) {
  const Rgba seam("#8e2f33"), ink(INK); const double h = b.h, x = front(yaw); weave(c, b, seam, Rgba("#ff9d8c"), 5, 1.3); penStroke(c, {{x + 7, 30}, {x + 8.5, h * 0.5}, {x + 9, h}}, seam, 3, 0.7); for (int i = 0; i < 3; i++) for (int s : {-1, 1}) button(c, x + s * 13 + 2, h * (0.4 + i * 0.15), 4.4, Rgba("#f6dfb4"));
  for (int s : {-1, 1}) { piece(c, [&] { c.beginPath(); c.roundRect(x * 0.8 + s * 36 - 14, h * 0.62, 28, 9, 3); }, Rgba("#dd5a54"), seam, 0.7, 1.4); } penStroke(c, {{-80, h * 0.55}, {-b.wm + 26, h * 0.52}}, rgba(seam, 0.7), 2.6, 0.2); penStroke(c, {{80, h * 0.5}, {b.wm - 20, h * 0.47}}, rgba(seam, 0.7), 2.6, 0.2);
  Pts w{{-60, -20, 1}, {60, -20, 1}, {50, 24}, {x + 14, 40}, {x - 20, 38}, {-52, 20}}; piece(c, [&] { curve(c, w); }, Rgba("#f2b53c"), ink, 1.3, 3); penStroke(c, {{-46, 8}, {x, 24}, {48, 6}}, Rgba("#b9791c"), 2.4, 0.2); piece(c, [&] { poly(c, {{x - 26, 34}, {x - 4, 38}, {x - 8, 92}, {x - 30, 88}}); }, Rgba("#f2b53c"), ink, 1.2, 2.6); for (int i = 0; i < 3; i++) line(c, {{x - 26 + i * 7, 79}, {x - 27 + i * 7, 90}}, Rgba("#b9791c"), 2.2, false);
}
/** Mustard cardigan over a shirt with a bow tie. */
static void cardigan(Canvas& c, const Body& b, double yaw) {
  const Rgba seam("#7a5210"), ink(INK); const double h = b.h, x = front(yaw); trousers(c, h * 0.9, "#4a4038"); for (int i = -10; i < 11; i++) { double u = i * 12 + x * 0.6; line(c, {{u * 0.86, 0}, {u, h * 0.8}}, rgba(seam, 0.24), i % 2 ? 1.2 : 2.0); } c.fillStyle(Rgba("#c78f22")); c.fillRect(-150, h * 0.81, 300, h * 0.09); penStroke(c, {{-90, h * 0.81}, {0, h * 0.815}, {90, h * 0.81}}, seam, 2.2, 0.8);
  piece(c, [&] { poly(c, {{x - 28, -20}, {x + 28, -20}, {x + 2, h * 0.46}, {x - 2, h * 0.46}}); }, Rgba("#e9eef6"), ink, 1.1, 1.4); penStroke(c, {{x, h * 0.46}, {x + 0.6, h * 0.7}, {x, h * 0.9}}, seam, 2.8, 0.6); for (int i = 0; i < 3; i++) button(c, x + 7, h * (0.53 + i * 0.11), 4.2, Rgba("#7a4d24"));
  for (int s : {-1, 1}) { piece(c, [&] { curve(c, {{x, 26, 1}, {x + s * 20, 15, 1}, {x + s * 21, 37, 1}}); }, Rgba("#b8342f"), ink, 1.2, 2.2); } piece(c, [&] { c.beginPath(); c.ellipse(x, 26, 5, 5.4, 0, 0, 2 * PI); }, Rgba("#c63f38"), ink, 1.1, 1.6);
}
/** Cream shirt with navy stripes and a small collar. */
static void stripedShirt(Canvas& c, const Body& b, double yaw) {
  const Rgba ink(INK); const double h = b.h, x = front(yaw); for (int i = 0; i < 6; i++) { double y = h * (0.2 + i * 0.125); line(c, {{-100, y - 5}, {x * 0.4, y + 3}, {100, y - 5}}, Rgba("#2f4a86"), 9.5); } trousers(c, h * 0.9, "#3a3f55");
  for (int s : {-1, 1}) { piece(c, [&] { curve(c, {{x, 14, 1}, {x + s * 32, -18, 1}, {x + s * 38, 14, 1}, {x + s * 16, 36, 1}}); }, Rgba("#f7efdf"), ink, 1.1, 2.4); } penStroke(c, {{x, 14}, {x + 0.5, 36}, {x, 58}}, ink, 2.6, 0.3); button(c, x + 6, 42, 2.8, Rgba("#d8cdb4"));
}

// ------------------------------------------------------------------ hair
/** Copper hair with short sides and a quiff that sweeps to the picture's right. */
static Hair quiff() {
  Hair h; h.on = true; h.col = "#b4552a"; h.dark = "#6e2f18"; h.hi = "#d9783a"; h.volume = 3; h.top = 3;
  h.line = {{-175, 58}, {-140, 54}, {-114, 46}, {-96, 37}, {-82, 27}, {-73, 12}, {-66, -14}, {-58, -44}, {-36, -61}, {-8, -67}, {22, -71}, {44, -68}, {58, -48}, {66, -14}, {73, 12}, {82, 27}, {96, 37}, {114, 46}, {140, 54}, {175, 58}};
  // the quiff: its lower edge lies just over the hairline. Two depths per point (turned left, turned right) keep the crest leaning forward over the forehead from either side
  Lock q; q.sway = 1; q.p = {{-68, -49, 60, 1, 34}, {-79, -84, 62, 0, -14}, {-52, -119, 58, 0, 0}, {-6, -142, 44, 0, 22}, {44, -146, 18, 0, 44}, {82, -128, -6, 1, 56}, {70, -118, 4, 0, 58}, {95, -104, -4, 1, 54}, {79, -84, 22, 0, 60}, {72, -54, 50, 1, 60}, {44, -67, 72, 0, 74}, {4, -63, 88, 0, 88}, {-36, -58, 80, 0, 66}};
  q.shine = {{-56, -92, 60, 0, 4}, {-22, -121, 48, 0, 20}, {28, -135, 26, 0, 40}, {54, -132, 12, 0, 46}, {20, -120, 40, 0, 44}, {-22, -103, 58, 0, 26}};
  q.strands = {{{-56, -66, 66, 0, 40}, {-26, -102, 58, 0, 30}, {36, -121, 34, 0, 46}}, {{-26, -66, 82, 0, 66}, {8, -94, 66, 0, 58}, {64, -106, 24, 0, 58}}, {{16, -72, 86, 0, 84}, {38, -87, 66, 0, 70}, {66, -90, 36, 0, 62}}}; h.locks.push_back(q);
  h.strands = {{{-80, -30, 0}, {-86, -8, 0}, {-88, 10, 0}}, {{80, -30, 0}, {86, -8, 0}, {88, 10, 0}}, {{-104, -52, 0}, {-112, -20, 0}, {-120, 14, 0}}, {{104, -52, 0}, {112, -20, 0}, {120, 14, 0}}}; return h;
}
/** Dark bob with a full fringe. */
static Hair bob() {
  Hair h; h.on = true; h.col = "#3f3552"; h.dark = "#231c33"; h.hi = "#6a5c8c"; h.volume = 9; h.top = 7;
  h.line = {{-175, 96}, {-120, 96}, {-84, 92}, {-60, 84, 1}, {-56, 40}, {-54, -6}, {-50, -34, 1}, {-28, -38}, {0, -36}, {28, -39}, {50, -34, 1}, {54, -6}, {56, 40}, {60, 84, 1}, {84, 92}, {120, 96}, {175, 96}};
  Lock b; b.behind = true; b.p = {{-100, -20, 0}, {-60, -60, -30}, {60, -60, -30}, {100, -20, 0}, {112, 46, -10}, {108, 92, -20, 1}, {60, 102, -50}, {0, 104, -60}, {-60, 102, -50}, {-108, 92, -20, 1}, {-112, 46, -10}}; h.locks.push_back(b);
  h.strands = {{{-34, -100, 0}, {-32, -70, 0}, {-30, -44, 0}}, {{-10, -102, 0}, {-8, -70, 0}, {-8, -44, 0}}, {{16, -102, 0}, {14, -70, 0}, {12, -44, 0}}, {{38, -98, 0}, {34, -70, 0}, {32, -46, 0}}, {{-78, -20, 0}, {-80, 30, 0}, {-78, 74, 0}}, {{78, -20, 0}, {80, 30, 0}, {78, 74, 0}}}; return h;
}
/** Tight dark curls. */
static Hair curls() {
  Hair h; h.on = true; h.col = "#4c352c"; h.dark = "#2a1b18"; h.hi = "#775243"; h.volume = 10; h.top = 14; h.bumps = 17; h.bump = 9;
  h.line = {{-175, 56}, {-130, 50}, {-104, 26}, {-94, 16, 1}, {-78, 18, 1}, {-70, -14}, {-60, -40}, {-46, -40}, {-38, -56}, {-22, -50}, {-10, -62}, {8, -52}, {22, -62}, {38, -50}, {50, -52}, {62, -36}, {70, -14}, {78, 18, 1}, {94, 16, 1}, {104, 26}, {130, 50}, {175, 56}};
  rng r(5); for (int i = 0; i < 40; i++) { double lon = -156 + (i % 10) * 34 + (i / 10 % 2) * 17 + r() * 8, y = -92 + (i / 10) * 30 + r() * 8, a0 = r() * 6; if (std::fabs(lon) < 74 && y > -58) continue; std::vector<P3> s; for (int k = 0; k <= 5; k++) { double a = a0 + k * 0.75; s.push_back({lon + std::cos(a) * 6, y + std::sin(a) * 6, 0}); } h.strands.push_back(s); }
  // close up
  h.ragged = 5;
  /** One curl drawn flat on the head at (longitude, latitude): a hook that rolls in. a0: where the pen lands, turns: how far it goes round (negative = the other way). */
  auto hook = [](double lon, double lat, double r, double a0, double turns, double in, double lift) { std::vector<P3> s; const double L = rad(lon), B = rad(lat), R = 104; const vec3 C{R * std::cos(B) * std::sin(L), -R * std::sin(B), R * std::cos(B) * std::cos(L)}, X{std::cos(L), 0, -std::sin(L)}, Y{std::sin(B) * std::sin(L), std::cos(B), std::sin(B) * std::cos(L)};
    for (int k = 0; k <= 12; k++) { double u = k / 12.0, a = a0 + turns * 2 * PI * u, q = r * 1.25 * lerp(1, in, u) + lift; vec3 p = C + X * (std::cos(a) * q) + Y * (std::sin(a) * q * 0.86); s.push_back({p.x, p.y, p.z}); } return s; };
  const double at[][5] = {{-46, 47, 15, 2.6, 0.62}, {-16, 56, 17, 3.4, 0.66}, {20, 49, 15, -0.4, -0.62}, {49, 55, 16, 0, -0.6}, {-74, 40, 14, 2.8, 0.6}, {80, 34, 15, 0.2, -0.62}, {2, 80, 15, 3, 0.55}, {-100, 14, 14, 2.6, 0.6}, {104, 6, 14, 0.4, -0.6}, {-118, 44, 16, 2.8, 0.6}, {122, 42, 16, 0.2, -0.6}, {-140, 4, 16, 2.6, 0.6}, {146, 6, 16, 0.4, -0.6}, {180, 34, 18, 3, 0.6}};   // few and big, like the strokes in the house style
  for (auto& c : at) { h.closeStrands.push_back(hook(c[0], c[1], c[2], c[3], c[4], 0.4, 0)); h.closeShine.push_back(hook(c[0], c[1], c[2], c[4] > 0 ? 3.6 : -0.45, c[4] > 0 ? 0.26 : -0.26, 1, 6)); }
  return h;
}

// ------------------------------------------------------------------ extras on the head
static void moustache(Canvas& c, double yaw, double pitch) {
  vec3 p = onHead(0, 42, yaw, pitch); double k = clamp(p.z / 106, 0.2, 1.0); at(c, {.x = p.x, .y = p.y, .sx = k, .sy = 1}, [&] {
    for (int s : {-1, 1}) { curve(c, {{0, -7, 1}, {s * 16.0, -11}, {s * 34.0, -2}, {s * 44.0, 9, 1}, {s * 26.0, 13}, {s * 8.0, 9}, {0, 3, 1}}); paint(c, bothInk(Rgba("#e3dfe2"), Rgba(INK), 5)); line(c, {{s * 9.0, -2}, {s * 20.0, 0}, {s * 32.0, 6}}, Rgba("#a49dab"), 2); } });
}
/** White hair over the ears of a bald head. */
static void tufts(Canvas& c, double yaw, double pitch) {
  for (int s : {-1, 1}) { vec3 p = turnHead({s * 98.0, -6, 8}, yaw, pitch); if (p.z < -46) continue; double w = 0.55 + 0.45 * std::fabs(p.z) / 100; at(c, {.x = p.x, .y = p.y, .sx = s * w, .sy = 1}, [&] {
    Pts t{{-14, -30, 1}, {6, -36}, {16, -22}, {24, -8}, {17, 6}, {18, 22}, {4, 30}, {-10, 24, 1}, {-6, 4}, {-12, -10}}; curve(c, t); paint(c, bothInk(Rgba("#dcd8de"), Rgba(INK), 2 * THIN)); curve(c, t); paint(c, fillInk(Rgba("#dcd8de"))); line(c, {{-4, -20}, {8, -14}, {6, 2}}, Rgba("#a49dab"), 2.6); line(c, {{4, 4}, {8, 14}, {0, 22}}, Rgba("#a49dab"), 2.6); }); }
}
static void earrings(Canvas& c, double yaw, double pitch) { for (int s : {-1, 1}) { vec3 p = turnHead({s * 90.0, 60, 34}, yaw, pitch); if (p.z > 10) ell(c, p.x, p.y, 6, 8, 0, bothInk(Rgba("#f6c33c"), Rgba(INK), 3.4)); } }

/** A straw boater: a round brim, a flat round crown with a ribbon. Drawn as the solid it is (discs become ellipses), so it is a whole hat from every side. Origin = middle of the head it sits on. */
void drawHat(Canvas& c, double yaw, const Light& L, double tumble) {
  const Rgba ink(INK), straw("#f0d497"), brimCol("#e9c987"), weaveCol("rgba(168,124,60,.5)"), red("#b8342f"); const double E = rad(tumble), k = std::sin(E), up = std::cos(E), flat = std::max(0.035, std::fabs(k)), x0 = yaw * 7, y0 = -66, BRIM = 126, FOOT = 69, TOP = 64, TALL = 64; const bool left = std::cos(rad(L.ang)) < 0;
  /** The hat at height h over the brim is a circle; f: which half of it, +1 the near one (low when we look from above). */
  auto level = [&](double h) { return y0 - h * up; }; auto wide = [&](double h) { return lerp(FOOT, TOP, h / TALL) - 9 * std::pow(clamp((h - TALL + 14) / 14), 2.2); };      // the upper edge is rounded off
  const double near = k * up >= 0 ? 1 : -1; auto ring = [&](double h, double r, const Ink& i) { ell(c, x0, level(h), r, r * flat, 0, i); };
  auto wall = [&](double h0, double h1) { Pts p; const int n = 28; for (int i = 0; i <= n; i++) { double a = PI * i / n; p.push_back({x0 - std::cos(a) * wide(h0), level(h0) + near * std::sin(a) * wide(h0) * flat}); } for (int i = 0; i <= 8; i++) { double h = lerp(h0, h1, i / 8.0); p.push_back({x0 + wide(h), level(h)}); } for (int i = n; i >= 0; i--) { double a = PI * i / n; p.push_back({x0 - std::cos(a) * wide(h1), level(h1) + near * std::sin(a) * wide(h1) * flat}); } for (int i = 8; i >= 0; i--) { double h = lerp(h0, h1, i / 8.0); p.push_back({x0 - wide(h), level(h)}); } poly(c, p); };
  auto shade = [&] { Gradient g = c.createLinearGradient(left ? x0 + 74 : x0 - 74, 0, left ? x0 - 78 : x0 + 78, 0); g.addColorStop(0, "rgba(255,250,225,.35)").addColorStop(0.45, "rgba(120,80,60,0)").addColorStop(1, "rgba(84,58,96,.5)"); c.fillStyle(Paint(g)); c.fill(); };
  auto brim = [&] { for (double d : {5.0, 2.5, 0.0}) ell(c, x0, y0 + d, BRIM, BRIM * flat, 0, bothInk(ink, ink, 2 * THIN)); ring(0, BRIM, fillInk(brimCol)); for (int i = 1; i < 4; i++) ring(0, BRIM - i * 15, strokeInk(weaveCol, 1.8)); };
  auto crown = [&] {
    for (double h = 0; h <= TALL; h += 2) ring(h, wide(h), bothInk(ink, ink, 2 * THIN)); for (double h = 0; h <= TALL; h += 1) ring(h, wide(h), fillInk(straw));                                          // the solid: a stack of discs, so its outline is always right
    if (std::fabs(up) < 0.08) return; wall(0, TALL); shade(); auto front = [&](double h, Rgba col, double w) { Pts p; for (int i = 0; i <= 28; i++) { double a = PI * i / 28; p.push_back({x0 - std::cos(a) * wide(h), level(h) + near * std::sin(a) * wide(h) * flat}); } line(c, p, col, w); };       // the side of the crown we can see
    for (double h : {34.0, 43.0, 52.0}) front(h, weaveCol, 1.8); wall(3, 25); paint(c, fillInk(red)); wall(3, 25); shade(); for (double h : {3.0, 25.0}) front(h, ink, 2.4);
  };
  if (k >= 0) {                                                                                         // from above: brim, crown, and the flat oval top nearest to us
    brim(); crown(); const double t = TALL - 3; ring(t, wide(t) - 1, bothInk(Rgba("#f7e0a8"), rgba(ink, 0.55), 2)); for (double q : {0.72, 0.44}) if (flat > 0.12) ring(t, wide(t) * q, strokeInk(weaveCol, 1.8));
  } else {                                                                                              // from below: the crown behind, the brim, and the hollow in it
    crown(); brim(); ring(0, FOOT - 3, bothInk(Rgba("#7a4f3a"), ink, 5)); ell(c, x0, y0, FOOT - 5, (FOOT - 5) * flat, 0, {}); clipped(c, [&] { ell(c, x0, level(TALL * 0.8), TOP - 6, (TOP - 6) * flat, 0, bothInk(Rgba("#a9794f"), Rgba("#5b382b"), 3)); ell(c, x0, y0, FOOT - 5, (FOOT - 5) * flat, 0, strokeInk(Rgba("#e6dcc8"), 9)); });      // sweat band, and the inside of the top
  }
}

// ------------------------------------------------------------------ original channel cast: outfits
/** Kiko: crimson streetwear hoodie with cream drawstrings, kangaroo pocket and amber chest emblem. */
static void crimsonHoodie(Canvas& c, const Body& b, double yaw) {
  const Rgba seam("#861b22"), dark("#b4242a"), deep("#961e25"), light("#ff736a"), cream("#f7efdc"), ink(INK);
  const double h = b.h, x = front(yaw), hem = h * 0.80, end = h * 0.90;
  weave(c, b, deep, light, 9);
  trousers(c, end, "#23283c");
  // ribbed waistband
  c.fillStyle(dark); c.fillRect(-150, hem, 300, end - hem);
  for (int i = -14; i < 15; i++) { double u = i * 8 + x * 0.6; line(c, {{u, hem + 3}, {u * 0.98, end - 2}}, rgba(seam, 0.55), 1.5, false); }
  penStroke(c, {{-82, hem - 1}, {0, hem + 2}, {82, hem - 1}}, seam, 2.6, 0.8);
  // raglan shoulder seams & elbow folds
  penStroke(c, {{x - 28, 12}, {x * 0.5 - 40, 42}, {-b.wm - 2, 76}}, rgba(seam, 0.78), 2.0);
  penStroke(c, {{x + 28, 12}, {x * 0.5 + 40, 42}, {b.wm + 2, 76}}, rgba(seam, 0.78), 2.0);
  fold(c, {-b.wm - 2, 92}, {-b.wm + 16, 100}, {-b.wm + 32, 98}, 3.4, rgba(deep, 0.78));
  fold(c, {b.wm + 2, 94}, {b.wm - 15, 102}, {b.wm - 30, 100}, 3.4, rgba(deep, 0.78));
  // front kangaroo pocket
  {
    double px = x * 0.86, py = hem - 48, pw = 42;
    piece(c, [&] { curve(c, {{px - pw + 8, py, 1}, {px + pw - 8, py, 1}, {px + pw + 3, hem - 2, 1}, {px - pw - 3, hem - 2, 1}}); }, Rgba("#c42b31"), seam, 1.3, 2.2);
    penStroke(c, {{px - pw + 4, py + 4}, {px - pw - 1, py + 24}}, rgba(ink, 0.72), 3.6, 0.3);
    penStroke(c, {{px + pw - 4, py + 4}, {px + pw + 1, py + 24}}, rgba(ink, 0.72), 3.6, 0.3);
  }
  // small amber-gold lightning badge on chest
  {
    double bx = x * 0.85 + 28, by = 66;
    piece(c, [&] { poly(c, {{bx + 4, by - 12}, {bx - 6, by + 1}, {bx + 1, by + 1}, {bx - 4, by + 13}, {bx + 8, by - 1}, {bx + 1, by - 1}}); }, Rgba("#f6bf2e"), ink, 1.0, 1.8);
  }
  // cream undershirt peek + folded hoodie collar
  piece(c, [&] { poly(c, {{x - 22, -20}, {x + 22, -20}, {x + 2, 34}, {x - 2, 34}}); }, cream, ink, 1.0, 1.2);
  Pts hood{{-52, -22, 1}, {52, -22, 1}, {48, 12}, {x + 18, 34}, {x, 38}, {x - 18, 34}, {-48, 12}};
  piece(c, [&] { curve(c, hood); }, Rgba("#c0272e"), ink, 1.3, 2.8);
  penStroke(c, {{-38, 6}, {x, 26}, {38, 6}}, rgba(seam, 0.85), 2.2, 0.2);
  // two cream drawstrings with knotted tips
  for (int s : {-1, 1}) {
    double dx = x + s * 11, botY = 74 + (s > 0 ? 7 : 0);
    line(c, {{dx, 30}, {dx + s * 2.5, 52}, {dx + s * 1.5, botY}}, ink, 6.2, true);
    line(c, {{dx, 30}, {dx + s * 2.5, 52}, {dx + s * 1.5, botY}}, cream, 3.2, true);
    ell(c, dx + s * 1.5, botY + 2, 3.6, 4.2, 0, bothInk(Rgba("#f0b429"), ink, 1.8));
  }
}

/** Bia: cobalt-blue varsity bomber jacket over a warm cream graphic tee with gold snaps. */
static void cobaltBomber(Canvas& c, const Body& b, double yaw) {
  const Rgba seam("#183782"), dark("#1e469e"), light("#6b97f5"), cream("#faf3e3"), gold("#f2bf38"), ink(INK);
  const double h = b.h, x = front(yaw), hem = h * 0.80, end = h * 0.90;
  weave(c, b, seam, light, 12);
  trousers(c, end, "#202438");
  // striped varsity ribbed hem (navy / cream / gold)
  c.fillStyle(dark); c.fillRect(-150, hem, 300, end - hem);
  c.fillStyle(cream); c.fillRect(-150, hem + 5, 300, 3.6);
  c.fillStyle(gold); c.fillRect(-150, hem + 11, 300, 3.0);
  penStroke(c, {{-82, hem - 1}, {0, hem + 2}, {82, hem - 1}}, seam, 2.4, 0.8);
  // cream raglan piping seams
  penStroke(c, {{x - 28, 2}, {x * 0.5 - 38, 36}, {-b.wm - 2, 74}}, cream, 3.2);
  penStroke(c, {{x + 28, 2}, {x * 0.5 + 38, 36}, {b.wm + 2, 74}}, cream, 3.2);
  // open center showing cream tee + coral graphic stripe
  piece(c, [&] { poly(c, {{x - 20, -20}, {x + 20, -20}, {x + 15, hem}, {x - 15, hem}}); }, cream, ink, 1.2, 1.8);
  c.fillStyle(Rgba("#ee6c5e")); c.fillRect(x - 16, 60, 32, 12);
  c.fillStyle(gold); c.fillRect(x - 16, 75, 32, 5);
  penStroke(c, {{x - 18, 8}, {x, 22}, {x + 18, 8}}, Rgba("#d2c4a6"), 2.4);
  // gold snap buttons down the left placket
  for (int i = 0; i < 4; i++) button(c, x + 22, 34 + i * 28, 3.8, gold);
  // varsity star patch on chest
  ell(c, x - 30, 56, 10, 10, 0, bothInk(gold, ink, 2.0));
  ell(c, x - 30, 56, 4.5, 4.5, 0, fillInk(cream));
  // slanted pockets with cream trim
  for (int s : {-1, 1}) {
    double px = x * 0.8 + s * 33;
    penStroke(c, {{px - s * 4, hem - 42}, {px + s * 5, hem - 14}}, seam, 4.2, 0.35);
    penStroke(c, {{px - s * 6.5, hem - 40}, {px + s * 2.5, hem - 14}}, cream, 1.8, 0.25);
  }
  // varsity ribbed collar
  Pts col{{-44, -18, 1}, {44, -18, 1}, {38, 12}, {x + 18, 20}, {x - 18, 20}, {-38, 12}};
  piece(c, [&] { curve(c, col); }, dark, ink, 1.2, 2.4);
  penStroke(c, {{-36, 4}, {x, 15}, {36, 4}}, cream, 2.2, 0.2);
}

/** Vitor: tailored charcoal blazer over crisp white shirt, emerald silk tie & gold pocket square. */
static void executiveSuit(Canvas& c, const Body& b, double yaw) {
  const Rgba seam("#1d202c"), light("#5e6782"), shirt("#f7f9fc"), emerald("#1b9c6e"), emDark("#0e6647"), gold("#f5c23b"), ink(INK);
  const double h = b.h, x = front(yaw), end = h * 0.90;
  weave(c, b, seam, light, 17, 0.8);
  trousers(c, end, "#1d202b");
  // crisp white shirt V opening
  piece(c, [&] { poly(c, {{x - 28, -20}, {x + 28, -20}, {x + 3, h * 0.50}, {x - 3, h * 0.50}}); }, shirt, ink, 1.1, 1.6);
  // emerald silk necktie + knot
  piece(c, [&] { poly(c, {{x - 6, 16}, {x + 6, 16}, {x + 11, h * 0.48}, {x, h * 0.56}, {x - 11, h * 0.48}}); }, emerald, ink, 1.1, 2.0);
  line(c, {{x - 4, 34}, {x + 7, 46}}, emDark, 2.2, false);
  line(c, {{x - 7, 56}, {x + 8, 70}}, emDark, 2.2, false);
  piece(c, [&] { poly(c, {{x - 9, 4}, {x + 9, 4}, {x + 6, 20}, {x - 6, 20}}); }, emerald, ink, 1.1, 2.0);
  // notched suit lapels
  for (int s : {-1, 1}) {
    Pts lap{{x + s * 22, -20, 1}, {x + s * 40, -14, 1}, {x + s * 36, 26, 1}, {x + s * 24, 32, 1}, {x + s * 32, 46, 1}, {x + s * 4, h * 0.52, 1}, {x + s * 14, 22}};
    piece(c, [&] { curve(c, lap); }, Rgba("#43495e"), ink, 1.1, 2.4);
  }
  // center closure & suit buttons
  penStroke(c, {{x, h * 0.50}, {x + 0.5, h * 0.72}, {x, end}}, seam, 3.0, 0.7);
  for (int i = 0; i < 2; i++) button(c, x + 9, h * (0.58 + i * 0.14), 4.2, Rgba("#222530"));
  // gold pocket square on left chest
  {
    double px = x * 0.85 + 31, py = 62;
    piece(c, [&] { poly(c, {{px - 10, py}, {px - 3, py - 11}, {px + 5, py - 7}, {px + 10, py}}); }, gold, ink, 1.0, 1.4);
    penStroke(c, {{px - 12, py + 1}, {px + 12, py - 1}}, seam, 3.6, 0.5);
  }
  // flap pockets lower sides
  for (int s : {-1, 1}) {
    double px = x * 0.8 + s * 34;
    piece(c, [&] { c.beginPath(); c.roundRect(px - 13, h * 0.70, 26, 8, 2); }, Rgba("#2c3140"), seam, 0.9, 1.5);
  }
}

/** Nina: plum-lavender argyle knit vest over mint collared shirt, with coral headphones round her neck. */
static void plumVest(Canvas& c, const Body& b, double yaw) {
  const Rgba seam("#512d6e"), light("#ae7ad0"), mint("#ebf8f2"), coral("#eb5c38"), ink(INK);
  const double h = b.h, x = front(yaw), hem = h * 0.81, end = h * 0.90;
  weave(c, b, seam, light, 21);
  // subtle argyle knit diamonds
  for (int row = 0; row < 4; row++) {
    double ry = 42 + row * 28;
    for (int col = -2; col <= 2; col++) {
      double rx = x * 0.7 + col * 28 + (row % 2 ? 14 : 0);
      poly(c, {{rx, ry - 11}, {rx + 10, ry}, {rx, ry + 11}, {rx - 10, ry}});
      paint(c, fillInk(rgba(col % 2 ? light : seam, 0.26)));
    }
  }
  trousers(c, end, "#2a2238");
  c.fillStyle(Rgba("#673b88")); c.fillRect(-150, hem, 300, end - hem);
  penStroke(c, {{-78, hem - 1}, {0, hem + 2}, {78, hem - 1}}, seam, 2.2, 0.8);
  // crisp mint V-neck shirt + pointed collar flaps
  piece(c, [&] { poly(c, {{x - 28, -20}, {x + 28, -20}, {x + 2, 46}, {x - 2, 46}}); }, mint, ink, 1.1, 1.6);
  for (int s : {-1, 1}) {
    piece(c, [&] { poly(c, {{x, 12}, {x + s * 26, -16}, {x + s * 36, 12}, {x + s * 14, 30}}); }, mint, ink, 1.1, 2.2);
  }
  // chunky coral-orange headphones resting around the neck
  penStroke(c, {{x - 36, 12}, {x - 16, 44}, {x, 49}, {x + 16, 44}, {x + 36, 12}}, ink, 11.5, 0.9);
  penStroke(c, {{x - 36, 12}, {x - 16, 44}, {x, 49}, {x + 16, 44}, {x + 36, 12}}, coral, 6.2, 0.9);
  for (int s : {-1, 1}) {
    double hx = x + s * 32, hy = 24;
    piece(c, [&] { c.beginPath(); c.ellipse(hx, hy, 12, 16, s * 0.25, 0, 2 * PI); }, coral, ink, 1.3, 2.4);
    ell(c, hx - s * 3, hy, 5.5, 9.5, s * 0.25, bothInk(Rgba("#2c2934"), ink, 1.6));
  }
}

/** Bruno: forest-green quilted puffer vest over rust flannel collar & denim belt. */
static void pufferVest(Canvas& c, const Body& b, double yaw) {
  const Rgba seam("#18422a"), dark("#225638"), light("#5ca87a"), rust("#c9582c"), rustDark("#7a2e16"), ink(INK);
  const double h = b.h, x = front(yaw), end = h * 0.88;
  weave(c, b, seam, light, 29, 0.7);
  // horizontal quilted puffer channels
  for (int i = 1; i <= 4; i++) {
    double qy = h * (0.16 + i * 0.16);
    penStroke(c, {{-b.wb - 4, qy - 3}, {x * 0.5, qy + 3}, {b.wb + 4, qy - 3}}, seam, 3.6, 0.7);
    penStroke(c, {{-b.wb, qy - 7}, {x * 0.5, qy - 1}, {b.wb, qy - 7}}, rgba(light, 0.55), 1.6, 0.5);
  }
  // dark denim + leather belt & brass buckle
  trousers(c, end, "#2b3e5e");
  c.fillStyle(Rgba("#5c3a22")); c.fillRect(-150, end - 12, 300, 14);
  penStroke(c, {{-90, end - 12}, {0, end - 10}, {90, end - 12}}, ink, 2.6, 0.8);
  piece(c, [&] { c.beginPath(); c.roundRect(x * 0.9 - 11, end - 14, 22, 17, 3); }, Rgba("#e5b13a"), ink, 1.2, 2.0);
  c.fillStyle(Rgba("#4a2e1a")); c.fillRect(x * 0.9 - 5, end - 9, 10, 7);
  // heavy brass center zipper
  double zx = x * 0.9;
  penStroke(c, {{x, 38}, {zx, end - 13}}, seam, 6.2, 0.8);
  c.setLineDash({3.0, 2.8}); line(c, {{x, 40}, {zx, end - 14}}, Rgba("#e6c36a"), 3.2); c.setLineDash({});
  // rust plaid flannel shirt & stand-up vest collar
  piece(c, [&] { poly(c, {{x - 32, -20}, {x + 32, -20}, {x + 2, 46}, {x - 2, 46}}); }, rust, ink, 1.1, 1.8);
  for (int k = -2; k <= 2; k++) line(c, {{x + k * 9, -18}, {x + k * 9, 36}}, rgba(rustDark, 0.55), 2.4, false);
  line(c, {{x - 24, 14}, {x + 24, 14}}, rgba(rustDark, 0.55), 2.8, false);
  for (int s : {-1, 1}) {
    piece(c, [&] { curve(c, {{x + s * 22, -20, 1}, {x + s * 46, -14, 1}, {x + s * 42, 20}, {x + s * 10, 42, 1}}); }, dark, ink, 1.2, 2.4);
  }
  // side utility pockets
  for (int s : {-1, 1}) {
    double px = x * 0.8 + s * 42;
    penStroke(c, {{px - s * 4, end - 48}, {px + s * 5, end - 20}}, seam, 4.6, 0.35);
  }
}

// ------------------------------------------------------------------ original channel cast: hairstyles
/** Kiko: energetic spiky dark hair peeking beneath his backwards cap. */
static Hair spikyBlack() {
  Hair h; h.on = true; h.col = "#282430"; h.dark = "#14121a"; h.hi = "#544d6c"; h.volume = 6; h.top = 7;
  h.line = {{-175, 54}, {-135, 50}, {-108, 38}, {-92, 26}, {-82, 12}, {-74, -14}, {-64, -44}, {-42, -52, 1}, {-26, -38, 1}, {-12, -56, 1}, {6, -40, 1}, {24, -55, 1}, {44, -42, 1}, {64, -46}, {74, -14}, {82, 12}, {92, 26}, {108, 38}, {135, 50}, {175, 54}};
  // playful front spiky tufts sticking out under the cap front!
  Lock t; t.sway = 0.8;
  t.p = {{-56, -46, 68, 1, 44}, {-42, -30, 88, 1, 74}, {-28, -50, 82, 1, 72}, {-6, -28, 96, 1, 90}, {14, -48, 88, 1, 88}, {36, -32, 82, 1, 88}, {52, -48, 66, 1, 78}, {32, -62, 68, 0, 74}, {0, -64, 78, 0, 78}, {-34, -60, 70, 0, 58}};
  h.locks.push_back(t);
  h.strands = {{{-84, -24, 0}, {-90, -2, 0}, {-90, 14, 0}}, {{84, -24, 0}, {90, -2, 0}, {90, 14, 0}}};
  return h;
}

/** Bia: warm chestnut-auburn hair with side-swept fringe & dynamic high swinging ponytail. */
static Hair auburnPonytail() {
  Hair h; h.on = true; h.col = "#8f3f26"; h.dark = "#521e12"; h.hi = "#cc6e42"; h.volume = 8; h.top = 8;
  h.line = {{-175, 68}, {-130, 62}, {-96, 48}, {-76, 30}, {-66, 4}, {-60, -28}, {-44, -42, 1}, {-16, -34}, {18, -42}, {46, -54, 1}, {64, -26}, {70, 6}, {80, 32}, {102, 50}, {135, 62}, {175, 68}};
  // flowing high ponytail swinging behind the head!
  Lock p; p.behind = true; p.sway = 1.4;
  p.p = {{52, -88, -32, 1, -18}, {86, -112, -28, 0, -2}, {128, -86, -24, 0, 12}, {148, -36, -22, 0, 10}, {144, 22, -26, 0, -4}, {124, 62, -30, 1, -14}, {106, 34, -36}, {102, -16, -38}, {76, -52, -38}};
  p.shine = {{82, -96, -24, 0, 0}, {114, -76, -20, 0, 10}, {126, -38, -20, 0, 8}, {106, -56, -28, 0, 0}};
  p.strands = {{{74, -84, -26, 0, -6}, {110, -56, -22, 0, 6}, {124, 2, -24, 0, 0}}, {{90, -78, -24, 0, 2}, {126, -32, -20, 0, 10}, {132, 30, -24, 0, -2}}};
  h.locks.push_back(p);
  // soft side-swept bang lock
  Lock b; b.sway = 0.5;
  b.p = {{-58, -42, 66, 1, 40}, {-32, -64, 72, 0, 56}, {14, -68, 78, 0, 74}, {48, -56, 62, 1, 76}, {22, -40, 88, 0, 88}, {-18, -32, 92, 0, 78}};
  h.locks.push_back(b);
  h.strands = {{{-28, -94, 0}, {-24, -66, 0}, {-20, -44, 0}}, {{12, -96, 0}, {14, -68, 0}, {14, -46, 0}}, {{-76, -18, 0}, {-80, 14, 0}, {-80, 38, 0}}, {{76, -18, 0}, {80, 14, 0}, {80, 38, 0}}};
  return h;
}

/** Vitor: slicked-back executive silver-slate pompadour. */
static Hair execPompadour() {
  Hair h; h.on = true; h.col = "#4e5466"; h.dark = "#282c38"; h.hi = "#c2ccde"; h.volume = 3; h.top = 5;
  h.line = {{-175, 56}, {-138, 52}, {-108, 42}, {-88, 28}, {-76, 8}, {-70, -24}, {-54, -56, 1}, {-26, -68}, {14, -70}, {48, -60, 1}, {68, -26}, {76, 8}, {88, 28}, {108, 42}, {138, 52}, {175, 56}};
  Lock q; q.sway = 0.5;
  q.p = {{-66, -54, 54, 1, 28}, {-70, -96, 48, 0, -4}, {-32, -132, 42, 0, 18}, {22, -134, 24, 0, 44}, {66, -112, 2, 1, 56}, {74, -72, 28, 0, 62}, {54, -58, 56, 1, 68}, {10, -68, 82, 0, 82}, {-34, -64, 74, 0, 58}};
  q.shine = {{-44, -104, 48, 0, 8}, {0, -124, 34, 0, 30}, {44, -112, 14, 0, 46}, {10, -108, 44, 0, 40}};
  q.strands = {{{-46, -72, 62, 0, 36}, {-10, -104, 52, 0, 42}, {40, -106, 26, 0, 54}}, {{-16, -72, 76, 0, 62}, {22, -92, 54, 0, 64}, {58, -88, 26, 0, 60}}};
  h.locks.push_back(q);
  h.strands = {{{-82, -26, 0}, {-88, -2, 0}, {-90, 16, 0}}, {{82, -26, 0}, {88, -2, 0}, {90, 16, 0}}};
  return h;
}

/** Nina: jet-black rounded bangs with iconic twin high space buns. */
static Hair spaceBuns() {
  Hair h; h.on = true; h.col = "#262430"; h.dark = "#141218"; h.hi = "#555070"; h.volume = 8; h.top = 7;
  h.line = {{-175, 76}, {-124, 72}, {-88, 60}, {-68, 36}, {-60, 0}, {-54, -36, 1}, {-26, -40}, {0, -38}, {26, -40}, {54, -36, 1}, {60, 0}, {68, 36}, {88, 60}, {124, 72}, {175, 76}};
  // two symmetrical round space buns on top-left and top-right of the crown
  for (int s : {-1, 1}) {
    Lock bun; bun.sway = 0.6;
    const double cx = s * 76.0, cy = -98.0, R = 36.0;
    for (int i = 0; i < 12; i++) {
      double a = i * 2 * PI / 12.0;
      bun.p.push_back({cx + std::cos(a) * R, cy + std::sin(a) * R * 0.92, -12, 0, -12});
    }
    bun.shine = {{cx - 12, cy - 16, -4, 0, -4}, {cx + 8, cy - 22, -4, 0, -4}, {cx + 14, cy - 10, -4, 0, -4}, {cx - 6, cy - 6, -4, 0, -4}};
    h.locks.push_back(bun);
  }
  h.strands = {{{-30, -96, 0}, {-28, -68, 0}, {-26, -44, 0}}, {{0, -98, 0}, {0, -68, 0}, {0, -44, 0}}, {{30, -96, 0}, {28, -68, 0}, {26, -44, 0}}};
  return h;
}

/** Bruno: warm brown short side-hair peeking cleanly under his knit beanie. */
static Hair shortUnderBeanie() {
  Hair h; h.on = true; h.col = "#5a3b26"; h.dark = "#362114"; h.hi = "#865c3e"; h.volume = 5; h.top = 4;
  h.line = {{-175, 58}, {-135, 54}, {-104, 42}, {-88, 28}, {-80, 10}, {-74, -22}, {-56, -48}, {0, -56}, {56, -48}, {74, -22}, {80, 10}, {88, 28}, {104, 42}, {135, 54}, {175, 58}};
  return h;
}

// ------------------------------------------------------------------ original channel cast: head extras
/** Kiko's signature amber-gold backwards baseball cap with crimson front emblem & rear visor! */
static void backwardsCap(Canvas& c, double yaw, double pitch) {
  const Rgba ink(INK), gold("#f2b429"), goldDark("#c28110"), goldHi("#ffdc6b"), brimCol("#c82e32"), brimDark("#84181d");
  // rear visor always projects out the BACK of his head (right when facing front/left, left when turning right!)
  double side = yaw > 0.25 ? -1.0 : 1.0;
  vec3 bv = turnHead({side * 96.0, -52.0, -24.0}, yaw, pitch);
  {
    double sx = side * clamp(0.68 + 0.35 * std::fabs(yaw), 0.68, 1.15);
    at(c, {.x = bv.x, .y = bv.y, .sx = sx, .sy = 1.0}, [&] {
      Pts visor{{-12, -10, 1}, {24, -14}, {52, -6}, {60, 4, 1}, {44, 12}, {10, 11}, {-12, 8, 1}};
      curve(c, visor); paint(c, bothInk(ink, ink, 2 * THIN));
      curve(c, visor); paint(c, fillInk(brimCol));
      line(c, {{0, 5}, {48, 3}}, brimDark, 4.0);
    });
  }
  // rounded cap dome sitting cleanly over the upper half of the head (above y = -50, clear of brows!)
  vec3 top = turnHead({0, -114, 0}, yaw, pitch);
  vec3 bandL = turnHead({-96, -46, 24}, yaw, pitch);
  vec3 bandM = turnHead({0, -54, 94}, yaw, pitch);
  vec3 bandR = turnHead({96, -46, 24}, yaw, pitch);
  Pts dome{
      {bandL.x - 4, bandL.y + 4, 1},
      {bandL.x - 6, top.y + 38},
      {top.x - 54, top.y + 6},
      {top.x, top.y - 4},
      {top.x + 54, top.y + 6},
      {bandR.x + 6, top.y + 38},
      {bandR.x + 4, bandR.y + 4, 1},
      {bandM.x, bandM.y + 4}
  };
  curve(c, dome); paint(c, bothInk(ink, ink, 2 * THIN));
  curve(c, dome); paint(c, fillInk(gold));
  curve(c, dome); clipped(c, [&] {
    Gradient g = c.createLinearGradient(-90, -115, 95, -45);
    g.addColorStop(0, rgba(goldHi, 0.85)).addColorStop(0.42, rgba(goldHi, 0.0)).addColorStop(0.68, rgba(goldDark, 0.35)).addColorStop(1, rgba(goldDark, 0.82));
    c.fillStyle(Paint(g)); c.fillRect(-140, -140, 280, 140);
    // stitched crown panel seams
    vec3 sL = turnHead({-44, -52, 86}, yaw, pitch), sR = turnHead({44, -52, 86}, yaw, pitch);
    penStroke(c, {{top.x, top.y}, {sL.x, sL.y - 18}, {sL.x, sL.y + 6}}, rgba(goldDark, 0.72), 2.4, 0.5);
    penStroke(c, {{top.x, top.y}, {sR.x, sR.y - 18}, {sR.x, sR.y + 6}}, rgba(goldDark, 0.72), 2.4, 0.5);
    // crisp crimson sweatband rim along bottom of cap
    penStroke(c, {{bandL.x - 6, bandL.y + 2}, {bandM.x, bandM.y + 2}, {bandR.x + 6, bandR.y + 2}}, brimCol, 11.0, 0.9);
    penStroke(c, {{bandL.x - 6, bandL.y - 4}, {bandM.x, bandM.y - 4}, {bandR.x + 6, bandR.y - 4}}, ink, 2.8, 0.9);
  });
  // top cap button
  ell(c, top.x, top.y - 5, 9, 5.5, 0, bothInk(brimCol, ink, 3.0));
  // iconic mini crimson/cream badge on front of cap
  vec3 emblem = onHead(0, -78, yaw, pitch, 102);
  if (emblem.z > 10) {
    double k = clamp(emblem.z / 102.0, 0.3, 1.0);
    at(c, {.x = emblem.x, .y = emblem.y, .sx = k, .sy = 1.0}, [&] {
      ell(c, 0, 0, 14, 14, 0, bothInk(brimCol, ink, 3.0));
      poly(c, {{2, -8}, {-5, 1}, {0, 1}, {-3, 9}, {6, -1}, {1, -1}});
      paint(c, fillInk(Rgba("#fff7dc")));
    });
  }
}

/** Bia's silver hoop earrings + cute soft freckles + golden ponytail band. */
static void biaExtras(Canvas& c, double yaw, double pitch) {
  const Rgba ink(INK);
  for (int s : {-1, 1}) {
    vec3 e = turnHead({s * 94.0, 48.0, 22.0}, yaw, pitch);
    if (e.z > -10) ell(c, e.x, e.y, 6.5, 9.5, 0, strokeInk(Rgba("#e8eef6"), 3.6));
    if (e.z > -10) ell(c, e.x, e.y, 7.8, 10.8, 0, strokeInk(ink, 1.6));
    // soft freckles on cheek below eye
    for (int i = 0; i < 3; i++) {
      vec3 f = onHead(s * (34.0 + i * 8.0), 34.0 + (i == 1 ? 4.0 : 0.0), yaw, pitch);
      if (f.z > 20) ell(c, f.x, f.y, 2.0, 1.8, 0, fillInk(Rgba("rgba(155,86,58,.55)")));
    }
  }
  vec3 tie = turnHead({62.0, -82.0, -18.0}, yaw, pitch);
  ell(c, tie.x, tie.y, 9.0, 12.0, -0.5, bothInk(Rgba("#f2bf38"), ink, 3.0));
}

/** Vitor's neat executive chin goatee (cleanly below the mouth). */
static void neatGoatee(Canvas& c, double yaw, double pitch) {
  vec3 p = onHead(0, 84, yaw, pitch);
  if (p.z < 12) return;
  double k = clamp(p.z / 104.0, 0.25, 1.0);
  at(c, {.x = p.x, .y = p.y, .sx = k, .sy = 1.0}, [&] {
    Pts g{{-18, -6, 1}, {18, -6, 1}, {14, 12}, {0, 18}, {-14, 12}};
    curve(c, g); paint(c, bothInk(Rgba("#4e5466"), Rgba(INK), 3.6));
    line(c, {{-6, -2}, {-4, 10}}, Rgba("#8e98b0"), 1.8, false);
    line(c, {{5, -2}, {4, 10}}, Rgba("#8e98b0"), 1.8, false);
  });
}

/** Nina's bright coral hairbands hugging the base of her twin space buns. */
static void bunBands(Canvas& c, double yaw, double pitch) {
  const Rgba ink(INK), coral("#eb5c38");
  for (int s : {-1, 1}) {
    vec3 p = turnHead({s * 64.0, -84.0, -4.0}, yaw, pitch);
    ell(c, p.x, p.y, 15.0, 5.2, s * 0.68, bothInk(coral, ink, 2.4));
  }
}

/** Bruno's cozy burnt-orange ribbed knit beanie + pom-pom + warm brown lower-jaw beard. */
static void beanieAndBeard(Canvas& c, double yaw, double pitch) {
  const Rgba ink(INK), orange("#e07622"), orDark("#9c440e"), orHi("#faa858"), beard("#5a3b26"), beardHi("#845a3d");
  // warm beard along the bottom jaw (y = 68..104, stays below mouth at y = 52!)
  vec3 bL = onHead(-68, 52, yaw, pitch), bC = onHead(0, 88, yaw, pitch), bR = onHead(68, 52, yaw, pitch);
  if (bC.z > 0) {
    Pts bd{{bL.x, bL.y}, {bL.x + 12, bC.y - 12}, {bC.x, bC.y - 14}, {bR.x - 12, bC.y - 12}, {bR.x, bR.y},
           {bR.x - 4, bC.y + 4}, {bC.x + 28, bC.y + 20}, {bC.x, bC.y + 24}, {bC.x - 28, bC.y + 20}, {bL.x + 4, bC.y + 4}};
    curve(c, bd); paint(c, bothInk(ink, ink, 2 * THIN));
    curve(c, bd); paint(c, fillInk(beard));
    for (int i = -2; i <= 2; i++) {
      vec3 q = onHead(i * 18.0, 86.0, yaw, pitch);
      if (q.z > 10) line(c, {{q.x, q.y - 4}, {q.x, q.y + 10}}, beardHi, 2.4, false);
    }
  }
  // knit beanie dome & fluffy pom-pom (with clean brow headroom)
  vec3 top = turnHead({0, -118, 0}, yaw, pitch);
  vec3 cL = turnHead({-98, -48, 24}, yaw, pitch), cM = turnHead({0, -56, 95}, yaw, pitch), cR = turnHead({98, -48, 24}, yaw, pitch);
  // pom-pom on top
  ell(c, top.x, top.y - 14, 18, 16, 0, bothInk(ink, ink, 2 * THIN));
  ell(c, top.x, top.y - 14, 17, 15, 0, fillInk(orHi));
  // beanie crown
  Pts dome{{cL.x - 4, cL.y + 6, 1}, {cL.x - 4, top.y + 34}, {top.x - 52, top.y + 4}, {top.x, top.y - 4}, {top.x + 52, top.y + 4}, {cR.x + 4, top.y + 34}, {cR.x + 4, cR.y + 6, 1}, {cM.x, cM.y + 6}};
  curve(c, dome); paint(c, bothInk(ink, ink, 2 * THIN));
  curve(c, dome); paint(c, fillInk(orange));
  curve(c, dome); clipped(c, [&] {
    Gradient g = c.createLinearGradient(-90, -118, 95, -48);
    g.addColorStop(0, rgba(orHi, 0.8)).addColorStop(0.45, rgba(orHi, 0.0)).addColorStop(0.7, rgba(orDark, 0.35)).addColorStop(1, rgba(orDark, 0.8));
    c.fillStyle(Paint(g)); c.fillRect(-140, -145, 280, 145);
  });
  // thick folded ribbed beanie cuff
  Pts cuff{{cL.x - 8, cL.y + 8, 1}, {cL.x - 6, cL.y - 16, 1}, {cM.x, cM.y - 18}, {cR.x + 6, cR.y - 16, 1}, {cR.x + 8, cR.y + 8, 1}, {cM.x, cM.y + 10}};
  curve(c, cuff); paint(c, bothInk(ink, ink, 2 * THIN));
  curve(c, cuff); paint(c, fillInk(orange));
  for (int i = -4; i <= 4; i++) {
    vec3 r1 = turnHead({i * 22.0, -68.0, 82.0}, yaw, pitch), r2 = turnHead({i * 22.0, -48.0, 88.0}, yaw, pitch);
    if (r1.z > 0) penStroke(c, {{r1.x, r1.y}, {r2.x, r2.y}}, rgba(orDark, 0.72), 2.6, 0.6);
  }
}

// ------------------------------------------------------------------ the cast
static const std::map<std::string, Cast>& cast() {
  static const std::map<std::string, Cast> lib = [] {
    std::map<std::string, Cast> m; auto add = [&](Cast c) { m[c.name] = std::move(c); };
    // Original built-in cast
    { Cast c; c.name = "max"; c.body = {.wt = 56, .wm = 62, .wb = 65, .h = 182, .col = "#1fa5a1"}; c.hair = quiff(); c.glasses.on = true; c.eyeX = 34; c.eyeY = 4; c.eyeS = 1.12; c.browY = -14; c.mouthY = 8; c.legs = 256; c.cut = {{{1.9, -12}, {1.9, 30}, {1.4, 12}, {1.7, -20}, {0.9, 9}}}; c.outfit = tealJacket; add(c); }
    { Cast c; c.name = "ivy"; c.body = {.wt = 48, .wm = 62, .wb = 76, .h = 236, .cr = 0.8, .ch = 0.08, .col = "#e8625a"}; c.hair = bob(); c.legs = 210; c.outfit = coralCoat; c.extra = earrings; c.eyeY = 2; c.browTop = -33; add(c); }
    { Cast c; c.name = "gus"; c.body = {.wt = 60, .wm = 80, .wb = 84, .h = 190, .cr = 0.64, .ch = 0.18, .col = "#dfa632"}; c.legs = 226; c.h = 0.94; c.cut = {{{1.9, -28}, {2.6, -15}, {1.2, -25}, {1.8, 27}, {0.9, -20}}}; c.outfit = cardigan; c.extra = [](Canvas& k, double y, double p) { tufts(k, y, p); moustache(k, y, p); }; c.mouthY = 11; c.browY = -4; add(c); }
    { Cast c; c.name = "leo"; c.body = {.wt = 58, .wm = 64, .wb = 66, .h = 186, .col = "#f3ead8"}; c.hair = curls(); c.legs = 260; c.cut = {{{2.2, 3}, {2.0, 20}, {1.6, 8}, {1.4, -30}, {0.8, 4}}}; c.outfit = stripedShirt; add(c); }
    // Original channel cast (Main protagonist: kiko + supporting cast: bia, vitor, nina, bruno)
    { Cast c; c.name = "kiko"; c.body = {.wt = 56, .wm = 64, .wb = 66, .h = 186, .col = "#d63638"}; c.hair = spikyBlack(); c.legs = 252; c.h = 0.99; c.eyeX = 31; c.eyeY = 3; c.eyeS = 1.06; c.browY = -9; c.mouthY = 6; c.browTop = -32; c.cut = {{{1.8, 12}, {2.1, -18}, {1.5, 22}, {1.6, -12}, {0.8, 15}}}; c.outfit = crimsonHoodie; c.extra = backwardsCap; add(c); }
    { Cast c; c.name = "bia"; c.body = {.wt = 48, .wm = 56, .wb = 64, .h = 184, .col = "#2b5cc2"}; c.hair = auburnPonytail(); c.legs = 248; c.h = 0.96; c.eyeX = 29; c.eyeY = 2; c.browY = -8; c.browTop = -34; c.cut = {{{1.6, -8}, {1.8, 24}, {1.3, -15}, {1.5, 18}, {0.8, -6}}}; c.outfit = cobaltBomber; c.extra = biaExtras; add(c); }
    { Cast c; c.name = "vitor"; c.body = {.wt = 62, .wm = 68, .wb = 66, .h = 196, .col = "#34394a"}; c.hair = execPompadour(); c.glasses.on = true; c.glasses.r = 25; c.glasses.w = 4.6; c.glasses.col = "#1e1e26"; c.glasses.tint = "#d8e4ee"; c.legs = 266; c.h = 1.05; c.eyeX = 33; c.eyeY = 3; c.eyeS = 1.04; c.browY = -13; c.mouthY = 7; c.cut = {{{2.0, -20}, {1.7, 14}, {1.5, -24}, {1.8, 8}, {0.9, 20}}}; c.outfit = executiveSuit; c.extra = neatGoatee; add(c); }
    { Cast c; c.name = "nina"; c.body = {.wt = 46, .wm = 54, .wb = 62, .h = 178, .col = "#7e4ea0"}; c.hair = spaceBuns(); c.glasses.on = true; c.glasses.r = 26; c.glasses.w = 3.4; c.glasses.col = "#c2922a"; c.glasses.tint = "#edf4f8"; c.legs = 230; c.h = 0.93; c.eyeX = 30; c.eyeY = 3; c.eyeS = 1.08; c.browY = -10; c.browTop = -34; c.cut = {{{1.7, 18}, {1.9, -22}, {1.4, 30}, {1.5, -8}, {0.8, 12}}}; c.outfit = plumVest; c.extra = bunBands; add(c); }
    { Cast c; c.name = "bruno"; c.body = {.wt = 66, .wm = 82, .wb = 84, .h = 194, .cr = 0.65, .ch = 0.18, .col = "#2c6d47"}; c.hair = shortUnderBeanie(); c.legs = 234; c.h = 1.02; c.eyeX = 30; c.eyeY = 2; c.browY = -8; c.mouthY = 6; c.browTop = -32; c.cut = {{{2.1, -16}, {2.4, 18}, {1.4, -18}, {1.7, 22}, {0.9, -14}}}; c.outfit = pufferVest; c.extra = beanieAndBeard; add(c); }
    return m;
  }();
  return lib;
}
const Cast& castOf(const std::string& name) { auto it = cast().find(name); if (it != cast().end()) return it->second; std::string s; for (auto& q : cast()) s += (s.empty() ? "" : ", ") + q.first; throw std::runtime_error("nobody called '" + name + "'. Have: " + s); }
std::vector<std::string> castNames() { std::vector<std::string> r; for (auto& q : cast()) r.push_back(q.first); return r; }
}  // namespace rk::people

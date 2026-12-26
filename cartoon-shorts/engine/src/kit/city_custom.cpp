// Original differentiated channel city system: 3 distinct districts ("solaria", "boardwalk", "metro")
// plus signature custom props (cafeSet, busStop, kiosk, neonSign) so videos never look generic or templated.
#include "city_parts.h"

namespace rk {
using namespace city;

namespace {
struct Lot { double w; FrontOpt f; int roof = 1; };
const char* const ROUND_FONT = "Arimo-Bold";
const char* const TALL = "Anton-Regular";
const char* const NARROW = "ArchivoNarrow-Bold";
const char* const COND = "BarlowCondensed-ExtraBold";
const double CA = -44, CB = 66, HC = 5;

void row(N out, double x0, double face, int side, const std::vector<Lot>& lots, double depth) {
  double x = x0; int n = (int)lots.size();
  for (int i = 0; i < n; i++) {
    BuildingOpt b; b.f = lots[i].f; b.f.w = lots[i].w; b.depth = depth; b.roof = lots[i].roof;
    bool first = i == 0, last = i == n - 1;
    b.left = side > 0 ? last : first; b.right = side > 0 ? first : last;
    N g = building(b);
    out->add(side > 0 ? place(g, {x + lots[i].w, WALK_Y, face}, PI) : place(g, {x, WALK_Y, face}, 0));
    x += lots[i].w;
  }
}

N treePit(double x, double z, const std::string& borderCol = "#8a7866") {
  return group({
      slab({x - 0.65, WALK_Y - 0.01, z - 0.65}, {x + 0.65, WALK_Y + 0.05, z + 0.65}, stoneMat(borderCol), {.r = 0.015}),
      slab({x - 0.54, WALK_Y, z - 0.54}, {x + 0.54, WALK_Y + 0.06, z + 0.54}, flat("#3b2d24"))
  });
}

N festoonPoles(double x0, double x1, double z, double step = 8.0) {
  N g = group();
  Mat pole = metal("#2a303e"), cord = flat("#24242b"), bulb = surf("#ffe99c", {.pattern = Pat::None, .emit = 1.4});
  for (double x = x0; x <= x1 + 0.1; x += step) {
    g->add(mesh(cylinderGeo(0.038, 0.048, 3.6, 10), pole, {x, WALK_Y + 1.8, z}));
    g->add(mesh(sphereGeo(0.065, 10, 8), pole, {x, WALK_Y + 3.62, z}));
    if (x + step <= x1 + 0.1) {
      std::vector<vec3> pts;
      for (int i = 0; i <= 8; i++) {
        double u = i / 8.0, px = lerp(x, x + step, u), sag = 0.42 * 4 * u * (1 - u);
        pts.push_back({px, WALK_Y + 3.55 - sag, z});
        if (i > 0 && i < 8) g->add(mesh(sphereGeo(0.055, 8, 6), bulb, {px, WALK_Y + 3.47 - sag, z}));
      }
      g->add(mesh(tubeGeo(pts, 0.012, 6, 12), cord));
    }
  }
  return g;
}

/** Sunlit vibrant Mediterranean/Modern pastel shops for "solaria". */
std::vector<Lot> solariaHeroRow() {
  Shop cafe{.w = 7, .name = "SOLAR CAFE", .body = "#3b2722", .ink = "#ffe49e", .awning = "#e08c24", .goods = 0, .icon = 1};
  Shop bakery{.w = 7, .name = "CLOUD BAKERY", .body = "#e87872", .ink = "#fff8eb", .awning = "#d85058", .goods = 0, .icon = 1, .doorRight = true};
  Shop pixel{.w = 7, .name = "PIXEL LAB", .body = "#1f4b8e", .ink = "#7ef2ff", .awning = "#2476c8", .goods = 5, .icon = 6};
  Shop velo{.w = 7, .name = "VELO WORKS", .body = "#1f6a52", .ink = "#f7ea9e", .awning = "#2b946c", .goods = 5, .icon = 6, .doorRight = true};
  Shop vinyl{.w = 8, .name = "VINYL CLUB", .body = "#4a2c68", .ink = "#ffd25a", .awning = "#7a44a8", .goods = 4, .icon = 5};
  Shop zest{.w = 8, .name = "ZEST BISTRO", .body = "#b8442a", .ink = "#fff3cf", .awning = "#df5e2c", .goods = 0, .icon = 1, .doorRight = true};
  Shop flora{.w = 7, .name = "FLORA STUDIO", .body = "#eaf0dc", .ink = "#285838", .awning = "#489852", .goods = 2, .icon = 3};
  Shop gear{.w = 7, .name = "URBAN GEAR", .body = "#24304c", .ink = "#ffba38", .awning = "#d63b3e", .goods = 3, .icon = 4, .doorRight = true};
  Shop books{.w = 7, .name = "SUNNY BOOKS", .body = "#285c68", .ink = "#fff0bf", .awning = "#348ca0", .goods = 1, .icon = 2};
  Shop gelato{.w = 7, .name = "GELATO BAR", .body = "#f2c952", .ink = "#4e221c", .awning = "#e2584a", .goods = 0, .icon = 1, .doorRight = true};
  Shop sound{.w = 7, .name = "SOUND WAVE", .body = "#2e2a42", .ink = "#6ef0c8", .awning = "#3e7cb8", .goods = 4, .icon = 5};
  Shop roast{.w = 7, .name = "ROAST HOUSE", .body = "#5a3424", .ink = "#ffe4b5", .awning = "#c46828", .goods = 0, .icon = 1, .doorRight = true};
  Shop craft{.w = 7, .name = "CRAFT STUDIO", .body = "#3c6858", .ink = "#f8ecd0", .awning = "#56967a", .goods = 3, .icon = 4};
  Shop juice{.w = 7, .name = "FRESH PRESS", .body = "#e29832", .ink = "#2d1f18", .awning = "#4ea248", .goods = 2, .icon = 3, .doorRight = true};

  for (Shop* s : {&pixel, &zest, &gear}) s->font = TALL;
  for (Shop* s : {&velo, &vinyl, &sound}) s->font = NARROW;
  for (Shop* s : {&cafe, &bakery, &flora, &gelato}) s->font = ROUND_FONT;

  std::vector<Lot> v;  // total width = 100 m (x = -39 to +61)
  v.push_back({14, {.floors = 2, .brick = "#e2b25c", .trim = "#f4ebd6", .seed = 11, .windows = 0, .top = 2, .quoins = true, .shops = {books, gelato}}});
  v.push_back({14, {.floors = 3, .brick = "#d47254", .trim = "#f6efe0", .seed = 12, .windows = 1, .top = 0, .shops = {cafe, bakery}}, 2});
  v.push_back({14, {.floors = 2, .brick = "#6ea89c", .trim = "#f4f1e4", .seed = 13, .windows = 2, .top = 2, .pilasters = true, .shops = {pixel, velo}}});
  v.push_back({16, {.floors = 3, .brick = "#e6dac0", .trim = "#f8f4e8", .seed = 14, .windows = 0, .top = 1, .fireEscape = false, .shops = {vinyl, zest}}, 2});
  v.push_back({14, {.floors = 2, .brick = "#6489b0", .trim = "#eef2f6", .seed = 15, .windows = 1, .top = 0, .quoins = true, .shops = {flora, gear}}});
  v.push_back({14, {.floors = 3, .brick = "#b086b4", .trim = "#f5eff2", .seed = 16, .windows = 0, .top = 2, .shops = {sound, roast}}});
  v.push_back({14, {.floors = 2, .brick = "#dc8478", .trim = "#f6efe4", .seed = 17, .windows = 2, .top = 1, .shops = {craft, juice}}});
  return v;
}

/** Pastel beach-town shophouses for "boardwalk". */
std::vector<Lot> boardwalkHeroRow() {
  Shop surf{.w = 7, .name = "SURFSIDE CAFE", .body = "#247fa4", .ink = "#fff4c8", .awning = "#f08a24", .goods = 0, .icon = 1};
  Shop gel{.w = 7, .name = "GELATO BAY", .body = "#f07c86", .ink = "#fff8f2", .awning = "#38a8b4", .goods = 0, .icon = 1, .doorRight = true};
  Shop tide{.w = 7, .name = "TIDE RECORDS", .body = "#28587a", .ink = "#ffdc64", .awning = "#e25c4a", .goods = 4, .icon = 5};
  Shop coral{.w = 7, .name = "CORAL MARKET", .body = "#52a28c", .ink = "#fff7de", .awning = "#f2b830", .goods = 2, .icon = 3, .doorRight = true};
  Shop wave{.w = 8, .name = "WAVE GEAR", .body = "#204e82", .ink = "#8cf0ff", .awning = "#2c92d0", .goods = 3, .icon = 4};
  Shop taco{.w = 8, .name = "SUNSET TACOS", .body = "#d85a32", .ink = "#fff2c2", .awning = "#e8a428", .goods = 0, .icon = 1, .doorRight = true};
  Shop palm{.w = 7, .name = "PALM BOOKS", .body = "#387864", .ink = "#f8eed0", .awning = "#e26a52", .goods = 1, .icon = 2};
  Shop juice{.w = 7, .name = "COCO JUICE", .body = "#f2c648", .ink = "#2c4a38", .awning = "#3ea474", .goods = 2, .icon = 3, .doorRight = true};
  Shop board{.w = 7, .name = "BOARD SHOP", .body = "#326498", .ink = "#ffe47a", .awning = "#f06e44", .goods = 5, .icon = 6};
  Shop breeze{.w = 7, .name = "SEA BREEZE", .body = "#62a6b4", .ink = "#ffffff", .awning = "#e65c72", .goods = 3, .icon = 4, .doorRight = true};
  Shop pier{.w = 7, .name = "PIER DONUTS", .body = "#e87e5c", .ink = "#fff8e8", .awning = "#3494b8", .goods = 0, .icon = 1};
  Shop shell{.w = 7, .name = "SHELL STUDIO", .body = "#82a88e", .ink = "#fff8ea", .awning = "#e8a838", .goods = 2, .icon = 3, .doorRight = true};
  Shop bay{.w = 7, .name = "BAY ROASTERS", .body = "#4c322a", .ink = "#ffe09a", .awning = "#d8643a", .goods = 0, .icon = 1};
  Shop sun{.w = 7, .name = "SUN CLUB", .body = "#2c749e", .ink = "#fff2a8", .awning = "#f0a028", .goods = 3, .icon = 4, .doorRight = true};

  for (Shop* s : {&wave, &taco, &board}) s->font = TALL;
  for (Shop* s : {&surf, &gel, &coral, &pier}) s->font = ROUND_FONT;

  std::vector<Lot> v;
  v.push_back({14, {.floors = 1, .brick = "#f0d47e", .trim = "#faf8f2", .seed = 21, .windows = 2, .top = 2, .shops = {bay, sun}}});
  v.push_back({14, {.floors = 2, .brick = "#7ec4c8", .trim = "#ffffff", .seed = 22, .windows = 0, .top = 1, .shops = {surf, gel}}});
  v.push_back({14, {.floors = 1, .brick = "#f0a298", .trim = "#fffaf2", .seed = 23, .windows = 2, .top = 2, .shops = {tide, coral}}});
  v.push_back({16, {.floors = 2, .brick = "#f2ead4", .trim = "#ffffff", .seed = 24, .windows = 0, .top = 0, .shops = {wave, taco}}});
  v.push_back({14, {.floors = 1, .brick = "#96cbb2", .trim = "#ffffff", .seed = 25, .windows = 1, .top = 2, .shops = {palm, juice}}});
  v.push_back({14, {.floors = 2, .brick = "#9ab8dc", .trim = "#ffffff", .seed = 26, .windows = 2, .top = 1, .shops = {board, breeze}}});
  v.push_back({14, {.floors = 1, .brick = "#f2c27a", .trim = "#fffaf0", .seed = 27, .windows = 0, .top = 2, .shops = {pier, shell}}});
  return v;
}

/** Sleek modern downtown fronts for "metro". */
std::vector<Lot> metroHeroRow() {
  Shop ramen{.w = 7, .name = "NEON RAMEN", .body = "#1e2030", .ink = "#ff688c", .awning = "#d82e58", .goods = 0, .icon = 1};
  Shop cyber{.w = 7, .name = "CYBER CAFE", .body = "#1a283c", .ink = "#4ef2ff", .awning = "#1f88c4", .goods = 0, .icon = 1, .doorRight = true};
  Shop tech{.w = 7, .name = "METRO TECH", .body = "#242c3e", .ink = "#ffffff", .awning = "#3464cc", .goods = 5, .icon = 6};
  Shop mart{.w = 7, .name = "24H MART", .body = "#1b4a48", .ink = "#7effb2", .awning = "#24a878", .goods = 0, .icon = 1, .doorRight = true};
  Shop arcade{.w = 8, .name = "ARCADE ZONE", .body = "#261a3c", .ink = "#ffdf48", .awning = "#7e38cc", .goods = 4, .icon = 5};
  Shop byte{.w = 8, .name = "BYTE STUDIO", .body = "#28303e", .ink = "#62d8ff", .awning = "#2878a8", .goods = 5, .icon = 6, .doorRight = true};
  Shop donut{.w = 7, .name = "NIGHT DONUT", .body = "#3a1e38", .ink = "#ffa8d8", .awning = "#d84888", .goods = 0, .icon = 1};
  Shop wear{.w = 7, .name = "APEX WEAR", .body = "#1e222a", .ink = "#f4c842", .awning = "#d84830", .goods = 3, .icon = 4, .doorRight = true};
  Shop hub{.w = 7, .name = "DATA HUB", .body = "#1e2e44", .ink = "#82f4ff", .awning = "#2668b4", .goods = 5, .icon = 6};
  Shop boba{.w = 7, .name = "BOBA LAB", .body = "#38264c", .ink = "#ffd878", .awning = "#8c4cc4", .goods = 0, .icon = 1, .doorRight = true};
  Shop synth{.w = 7, .name = "SYNTH SHOP", .body = "#222436", .ink = "#5ef2c2", .awning = "#229892", .goods = 4, .icon = 5};
  Shop brew{.w = 7, .name = "PULSE BREW", .body = "#2c2228", .ink = "#ffae54", .awning = "#c85828", .goods = 0, .icon = 1, .doorRight = true};
  Shop ink{.w = 7, .name = "METRO BOOKS", .body = "#20303c", .ink = "#e6f2ff", .awning = "#34789c", .goods = 1, .icon = 2};
  Shop fit{.w = 7, .name = "NEXT GEAR", .body = "#262834", .ink = "#ff6c52", .awning = "#cc3838", .goods = 3, .icon = 4, .doorRight = true};

  for (Shop* s : {&ramen, &arcade, &mart, &wear}) s->font = TALL;
  for (Shop* s : {&cyber, &tech, &byte, &hub}) s->font = NARROW;

  std::vector<Lot> v;
  v.push_back({14, {.floors = 4, .brick = "#586478", .trim = "#cfd6e0", .seed = 31, .windows = 2, .top = 1, .shops = {ink, fit}}});
  v.push_back({14, {.floors = 4, .brick = "#3b4252", .trim = "#b8c4d4", .seed = 32, .windows = 2, .top = 1, .fireEscape = true, .shops = {ramen, cyber}}});
  v.push_back({14, {.floors = 5, .brick = "#7c8898", .trim = "#dfe5ec", .seed = 33, .windows = 3, .top = 1, .pilasters = true, .shops = {tech, mart}}});
  v.push_back({16, {.floors = 4, .brick = "#464d62", .trim = "#c4cce0", .seed = 34, .windows = 2, .top = 1, .shops = {arcade, byte}}});
  v.push_back({14, {.floors = 5, .brick = "#66748a", .trim = "#d8e0ea", .seed = 35, .windows = 3, .top = 1, .shops = {donut, wear}}});
  v.push_back({14, {.floors = 4, .brick = "#4c5468", .trim = "#ccd4e0", .seed = 36, .windows = 2, .top = 1, .shops = {hub, boba}}});
  v.push_back({14, {.floors = 5, .brick = "#5a667a", .trim = "#d4dce6", .seed = 37, .windows = 3, .top = 1, .shops = {synth, brew}}});
  return v;
}

std::vector<Lot> fillerRow(double len, int seed, int minF, int maxF, const std::string& district, double ground = 4.0) {
  static const char* solBr[] = {"#e2b25c", "#d47254", "#6ea89c", "#e6dac0", "#6489b0", "#b086b4", "#dc8478", "#d2965c"};
  static const char* bwBr[] = {"#f0d47e", "#7ec4c8", "#f0a298", "#f2ead4", "#96cbb2", "#9ab8dc", "#f2c27a", "#e8c4c8"};
  static const char* metBr[] = {"#4a5264", "#5e6a7e", "#3d4454", "#727e90", "#4e586e", "#606c80", "#424a5c", "#687488"};
  static const char* aw[] = {"#e08c24", "#2476c8", "#2b946c", "#d85058", "#7a44a8", "#348ca0"};
  static const char* names[] = {"SOLAR CAFE", "CLOUD BAKERY", "PIXEL LAB", "VELO WORKS", "ZEST BISTRO", "FLORA STUDIO", "GELATO BAR", "METRO TECH", "FRESH PRESS", "SUNNY BOOKS"};
  const char** br = district == "boardwalk" ? bwBr : district == "metro" ? metBr : solBr;
  rng r(seed * 73 + 11);
  std::vector<Lot> v;
  int last = -1, name = (int)(r() * 10);
  double x = 0;
  while (x < len - 1) {
    double w = std::min(len - x, 12 + std::floor(r() * 4) * 2);
    if (len - x - w < 9) w = len - x;
    int c; do c = (int)(r() * 8); while (c == last); last = c;
    Lot l{w, {.floors = minF + (int)(r() * (maxF - minF + 1)), .brick = br[c], .trim = "#f2ede0", .seed = std::floor(r() * 90), .windows = (int)(r() * 4), .top = (int)(r() * 3), .ground = ground, .detail = false}};
    for (int i = 0, n = std::max(1, (int)std::round(w / 7)); i < n; i++)
      l.f.shops.push_back({.w = 7, .name = names[name++ % 10], .body = r() < 0.5 ? "#263848" : "#4a2c2c", .awning = aw[(int)(r() * 6)], .goods = (int)(r() * 6), .doorRight = r() < 0.5});
    v.push_back(l);
    x += w;
  }
  return v;
}

void buildRoad(N s, double K, const std::string& district) {
  s->add(asphalt(-260, -K - 0.3, 320, K + 0.3));
  for (double c : {CA, CB}) {
    s->add(asphalt(c - HC - 0.3, -180, c + HC + 0.3, -K - 0.3));
    s->add(asphalt(c - HC - 0.3, K + 0.3, c + HC + 0.3, 180));
  }
  const double part[3][2] = {{CA + HC, CB - HC}, {-240, CA - HC}, {CB + HC, 300}};
  std::string kerbCol = district == "metro" ? "#34b8e8" : district == "boardwalk" ? "#f0a428" : "#e8a828";
  for (auto& q : part) {
    s->add(pavement(q[0], K, q[1], 60));
    if (district != "boardwalk") s->add(pavement(q[0], -60, q[1], -K));
    else s->add(pavement(q[0], -K - 0.6, q[1], -K));  // narrow kerb border before wooden boardwalk
    double a = q[0] + 4, b = q[1] - 4;
    s->add(roadLine({a, -0.75}, {b, -0.75}, 0.17, "#f4f2ea", 3, 3));
    s->add(roadLine({a, -K + 0.55}, {b, -K + 0.55}, 0.16, kerbCol));
    s->add(roadLine({a, 3.2}, {b, 3.2}, 0.12));
    for (double x = a; x < b; x += 6.2) s->add(roadLine({x, 3.2}, {x, K - 0.15}, 0.11));
  }
  for (double c : {CA, CB}) {
    for (int k : {-1, 1}) {
      double x = c + k * (HC + 1.9);
      s->add(zebra(x - 1.3, x + 1.3, -K + 0.4, K - 0.3));
    }
    s->add(roadLine({c - HC - 4.0, -K + 0.3}, {c - HC - 4.0, 3.2}, 0.34));
  }
  for (auto [x, z] : {std::pair{-18.0, 1.5}, {2.0, -3.8}, {14.0, 1.3}, {28.0, -3.1}, {48.0, 1.2}}) s->add(manhole(x, z));
}
}  // namespace

// ------------------------------------------------------------------ custom signature street props
N cafeSet(vec3 at, double turn, const std::string& umbrellaCol, const std::string& stripeCol) {
  Bag b;
  Mat iron = metal("#252832"), top = surf("#f4ede0", {.pattern = Pat::Speckle}), wood = surf("#b87c44", {.pattern = Pat::Planks, .w = 0.8, .h = 0.12});
  Mat umb1 = surf(umbrellaCol, {.pattern = Pat::None, .rough = 0.8, .side = Side::Double});
  Mat umb2 = surf(stripeCol, {.pattern = Pat::None, .rough = 0.8, .side = Side::Double});
  // round bistro table
  b.add(iron, cylinderGeo(0.24, 0.28, 0.04, 16), {0, 0.02, 0});
  b.add(iron, cylinderGeo(0.035, 0.045, 0.74, 12), {0, 0.39, 0});
  b.add(top, cylinderGeo(0.46, 0.46, 0.045, 20), {0, 0.76, 0});
  // umbrella pole + octagonal striped canopy
  b.add(wood, cylinderGeo(0.026, 0.028, 2.35, 10), {0, 1.18, 0});
  for (int i = 0; i < 8; i++) {
    double a0 = i * PI / 4.0, a1 = (i + 1) * PI / 4.0;
    Geo seg = geometry();
    vec3 apex{0, 2.42, 0};
    vec3 p0{std::cos(a0) * 1.15, 2.02, std::sin(a0) * 1.15};
    vec3 p1{std::cos(a1) * 1.15, 2.02, std::sin(a1) * 1.15};
    vec3 d0{std::cos(a0) * 1.15, 1.90, std::sin(a0) * 1.15};
    vec3 d1{std::cos(a1) * 1.15, 1.90, std::sin(a1) * 1.15};
    vec3 n = normalize(cross(p1 - apex, p0 - apex));
    uint32_t k = 0;
    seg->vert(apex, n); seg->vert(p1, n); seg->vert(p0, n); seg->tri(k, k + 1, k + 2);
    quadUV(*seg, p0, p1, d1, d0);
    b.add(i % 2 ? umb2 : umb1, seg);
  }
  b.add(wood, sphereGeo(0.055, 10, 8), {0, 2.44, 0});
  // two bistro chairs on left and right
  for (int s : {-1, 1}) {
    double cx = s * 0.72;
    b.add(wood, cylinderGeo(0.21, 0.21, 0.038, 16), {cx, 0.46, 0});
    for (double lx : {-0.14, 0.14}) for (double lz : {-0.14, 0.14})
      b.add(iron, cylinderGeo(0.016, 0.016, 0.45, 8), {cx + lx, 0.225, lz});
    b.add(iron, cylinderGeo(0.016, 0.016, 0.44, 8), {cx + s * 0.16, 0.68, -0.13});
    b.add(iron, cylinderGeo(0.016, 0.016, 0.44, 8), {cx + s * 0.16, 0.68, 0.13});
    b.add(wood, roundBoxGeo(0.04, 0.16, 0.34, 0.01, 2), {cx + s * 0.17, 0.80, 0});
  }
  return place(inked(b.node(), turn, 0.012), at, turn);
}

N busStop(vec3 at, double turn, const std::string& label) {
  static std::map<std::string, Tex> T;
  Tex& t = T[label];
  if (!t) t = tex(384, 512, [&](Canvas& c) {
    c.fillStyle("#18253c"); c.fillRect(0, 0, 384, 512);
    c.fillStyle("#f2b82e"); c.fillRect(0, 0, 384, 92);
    word(c, label, 192, 62, 48, 340, "#18253c", COND);
    c.fillStyle("#eef4fa"); c.beginPath(); c.roundRect(24, 114, 336, 368, 14); c.fill();
    // stylized transit map lines
    c.strokeStyle("#d8433c"); c.lineWidth(12); c.beginPath(); c.moveTo(56, 200); c.lineTo(180, 200); c.lineTo(290, 310); c.stroke();
    c.strokeStyle("#2878c8"); c.lineWidth(12); c.beginPath(); c.moveTo(72, 390); c.lineTo(180, 280); c.lineTo(324, 280); c.stroke();
    c.strokeStyle("#24a06e"); c.lineWidth(12); c.beginPath(); c.moveTo(180, 148); c.lineTo(180, 444); c.stroke();
    for (auto [x, y] : {std::pair{180, 200}, {180, 280}, {290, 310}, {72, 390}, {180, 420}}) {
      c.fillStyle("#ffffff"); c.beginPath(); c.arc(x, y, 12, 0, 2 * PI); c.fill();
      c.strokeStyle("#18253c"); c.lineWidth(5); c.stroke();
    }
  });
  Bag b;
  Mat steel = metal("#2a3444"), accent = surf("#f2b82e", {.pattern = Pat::None, .rough = 0.45}), glass = surf("#a6d4e8", {.pattern = Pat::None, .rough = 0.15, .opacity = 0.42, .blend = Blend::Alpha, .depthWrite = false});
  Mat wood = surf("#b87c44", {.pattern = Pat::Planks, .w = 1.2, .h = 0.12});
  // back posts + roof frame
  for (double x : {-1.85, 0.0, 1.85}) b.add(steel, boxGeo(0.11, 2.55, 0.11), {x, 1.275, -0.62});
  b.add(steel, roundBoxGeo(4.1, 0.12, 1.75, 0.03, 2), {0, 2.58, 0.12});
  b.add(accent, boxGeo(4.14, 0.07, 0.06), {0, 2.58, 0.99});
  // advertising / route map lightbox on right side
  b.add(steel, roundBoxGeo(0.16, 2.25, 1.25, 0.03, 2), {1.92, 1.15, 0.08});
  // bench inside shelter
  b.add(wood, roundBoxGeo(2.5, 0.06, 0.42, 0.015, 2), {-0.45, 0.48, -0.30});
  for (double x : {-1.45, 0.55}) b.add(steel, boxGeo(0.08, 0.46, 0.34), {x, 0.23, -0.30});
  N g = inked(b.node(), turn, 0.014);
  // translucent back glass panel + glowing transit map
  g->add(mesh(planeGeo(3.6, 2.1), glass, {0, 1.35, -0.58}));
  g->add(mesh(planeGeo(1.06, 1.45), picture(t, 0.45), {1.835, 1.28, 0.08}, euler(0, -PI / 2, 0)));
  g->add(mesh(planeGeo(1.06, 1.45), picture(t, 0.45), {2.005, 1.28, 0.08}, euler(0, PI / 2, 0)));
  return place(g, at, turn);
}

N kiosk(vec3 at, double turn, const std::string& title, const std::string& col) {
  static std::map<std::string, Tex> T;
  Tex& t = T[title];
  if (!t) t = tex(512, 128, [&](Canvas& c) {
    c.fillStyle("#232530"); c.fillRect(0, 0, 512, 128);
    c.strokeStyle("#f5c842"); c.lineWidth(8); c.strokeRect(8, 8, 496, 112);
    word(c, title, 256, 86, 68, 450, "#fff4d2", COND);
  });
  Bag b;
  Mat body = surf(col, {.pattern = Pat::Siding, .w = 0.8, .h = 0.14}), trim = flat("#f4eee2"), wood = surf("#b87c44", {.pattern = Pat::Planks, .w = 1.0, .h = 0.14});
  Mat inside = flat("#2c2524"), cup = flat("#f7efe0"), roof = metal("#2d3240");
  // base counter + side walls + back + service window cavity
  b.add(body, roundBoxGeo(2.8, 1.05, 1.8, 0.03, 2), {0, 0.525, 0});
  b.add(wood, roundBoxGeo(3.0, 0.08, 0.55, 0.015, 2), {0, 1.06, 0.82});
  b.add(body, boxGeo(0.24, 1.45, 1.8), {-1.28, 1.75, 0});
  b.add(body, boxGeo(0.24, 1.45, 1.8), {1.28, 1.75, 0});
  b.add(body, boxGeo(2.8, 1.45, 0.24), {0, 1.75, -0.78});
  b.add(inside, boxGeo(2.3, 1.35, 0.1), {0, 1.72, -0.62});
  // cups on counter
  for (double cx : {-0.75, -0.58, 0.65}) b.add(cup, cylinderGeo(0.045, 0.035, 0.12, 12), {cx, 1.16, 0.84});
  // roof + fascia
  b.add(roof, roundBoxGeo(3.15, 0.22, 2.25, 0.04, 2), {0, 2.56, 0.12});
  b.add(trim, boxGeo(2.9, 0.52, 0.12), {0, 2.92, 0.96});
  N g = inked(b.node(), turn, 0.014);
  g->add(awning({.x = -1.45, .y = 2.48, .w = 2.9, .out = 0.95, .drop = 0.42, .stripe = 0.24, .col = "#e0523c", .col2 = "#f7f0e2"}));
  g->add(mesh(planeGeo(2.74, 0.44), picture(t, 0.35), {0, 2.92, 1.028}));
  return place(g, at, turn);
}

N neonSign(vec3 at, double turn, const std::string& text, const std::string& bgCol, const std::string& glowCol) {
  Tex t = tex(160, 512, [&](Canvas& c) {
    c.fillStyle(bgCol); c.fillRect(0, 0, 160, 512);
    c.strokeStyle(glowCol); c.lineWidth(10); c.strokeRect(10, 10, 140, 492);
    int n = (int)text.size();
    double step = 420.0 / std::max(1, n);
    for (int i = 0; i < n; i++) {
      std::string ch(1, text[i]);
      word(c, ch, 80, 62 + i * step + step * 0.45, std::min(74.0, step * 0.88), 116, glowCol, TALL);
    }
  });
  Bag b;
  Mat frame = metal("#202430");
  b.add(frame, roundBoxGeo(0.14, 2.15, 0.76, 0.02, 2), {0, 0, 0});
  b.add(frame, boxGeo(0.06, 0.06, 0.55), {0, 0.72, 0.58});
  b.add(frame, boxGeo(0.06, 0.06, 0.55), {0, -0.72, 0.58});
  N g = inked(b.node(), turn, 0.012);
  g->add(mesh(planeGeo(0.68, 2.02), picture(t, 1.8), {0.075, 0, 0}, euler(0, PI / 2, 0)));
  g->add(mesh(planeGeo(0.68, 2.02), picture(t, 1.8), {-0.075, 0, 0}, euler(0, -PI / 2, 0)));
  return place(g, at, turn);
}

// ------------------------------------------------------------------ main differentiated city builder
N novaCity(const NovaCityOpt& o) {
  N s = group();
  const std::string& D = o.district;
  const double K = o.road / 2.0, W = K + o.walk;  // K = 5.5, W = 10.0

  // 1. Road, crosswalks, curbs
  buildRoad(s, K, D);

  // 2. Hero + surrounding buildings
  auto hero = D == "boardwalk" ? boardwalkHeroRow() : D == "metro" ? metroHeroRow() : solariaHeroRow();
  int maxH = D == "boardwalk" ? 2 : D == "metro" ? 5 : 3;
  int minH = D == "boardwalk" ? 1 : D == "metro" ? 3 : 2;

  row(s, CA + HC, W, 1, hero, 17);
  row(s, CB + HC, W, 1, fillerRow(84, o.seed + 1, minH, maxH, D), 17);
  row(s, CB + HC + 84, W, 1, fillerRow(100, o.seed + 2, minH, maxH, D), 17);
  row(s, CA - HC - 160, W, 1, fillerRow(160, o.seed + 3, minH, maxH, D), 17);

  if (D != "boardwalk") {
    // Keep -z side low between -30 and 45 so golden sunlight always floods the avenue and characters!
    row(s, -34, -W, -1, fillerRow(20, o.seed + 4, 0, 0, D, 3.6), 10);
    row(s, 45, -W, -1, fillerRow(CB - HC - 45, o.seed + 5, 1, 2, D), 16);
    row(s, CB + HC, -W, -1, fillerRow(84, o.seed + 6, minH, maxH, D), 16);
    row(s, CA - HC - 150, -W, -1, fillerRow(150, o.seed + 7, minH, maxH, D), 16);
    row(s, CA + HC + 2, -36, -1, fillerRow(96, o.seed + 8, 1, 2, D), 15);
    row(s, CA + HC, 46, 1, fillerRow(100, o.seed + 9, minH + 1, maxH + 1, D), 15);
  } else {
    // Boardwalk: vibrant wooden promenade + white coastal balustrade + golden sandy beach + turquoise ocean!
    Mat deck = surf("#c69258", {.pattern = Pat::Planks, .w = 2.4, .h = 0.24});
    Mat sand = surf("#ead39a", {.pattern = Pat::Dirt, .w = 2.0, .h = 2.0});
    Mat foam = flat("#e8f6fa");
    Mat sea = surf("#1e8cb4", {.pattern = Pat::None, .rough = 0.22, .env = 0.22});
    Mat whiteWood = flat("#f6f2e8");
    s->add(slab({-240, -0.05, -12.0}, {260, WALK_Y, -K - 0.55}, deck));
    s->add(slab({-260, -0.55, -36.0}, {300, -0.32, -12.0}, sand));
    s->add(slab({-280, -0.62, -39.5}, {320, -0.46, -34.5}, foam));
    s->add(slab({-420, -0.65, -480.0}, {460, -0.48, -38.5}, sea));
    // crisp white balustrade along boardwalk edge (z = -11.7)
    Bag rail;
    rail.add(whiteWood, boxGeo(160, 0.09, 0.12), {10, WALK_Y + 0.96, -11.7});
    rail.add(whiteWood, boxGeo(160, 0.06, 0.08), {10, WALK_Y + 0.22, -11.7});
    for (double x = -50; x <= 80; x += 2.6) {
      rail.add(whiteWood, boxGeo(0.14, 1.05, 0.14), {x, WALK_Y + 0.52, -11.7});
      rail.add(whiteWood, sphereGeo(0.085, 10, 8), {x, WALK_Y + 1.09, -11.7});
    }
    for (double x = -50; x <= 80; x += 0.45) {
      rail.add(whiteWood, boxGeo(0.045, 0.72, 0.045), {x, WALK_Y + 0.58, -11.7});
    }
    s->add(rail.node());
    // colorful beach umbrellas dotting the golden sand!
    const char* uCol[] = {"#e8524a", "#f2ba2c", "#2c98cc", "#4ab478", "#e86ca4"};
    for (int i = 0; i < 10; i++) {
      double bx = -24 + i * 7.8, bz = -17.5 - (i % 3) * 4.5;
      s->add(cafeSet({bx, -0.32, bz}, i * 0.7, uCol[i % 5], "#fff8ea"));
    }
    s->add(festoonPoles(-28, 44, -11.2, 9.0));
  }

  // 3. Skyline towers (distinct per district!)
  if (D == "metro") {
    const double T[][6] = {
        {-110, 74, 28, 128, 0, 1}, {-58, 86, 32, 145, 1, 2}, {-12, 82, 28, 134, 0, 0},
        {34, 80, 32, 152, 3, 1}, {84, 76, 30, 126, 0, 2}, {136, 68, 32, 140, 1, 0},
        {-80, -96, 30, 118, 0, 1}, {-22, -104, 28, 130, 3, 2}, {36, -98, 32, 122, 1, 0}, {96, -88, 28, 112, 0, 1}
    };
    for (auto& t : T) s->add(tower({t[0], 0, t[1]}, t[2], t[2] * 0.9, t[3], (int)t[4], (int)t[5]));
  } else if (D == "solaria") {
    const double T[][6] = {
        {-140, 88, 26, 78, 3, 2}, {-74, 98, 28, 92, 2, 1}, {-16, 106, 26, 84, 3, 0},
        {42, 96, 28, 96, 0, 2}, {104, 86, 26, 82, 3, 1}, {170, 72, 30, 88, 2, 0},
        {-90, -108, 28, 76, 3, 1}, {10, -118, 26, 86, 2, 2}, {92, -104, 28, 78, 0, 1}
    };
    for (auto& t : T) s->add(tower({t[0], 0, t[1]}, t[2], t[2] * 0.9, t[3], (int)t[4], (int)t[5]));
  } else {
    // boardwalk: subtle distant coastal hotels only on landward (+z) side!
    const double T[][6] = {{-110, 96, 28, 64, 3, 2}, {-32, 108, 30, 74, 3, 1}, {52, 102, 28, 68, 3, 2}, {128, 88, 30, 70, 3, 0}};
    for (auto& t : T) s->add(tower({t[0], 0, t[1]}, t[2], t[2] * 0.9, t[3], (int)t[4], (int)t[5]));
  }

  // 4. Signature Trees (clean sunlit golden-lime & vibrant foliage!)
  const double tz = K + 1.45;
  int tk = 0;
  auto plantTree = [&](double x, double z, double h, double detail) {
    std::string col = "#ffffff";
    if (D == "solaria") col = (tk % 2 == 0) ? "#ffe87a" : "#d8ff9a";       // warm golden-sunlit & bright lime foliage!
    else if (D == "boardwalk") col = (tk % 2 == 0) ? "#c8f89a" : "#ffe082";
    else col = "#b4e0c0";
    s->add(tree({x, WALK_Y, z}, {.h = h, .col = col, .seed = 15.0 + tk, .detail = detail}));
    s->add(treePit(x, z, D == "metro" ? "#566070" : "#c89e78"));
    tk++;
  };
  if (D == "metro") {
    // Keep the NEON RAMEN / CYBER CAFE hero block (-19..-9) cleanly unobstructed!
    for (double x : {-32.0, -23.0, -6.5, 9.5, 22.0, 36.0, 50.0}) plantTree(x, tz, 5.1 + (tk % 3) * 0.25, 0.82);
  } else {
    for (double x : {-32.0, -21.0, -13.0, -5.2, 7.2, 17.5, 28.0, 39.0, 50.0}) plantTree(x, tz, 5.1 + (tk % 3) * 0.25, 0.82);
  }
  if (D != "boardwalk") {
    for (double x : {-32.0, -21.0, -9.5, 24.5, 36.5, 50.0}) plantTree(x, -tz, 5.0 + (tk % 3) * 0.25, 0.9);
  } else {
    for (double x : {-26.0, -12.0, 22.0, 38.0}) plantTree(x, -K - 1.5, 5.4, 0.85);
  }

  // 5. Modern Plaza on -z side (for "solaria" and "metro") — NO default iron fence!
  if (D != "boardwalk") {
    const double g0 = -W - 1.4, g1 = -32;
    Mat plazaFloor = D == "metro" ? surf("#646c7c", {.pattern = Pat::Paving, .w = 1.4, .h = 1.4})
                                  : surf("#dfd4be", {.pattern = Pat::Paving, .w = 1.1, .h = 1.1});
    Mat wallMat = D == "metro" ? stoneMat("#768094") : stoneMat("#d89674");
    Mat capMat = stoneMat(D == "metro" ? "#c2cad6" : "#f0e8d8");
    Mat turf = surf(D == "metro" ? "#4a7a42" : "#5e8f34", {.pattern = Pat::Grass});
    s->add(slab({-12.0, WALK_Y - 0.02, g1}, {44.0, WALK_Y + 0.04, g0 + 0.4}, plazaFloor));
    for (auto [a, e] : {std::pair{-11.5, 9.5}, {16.5, 43.0}}) {
      s->add(slab({a, WALK_Y, g1}, {e, WALK_Y + 0.36, g0}, turf));
      s->add(slab({a, WALK_Y, g0}, {e, WALK_Y + 0.48, g0 + 0.38}, wallMat, {.r = 0.02}));
      s->add(slab({a - 0.05, WALK_Y + 0.48, g0 - 0.05}, {e + 0.05, WALK_Y + 0.56, g0 + 0.43}, capMat, {.r = 0.02}));
      int pi = 0;
      for (double x = a + 1.5; x < e - 1.0; x += 3.0)
        s->add(planter({x, WALK_Y + 0.04, g0 - 0.65}, 2.4, 0, 80.0 + pi++));
    }
    for (auto [x, z, h] : {std::tuple{-6.0, -17.0, 6.0}, {4.5, -20.5, 6.8}, {22.5, -17.5, 6.2}, {33.0, -21.0, 7.0}})
      s->add(tree({x, WALK_Y + 0.34, z}, {.h = h, .col = D == "solaria" ? "#ffe87a" : "#c0e2c2", .seed = 50.0 + tk++, .detail = 0.72}));
    for (double x : {-4.5, 4.5, 22.0, 32.0}) s->add(bench({x, WALK_Y, g0 + 0.85}, 0));
  }

  // 6. Signature Props: Café Umbrellas, Glass Bus Stop, Street Kiosk, Neon Blade Signs & String Lights!
  if (D == "solaria") {
    s->add(cafeSet({-10.2, WALK_Y, 8.3}, 0.2, "#e0523c", "#f8f2e2"));
    s->add(cafeSet({2.6, WALK_Y, 8.35}, -0.25, "#e89c28", "#f8f2e2"));   // right in hero café view!
    s->add(cafeSet({12.6, WALK_Y, 8.3}, 0.15, "#2c82c4", "#f8f2e2"));
    s->add(cafeSet({24.2, WALK_Y, 8.3}, -0.2, "#469c68", "#f8f2e2"));
    s->add(busStop({-13.8, WALK_Y, -7.8}, 0, "SOLARIA BUS"));
    s->add(kiosk({-8.2, WALK_Y, -9.2}, 0, "SOLAR COFFEE", "#1f7d76"));
    s->add(festoonPoles(-18.0, 30.0, 7.1, 12.0));
  } else if (D == "boardwalk") {
    s->add(cafeSet({-10.0, WALK_Y, 8.3}, 0.1, "#2c98cc", "#ffffff"));
    s->add(cafeSet({2.4, WALK_Y, 8.35}, -0.2, "#f07c52", "#ffffff"));
    s->add(cafeSet({11.5, WALK_Y, 8.3}, 0.3, "#f2b82e", "#ffffff"));
    s->add(kiosk({12.5, WALK_Y, -8.5}, 0, "BEACH JUICE", "#e8624a"));
    s->add(busStop({-15.0, WALK_Y, -8.0}, 0, "COAST LINE"));
  } else {
    // metro: bold glowing vertical neon blade signs right above awnings + glass bus stops + urban kiosk!
    s->add(neonSign({-16.8, 4.35, W - 0.85}, 0, "RAMEN", "#1a1828", "#ff5c8a"));
    s->add(neonSign({-11.2, 4.35, W - 0.85}, 0, "CYBER", "#142238", "#42f0ff"));
    s->add(neonSign({3.8, 4.35, W - 0.85}, 0, "24H", "#142c28", "#58ff9c"));
    s->add(neonSign({12.4, 4.35, W - 0.85}, 0, "ARCADE", "#241638", "#ffdf48"));
    s->add(neonSign({26.5, 4.35, W - 0.85}, 0, "DONUT", "#30162e", "#ff90d4"));
    s->add(busStop({-13.5, WALK_Y, -7.8}, 0, "METRO LINE"));
    s->add(busStop({19.5, WALK_Y, -7.8}, 0, "METRO LINE"));
    s->add(kiosk({13.0, WALK_Y, -9.2}, 0, "CYBER BREW", "#283652"));
  }

  // 7. Street lamps, traffic lights, speed sign, planters & subtle street furniture
  auto lamp = [&](double x, int side) { s->add(streetLamp({x, WALK_Y, side * (K + 0.65)}, side * PI / 2)); };
  for (double x : {-36.0, -8.0, 22.0, 44.0}) lamp(x, 1);
  for (double x : {-24.0, 6.0, 32.0, 56.0}) lamp(x, -1);
  s->add(trafficLight({CB - HC - 1.0, WALK_Y, -K - 0.6}, -PI / 2, "green"));
  s->add(trafficLight({CA - HC - 1.0, WALK_Y, -K - 0.6}, -PI / 2, "green"));
  s->add(trafficLight({CA + HC + 0.9, WALK_Y, K + 0.6}, PI / 2, "red"));
  s->add(speedSign({19.5, WALK_Y, -K - 0.65}, -PI / 2, 30));
  s->add(hydrant({4.2, WALK_Y, -K - 0.95}, 0, D == "metro" ? "#e2b01c" : "#e04436"));
  s->add(litterBin({7.8, WALK_Y, -K - 0.95}));
  s->add(litterBin({-5.8, WALK_Y, K + 0.85}));
  s->add(menuBoard({-5.4, WALK_Y, W - 1.1}, PI + 0.25, D == "boardwalk" ? "COLD" : "FRESH", D == "boardwalk" ? "GELATO" : "ESPRESSO"));
  s->add(menuBoard({15.8, WALK_Y, W - 1.1}, PI - 0.2, "DAILY", "SPECIAL"));
  for (double x : {-26.0, -16.0, 3.2, 16.4, 31.5, 42.0}) s->add(planter({x, WALK_Y, W - 0.58}, 1.3, PI, 20.0 + x));

  return bake(s);
}
}  // namespace rk

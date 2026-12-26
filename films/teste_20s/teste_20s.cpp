// Visual test Short (20.0 s, no narration): "O Apressadinho" (Instant Karma)
//   1. strut       (2.8 s) Leo struts forward-left on bakery pavement and puts on shades with glint; Ivy unimpressed cleanly in frame
//   2. bystanders  (2.0 s) Diagonal street-depth shot: Ivy & Gus share a deadpan "this guy..." reaction
//   3. speeding    (3.0 s) Blockbuster kerb angle: Speed Camera #1 HUGE on right, red coupe rockets in -> FLASH! Pigeons scatter, clean brake dive
//   4. window      (3.2 s) Close-up at open window: pure panic & sweat -> relieved sigh -> shades snap back up -> cocky grin & accelerates
//   5. flash2      (2.8 s) Speed Camera #2 next to the "25" sign blasts Leo -> dead stop in terror; Max jumps in shock on pavement
//   6. karma       (3.4 s) Elevated 3/4 diagonal angle (zero obstructions!): Grandpa Gus blasts past in the silver wedge Truck with Shockwave & debris
//   7. ending      (2.8 s) Tight on dazed/humbled Leo -> smooth camera pull-back revealing Ivy & Max laughing beside his stopped car
#include "kit.h"
#include "kit/blast.h"
#include "kit/truck.h"
using namespace rk;

namespace {
constexpr double LANE = -3.35, FAR_LANE = 0.25;
using W = std::shared_ptr<World>;
using Stops = std::vector<std::pair<double, double>>;

double track(const Stops& k, double t) {
  if (t <= k.front().first) return k.front().second;
  if (t >= k.back().first) return k.back().second;
  size_t i = 0;
  while (t > k[i + 1].first) i++;
  auto slope = [&](size_t j) { return (k[j + 1].second - k[j].second) / (k[j + 1].first - k[j].first); };
  auto tangent = [&](size_t j) {
    if (j == 0 || j + 1 == k.size()) return 0.;
    double a = slope(j - 1), b = slope(j);
    return a * b <= 0 ? 0. : 2 * a * b / (a + b);
  };
  double h = k[i + 1].first - k[i].first, u = (t - k[i].first) / h, u2 = u * u, u3 = u2 * u;
  return (2 * u3 - 3 * u2 + 1) * k[i].second + (u3 - 2 * u2 + u) * h * tangent(i)
       + (-2 * u3 + 3 * u2) * k[i + 1].second + (u3 - u2) * h * tangent(i + 1);
}

double flashAt(double t, double f) {
  static const double left[] = {1.0, 0.65, 0.36, 0.16, 0.05};
  if (t < f - 1e-4) return 0.0;
  int n = std::max(0, (int)std::floor((t - f) * 30 + 1e-4));
  return n > 4 ? 0.0 : left[n];
}

/** Shared sunny city world. Static street mesh built once and reused across shots. */
W makeStreet(bool closeUp = false) {
  static N set = cityStreet();
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.85, -0.75});
  Look& L = w->look;
  L.sky = {"#5f7fce", "#86a0dd", "#c3d3ec"};
  L.clouds = 0.42;
  L.bank.reset();
  L.face.cast = "#dcd6ea";
  breathe(*w, {.place = "city"});
  if (closeUp) {
    L.hazeLen = 38;
    L.hazeFrom = 0;
    L.hazeThin = 0;
  }
  w->add(set);
  // Parked cars along the shop kerb (kept clear of bakery x=-4..4)
  w->add(parked({
      {-24, 0, 4.35, 0, "#1f4fa8", "sedan"},
      {-14, 0, 4.35, 0, "#c9ccd6", "estate"},
      {-8.0, 0, 4.35, 0, "#2c8a86", "van"},
      {8.5, 0, 4.35, 0, "#8a1a26", "sedan"},
      {15.5, 0, 4.35, 0, "#1f4fa8", "estate"},
      {25.5, 0, 4.35, 0, "#16202e", "sedan"},
      {34.0, 0, 4.35, 0, "#d8d4cc", "van"}
  }));
  return w;
}

std::shared_ptr<Car> redCoupe() {
  return car({.type = "coupe", .col = "#d9482f", .plate = "FAST 1", .sport = true});
}

// ================================================================== Shot 1: strut (2.8 s)
// Leo walks diagonally forward toward the lens so his smug face is crystal-clear from frame 0,
// stops and puts on sunglasses with a sun glint while Ivy watches cleanly in frame behind him.
W strutShot() {
  auto w = makeStreet();
  auto leo = w->keep(std::make_shared<Actor>("leo", ActorOpt{.at = {-1.15, WALK_Y, 8.25}, .base = PI}));
  auto ivy = w->keep(std::make_shared<Actor>("ivy", ActorOpt{.at = {-2.55, WALK_Y, 7.85}, .base = PI - 0.5}));
  w->add(leo->node);
  w->add(ivy->node);

  // Leo struts diagonally forward-left toward camera so his face is fully visible from t=0!
  leo->key({.t = 0.0, .dur = 0.0, .face = "smug", .pose = "strut", .yaw = 0.15});
  leo->key({.t = 0.001, .dur = 1.0, .ease = "linear", .at = vec3{-0.55, WALK_Y, 7.15}, .walk = 1});
  leo->key({.t = 1.04, .dur = 0.16, .ease = "back", .face = "grin", .pose = "handOnHip", .yaw = 0.12, .tilt = -4});
  leo->putOnShades(1.20, 0.72);
  leo->key({.t = 1.98, .dur = 0.14, .ease = "back", .face = "smug", .pose = "hipsHands", .yaw = -0.1, .tilt = 5, .pop = 0.7});
  leo->blink({0.52, 1.14});
  leo->live(*w);

  // Ivy stands cleanly inside the right side of the frame watching Leo (+x is picture left)
  ivy->key({.t = 0.0, .dur = 0.0, .face = "notice", .pose = "relaxed", .gaze = vec2{-0.7, 0}, .yaw = -0.4});
  ivy->key({.t = 0.65, .dur = 0.12, .face = "suspicious", .gaze = vec2{-0.9, 0}, .yaw = -0.55});
  ivy->key({.t = 1.55, .dur = 0.16, .face = "deadpan", .pose = "handOnHip", .gaze = vec2{-0.9, 0}, .yaw = -0.55, .tilt = 5});
  ivy->blink({0.62, 1.52});
  ivy->live(*w);

  w->nearShadow = {{-1.0, 0.5, 7.4}, 12};
  w->farShadow.at = {-1.0, 0, 0};
  // Angled slightly from the right so the street has depth and Ivy stays cleanly framed, then glides closer to Leo
  w->camera = cameraPath({
      {.t = 0.0, .p = {-2.25, 1.40, 4.20}, .look = vec3{-1.50, 1.32, 7.65}, .fov = 70},
      {.t = 1.25, .p = {0.15, 1.44, 4.95}, .look = vec3{-0.50, 1.38, 7.15}, .fov = 68, .move = 1.15, .creep = 0.22, .ease = "soft"}
  });
  return w;
}

// ================================================================== Shot 2: bystanders (2.0 s)
// Diagonal down-the-street two-shot: deep urban background instead of a flat wall!
W bystandersShot() {
  auto w = makeStreet();
  auto ivy = w->keep(std::make_shared<Actor>("ivy", ActorOpt{.at = {-1.55, WALK_Y, 7.55}, .base = PI - 0.8}));
  auto gus = w->keep(std::make_shared<Actor>("gus", ActorOpt{.at = {-0.15, WALK_Y, 7.40}, .base = PI + 0.85}));
  w->add(ivy->node);
  w->add(gus->node);

  // Camera is at x=-3.15, z=4.95 looking toward {-0.85, 7.45} (looking diagonally toward +x and +z):
  // Gus (x=-0.15) is further left/deep, Ivy (x=-1.55) is closer right. Both react big!
  ivy->key({.t = 0.0, .dur = 0.0, .face = "suspicious", .pose = "handOnHip", .gaze = vec2{-0.85, 0}, .yaw = -0.55});
  ivy->key({.t = 0.45, .dur = 0.12, .face = "deadpan", .gaze = vec2{-0.65, 0.05}, .yaw = -0.45});
  ivy->key({.t = 0.58, .dur = 0.16, .ease = "back", .pose = "shrug", .tilt = 7, .pop = 0.4});
  ivy->key({.t = 1.30, .dur = 0.14, .face = "wince", .tilt = -4});
  ivy->blink({0.42, 1.26});
  ivy->live(*w);

  gus->key({.t = 0.0, .dur = 0.0, .face = "surprised", .pose = "pockets", .gaze = vec2{-0.8, 0}, .yaw = -0.45});
  gus->key({.t = 0.40, .dur = 0.10, .face = "suspicious", .gaze = vec2{0.85, 0}});
  gus->key({.t = 0.48, .dur = 0.14, .ease = "back", .yaw = 0.55, .tilt = -5});
  gus->key({.t = 0.82, .dur = 0.14, .ease = "back", .face = "sad", .pose = "armsUp", .tilt = 6, .pop = 0.5});
  gus->key({.t = 1.45, .dur = 0.16, .face = "deadpan", .pose = "hipsHands", .tilt = 0});
  gus->blink({0.38, 0.79});
  gus->live(*w);

  auto bgCar = trafficCar("sedan", "#2c8a86");
  w->add(bgCar);
  w->tick([=](double t, World&) { bgCar->pos = {-15 + 7.5 * t, 0, FAR_LANE}; });

  w->nearShadow = {{-0.8, 0.5, 7.45}, 12};
  w->farShadow.at = {-0.8, 0, 0};
  w->camera = cameraPath({
      {.t = 0.0, .p = {-3.15, 1.42, 4.95}, .look = vec3{-0.85, 1.28, 7.45}, .fov = 66, .creep = 0.18}
  });
  return w;
}

// ================================================================== Shot 3: speeding (3.0 s)
// Speed Camera #1 HUGE on the right, red sports coupe rockets straight down the lane -> FLASH!
// Pigeons scatter, car nose-dives cleanly (zero bumper clipping!), camera pulls cleanly to front-3/4 (zero A-pillar occlusion!).
W speedingShot() {
  auto w = makeStreet();
  constexpr double FLASH = 1.25, FAST = 14.0, SLOW = 3.5, BRAKE_AT = FLASH + 0.07, BRAKE = 0.65;
  auto carX = [=](double t) {
    double x0 = 1.5 - FAST * FLASH;
    double u = std::max(0., t - BRAKE_AT), b = std::min(u, BRAKE);
    return x0 + FAST * std::min(t, BRAKE_AT) + FAST * b - (FAST - SLOW) * b * b / (2 * BRAKE) + SLOW * (u - b);
  };

  auto box = std::make_shared<SpeedCamera>(speedCamera(2.45, -0.16));
  box->node->pos = {SPEED_CAMERA_X, WALK_Y, SPEED_CAMERA_Z};
  w->add(box->node);
  auto birds = pigeons({{1.15, WALK_Y, -5.95}, {1.85, WALK_Y, -6.55}, {-1.0, WALK_Y, -6.75}, {-1.6, WALK_Y, -7.1}});
  w->add(birds.node);
  auto burst = std::make_shared<Star>(8, true);
  auto glint = std::make_shared<Star>(4, false);
  w->add(burst->node);
  w->add(glint->node);

  auto c = redCoupe();
  w->add(c->node);
  auto leo = w->keep(std::make_shared<Actor>("leo", ActorOpt{.at = c->hip, .seated = true, .armsFront = 0.12}));
  c->node->add(leo->node);

  leo->key({.t = 0.0, .dur = 0.0, .face = "grin", .pose = "drive", .yaw = -0.25, .wind = 1, .shades = 1});
  leo->key({.t = 0.80, .dur = 0.08, .face = "spot", .gaze = vec2{0.9, -0.2}});
  leo->key({.t = 0.88, .dur = 0.14, .ease = "back", .yaw = 0.45, .tilt = -3});
  leo->key({.t = FLASH + 0.04, .dur = 0.06, .face = "shock", .lean = -4, .pop = 1, .shades = 1.25});
  leo->key({.t = BRAKE_AT + 0.05, .dur = 0.14, .lean = 14, .squeeze = 1});
  leo->key({.t = 1.95, .dur = 0.14, .face = "nervousPeak", .lean = 2, .sweat = 1, .shake = 1.6});
  leo->blink({FLASH + 0.02});
  seatDriver(*leo, *c);
  leo->live(*w);

  auto blue = trafficCar("sedan", "#1f4fa8");
  w->add(blue);
  walker(*w, "ivy", {-10, WALK_Y, 7.4}, {-5, WALK_Y, 7.4}, 1.1);
  auto w1 = walker(*w, "max", {-8, WALK_Y, -7.8}, {-4, WALK_Y, -7.8}, 1.1);
  w1->key({.t = FLASH + 0.12, .dur = 0.08, .face = "surprised"});

  w->tick([=](double t, World& q) {
    birds.put(t, FLASH);
    blue->pos = {-13.5 + 4.8 * t, 0, FAR_LANE};
    double x = carX(t);
    double spd = (carX(t + 0.01) - carX(t - 0.01)) / 0.02;
    c->put(x, 0, LANE, 0);
    c->roll(x);
    c->spinBlur(Car::spinAt(spd));

    double u = std::max(0., t - BRAKE_AT);
    double hold = smoothstep(0, 0.12, u) * (1 - smoothstep(BRAKE - 0.05, BRAKE + 0.1, u));
    double v = std::max(0., u - BRAKE);
    double dive = 0.085 * hold - 0.028 * (v > 0 ? std::exp(-6 * v) * std::sin(15 * v) : 0);
    double bump = 0.004 * std::sin(x * 2.1) + 0.002 * std::sin(x * 5.3 + 1);
    c->node->pos.y = std::max(0., bump + 0.003 + 0.04 * hold);
    c->node->rot = quat::axis({1, 0, 0}, 0.005 * std::sin(x * 1.3)) * quat::axis({0, 0, 1}, -dive + bump * 0.4);
    c->steer(0.03 * std::sin(t * 2.8) + 0.07 * std::exp(-30 * (t - FLASH - 0.12) * (t - FLASH - 0.12)));
    c->brakelights(hold);

    double k = flashAt(t, FLASH);
    box->flash(k);
    q.flash = 0.28 * k;
    q.lamps.clear();
    if (k > 0) q.lamps.push_back({box->node->pos + box->node->rot * (box->lens + vec3{0.9, 0, 0.35}), {0.9, 0.95, 1}, 7 * k, 9});

    q.nearShadow = {{x + 2 * (1 - smoothstep(0.5, 1.4, t)), 0.5, LANE}, lerp(24, 12, smoothstep(0.8, 1.8, t))};
    q.farShadow.at = {x + 4, 0, 0};
  });

  w->lateTick([=](double t, World& q) {
    burst->show(flashAt(t, FLASH), box->node->pos + box->node->rot * box->lens, 1.7, q, 0.12);
    glint->show(0.95 * smoothstep(0.25, 0.42, t) * (1 - smoothstep(0.85, 1.05, t)), c->node->matrix().point(c->sparkle), 0.38, q, 0.25 * t);
  });

  // Camera sits ahead of Speed Camera #1 (x=5.0) looking back so the yellow box is HUGE on the right
  // and the coupe rushes straight into frame -> FLASH -> glides cleanly to front-3/4 with Leo clearly visible!
  w->camera = [=](double t, Camera& cam) {
    double x = carX(t);
    double follow = smoothstep(1.55, 2.25, t);
    vec3 standPos{5.1 - 0.18 * t, 1.72, track({{0, -4.85}, {FLASH, -4.35}}, t)};
    vec3 standLook = standPos + vec3{-5.0, track({{0, 0.15}, {FLASH, -0.22}}, t), track({{0, -0.42}, {FLASH, -0.58}}, t)};
    vec3 followPos{x + 2.65, 1.55, LANE - 2.65};
    vec3 followLook{x + 0.15, 1.15, LANE - 0.15};
    cam.pos = mix(standPos, followPos, follow);
    vec3 d1 = normalize(standLook - standPos), d2 = normalize(followLook - followPos);
    cam.lookAt(cam.pos + normalize(mix(d1, d2, follow)), track({{0, 0}, {FLASH + 0.08, 0.03}, {2.2, -0.02}}, t));
    cam.fov = lerp(73, 68, follow);
  };
  return w;
}

// ================================================================== Shot 4: window (3.2 s)
// Close-up through open window: pure panic & sweat -> relieved sigh -> shades back up -> cocky grin & accelerates!
W windowShot() {
  auto w = makeStreet(true);
  auto c = redCoupe();
  w->add(c->node);
  auto leo = w->keep(std::make_shared<Actor>("leo", ActorOpt{.at = c->hip, .seated = true, .armsFront = 0.12}));
  c->node->add(leo->node);

  auto carX = [](double t) {
    double u = std::max(0., t - 2.15);
    return 4.5 + 3.0 * t + 3.4 * u * u;
  };

  leo->key({.t = 0.0, .dur = 0.0, .face = "panic", .pose = "drive", .gaze = vec2{0.6, 0.0}, .yaw = 0.15, .sweat = 1, .shake = 1.6, .squeeze = 1, .wind = 0.3, .shades = 1.25});
  leo->key({.t = 0.48, .dur = 0.08, .face = "nervousPeak", .gaze = vec2{-0.85, 0.05}, .yaw = -0.25, .shake = 1.8});
  leo->key({.t = 0.88, .dur = 0.08, .face = "nervous", .gaze = vec2{0.85, -0.05}, .yaw = 0.28, .shake = 1.1});
  leo->key({.t = 1.28, .dur = 0.14, .face = "relieved", .gaze = vec2{0, 0.1}, .yaw = 0.0, .tilt = 4, .sweat = 0, .shake = 0, .squeeze = 0});
  leo->key({.t = 1.82, .dur = 0.14, .ease = "back", .face = "smug", .gaze = vec2{-0.4, 0}, .yaw = -0.22, .tilt = -4, .pop = 0.5, .shades = 1.0});
  leo->key({.t = 2.25, .dur = 0.14, .ease = "back", .face = "grin", .yaw = -0.32, .tilt = -2, .lean = -5, .wind = 1.0});
  leo->blink({0.42, 1.25, 1.78});
  seatDriver(*leo, *c);
  leo->live(*w);

  w->tick([=](double t, World& q) {
    double x = carX(t);
    double spd = (carX(t + 0.01) - carX(t - 0.01)) / 0.02;
    c->put(x, 0, LANE, 0);
    c->roll(x);
    c->spinBlur(Car::spinAt(spd));
    double accel = smoothstep(2.15, 2.45, t) * (1 - smoothstep(2.85, 3.2, t));
    double bump = 0.004 * std::sin(x * 2.2) + 0.002 * std::sin(x * 5.7 + 1);
    c->node->pos.y = std::max(0., bump + 0.003);
    c->node->rot = quat::axis({0, 0, 1}, 0.04 * accel + bump * 0.4);
    c->steer(0.03 * std::sin(t * 2.8) + (1 - smoothstep(1.1, 1.35, t)) * 0.025 * std::sin(26 * t));
    q.nearShadow = {{x, 0.5, LANE}, 8};
    q.farShadow.at = {x + 6, 0, 0};
  });

  w->camera = [=](double t, Camera& cam) {
    double x = carX(t);
    double push = smoothstep(1.3, 2.8, t);
    cam.pos = {x + lerp(0.42, 0.36, push), lerp(1.40, 1.37, push), LANE - lerp(1.20, 1.06, push)};
    cam.lookAt({x + 0.05, 1.06, LANE - 0.33}, lerp(-0.025, 0.02, push));
    cam.fov = 74;
  };
  return w;
}

// ================================================================== Shot 5: flash2 (2.8 s)
// Speed Camera #2 right next to the real "25" speed sign on the square kerb (x=17.8, z=-6.15)!
// Camera sits at x=22.4 looking back: huge Speed Camera #2 + "25" sign on right, Max jumping behind it,
// and Leo's coupe rocketing dead-center into a massive FLASH #2 and clean brake-stop!
W flash2Shot() {
  auto w = makeStreet();
  constexpr double FLASH2 = 0.90, FAST = 11.0, BRAKE_AT = FLASH2 + 0.05, BRAKE = 0.55;
  // Stops cleanly right past the speed camera at x = 19.2!
  auto carX = [=](double t) {
    double x0 = 19.2 - FAST * BRAKE_AT - 0.5 * FAST * BRAKE;
    double u = std::max(0., t - BRAKE_AT), b = std::min(u, BRAKE);
    return x0 + FAST * std::min(t, BRAKE_AT) + FAST * b - FAST * b * b / (2 * BRAKE);
  };

  auto box2 = std::make_shared<SpeedCamera>(speedCamera(2.35, -0.22));
  box2->node->pos = {17.8, WALK_Y, -6.15};
  w->add(box2->node);
  auto burst2 = std::make_shared<Star>(8, true);
  w->add(burst2->node);
  auto birds = pigeons({{17.0, WALK_Y, -6.4}, {18.6, WALK_Y, -6.6}, {16.4, WALK_Y, -7.1}});
  w->add(birds.node);

  // Max standing on the square pavement right behind Speed Camera #2, startled by the flash!
  auto max = w->keep(std::make_shared<Actor>("max", ActorOpt{.at = {15.5, WALK_Y, -7.2}, .base = PI / 2}));
  w->add(max->node);
  max->key({.t = 0.0, .dur = 0.0, .face = "content", .pose = "pockets", .gaze = vec2{-0.3, 0}});
  max->key({.t = FLASH2 + 0.06, .dur = 0.06, .face = "shock", .pop = 1});
  max->key({.t = FLASH2 + 0.10, .dur = 0.14, .ease = "back", .pose = "armsUp", .lean = -6});
  max->key({.t = 1.90, .dur = 0.16, .face = "surprised", .pose = "hipsHands", .lean = 0});
  max->blink({0.45, 1.86});
  max->live(*w);

  auto c = redCoupe();
  w->add(c->node);
  auto leo = w->keep(std::make_shared<Actor>("leo", ActorOpt{.at = c->hip, .seated = true, .armsFront = 0.12}));
  c->node->add(leo->node);

  leo->key({.t = 0.0, .dur = 0.0, .face = "grin", .pose = "drive", .yaw = -0.25, .wind = 1, .shades = 1});
  leo->key({.t = FLASH2 + 0.04, .dur = 0.05, .face = "terror", .gaze = vec2{0.85, -0.2}, .pop = 1.3, .shades = 1.25});
  leo->key({.t = BRAKE_AT + 0.05, .dur = 0.12, .lean = 14, .squeeze = 1, .wind = 0});
  leo->key({.t = 1.60, .dur = 0.16, .face = "panic", .lean = 2, .sweat = 1, .shake = 2.0});
  leo->blink({FLASH2 + 0.01});
  seatDriver(*leo, *c);
  leo->live(*w);

  const Kick kick{.at = FLASH2 + 0.02, .power = 0.07, .fade = 7, .push = {0, 0.25, -1}};

  w->tick([=](double t, World& q) {
    birds.put(t, FLASH2);
    double x = carX(t);
    double spd = (carX(t + 0.01) - carX(t - 0.01)) / 0.02;
    c->put(x, 0, LANE, 0);
    c->roll(x);
    c->spinBlur(Car::spinAt(spd));

    double u = std::max(0., t - BRAKE_AT);
    double hold = smoothstep(0, 0.10, u) * (1 - smoothstep(BRAKE - 0.05, BRAKE + 0.1, u));
    double v = std::max(0., u - BRAKE);
    double dive = 0.085 * hold - 0.028 * (v > 0 ? std::exp(-5.5 * v) * std::sin(15 * v) : 0);
    double bump = (spd > 0.2 ? 0.004 * std::sin(x * 2.1) : 0.0);
    c->node->pos.y = std::max(0., bump + 0.003 + 0.042 * hold);
    c->node->rot = quat::axis({0, 0, 1}, -dive + bump * 0.4);
    c->brakelights(t >= BRAKE_AT ? 1.0 : 0.0);

    double k = flashAt(t, FLASH2);
    box2->flash(k);
    q.flash = 0.30 * k;
    q.lamps.clear();
    if (k > 0) q.lamps.push_back({box2->node->pos + box2->node->rot * (box2->lens + vec3{0.9, 0, 0.35}), {0.9, 0.95, 1}, 8 * k, 11});
    q.nearShadow = {{18.5, 0.5, -4.5}, 18};
    q.farShadow.at = {18.0, 0, 0};
  });

  w->lateTick([=](double t, World& q) {
    burst2->show(flashAt(t, FLASH2), box2->node->pos + box2->node->rot * box2->lens, 2.0, q, 0.14);
  });

  // Camera sits ahead at x=22.4, z=-5.0 looking back at Speed Camera #2 + oncoming red coupe,
  // then moves smoothly onto Leo's stopped shocked face!
  w->camera = [=](double t, Camera& cam) {
    double close = smoothstep(1.35, 2.25, t);
    vec3 p1{22.4, 1.62, -5.0}, l1{16.5, 1.38, -4.4};
    vec3 p2{21.8, 1.48, -5.5}, l2{19.0, 1.18, LANE - 0.15};
    cam.pos = mix(p1, p2, close) + kick(t);
    cam.lookAt(mix(l1, l2, close), kick.roll(t));
    cam.fov = lerp(72, 66, close);
  };
  return w;
}

// ================================================================== Shot 6: karma (3.4 s)
// Elevated 3/4 diagonal angle on the 100% OBSTACLE-FREE stretch (x=-2..2)!
// Leo's stopped red coupe sits foreground-right; Grandpa Gus's gleaming silver wedge Truck
// roars straight down the avenue in the far lane (completely visible!) with Shockwave, DustTrail & Debris!
W karmaShot() {
  auto w = makeStreet();
  constexpr double X0 = -1.2, PASS = 1.05, BOOM = PASS + 0.08, V = 15.0;
  auto truckX = [=](double t) { return X0 + V * (t - PASS); };

  // Leo's stopped red coupe in the near lane (completely unobstructed!)
  auto c = redCoupe();
  c->put(X0, 0, LANE, 0);
  c->brakelights(1.0);
  w->add(c->node);
  auto leo = w->keep(std::make_shared<Actor>("leo", ActorOpt{.at = c->hip, .seated = true, .armsFront = 0.12}));
  c->node->add(leo->node);

  // Grandpa Gus driving the futuristic steel wedge Truck in the far lane!
  auto tr = truck({.plate = "GUS 99"});
  tr->lightbar(1);
  w->add(tr->node);
  w->keep(tr);
  auto gus = w->keep(std::make_shared<Actor>("gus", ActorOpt{.at = tr->hip, .seated = true, .armsFront = 0.12}));
  tr->sprung->add(gus->node);
  gus->key({.t = 0.0, .dur = 0.0, .face = "laugh", .pose = "drive", .wind = 1, .shades = 1});
  seatDriver(*gus, *tr);
  gus->live(*w);

  auto wave = w->keep(std::make_shared<Shockwave>(ShockOpt{.at = {X0 + 0.8, 0.02, FAR_LANE}, .start = BOOM, .speed = 34, .size = 24}));
  w->add(wave->node);

  // Elevated diagonal vantage on clear square side (lamp is at x=5.6, z=-6.1 -> x=4.2, z=-7.5 is 100% clear!)
  vec3 lens{4.2, 2.25, -7.5};
  double hitLeo = wave->reaches({X0, 0.5, LANE});

  leo->key({.t = 0.0, .dur = 0.0, .face = "panic", .pose = "drive", .gaze = vec2{0.2, 0.2}, .sweat = 1, .shake = 1.4, .shades = 1.25});
  leo->key({.t = PASS - 0.45, .dur = 0.08, .face = "spot", .gaze = vec2{-0.9, 0.0}, .yaw = -0.5});
  leo->key({.t = hitLeo, .dur = 0.06, .face = "terror", .pose = "slammed", .pop = 1.4, .wind = 1, .slam = 0.9});
  leo->key({.t = hitLeo + 0.9, .dur = 0.22, .face = "dazed", .pose = "drive", .tilt = 10, .shake = 2.0, .wind = 0, .slam = 0});
  leo->blink({PASS - 0.48, hitLeo + 0.86});
  seatDriver(*leo, *c);
  leo->live(*w);

  // Bystanders on the sunny shop pavement blown by the gust!
  blown(*w, "max", {X0 - 0.2, WALK_Y, 7.2}, wave->reaches({X0 - 0.2, WALK_Y, 7.2}), normalize(vec3{0.85, 0, 0.35}), 0.85,
        {.how = "hat", .walkFrom = vec3{X0 - 1.5, WALK_Y, 7.2}, .hat = true, .lookAfter = vec3{X0 + 30, 1, FAR_LANE}});
  blown(*w, "ivy", {X0 - 3.6, WALK_Y, 7.2}, wave->reaches({X0 - 3.6, WALK_Y, 7.2}), normalize(vec3{-0.4, 0, 0.7}), 0.65,
        {.how = "slide", .walkFrom = vec3{X0 - 4.5, WALK_Y, 7.2}, .lookAfter = vec3{X0 + 30, 1, FAR_LANE}});

  auto birds = pigeons({{0.8, WALK_Y, -6.5}, {-0.2, WALK_Y, -6.9}, {1.6, WALK_Y, -7.1}});
  w->add(birds.node);
  auto stuff = w->keep(std::make_shared<Debris>(DebrisOpt{
      .at = {X0, 0, -1.5}, .half = {8, 7}, .fall = 2.0,
      .lens = lens - vec3{0, 0.6, 0}, .close = 4,
      .keepOff = [](double, double z) { return z < -7.2; }
  }, *wave));
  w->add(stuff->node);
  auto dust = w->keep(std::make_shared<DustTrail>(DustOpt{
      .path = [=](double t) { return vec3{truckX(t) - 2.0, 0, FAR_LANE}; },
      .from = 0.0, .to = PASS + 0.55, .blown = BOOM + 0.08
  }));
  w->add(dust->node);

  const Kick kick{.at = wave->reaches(lens) - 0.02, .power = 0.16, .push = {0, 0.35, -1}};
  const double scare = PASS - 0.55;

  w->tick([=](double t, World&) {
    double tx = truckX(t);
    tr->put(tx, 0, FAR_LANE, 0);
    tr->roll(tx);
    tr->spinBlur(1.0);
    tr->pitch(0.045, 0.02);
    birds.put(t, scare);

    // Leo's stopped red coupe gets rocked violently sideways by the shockwave!
    double u = std::max(0., t - hitLeo);
    double rock = u > 0 ? 0.11 * std::exp(-3.6 * u) * std::sin(16 * u) : 0.0;
    double joltZ = u > 0 ? -0.15 * std::exp(-4.2 * u) * std::sin(9 * u) : 0.0;
    c->put(X0, std::max(0., std::abs(rock) * 0.25), LANE + joltZ, 0);
    c->node->rot = quat::axis({1, 0, 0}, rock) * quat::axis({0, 0, 1}, rock * 0.35);
  });

  w->lateTick([=](double t, World& q) {
    wave->show(t, q);
    stuff->show(t, q);
    dust->show(t, q);
  });

  w->nearShadow = {{X0, 0.5, -1.5}, 20};
  w->farShadow.at = {X0, 0, 0};
  w->camera = [=](double t, Camera& cam) {
    cam.pos = lens + kick(t);
    cam.lookAt(vec3{X0 - 1.0, 1.12, -1.1} + kick(t) * 0.4, kick.roll(t));
    cam.fov = 72;
  };
  return w;
}

// ================================================================== Shot 7: ending (2.8 s)
// Starts tight on dazed, humbled Leo in his red coupe -> smoothly pulls back to reveal
// BOTH Ivy and Max standing cleanly on the sidewalk next to his car pointing and laughing!
W endingShot() {
  auto w = makeStreet();
  constexpr double X0 = -1.2;

  auto c = redCoupe();
  c->put(X0, 0, LANE, 0);
  c->brakelights(1.0);
  w->add(c->node);
  auto leo = w->keep(std::make_shared<Actor>("leo", ActorOpt{.at = c->hip, .seated = true, .armsFront = 0.12}));
  c->node->add(leo->node);

  leo->key({.t = 0.0, .dur = 0.0, .face = "dazed", .pose = "drive", .yaw = 0.05, .tilt = 10, .sweat = 1, .shake = 1.6, .shades = 1.25});
  leo->key({.t = 0.72, .dur = 0.12, .face = "wince", .tilt = -4, .lean = 6, .shake = 0.8});
  leo->key({.t = 1.25, .dur = 0.16, .ease = "back", .face = "sad", .gaze = vec2{0.0, 0.05}, .yaw = 0.15, .pitch = 0.12, .tilt = 4, .lean = 4, .sweat = 1, .shake = 0.3});
  leo->key({.t = 1.95, .dur = 0.14, .face = "deadpan", .gaze = vec2{0.35, 0.0}, .yaw = 0.25, .tilt = 2, .sweat = 1});
  leo->blink({0.69, 1.22, 1.92});
  seatDriver(*leo, *c);
  leo->live(*w);

  // Ivy and Max standing cleanly side-by-side on the obstacle-free square pavement beside Leo's stopped car, pointing & laughing!
  auto ivy = w->keep(std::make_shared<Actor>("ivy", ActorOpt{.at = {-2.75, WALK_Y, -5.75}, .base = PI / 2 - 0.55}));
  auto max = w->keep(std::make_shared<Actor>("max", ActorOpt{.at = {-3.55, WALK_Y, -6.55}, .base = PI / 2 - 0.35}));
  w->add(ivy->node);
  w->add(max->node);

  ivy->key({.t = 0.0, .dur = 0.0, .face = "laugh", .pose = "point", .yaw = -0.3, .tilt = 6});
  ivy->key({.t = 1.15, .dur = 0.16, .ease = "back", .face = "laugh", .pose = "hipsHands", .tilt = -5, .pop = 0.6});
  ivy->key({.t = 1.85, .dur = 0.16, .face = "laugh", .pose = "point", .tilt = 6, .pop = 0.4});
  ivy->live(*w);

  max->key({.t = 0.0, .dur = 0.0, .face = "laugh", .pose = "hipsHands", .yaw = -0.25, .tilt = -5});
  max->key({.t = 1.05, .dur = 0.16, .ease = "back", .face = "laugh", .pose = "armsUp", .tilt = 6, .pop = 0.7});
  max->key({.t = 1.90, .dur = 0.18, .face = "happy", .pose = "point", .tilt = -4});
  max->live(*w);

  w->tick([=](double t, World& q) {
    c->node->pos.y = 0.0025 + 0.0018 * std::sin(28 * t);
    double pull = smoothstep(0.95, 1.95, t);
    q.look.hazeLen = lerp(38, 75, pull);
    q.look.hazeFrom = lerp(0, 20, pull);
    q.look.hazeThin = lerp(0, 0.4, pull);
    q.nearShadow = {{lerp(X0, -2.5, pull), 0.5, lerp(LANE, -4.8, pull)}, lerp(8, 16, pull)};
  });

  w->farShadow.at = {X0, 0, 0};
  w->camera = [=](double t, Camera& cam) {
    double pull = smoothstep(0.95, 1.95, t);
    vec3 p1{X0 + 0.40, 1.38, LANE - 1.14}, l1{X0 + 0.05, 1.06, LANE - 0.33};
    vec3 p2{2.25, 1.52, -9.20}, l2{-2.25, 1.20, -4.80};
    cam.pos = mix(p1, p2, pull);
    cam.lookAt(mix(l1, l2, pull), lerp(-0.02, 0.01, pull));
    cam.fov = 74;
  };
  return w;
}
}  // namespace

RK_SCENE(teste_20s) {
  return joinShots({
      {"strut", 2.8, strutShot},
      {"bystanders", 2.0, bystandersShot},
      {"speeding", 3.0, speedingShot},
      {"window", 3.2, windowShot},
      {"flash2", 2.8, flash2Shot},
      {"karma", 3.4, karmaShot},
      {"ending", 2.8, endingShot}
  });
}

// Visual showcase of our 3 differentiated city districts (solaria, boardwalk, metro) starring our 5 new characters!
#include "kit.h"
using namespace rk;

namespace {
using W = std::shared_ptr<World>;

W makeWorld(const std::string& district, const std::string& lookName = "cityDay", bool nightRain = false) {
  auto w = std::make_shared<World>(lookName);
  if (nightRain) {
    w->look.face.cast = "#f3dcc4";
    breathe(*w, {.place = "city", .time = "night", .weather = "rain", .strength = 1.35});
  } else {
    w->sun({0.45, 0.85, -0.75});
    w->look.sky = {"#5282d6", "#7ea8e6", "#c6dbf2"};
    w->look.clouds = 0.36;
    w->look.face.cast = "#e2dcf0";
    breathe(*w, {.place = "city"});
  }
  w->add(novaCity({.district = district}));
  return w;
}

// 1. Avenida Solaria — colorful cafés, striped umbrellas, Jacaranda trees, Kiko & Bia!
W solariaCafeShot() {
  auto w = makeWorld("solaria");
  auto kiko = w->keep(std::make_shared<Actor>("kiko", ActorOpt{.at = {-1.8, WALK_Y, 7.6}, .base = PI - 0.5}));
  auto bia = w->keep(std::make_shared<Actor>("bia", ActorOpt{.at = {-0.3, WALK_Y, 7.5}, .base = PI + 0.6}));
  w->add(kiko->node); w->add(bia->node);
  kiko->key({.t = 0, .dur = 0, .face = "grin", .pose = "point", .yaw = -0.35}); kiko->live(*w);
  bia->key({.t = 0, .dur = 0, .face = "laugh", .pose = "handOnHip", .yaw = 0.4}); bia->live(*w);
  w->add(parked({{-18, 0, 4.35, 0, "#d8483c", "coupe"}, {14, 0, 4.35, 0, "#2c8a86", "sedan"}}));
  w->nearShadow = {{-1.5, 0.5, 7.5}, 14};
  w->camera = cameraPath({{.t = 0, .p = {-5.4, 1.50, 3.8}, .look = vec3{0.2, 1.45, 7.9}, .fov = 70}});
  return w;
}

// 2. Avenida Solaria — Glass Bus Stop, Street Coffee Kiosk & Plaza with Bruno & Kiko!
W solariaPlazaShot() {
  auto w = makeWorld("solaria");
  auto bruno = w->keep(std::make_shared<Actor>("bruno", ActorOpt{.at = {-12.8, WALK_Y, -6.5}, .base = 0.2}));
  auto kiko = w->keep(std::make_shared<Actor>("kiko", ActorOpt{.at = {-10.6, WALK_Y, -6.4}, .base = -0.5}));
  w->add(bruno->node); w->add(kiko->node);
  bruno->key({.t = 0, .dur = 0, .face = "happy", .pose = "wave", .yaw = 0.2}); bruno->live(*w);
  kiko->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "hipsHands", .yaw = -0.3}); kiko->live(*w);
  w->nearShadow = {{-11.5, 0.5, -7.2}, 18};
  w->camera = cameraPath({{.t = 0, .p = {-11.0, 1.58, -1.6}, .look = vec3{-11.2, 1.50, -8.2}, .fov = 72}});
  return w;
}

// 3. Orla do Sol (Boardwalk) — Wooden promenade, white railing, sandy beach umbrellas & turquoise ocean!
W boardwalkOceanShot() {
  auto w = makeWorld("boardwalk");
  auto kiko = w->keep(std::make_shared<Actor>("kiko", ActorOpt{.at = {-1.4, WALK_Y, -8.8}, .base = PI + 0.6}));
  auto nina = w->keep(std::make_shared<Actor>("nina", ActorOpt{.at = {0.3, WALK_Y, -9.2}, .base = PI - 0.5}));
  w->add(kiko->node); w->add(nina->node);
  kiko->key({.t = 0, .dur = 0, .face = "happy", .pose = "armsUp", .yaw = 0.25, .shades = 1}); kiko->live(*w);
  nina->key({.t = 0, .dur = 0, .face = "laugh", .pose = "wave", .yaw = -0.25}); nina->live(*w);
  w->nearShadow = {{-0.5, 0.5, -9.0}, 14};
  w->camera = cameraPath({{.t = 0, .p = {3.2, 1.58, -5.2}, .look = vec3{-1.2, 1.15, -10.5}, .fov = 72}});
  return w;
}

// 4. Orla do Sol (Boardwalk) — Pastel coastal shops & striped umbrellas with Vitor!
W boardwalkShopsShot() {
  auto w = makeWorld("boardwalk");
  auto vitor = w->keep(std::make_shared<Actor>("vitor", ActorOpt{.at = {-1.2, WALK_Y, 7.6}, .base = PI}));
  w->add(vitor->node);
  vitor->key({.t = 0, .dur = 0, .face = "smug", .pose = "hipsHands", .yaw = -0.2}); vitor->live(*w);
  w->nearShadow = {{-1.2, 0.5, 7.6}, 14};
  w->camera = cameraPath({{.t = 0, .p = {-5.0, 1.5, 4.1}, .look = vec3{0.0, 1.48, 8.0}, .fov = 70}});
  return w;
}

// 5. Centro Metro (Day) — Sleek modern avenue, glowing vertical signs & skyscraper skyline!
W metroDayShot() {
  auto w = makeWorld("metro");
  auto kiko = w->keep(std::make_shared<Actor>("kiko", ActorOpt{.at = {-14.5, WALK_Y, 7.7}, .base = PI - 0.6}));
  auto vitor = w->keep(std::make_shared<Actor>("vitor", ActorOpt{.at = {-12.8, WALK_Y, 7.7}, .base = PI + 0.6}));
  w->add(kiko->node); w->add(vitor->node);
  kiko->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "hipsHands", .yaw = -0.45}); kiko->live(*w);
  vitor->key({.t = 0, .dur = 0, .face = "mean", .pose = "point", .yaw = 0.45}); vitor->live(*w);
  w->nearShadow = {{-13.6, 0.5, 7.7}, 14};
  w->camera = cameraPath({{.t = 0, .p = {-18.2, 1.55, 3.6}, .look = vec3{-12.4, 2.05, 8.6}, .fov = 74}});
  return w;
}

// 6. Centro Metro (Rainy Neon Night!) — Kiko under glowing vertical neon blade signs & rain!
W metroNightShot() {
  auto w = makeWorld("metro", "street", true);
  w->lamps = {
      {{-16.0, 3.2, 7.0}, hex("#ff7098"), 2.8, 10},
      {{-10.8, 3.2, 7.0}, hex("#58e0ff"), 3.0, 10},
      {{-4.0, 3.0, 7.0}, hex("#ffc478"), 2.6, 9}
  };
  auto kiko = w->keep(std::make_shared<Actor>("kiko", ActorOpt{.at = {-13.8, WALK_Y, 7.9}, .base = PI}));
  w->add(kiko->node);
  kiko->key({.t = 0, .dur = 0, .face = "notice", .pose = "pockets", .gaze = vec2{-0.3, -0.3}, .pitch = -0.15}); kiko->live(*w);
  w->nearShadow = {{-13.8, 0.5, 7.9}, 12};
  w->camera = cameraPath({{.t = 0, .p = {-18.0, 1.50, 4.0}, .look = vec3{-12.4, 2.10, 8.6}, .fov = 74}});
  return w;
}
}  // namespace

RK_SCENE(city_showcase) {
  return joinShots({
      {"solaria_cafe", 1, solariaCafeShot},
      {"solaria_plaza", 1, solariaPlazaShot},
      {"boardwalk_ocean", 1, boardwalkOceanShot},
      {"boardwalk_shops", 1, boardwalkShopsShot},
      {"metro_day", 1, metroDayShot},
      {"metro_night", 1, metroNightShot}
  });
}

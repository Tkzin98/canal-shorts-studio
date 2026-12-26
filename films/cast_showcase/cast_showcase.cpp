// Studio showcase for the 5 original channel characters: kiko (main host), bia, vitor, nina, bruno
#include "kit.h"
using namespace rk;

namespace {
std::shared_ptr<World> studio(const std::string& who, const std::string& face, const std::string& pose, double yaw = 0, double shades = 0) {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.85, 0.75});
  w->look.sky = {"#d8e2f0", "#e6eef8", "#f2f5fa"};
  w->look.clouds = 0.0;
  // Clean studio floor & soft cyclorama backdrop
  w->add(box({20, 0.2, 20}, {0, -0.1, 0}, surf("#dfe6f0", {.pattern = Pat::Paving, .w = 1.2, .h = 1.2})));
  w->add(box({20, 12, 0.2}, {0, 6, -3.2}, surf("#e6edf6")));

  auto a = w->keep(std::make_shared<Actor>(who, ActorOpt{.at = {0, 0, 0}, .base = 0}));
  w->add(a->node);
  Key k{.t = 0, .dur = 0, .face = face, .pose = pose, .yaw = yaw};
  if (shades > 0) k.shades = shades;
  a->key(k);
  a->live(*w);
  w->nearShadow = {{0, 0.5, 0}, 8};
  w->camera = cameraPath({{.t = 0, .p = {0.0, 1.15, 2.75}, .look = vec3{0, 1.02, 0}, .fov = 62}});
  return w;
}

std::shared_ptr<World> kikoFrontShot() { return studio("kiko", "happy", "wave"); }
std::shared_ptr<World> kikoTurnShot() { return studio("kiko", "smug", "hipsHands", -0.65); }
std::shared_ptr<World> kikoShockShot() { return studio("kiko", "shock", "armsUp", 0.2); }
std::shared_ptr<World> kikoShadesShot() { return studio("kiko", "grin", "handOnHip", 0.35, 1.0); }
std::shared_ptr<World> biaShot() { return studio("bia", "happy", "handOnHip", -0.35); }
std::shared_ptr<World> vitorShot() { return studio("vitor", "smug", "hipsHands", 0.35); }
std::shared_ptr<World> ninaShot() { return studio("nina", "cheerful", "wave", -0.25); }
std::shared_ptr<World> brunoShot() { return studio("bruno", "laugh", "relaxed", 0.25); }

std::shared_ptr<World> lineupShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.85, 0.75});
  w->look.sky = {"#d8e2f0", "#e6eef8", "#f2f5fa"};
  w->look.clouds = 0.0;
  w->add(box({24, 0.2, 24}, {0, -0.1, 0}, surf("#dfe6f0", {.pattern = Pat::Paving, .w = 1.2, .h = 1.2})));
  w->add(box({24, 12, 0.2}, {0, 6, -3.5}, surf("#e6edf6")));

  struct Member { const char* name; double x; const char* face; const char* pose; double yaw; };
  const Member cast[] = {
      {"bruno", -1.65, "laugh", "relaxed", 0.2},
      {"bia", -0.82, "happy", "handOnHip", 0.15},
      {"kiko", 0.0, "grin", "wave", 0.0},
      {"nina", 0.82, "cheerful", "hipsHands", -0.15},
      {"vitor", 1.65, "smug", "pockets", -0.2}
  };
  for (auto& m : cast) {
    auto a = w->keep(std::make_shared<Actor>(m.name, ActorOpt{.at = {m.x, 0, 0}, .base = 0}));
    w->add(a->node);
    a->key({.t = 0, .dur = 0, .face = m.face, .pose = m.pose, .yaw = m.yaw});
    a->live(*w);
  }
  w->nearShadow = {{0, 0.5, 0}, 12};
  w->camera = cameraPath({{.t = 0, .p = {0.0, 1.15, 5.2}, .look = vec3{0, 1.0, 0}, .fov = 66}});
  return w;
}
}  // namespace

RK_SCENE(cast_showcase) {
  return joinShots({
      {"kiko_front", 1, kikoFrontShot},
      {"kiko_turn", 1, kikoTurnShot},
      {"kiko_shock", 1, kikoShockShot},
      {"kiko_shades", 1, kikoShadesShot},
      {"bia", 1, biaShot},
      {"vitor", 1, vitorShot},
      {"nina", 1, ninaShot},
      {"bruno", 1, brunoShot},
      {"lineup", 1, lineupShot}
  });
}

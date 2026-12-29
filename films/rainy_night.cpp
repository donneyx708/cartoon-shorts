// Rainy night. Ivy waits alone at a bus stop, hears something behind her, turns round and gets the fright of her life. It is only Gus, with an umbrella.
// Lengths and speeds: rainy_night_timing.txt
#include "kit.h"
using namespace rk;

namespace {
constexpr double Y = WALK_Y;
const vec3 IVY{0, Y, 7.9};                                  // where she waits; the camera looks down the street (toward -x), so +z is on the left

// ------------------------------------------------------------------ props
/** An umbrella. Origin = the hand on the shaft. */
N umbrella(const std::string& col) {
  const double R = 0.86, H = 0.34, TOP = 1.32;
  auto skin = [=](double u, double v) { double a = 2 * PI * u, rib = std::fabs(std::sin(4 * a)); double r = R * v * (1 - 0.07 * rib * v); return vec3{r * std::cos(a), TOP - H * std::pow(v, 1.9) + 0.05 * rib * v * v, r * std::sin(a)}; };
  auto n = group();
  n->add(mesh(gridGeo(96, 14, skin), surf(col, {.pattern = Pat::None, .side = Side::Double, .local = true})));
  Mat steel = surf("#c9ccd6", {.pattern = Pat::None, .rough = 0.5, .local = true}), wood = surf("#7a4526", {.pattern = Pat::None, .local = true});
  n->add(bar({0, -0.1, 0}, {0, TOP + 0.09, 0}, 0.024, steel, true));
  for (int i = 0; i < 8; i++) { double a = 2 * PI * i / 8; n->add(bar({0, TOP - 0.02, 0}, {R * 0.98 * std::cos(a), TOP - H - 0.005, R * 0.98 * std::sin(a)}, 0.011, steel, true)); }
  n->add(mesh(tubeGeo({{0, 0.05, 0}, {0, -0.16, 0}, {0, -0.25, 0.04}, {0, -0.27, 0.10}, {0, -0.21, 0.145}}, 0.021), wood));
  return n;
}
/** The bus stop: a pole with a round sign and a timetable, front toward +x. */
N busStop() {
  auto n = group(); Mat pole = surf("#3a4a78", {.pattern = Pat::None, .rough = 0.5});
  n->add(bar({0, 0, 0}, {0, 2.75, 0}, 0.07, pole, true)); n->add(box({0.3, 0.05, 0.3}, {0, 0.025, 0}, pole, {.r = 0.01}));
  n->add(box({0.05, 0.62, 0.62}, {0.03, 2.55, 0}, surf("#f0c21c", {.pattern = Pat::None, .emit = 0.12}), {.r = 0.02}));
  Tex s = tex(256, 256, [](Canvas& c) {
    ell(c, 128, 128, 256, 256, 0, fillInk(Paint(Rgba("#f0c21c")))); Paint ink(Rgba("#1c2440")), pale(Rgba("#f8e08a"));
    auto rect = [&](double x, double y, double w, double h, Paint p) { poly(c, {{x, y}, {x + w, y}, {x + w, y + h}, {x, y + h}}); paint(c, fillInk(p)); };
    rect(48, 40, 160, 112, ink); rect(62, 56, 60, 44, pale); rect(134, 56, 60, 44, pale); ell(c, 84, 156, 18, 18, 0, fillInk(ink)); ell(c, 172, 156, 18, 18, 0, fillInk(ink));
    rect(40, 186, 176, 44, ink); rect(52, 198, 152, 6, pale); rect(52, 212, 104, 6, pale); });
  n->add(decal(s, 0.58, 0.58, {0.058, 2.55, 0}, {.rot = {0, PI / 2, 0}, .emit = 0.25}));
  n->add(box({0.04, 0.46, 0.32}, {0.05, 1.5, 0}, surf("#e9e6da", {.pattern = Pat::None}), {.r = 0.01}));
  for (int i = 0; i < 6; i++) n->add(box({0.006, 0.018, i % 3 ? 0.22 : 0.14}, {0.074, 1.66 - i * 0.06, 0}, surf("#4a5270", {.pattern = Pat::None})));
  return n;
}

// ------------------------------------------------------------------ the place
struct Stage { std::shared_ptr<World> w; std::shared_ptr<Actor> ivy, gus; };
Stage stage(vec3 ivyAt, vec3 gusAt) {
  Stage s; s.w = std::make_shared<World>("street"); World& w = *s.w; w.look.face.cast = "#f3dcc4"; w.look.bloom = 0.06;
  breathe(w, {.place = "city", .time = "night", .weather = "rain", .strength = 1.5});
  w.add(cityStreet()); auto stop = busStop(); stop->pos = {-1.5, Y, 6.15}; w.add(bake(stop));
  w.add(parked({{-16, 0, 4.35, 0, "#1f4fa8", "sedan"}, {-9.5, 0, 4.35, 0, "#8a1a26", "estate"}}));
  w.lamps = {{{1.7, 3.9, 7.0}, hex("#ffd09a"), 2.6, 8}, {{-10, 3.2, 7.4}, hex("#ffb060"), 1.6, 7}, {{-22, 3.2, 7.4}, hex("#ffb060"), 1.6, 8}};   // hers, then two far down the street
  s.ivy = w.keep(std::make_shared<Actor>("ivy", ActorOpt{.at = ivyAt, .base = PI / 2})); w.add(s.ivy->node);
  s.gus = w.keep(std::make_shared<Actor>("gus", ActorOpt{.at = gusAt, .base = PI / 2})); w.add(s.gus->node);
  w.nearShadow = {{ivyAt.x, 0.5, ivyAt.z}, 12}; return s;
}
void run(Stage& s, std::vector<Stop> cam) { s.ivy->live(*s.w); s.gus->live(*s.w); s.w->camera = cameraPath(std::move(cam)); }
const vec3 AWAY{-60, WALK_Y, 7.6};

/** Her lamp stutters for a moment, starting at t0. */
void flicker(World& w, double t0) {
  double full = w.lamps[0].k; w.tick([=](double t, World& q) { double u = (t - t0) * 30, k = 1; if (u >= 0 && u < 22) { int f = (int)u; k = (f < 3 || (f > 6 && f < 9) || (f > 11 && f < 17)) ? 0.12 : 1; } q.lamps[0].k = full * k; });
}

// ------------------------------------------------------------------ 1: alone in the rain
std::shared_ptr<World> aloneShot() {
  Stage s = stage(IVY, AWAY);
  s.ivy->key({.t = 0, .dur = 0, .face = "tired", .pose = "relaxed", .gaze = vec2{0.8, 0.1}, .yaw = 0.35, .shake = 1.2, .handL = vec2{34, 66}, .handR = vec2{-34, 50}});
  s.ivy->key({.t = 0.75, .dur = 0.1, .gaze = vec2{0, 0.7}}).key({.t = 0.85, .dur = 0.3, .face = "sad", .yaw = 0, .pitch = 0.2, .tilt = 4});         // no bus. A sigh
  s.ivy->key({.t = 2.0, .dur = 0.08, .face = "spot", .gaze = vec2{0.1, -0.9}}).key({.t = 2.08, .dur = 0.16, .ease = "back", .pitch = -0.25, .tilt = -3});  // the lamp
  s.ivy->blink({0.72, 1.4, 1.97}); flicker(*s.w, 1.85);
  run(s, {{.t = 0, .p = {4.3, 1.25, 6.9}, .look = vec3{-0.3, 1.45, 7.45}, .fov = 70, .creep = 0.28}}); return s.w;
}
// ------------------------------------------------------------------ 2: a sound behind her
std::shared_ptr<World> hearShot() {
  Stage s = stage(IVY, AWAY);
  s.ivy->key({.t = 0, .dur = 0, .face = "tired", .pose = "relaxed", .gaze = vec2{0, 0.3}, .shake = 1, .handL = vec2{34, 66}, .handR = vec2{-34, 50}});
  s.ivy->key({.t = 0.5, .dur = 0.06, .face = "spot", .gaze = vec2{0.95, 0}, .shake = 0, .pop = 0.5});                                               // splash. Only the eyes move
  s.ivy->key({.t = 1.15, .dur = 0.08, .gaze = vec2{-0.95, 0}}).key({.t = 1.6, .dur = 0.12, .face = "nervous", .gaze = vec2{0.95, 0}, .sweat = 1, .shake = 1}).key({.t = 1.75, .dur = 0.5, .ease = "soft", .yaw = 0.55, .tilt = 3});
  s.ivy->blink({0.25, 1.12, 1.57});
  run(s, {{.t = 0, .p = {1.95, 1.45, 7.25}, .look = vec3{0, 1.33, 7.82}, .fov = 68, .creep = 0.14}}); return s.w;
}
// ------------------------------------------------------------------ 3: something is coming
std::shared_ptr<World> shapeShot() {
  Stage s = stage({40, Y, 7.6}, {-14.4, Y, 8.0}); World& w = *s.w; FaceLight& F = w.look.face; F.key = "#1b1c2c"; F.shade = "#10111c"; F.body = 1; F.bodyCol = "#0c0d18"; F.cast = "#000000"; F.amt = 1;
  w.lamps = {{{-17.0, 2.4, 8.0}, hex("#ffb566"), 4.2, 10}, {{-26, 3, 7.4}, hex("#ffb566"), 2, 9}};                                                 // the light stands behind him
  w.look.fogCol = "#6f7396"; w.look.hazeLen = 17; w.look.haze = 0.9; w.look.veil = 0.95;   // mist that glows behind him
  const vec3 a{-14.4, Y, 8.0}, b{-11.4, Y, 8.0}, hand{0.1, 0.92, -0.36}; auto u = umbrella("#14131f"); w.add(u);
  s.gus->key({.t = 0, .dur = 0, .face = "deadpan", .pose = "relaxed", .gripR = a + hand}).key({.t = 0.001, .dur = 2.6, .ease = "linear", .gripR = b + hand, .at = b, .walk = 1});
  auto g = s.gus; w.tick([=](double t, World&) { u->pos = g->placeAt(t) + hand + vec3{0, 0.015 * std::sin(t * 9), 0}; u->rot = euler(0.03 * std::sin(t * 4.5), 0, 0.05); });
  w.nearShadow = {{-12, 0.5, 7.6}, 14}; run(s, {{.t = 0, .p = {-7.9, 0.7, 7.75}, .look = vec3{-13, 1.55, 7.85}, .fov = 60, .creep = 0.15}});
  w.lateTick([=](double, World&) { std::function<void(Node&)> dark = [&](Node& n) { if (n.mat && n.mat->special == 1) n.mat->mul = {0.012, 0.012, 0.022}; for (auto& k : n.kids) dark(*k); }; dark(*g->node); });   // nothing but a shape
  return s.w;
}
// ------------------------------------------------------------------ 4: she turns round
std::shared_ptr<World> frightShot() {
  Stage s = stage(IVY, AWAY);
  s.ivy->key({.t = 0, .dur = 0, .face = "nervous", .pose = "relaxed", .gaze = vec2{0.8, 0}, .yaw = 0.3, .sweat = 1, .shake = 1.2, .handL = vec2{34, 66}, .handR = vec2{-34, 50}});
  s.ivy->key({.t = 0.1, .dur = 0.75, .ease = "soft", .yaw = 0.95, .tilt = 3});                                                                     // slowly, slowly
  s.ivy->key({.t = 1.0, .dur = 0.05, .face = "terror", .yaw = 0.35, .tilt = 0, .sweat = 0, .shake = 1.8, .pop = 1}).key({.t = 1.05, .dur = 0.16, .ease = "back", .pose = "armsUp", .lean = 5});
  s.ivy->blink({0.96});
  s.w->tick([](double t, World& q) { double d = t - 0.98; q.flash = d >= 0 ? 0.55 * std::exp(-9 * d) + (d > 0.2 ? 0.25 * std::exp(-9 * (d - 0.2)) : 0) : 0; });                     // lightning, of course
  run(s, {{.t = 0, .p = {1.62, 1.3, 7.15}, .look = vec3{0, 1.4, 7.8}, .roll = 0.05, .fov = 68, .creep = 0.14}}); return s.w;
}
// ------------------------------------------------------------------ 5 and 6: only Gus
constexpr double IZ = 8.2, GZ = 6.95;                                                                                                               // Ivy left, Gus right
const vec3 HAND{-0.05, 0.95, 0.40};                                                                                                                  // the hand on the shaft, seen from his feet
std::shared_ptr<World> onlyGusShot() {
  Stage s = stage({0, Y, IZ}, {-1.5, Y, GZ}); World& w = *s.w; auto u = umbrella("#b02a28"); w.add(u);
  const vec3 a{-1.5, Y, GZ}, b{-0.25, Y, GZ}; const vec3 over{-0.05, 1.06, 0.60};                                                                       // then he holds it out over her
  s.gus->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .yaw = -0.25, .gripL = a + HAND}).key({.t = 0.001, .dur = 0.85, .ease = "linear", .gripL = b + HAND, .at = b, .walk = 1});
  s.gus->key({.t = 0.95, .dur = 0.12, .face = "happy", .yaw = -0.45, .tilt = -4, .talk = "happy", .pop = 0.5}).key({.t = 1.75, .dur = 0.3, .ease = "back", .gripL = b + over}).key({.t = 1.8, .dur = 0.1, .face = "cheerful", .talk = "off"});
  s.ivy->key({.t = 0, .dur = 0, .face = "nervousPeak", .pose = "armsUp", .gaze = vec2{0.6, 0}, .yaw = 0.4, .lean = -4, .shake = 1.4});
  s.ivy->key({.t = 1.2, .dur = 0.08, .face = "deadpan", .shake = 0, .gaze = vec2{0.8, 0}}).key({.t = 1.5, .dur = 0.25, .pose = "slump", .lean = 0});                                   // oh. You
  s.ivy->key({.t = 2.05, .dur = 0.08, .gaze = vec2{0.4, -0.9}}).key({.t = 2.12, .dur = 0.18, .ease = "back", .pitch = -0.2}).key({.t = 2.55, .dur = 0.12, .face = "relieved", .pitch = 0});
  s.ivy->blink({1.17, 2.02, 2.52}); s.gus->blink({0.92, 1.77});
  auto g = s.gus; w.tick([=](double t, World& q) { double k = ease(clamp((t - 1.75) / 0.3), "back"); u->pos = g->placeAt(t) + mix(HAND, over, k); u->rot = euler(0.05 + 0.10 * k, 0, 0.03 * std::sin(t * 6) * (1 - k)); q.shelter.at = u->pos + vec3{0, 0.1, 0}; q.shelter.half = {0.7, 1.05, 0.7}; });
  run(s, {{.t = 0, .p = {2.95, 1.35, 7.3}, .look = vec3{-0.1, 1.36, 7.55}, .fov = 70, .creep = 0.14}}); return s.w;
}
std::shared_ptr<World> togetherShot() {
  Stage s = stage({0, Y, IZ - 0.2}, {-0.1, Y, GZ + 0.2}); World& w = *s.w; auto u = umbrella("#b02a28"); w.add(u);
  const vec3 hand = vec3{-0.1, Y, GZ + 0.2} + vec3{-0.05, 1.04, 0.42};
  s.gus->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "relaxed", .gaze = vec2{0.3, 0}, .gripL = hand}).key({.t = 0.7, .dur = 0.08, .gaze = vec2{-0.9, 0}}).key({.t = 0.78, .dur = 0.2, .ease = "back", .yaw = -0.4, .tilt = -3});
  s.gus->key({.t = 1.5, .dur = 0.12, .face = "content", .yaw = 0});
  s.ivy->key({.t = 0, .dur = 0, .face = "drive", .pose = "relaxed", .gaze = vec2{0, 0}}).key({.t = 0.95, .dur = 0.08, .gaze = vec2{0.9, 0}}).key({.t = 1.03, .dur = 0.2, .ease = "back", .yaw = 0.4, .tilt = 4}).key({.t = 1.6, .dur = 0.12, .face = "content", .tilt = 7});
  s.ivy->blink({0.4, 0.92, 1.57}); s.gus->blink({0.67, 1.47, 2.4});
  w.tick([=](double t, World& q) { u->pos = hand + vec3{0, 0.006 * std::sin(t * 3), 0}; u->rot = euler(0.05 + 0.012 * std::sin(t * 2), 0, 0.02); q.shelter.at = u->pos + vec3{0, 0.1, 0}; q.shelter.half = {0.7, 1.05, 0.7}; });
  run(s, {{.t = 0, .p = {2.5, 1.35, 7.0}, .look = vec3{0, 1.42, 7.55}, .fov = 70}, {.t = 3.0, .p = {3.7, 1.45, 7.05}, .look = vec3{-0.2, 1.6, 7.45}, .fov = 70, .move = 2.9, .ease = "soft"}}); return s.w;
}
}  // namespace

RK_SCENE(rainy_night) {
  return joinShots({{"alone", 2.8, aloneShot}, {"hear", 2.4, hearShot}, {"shape", 2.1, shapeShot}, {"fright", 2.0, frightShot}, {"gus", 3.1, onlyGusShot}, {"together", 3.0, togetherShot}});
}

#include "../../client/animation.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <stdexcept>

namespace
{
  using namespace sky;

  struct Bounds
  {
    Vec3 lo{100, 100, 100}, hi{-100, -100, -100};

    void add(Vec3 p)
    {
      if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z))
        throw std::runtime_error("invalid skin position");
      lo = {std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z)};
      hi = {std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z)};
    }

    Vec3 centre() const
    {
      return {(lo.x + hi.x) / 2, (lo.y + hi.y) / 2, (lo.z + hi.z) / 2};
    }
  };

  float distance(Vec3 a, Vec3 b)
  {
    return std::hypot(a.x - b.x, a.y - b.y, a.z - b.z);
  }

  struct Model
  {
    Bounds face, hair;
    JetSockets jets;
  };

  Model pose(Animator& animator, const Actor& actor, const Appearance& look, float seconds)
  {
    Animator::Figure figure;
    animator.pose(actor, look.species, look, seconds, figure);
    Model model{.jets = figure.jets};
    std::vector<Vertex> vertices;
    for (const auto& part : figure.parts)
    {
      const auto& piece = *part.piece;
      const bool face = part.material->texture.find("/faces/") != std::string::npos;
      const bool hair = piece.option == 1 || piece.option == 2;
      if (!face && !hair)
        continue;
      vertices.resize(piece.vertices.size());
      Animator::skin(part, figure.poses.at(part.pose), vertices.data());
      for (auto index : piece.indices)
        (hair ? model.hair : model.face).add(vertices.at(index).position);
    }
    if (model.face.hi.y - model.face.lo.y < .1f)
      throw std::runtime_error("pilot lost their face");
    if (look.hair && (model.hair.hi.y <= model.hair.lo.y || distance(model.hair.centre(), model.face.centre()) > .4f))
      throw std::runtime_error("hair did not follow the head");
    return model;
  }

  void compare(Animator& animator, const Actor& actor, Appearance look, float seconds)
  {
    const auto human = pose(animator, actor, look, seconds);
    for (int species : {1, 2})
    {
      look.species = species;
      const auto other = pose(animator, actor, look, seconds);
      if (distance(human.face.centre(), other.face.centre()) > .25f)
        throw std::runtime_error("head detached from the pilot during " + actor.clip);
      if (actor.model == "avatar" && actor.clip == "idle001" && human.face.lo.x == other.face.lo.x && human.face.hi.x == other.face.hi.x)
        throw std::runtime_error("species selection left the human head unchanged");
      if (actor.model != "avatar")
        for (int side : {0, 1})
          if (distance(human.jets.thrust[side], other.jets.thrust[side]) > .001f ||
              distance(human.jets.pipe[side], other.jets.pipe[side]) > .001f)
            throw std::runtime_error("rider proportions moved the skimmer engines");
    }
  }
}

int main(int argc, char** argv)
try
{
  if (argc != 2)
    throw std::runtime_error("expected staged actors.anim");
  Animator animator{Path(argv[1])};
  constexpr std::pair<const char*, const char*> motions[]{
    {"avatar", "idle001"}, {"avatar", "sprint001"}, {"avatar", "bowing001"},
    {"bike", "getonbike001"}, {"bike", "bike_to_fly"}, {"plane", "leftplane"}
  };
  float seconds = 0;
  for (const auto& [model, clip] : motions)
    for (int gender : {0, 1})
      for (int hair : {0, 1, 2})
      {
        const Actor actor{.model = model, .clip = clip, .phase = .5f, .pilot = true};
        compare(animator, actor, {.gender = gender, .hair = hair, .clothes = hair, .item = hair == 1 ? 14 : 0}, ++seconds);
      }
  return 0;
}
catch (const std::exception& error)
{
  std::fprintf(stderr, "PilotModels: %s\n", error.what());
  return 1;
}

#include "track.hpp"
#include "game.hpp"
#include <format>

namespace sky::track
{
  namespace
  {
    std::string name(const std::string& title)
    {
      std::string text = title.substr(0, 48);
      for (char& c : text)
        if (c < ' ' || c > '~' || c == '|')
          c = '_';
      return text.find_first_not_of(' ') == std::string::npos ? "Custom course" : text;
    }

    std::string point(Vec3 p, float extra)
    {
      return std::format("{:.4f},{:.4f},{:.4f},{:.4f}", p.x, p.y, p.z, extra);
    }

    std::string start(Game& game, const MapStage& stage)
    {
      const auto& course = stage.course;
      std::string request = std::format(
        "track|custom|{}|{}|{}|{}|{}|", name(stage.title), course.laps, course.circuit ? 1 : 0, course.plane ? 1 : 0,
        point(stage.spawn, stage.yaw)
      );
      for (const auto& gate : course.gates)
        request += point(gate.position, gate.radius) + ';';
      request += '|';
      for (const auto& pickup : course.pickups)
        request += std::format("{},{};", static_cast<int>(pickup.kind), point(pickup.position, pickup.yaw));
      return game.command(request);
    }
  }

  std::string apply(Game& game, const MapStage& stage)
  {
    switch (stage.kind)
    {
      case MapStage::Kind::Play:
        return start(game, stage);
      case MapStage::Kind::Restore:
        return game.command("track|stop");
      default:
        return game.command("track|park");
    }
  }

  std::string retry(Game& game)
  {
    return game.command("track|retry");
  }

  Status status(Game& game)
  {
    const auto rows = game.query("track");
    const auto& row = rows.at(0);
    return {static_cast<Phase>(std::stoi(row.at(0))), row.at(1) == "1", std::stof(row.at(2)), std::stoi(row.at(3)), std::stoi(row.at(4))};
  }
}

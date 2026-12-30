#pragma once
#include "canvas.hpp"
#include "runtime.hpp"
#include <functional>
#include <span>
#include <string>
#include <vector>

namespace sky
{
  // Where drawHud lists the running order, in HUD units. Empty without standings.
  ui::Rect standings_area(const Frame& f, float height);

  // Names and speech above computer-controlled people.
  class NameTags
  {
  public:
    // True when a wall stands between two points.
    using Blocked = std::function<bool(Vec3 from, Vec3 to)>;

    struct Label
    {
      uint32_t id;
      ui::Rect box;
      float alpha;
      bool speech;
    };

    // At most once per frame, between ui::begin_paint and ui::end_paint.
    void draw(const Frame& f, const Blocked& blocked = {});

    // What the last draw() put on the screen, in pixels.
    std::span<const Label> drawn() const
    {
      return m_labels;
    }

  private:
    // What is remembered about someone near the camera.
    struct Person
    {
      uint32_t id = 0;
      float fade = 0, tried = 0;
      int level = 0;
      bool hidden = false, present = false;
      std::string name, title, says;
      std::vector<std::string> lines;
      float title_size = 0, line_size = 0, title_width = 0, line_width = 0;
    };

    struct Mark
    {
      const Actor* actor;
      size_t person;
      float x, y, order, alpha;
    };

    Person& person(uint32_t id);
    void clear();
    void collect(const Frame& f, const Blocked& blocked, float dt);
    void speak(const Mark& mark);
    void name(const Mark& mark, bool racing);
    bool free(const ui::Rect& r) const;

    std::vector<Person> m_people;
    std::vector<Mark> m_marks;
    // Readouts, then speech, then names.
    std::vector<ui::Rect> m_taken;
    size_t m_solid = 0;
    std::vector<Label> m_labels;
    std::string m_mode;
    float m_seconds = 0;
  };
}

#include "name_tags.hpp"
#include "artwork.hpp"
#include "effects.hpp"
#include <algorithm>
#include <cmath>

namespace sky
{
  namespace
  {
    using ui::Color;
    using ui::Rect;

    constexpr Color plate = 0xb0051521, ivory = 0xfffffae5, navy = 0xff092236, sea = 0xff10506a;
    // Metres from the camera.
    constexpr float town_range = 32, race_range = 150, voice_range = 45;
    constexpr size_t crowd = 40, max_lines = 5, max_speech = 400;
    constexpr int levels = 3;

    float hud_scale()
    {
      const auto& in = ui::input();
      return std::min(in.width / 1280, in.height / 720);
    }

    float ramp(float from, float to, float value)
    {
      return std::clamp((value - from) / (to - from), 0.f, 1.f);
    }

    Color fade(Color color, float alpha)
    {
      return (color & 0xffffff) | static_cast<Color>(static_cast<float>(color >> 24) * alpha + .5f) << 24;
    }

    bool overlap(const Rect& a, const Rect& b)
    {
      return a.x < b.x + b.w && b.x < a.x + a.w && a.y < b.y + b.h && b.y < a.y + a.h;
    }

    // Length without the last UTF-8 character.
    size_t shorter(std::string_view s)
    {
      size_t n = s.size();
      while (n > 0 && (s[--n] & 0xc0) == 0x80)
        ;
      return n;
    }

    std::string fitted(std::string_view s, float size, float width, bool bold)
    {
      std::string result(s);
      while (!s.empty() && ui::measure(result, size, bold) > width)
      {
        s = s.substr(0, shorter(s));
        result.assign(s).append("\xe2\x80\xa6");
      }
      return result;
    }

    std::vector<std::string> wrapped(std::string_view text, float size, float width)
    {
      if (text.size() > max_speech)
      {
        size_t end = max_speech;
        while (end > 0 && (text[end] & 0xc0) == 0x80)
          --end;
        text = text.substr(0, end);
      }
      std::vector<std::string> lines;
      std::string line, longer;
      const auto finish = [&]
      {
        if (!line.empty())
          lines.push_back(std::move(line));
        line.clear();
      };
      while (!text.empty() && lines.size() <= max_lines)
      {
        const size_t end = std::min(text.find_first_of(" \n"), text.size());
        std::string_view word = text.substr(0, end);
        const bool stop = end < text.size() && text[end] == '\n';
        text.remove_prefix(std::min(end + 1, text.size()));
        if (!word.empty())
        {
          longer.assign(line).append(line.empty() ? "" : " ").append(word);
          if (ui::measure(longer, size) > width)
          {
            finish();
            // A word wider than the bubble is cut wherever it fills a line.
            while (ui::measure(word, size) > width)
            {
              std::string_view head = word;
              while (shorter(head) > 0 && ui::measure(head, size) > width)
                head = head.substr(0, shorter(head));
              lines.emplace_back(head);
              word.remove_prefix(head.size());
              if (lines.size() > max_lines)
                break;
            }
            line = word;
          }
          else
            line.swap(longer);
        }
        if (stop)
          finish();
      }
      finish();
      if (lines.size() > max_lines)
      {
        lines.resize(max_lines);
        lines.back() = fitted(lines.back() + "\xe2\x80\xa6", size, width, false);
      }
      return lines;
    }

    // What drawHud and Artwork cover, in pixels. Speech and names stay clear of it.
    void readouts(const Frame& f, std::vector<Rect>& out)
    {
      const float s = hud_scale(), w = ui::input().width / s, h = ui::input().height / s, mid = w / 2;
      constexpr float gap = 2;
      const auto add = [&](float x, float y, float width, float height)
      {
        out.push_back({x * s - gap, y * s - gap, width * s + 2 * gap, height * s + 2 * gap});
      };
      if (f.freeCamera)
      {
        add(mid - 312, h - 76, 624, 48);
        return;
      }
      const bool racing = f.mode == "race";
      if (racing)
      {
        add(26, 23, 337, 88);
        if (!f.rivalry.empty())
          add(26, 118, 383, 41);
        if (!f.standings.empty())
        {
          const Rect order = standings_area(f, h);
          add(order.x, order.y, order.w, order.h + 4);
        }
        add(w - 255, 23, 229, 88);
        add(mid - 135, 23, 270, 88);
        add(w - 226, h - 316, 205, 294);
        if (!f.message.empty())
          add(mid - 164, .29f * h - 46, 328, 96);
      }
      else if (f.playtest)
        add(w - 255, 119, 229, 48);
      else
      {
        add(26, 23, 296, 139);
        add(26, 172, 110, 265);
        // The compass and the guide below it.
        add(mid - 190, 23, 380, 95);
        add(w - 330, 23, 304, 89);
        add(w - 220, h - 292, 200, 200);
      }
      add(26, h - 115, 264, 91);
      const float span = racing ? 588.f : f.vehicle == "bike" || f.vehicle == "plane" ? 638.f : 544.f;
      add(racing ? mid - span / 2 : w - 26 - span, h - 90, span, 66);
      if (!f.notice.empty())
        add(mid - 310, h - 179, 620, 50);
    }
  }

  void NameTags::clear()
  {
    m_people.clear();
    m_marks.clear();
    m_labels.clear();
  }

  NameTags::Person& NameTags::person(uint32_t id)
  {
    const auto found = std::ranges::find(m_people, id, &Person::id);
    if (found != m_people.end())
      return *found;
    m_people.emplace_back().id = id;
    return m_people.back();
  }

  bool NameTags::free(const Rect& r) const
  {
    return std::ranges::none_of(m_taken, [&](const Rect& taken) { return overlap(r, taken); });
  }

  void NameTags::collect(const Frame& f, const Blocked& blocked, float dt)
  {
    const View view(f, ui::input().width, ui::input().height);
    const float range = f.mode == "race" ? race_range : town_range;
    m_marks.clear();
    for (auto& p : m_people)
      p.present = false;
    for (const auto& actor : f.actors)
    {
      if (!actor.id || (actor.name.empty() && actor.says.empty()))
        continue;
      const bool speaking = !actor.says.empty();
      const float reach = speaking ? std::max(range, voice_range) : range;
      const float dx = actor.position.x - f.camera.x, dy = actor.position.y - f.camera.y, dz = actor.position.z - f.camera.z;
      const float distance = std::sqrt(dx * dx + dy * dy + dz * dz);
      if (distance >= reach)
        continue;
      // The renderer leaves out whoever stands in the way of the camera.
      if (!speaking && blocks_pilot(f, actor))
        continue;
      const bool walking = actor.model.starts_with("avatar");
      const Vec3 head{actor.position.x, actor.position.y + 1.6f * actor.scale, actor.position.z};
      Vec3 above = head;
      above.y += (walking ? .45f : .95f) * actor.scale;
      float x, y, depth;
      if (!view.project(above, x, y, depth) || x < 0 || x > view.width || y < 0 || y > view.height)
        continue;
      Person& p = person(actor.id);
      if (p.present)
        continue;
      p.present = true;
      if (!blocked)
        p.hidden = false;
      // A few walls per frame. Newcomers are tested at once.
      else if (p.tried <= f.seconds)
      {
        p.hidden = blocked(f.camera, head);
        p.tried = f.seconds + .12f + .01f * static_cast<float>(actor.id % 7);
      }
      const float step = dt * 6;
      p.fade = std::clamp(p.fade + (p.hidden ? -step : step), 0.f, 1.f);
      const float alpha = p.fade * ramp(.9f, 1.8f, depth) * (1 - ramp(reach * .6f, reach, distance));
      if (alpha < .03f)
        continue;
      // Whoever is already named keeps the spot until clearly farther away.
      const float order = distance * (p.fade > .5f ? .85f : 1.f) - (speaking ? 1e4f : 0.f);
      m_marks.push_back({&actor, static_cast<size_t>(&p - m_people.data()), x, y, order, alpha});
    }
    std::ranges::sort(
      m_marks, [](const Mark& a, const Mark& b) { return a.order != b.order ? a.order < b.order : a.actor->id < b.actor->id; }
    );
    if (m_marks.size() > crowd)
      m_marks.resize(crowd);
  }

  void NameTags::speak(const Mark& mark)
  {
    const Actor& actor = *mark.actor;
    Person& p = m_people[mark.person];
    const float s = hud_scale(), size = std::max(13.f, 17 * s), caption = std::max(11.f, 14 * s);
    if (p.says != actor.says || p.line_size != size)
    {
      p.says = actor.says;
      p.line_size = size;
      p.lines = wrapped(p.says, size, size * 20);
      p.line_width = 0;
      for (const auto& line : p.lines)
        p.line_width = std::max(p.line_width, ui::measure(line, size));
    }
    if (p.lines.empty())
      return;
    const float row = size * 1.3f, pad = size * .6f, tail = size * .6f, margin = 4;
    const float head = actor.name.empty() ? 0 : caption * 1.35f;
    const float w = std::max(p.line_width, p.title_width) + 2 * pad, h = head + row * static_cast<float>(p.lines.size()) + pad;
    const float width = ui::input().width, height = ui::input().height;
    const float left = std::clamp(mark.x - w / 2, margin, std::max(margin, width - w - margin));
    const float top = std::clamp(mark.y - tail - h, margin, std::max(margin, height - h - margin));

    // The nearest place that touches nothing lies against the side of an obstacle.
    Rect best{};
    float nearest = height * .4f;
    const auto columns = m_taken.size() * 2 + 1;
    const auto edge = [&](size_t i, bool across)
    {
      if (i == 0)
        return across ? left : top;
      const Rect& r = m_taken[(i - 1) / 2];
      const bool before = i % 2 != 0;
      if (across)
        return before ? r.x - w - margin : r.x + r.w + margin;
      return before ? r.y - h - margin : r.y + r.h + margin;
    };
    for (size_t i = 0; i < columns; ++i)
      for (size_t j = 0; j < columns; ++j)
      {
        const Rect r{edge(i, true), edge(j, false), w, h};
        const float moved = std::hypot(r.x - left, r.y - top);
        if (moved >= nearest || r.x < margin || r.y < margin || r.x + w > width - margin || r.y + h > height - margin || !free(r))
          continue;
        best = r;
        nearest = moved;
      }
    if (best.w == 0)
      return;
    m_taken.push_back(best);
    m_solid = m_taken.size();
    m_labels.push_back({actor.id, best, mark.alpha, true});

    const float a = mark.alpha, base = best.y + h;
    // The tail only when the bubble still hangs above its speaker.
    const Rect tip{mark.x - tail * .6f, base, tail * 1.2f, tail};
    if (mark.x > best.x + pad + tail && mark.x < best.x + w - pad - tail && mark.y > base && free(tip))
      ui::triangle({tip.x, base}, {tip.x + tip.w, base}, {mark.x, base + tail}, fade(ivory, a));
    ui::fill(best, fade(ivory, a), size * .45f);
    float y = best.y + pad / 2;
    if (head > 0)
    {
      ui::text({best.x + pad, y, w - 2 * pad, head}, p.title, fade(sea, a), caption, ui::left, true);
      y += head;
    }
    for (const auto& line : p.lines)
    {
      ui::text({best.x + pad, y, w - 2 * pad, row}, line, fade(navy, a), size);
      y += row;
    }
  }

  void NameTags::name(const Mark& mark, bool racing)
  {
    Person& p = m_people[mark.person];
    const float size = p.title_size, pad = size * .45f, dot = racing ? size * .9f : 0;
    const float w = p.title_width + dot + 2 * pad, h = size * 1.45f;
    const float width = ui::input().width, height = ui::input().height, natural = mark.y - h;
    Rect r{mark.x - w / 2, natural, w, h};
    if (r.x < 0 || r.x + w > width)
      return;
    // Neighbours push a name up. Behind a readout or speech it goes down to the free space below.
    const auto fits = [&](int level)
    {
      if (level < levels)
      {
        r.y = natural - static_cast<float>(level) * (h + 2);
        return r.y >= 0 && r.y + h <= height && free(r);
      }
      r.y = natural;
      while (r.y <= natural + 4 * h && r.y + h <= height)
      {
        const auto blocker = std::ranges::find_if(m_taken, [&](const Rect& taken) { return overlap(r, taken); });
        if (blocker == m_taken.end())
          return true;
        if (r.y == natural && static_cast<size_t>(blocker - m_taken.begin()) >= m_solid)
          return false;
        r.y = blocker->y + blocker->h + 2;
      }
      return false;
    };
    // The last level first, so that a name does not jump about.
    int level = p.level;
    if (!fits(level))
    {
      level = 0;
      while (level <= levels && !fits(level))
        ++level;
    }
    if (level > levels)
    {
      p.level = 0;
      p.fade = std::min(p.fade, .1f);
      return;
    }
    p.level = level;
    m_taken.push_back(r);
    m_labels.push_back({p.id, r, mark.alpha, false});
    ui::fill(r, fade(plate, mark.alpha), size * .35f);
    if (racing)
      ui::circle({r.x + pad + size * .3f, r.y + h / 2}, size * .3f, fade(person_color(p.id), mark.alpha));
    ui::text({r.x + pad + dot, r.y, p.title_width + pad, h}, p.title, fade(ivory, mark.alpha), size, ui::left, true);
  }

  void NameTags::draw(const Frame& f, const Blocked& blocked)
  {
    const bool racing = f.mode == "race";
    if ((!racing && f.mode != "world") || f.paused || f.help || f.panel || f.editing || ui::input().width <= 0 || ui::input().height <= 0)
    {
      clear();
      return;
    }
    if (m_mode != f.mode || f.seconds < m_seconds)
    {
      clear();
      m_mode = f.mode;
      m_seconds = f.seconds;
    }
    const float dt = std::min(f.seconds - m_seconds, .25f);
    m_seconds = f.seconds;
    m_labels.clear();
    collect(f, blocked, dt);
    if (!m_marks.empty())
    {
      m_taken.clear();
      readouts(f, m_taken);
      m_solid = m_taken.size();
      const float size = std::max(11.f, 14 * hud_scale());
      for (const Mark& mark : m_marks)
      {
        const Actor& actor = *mark.actor;
        Person& p = m_people[mark.person];
        if (p.name != actor.name || p.title_size != size)
        {
          p.name = actor.name;
          p.title_size = size;
          p.title = fitted(p.name, size, size * 11, true);
          p.title_width = ui::measure(p.title, size, true);
        }
        const size_t before = m_labels.size();
        if (!actor.says.empty())
          speak(mark);
        if (m_labels.size() == before && !p.title.empty())
          name(mark, racing);
      }
    }
    std::erase_if(m_people, [](const Person& p) { return !p.present; });
  }
}

#pragma once
#include "canvas.hpp"
#include "runtime.hpp"
#include <string>
#include <string_view>
#include <vector>

namespace sky
{
  // The colour of a computer-controlled person on the map, in the running order and on name tags.
  ui::Color person_color(uint32_t id);

  // The original interface art of data/artwork.bin. ui::sprite draws from the live instance.
  class Artwork
  {
  public:
    explicit Artwork(const Path& data);
    ~Artwork();
    Artwork(const Artwork&) = delete;
    Artwork& operator=(const Artwork&) = delete;
    // After every simulation step, drawn or not.
    void update(const Frame& f);
    // Between ui::begin_paint and ui::end_paint: hud, then cover.
    void draw(const Frame& f) const;
    // Minimap, town buttons and crystal holders, under the panels.
    void hud(const Frame& f) const;
    // Loading and title screens, over everything.
    void cover(const Frame& f) const;
    // Virtual key of the town button at a point in 1280 x 720 HUD units, or 0.
    // VK_RBUTTON stands for the actions menu.
    static unsigned button(const Frame& f, float x, float y);
    // The original clothing icon of a wardrobe style in a square of physical pixels.
    // False without a live Artwork.
    static bool garment(float x, float y, float size, int style, ui::Color bright, ui::Color dark);
    // Visible size in art pixels of one tile, or zero when absent.
    static ui::Point extent(std::string_view name);
    // ui::sprite. Tiles count along the rows of the grid and wrap.
    static bool sprite(std::string_view name, ui::Rect dest, int tile, ui::Color tint, float radians);

  private:
    struct Canvas;

    // A grid of tiles, each with a one pixel border around its visible part.
    struct Sprite
    {
      std::string name;
      uint32_t offset;
      uint16_t w, h, columns, rows;
    };

    const Sprite* find(std::string_view name) const;
    void map(Canvas& c, const Frame& f) const;
    void holders(Canvas& c, const Frame& f) const;
    void buttons(Canvas& c, const Frame& f) const;
    void loading(Canvas& c, float age) const;
    void title(Canvas& c, float age) const;

    static const Artwork* live;
    // Sorted by name.
    std::vector<Sprite> m_sprites;
    // Straight alpha BGRA, one image per sprite.
    std::vector<uint32_t> m_pixels;
    std::string m_mode;
    int m_custom = 0;
    float m_cover_start = -1, m_title_start = -1;
    bool m_near_town = true;
  };
}

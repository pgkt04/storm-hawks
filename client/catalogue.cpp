#include "session.hpp"
#include <algorithm>
#include <array>
#include <format>
#include <span>

namespace sky
{
  namespace
  {
    struct Prototype
    {
      int id, style, cost;
      std::string_view trim;
    };

    struct Style
    {
      std::string_view title, text;
    };

    struct Metal
    {
      char code;
      std::string_view name, swatch;
    };

    struct Piece
    {
      std::string_view name;
      std::array<std::string_view, 6> zones;
    };

    struct Menu
    {
      std::string_view name;
      std::array<std::string_view, 7> labels;
    };

    using Rgb = std::array<int, 3>;

    constexpr Prototype prototypes[] = {
#include "catalogue_items.inc"
    };

    // item_card and friends index the table by id.
    static_assert(
      []
      {
        for (size_t i = 0; i < std::size(prototypes); ++i)
          if (prototypes[i].id != int(i) + 1)
            return false;
        return true;
      }()
    );

    // common/items.py CLOTHES_DESC, indexed by clothes setting.
    constexpr Style styles[] = {
      {"Patchwork Clothes", "the most basic clothing."},
      {"Military Dress", "for parades and high level meetings."},
      {"Flight Suit", "worn in combat to prevent blackout during high G maneuvers."},
      {"DarkAce Sword", "there are many like it but this one is yours."},
      {"Aerrow's Sword", "twin tools of terror."},
      {"Twisty Wrench", "fix some things; break others."},
      {"Finn's Crossbow", "do you see that cyclonian waayyyyyy over there?"},
    };

    // ShopMode MATERIAL_COLOURS. Alphabetical: the first of equally common metals is the dominant one.
    constexpr Metal metals[] = {
      {'c', "copper", "b87333"},
      {'g', "gold", "d4af37"},
      {'s', "silver", "c4c4cc"},
    };

    // Zones in the order of a prototype's trim letters.
    constexpr Piece pieces[] = {
      {"Gloves", {"left forearm", "right forearm", "left hand", "right hand", "left wrist", "right wrist"}},
      {"Shirt", {"breast", "stomach", "left upper arm", "right upper arm"}},
      {"Pants", {"left knee", "right knee", "left leg", "right leg"}},
      {"Shoes", {"left foot", "right foot", "left shin", "right shin"}},
    };

    // CharCreationColours clothesColour1 and clothesColour2.
    constexpr Rgb bright[] = {
      {133, 83, 58}, {133, 117, 56}, {235, 249, 250}, {98, 98, 98},   {198, 74, 74}, {198, 198, 74},
      {74, 198, 74}, {74, 198, 198}, {74, 74, 198},   {198, 74, 198}, {198, 74, 74},
    };
    constexpr Rgb dark[] = {
      {107, 44, 44}, {107, 73, 42},  {182, 227, 232}, {40, 40, 40},   {132, 23, 23}, {131, 131, 22},
      {22, 131, 22}, {22, 131, 131}, {39, 39, 114},   {131, 22, 131}, {132, 23, 23},
    };

    // Bitcasters/mode/chat.py. A label ending in " >" opens the menu of that name.
    constexpr Menu menus[] = {
      {"__root__", {"Hi!", "Bye!", "Yes", "No", "Ok", "Thanks!", "MORE >"}},
      {"MORE", {"Hello >", "Goodbye >", "Game >", "Trade >", "Hurray >", "Boo >"}},
      {"Hello", {"Hi everyone!", "Hey there!", "Welcome!", "How's it going?", "Hiya!"}},
      {"Goodbye", {"See you later!", "I'll be right back.", "Take care.", "Have a nice day!", "I'm outta here!"}},
      {"Game", {"Does anyone want to race me?", "Do you want to race?", "Good game!", "Want to play again?"}},
      {"Trade", {"Does anyone want to trade?", "Do you want to trade?", "A pleasure doing business with you.", "Thank you, come again!"}},
      {"Hurray", {"Yay!", "Woo hoo!", "I win!", "Oh yeah!"}},
      {"Boo", {"Oh no!", "Gah!", "Argh!", "Wooops!"}},
    };

    const Prototype* lookup(int prototype)
    {
      return prototype >= 1 && prototype <= int(std::size(prototypes)) ? &prototypes[prototype - 1] : nullptr;
    }

    const Metal* metal(char code)
    {
      const auto found = std::ranges::find(metals, code, &Metal::code);
      return found == std::end(metals) ? nullptr : found;
    }

    std::string trim_text(std::string_view trim)
    {
      std::string text;
      const char* code = trim.data();
      for (const Piece& piece : pieces)
      {
        std::string zones;
        for (std::string_view zone : piece.zones)
        {
          if (zone.empty())
            break;
          if (const Metal* plating = metal(*code++))
            zones += std::format("{}{} {}", zones.empty() ? "" : ", ", zone, plating->name);
        }
        ++code; // the space between two pieces
        if (!zones.empty())
          text += std::format("{}{}: {}", text.empty() ? "" : ". ", piece.name, zones);
      }
      return text.empty() ? "No metal trim" : text;
    }

    std::string swatch(std::string_view trim)
    {
      const Metal* dominant = nullptr;
      ptrdiff_t most = 0;
      for (const Metal& candidate : metals)
        if (const ptrdiff_t count = std::ranges::count(trim, candidate.code); count > most)
          dominant = &candidate, most = count;
      return dominant ? std::string(dominant->swatch) : std::string();
    }

    // CharacterModel.translateColour blends two neighbouring palette stops. The result goes through a
    // 0..1 fraction as the original does, so that channels landing on .5 round the same way.
    std::string shade(int colour, std::span<const Rgb> stops)
    {
      const double value = std::clamp(colour, 0, 255) / 256.0 * double(stops.size() - 1);
      const size_t k = size_t(value);
      const auto channel = [&](size_t c)
      {
        const double fraction = (stops[k][c] + (stops[k + 1][c] - stops[k][c]) * (value - k)) / 255;
        return int(fraction * 255 + .5);
      };
      return std::format("{:02x}{:02x}{:02x}", channel(0), channel(1), channel(2));
    }

    void list_phrases(std::string_view name, const std::string& path, Rows& rows)
    {
      const Menu& menu = *std::ranges::find(menus, name, &Menu::name);
      for (size_t i = 0; i < menu.labels.size() && !menu.labels[i].empty(); ++i)
      {
        const std::string_view label = menu.labels[i];
        const std::string here = path.empty() ? std::to_string(i) : std::format("{}.{}", path, i);
        const bool leaf = !label.ends_with(" >");
        rows.push_back({here, std::string(label), leaf ? "1" : "0"});
        if (!leaf)
          list_phrases(label.substr(0, label.size() - 2), here, rows);
      }
    }
  } // namespace

  // Columns: prototype, title, text, trim, cost, sale value, style, then the bright, dark and metal colours
  // as RRGGBB (metal is empty without trim). An unknown prototype has no card.
  Row item_card(int prototype, int colour1, int colour2)
  {
    const Prototype* item = lookup(prototype);
    if (!item)
      return {};
    const Style& style = styles[item->style];
    return {std::to_string(item->id),    std::string(style.title),   std::string(style.text),
            trim_text(item->trim),       std::to_string(item->cost), std::to_string(item->cost / 2),
            std::to_string(item->style), shade(colour1, bright),     shade(colour2, dark),
            swatch(item->trim)};
  }

  int item_price(int prototype)
  {
    const Prototype* item = lookup(prototype);
    return item ? item->cost : 0;
  }

  int item_style(int prototype)
  {
    const Prototype* item = lookup(prototype);
    return item ? item->style : -1;
  }

  // Rows of dotted path, label and leaf flag, each menu directly followed by its own phrases.
  Rows phrase_tree()
  {
    Rows rows;
    list_phrases("__root__", {}, rows);
    return rows;
  }
} // namespace sky

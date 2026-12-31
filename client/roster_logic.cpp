#include "session.hpp"
#include <algorithm>
#include <charconv>
#include <cmath>
#include <format>
#include <numbers>
#include <span>
#include <stdexcept>
#ifdef __APPLE__
#include <cstdio>
#else
#include <windows.h>
#endif

namespace sky
{
  namespace
  {
    // Limits of the original roster layer and Account.NAME_LENGTH.
    constexpr size_t rosterCap = 5, nameLength = 15;
    constexpr int classes = 6, shirtSlot = 0;
    constexpr float degree = std::numbers::pi_v<float> / 180;
    constexpr std::string_view blanks = " \t\r\n\v\f";
    constexpr std::string_view nameCharacters = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 -_'.";

    // What the original creation layer starts from.
    constexpr Appearance newcomer{
      .gender = 1, .hair = 0, .clothes = 0, .skin = 128, .eyes = 128, .hair1 = 128, .hair2 = 128, .cloth1 = 128, .cloth2 = 128
    };

    struct Trait
    {
      std::string_view key;
      int choices;
      int Appearance::* value;
      bool outfit = false;
    };

    // In the order a pilot row reports them, after class and species.
    constexpr Trait traits[]{
      {"gender", 2, &Appearance::gender},
      {"hair", 3, &Appearance::hair},
      {"clothes", 3, &Appearance::clothes, true},
      {"eyeColour", 256, &Appearance::eyes},
      {"skinColour", 256, &Appearance::skin},
      {"hairColour1", 256, &Appearance::hair1},
      {"hairColour2", 256, &Appearance::hair2},
      {"clothesColour1", 256, &Appearance::cloth1, true},
      {"clothesColour2", 256, &Appearance::cloth2, true},
    };

    // A request the player can correct; its text is shown as written.
    struct Refused : std::runtime_error
    {
      using std::runtime_error::runtime_error;
    };

    using Arguments = std::span<const std::string>;

    const ItemNode* worn_shirt(const Pilot& pilot)
    {
      const auto slot = pilot.inventory.find(shirtSlot);
      if (slot == pilot.inventory.end())
        return nullptr;
      const auto root = std::ranges::find(slot->second, 1, &ItemNode::socket);
      return root == slot->second.end() ? nullptr : &*root;
    }

    // An equipped shirt covers the base outfit without replacing it.
    Appearance dressed(const Pilot& pilot)
    {
      Appearance look = pilot.look;
      look.item = 0;
      if (const ItemNode* shirt = worn_shirt(pilot))
      {
        look.item = shirt->prototype;
        look.clothes = item_style(shirt->prototype);
        look.cloth1 = shirt->colour1;
        look.cloth2 = shirt->colour2;
      }
      return look;
    }

    // Panels and requests carry names as ASCII, with one '?' for any other character.
    std::string display_name(std::string_view name)
    {
      std::string text;
      for (const unsigned char c : name)
      {
        const bool continuation = (c & 0xc0) == 0x80;
        if (!continuation)
          text += c >= ' ' && c <= '~' ? static_cast<char>(c) : '?';
      }
      return text;
    }

    Row describe(std::string kind, const Pilot& pilot, std::string name, int64_t gold)
    {
      const Appearance look = dressed(pilot);
      Row row{std::move(kind),           std::move(name),           std::to_string(gold),
              std::to_string(look.item), std::to_string(pilot.job), std::to_string(pilot.species)};
      for (const Trait& trait : traits)
        row.push_back(std::to_string(look.*trait.value));
      return row;
    }

    int choice(std::string_view text, size_t count)
    {
      unsigned value = 0;
      const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
      const bool whole = error == std::errc{} && end == text.data() + text.size();
      if (!whole || text.size() > 3 || value >= count)
        throw Refused("That setting is not available.");
      return static_cast<int>(value);
    }

    std::string_view trimmed(std::string_view text)
    {
      const size_t first = text.find_first_not_of(blanks);
      return first == text.npos ? std::string_view{} : text.substr(first, text.find_last_not_of(blanks) - first + 1);
    }

    bool same_name(std::string_view a, std::string_view b)
    {
      auto lower = [](char c)
      {
        return c >= 'A' && c <= 'Z' ? static_cast<char>(c + 32) : c;
      };
      return std::ranges::equal(a, b, {}, lower, lower);
    }

    bool name_taken(const std::vector<Pilot>& pilots, std::string_view name)
    {
      return std::ranges::any_of(pilots, [&](const Pilot& pilot) { return same_name(pilot.name, name); });
    }

    // Membership is decided solely by player.dat. A stale backup left by an interrupted
    // removal or restore can never become a second active pilot.
    std::vector<Pilot> archived_pilots(const Session& session)
    {
      auto stored = parse_pilots(session.read("hangar.dat"));
      std::erase_if(
        stored, [&](const Pilot& pilot) { return std::ranges::find(session.pilots, pilot.name, &Pilot::name) != session.pilots.end(); }
      );
      return stored;
    }

    // The roster in memory only changes together with the one on disk.
    void commit(Session& session, std::vector<Pilot> roster, size_t selected)
    {
      session.pilots.swap(roster);
      try
      {
        session.save();
      }
      catch (...)
      {
        session.pilots.swap(roster);
        throw;
      }
      session.selected = selected;
    }

    void select(Session& session, Arguments args)
    {
      session.selected = choice(args[0], session.pilots.size());
      session.draft.reset();
    }

    void create(Session& session, Arguments)
    {
      if (session.pilots.size() >= rosterCap)
        throw Refused(std::format("The roster is full ({} pilots).", rosterCap));
      session.draft = DraftPilot{.pilot = {.look = newcomer}};
    }

    void customize(Session& session, Arguments)
    {
      session.draft = DraftPilot{.pilot = session.current(), .editing = true};
    }

    void change(Session& session, Arguments args)
    {
      if (!session.draft || args.empty() || args.size() % 2)
        throw Refused("There is no pilot to change.");
      auto& [pilot, editing] = *session.draft;
      const bool covered = worn_shirt(pilot) != nullptr;
      Appearance look = pilot.look;
      int job = pilot.job;
      for (size_t i = 0; i < args.size(); i += 2)
      {
        const bool is_class = args[i] == "class";
        const auto trait = std::ranges::find(traits, args[i], &Trait::key);
        const bool known = trait != std::end(traits);
        if (editing && (is_class || (covered && known && trait->outfit)))
          throw Refused("That setting is fixed for this pilot.");
        // Species stays unavailable: Merb and Wallop pilots were never released.
        const int choices = is_class ? classes : known ? trait->choices : 0;
        int& value = known ? look.*trait->value : job;
        value = choice(args[i + 1], choices);
      }
      pilot.look = look;
      pilot.job = job;
    }

    void turn(Session& session, Arguments args)
    {
      session.preview_yaw = choice(args[0], 360) * degree;
    }

    void require_free_name(const Session& session, std::string_view name)
    {
      if (name.empty())
        throw Refused("You must give your character a name.");
      if (name.size() > nameLength)
        throw Refused("That name is too long.");
      if (name.find_first_not_of(nameCharacters) != name.npos)
        throw Refused("Use letters, numbers, spaces and - _ ' . only.");
      if (name_taken(session.pilots, name))
        throw Refused(std::format("You already have a character named '{}'.", name));
      if (name_taken(archived_pilots(session), name))
        throw Refused("That pilot is archived. Restore it from the roster.");
      if (session.pilots.size() >= rosterCap)
        throw Refused(std::format("The roster is full ({} pilots).", rosterCap));
    }

    void save_draft(Session& session, Arguments args)
    {
      if (!session.draft)
        throw Refused("There is no pilot to save.");
      auto roster = session.pilots;
      size_t index = session.selected;
      if (session.draft->editing)
        roster.at(index).look = session.draft->pilot.look;
      else
      {
        const std::string_view name = args.empty() ? std::string_view{} : trimmed(args[0]);
        require_free_name(session, name);
        index = roster.size();
        Pilot& pilot = roster.emplace_back(session.draft->pilot);
        pilot.name = name;
        // The account server used to dress a new pilot in the chosen outfit.
        pilot.inventory[shirtSlot] =
          Item{ItemNode{.prototype = pilot.look.clothes + 1, .colour1 = pilot.look.cloth1, .colour2 = pilot.look.cloth2}};
      }
      commit(session, std::move(roster), index);
      session.draft.reset();
    }

    void archive(Session& session, Arguments args)
    {
      if (session.pilots.size() <= 1)
        throw Refused("Keep at least one pilot in the roster.");
      if (session.draft || display_name(session.current().name) != args[0])
        throw Refused("Confirm the selected pilot name first.");
      auto stored = archived_pilots(session);
      stored.push_back(session.current());
      // The backup lands first, so an interruption can only leave a harmless duplicate.
      session.write("hangar.dat", encode_pilots(stored));
      auto roster = session.pilots;
      roster.erase(roster.begin() + session.selected);
      const size_t next = std::min(session.selected, roster.size() - 1);
      commit(session, std::move(roster), next);
    }

    void restore(Session& session, Arguments args)
    {
      if (session.draft || session.pilots.size() >= rosterCap)
        throw Refused("Free a pilot slot before restoring.");
      auto stored = archived_pilots(session);
      const auto found = std::ranges::find(stored, args[0], [](const Pilot& pilot) { return display_name(pilot.name); });
      if (found == stored.end())
        throw Refused("That pilot is no longer archived.");
      auto roster = session.pilots;
      roster.push_back(std::move(*found));
      const size_t last = roster.size() - 1;
      commit(session, std::move(roster), last);
    }

    constexpr size_t anyCount = ~size_t{};

    struct Verb
    {
      std::string_view name;
      void (*run)(Session&, Arguments);
      size_t arguments;
    };

    constexpr Verb verbs[]{
      {"select", select, 1},          {"new", create, 0},      {"edit", customize, 0},  {"set", change, anyCount}, {"turn", turn, 1},
      {"save", save_draft, anyCount}, {"archive", archive, 1}, {"restore", restore, 1},
    };
  }

  Appearance Session::appearance() const
  {
    return dressed(menu && draft ? draft->pilot : current());
  }

  Rows Session::pilot_query(const Parts& parts)
  {
    if (!menu)
      return {};
    Rows rows;
    if (parts == Parts{"archived"})
    {
      try
      {
        for (const Pilot& pilot : archived_pilots(*this))
          rows.push_back({display_name(pilot.name)});
      }
      catch (const std::exception&)
      {
        // A damaged archive offers nothing to restore; the active roster stays usable.
        return {};
      }
      return rows;
    }
    const char* mode = !draft ? "" : draft->editing ? "edit" : "new";
    rows.push_back({"status", mode, std::to_string(selected), std::to_string(rosterCap), std::to_string(std::lround(preview_yaw / degree))}
    );
    if (draft)
      rows.push_back(describe("draft", draft->pilot, display_name(draft->pilot.name), 0));
    for (const Pilot& pilot : pilots)
      rows.push_back(describe("pilot", pilot, display_name(pilot.name), pilot.gold));
    return rows;
  }

  std::string Session::pilot_command(const Parts& parts)
  {
    if (parts == Parts{"cancel"})
    {
      draft.reset();
      preview_yaw = 0;
      return {};
    }
    const auto verb = parts.empty() ? std::end(verbs) : std::ranges::find(verbs, parts[0], &Verb::name);
    if (verb == std::end(verbs) || (verb->arguments != anyCount && parts.size() != verb->arguments + 1))
      return "Unknown pilot request.";
    if (!menu)
      return "Pilots can only be changed on the character screen.";
    try
    {
      verb->run(*this, Arguments(parts).subspan(1));
    }
    catch (const Refused& refusal)
    {
      return refusal.what();
    }
    catch (const std::exception& error)
    {
#ifdef __APPLE__
      std::fprintf(stderr, "[pilots] %s failed: %s\n", parts[0].c_str(), error.what());
#else
      OutputDebugStringA(std::format("[pilots] {} failed: {}\n", parts[0], error.what()).c_str());
#endif
      return "The pilot could not be saved. Nothing was changed.";
    }
    return {};
  }
}

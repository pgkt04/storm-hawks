// Friends, phrase chat and signed trades between the pilots saved on this computer.
//
// Only one pilot is in the world at a time. Whatever is addressed to another
// pilot waits in social.dat until the player enters the town as that pilot.
#include "outfit_logic.hpp"
#include "session.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <initializer_list>
#include <ranges>
#include <set>
#include <span>
#include <stdexcept>

namespace sky
{
  namespace
  {
    // ChatConsole keeps 30 lines and the trade window has four cells on each side.
    constexpr size_t kept_lines = 30, trade_cells = 4, waiting_offers = 8, file_budget = 65536;
    constexpr int64_t whisper = 0, yell = 1, to_friends = 2;
    constexpr const char* log_file = "social.dat";
    constexpr const char* damaged = "The local social log could not be read. It has been left unchanged.";

    struct Refused : std::runtime_error
    {
      using std::runtime_error::runtime_error;
    };

    using Bag = std::map<int, Item>;
    using Roster = std::map<std::string, size_t>;
    using Args = std::span<const std::string>;

    struct Goods
    {
      int slot;
      Value packed;
    };

    struct Letter
    {
      int64_t id;
      std::string from;
      std::vector<std::string> to;
      int64_t how;
      std::vector<int64_t> code;
    };

    struct Trade
    {
      int64_t id;
      std::string from, to;
      std::vector<Goods> give, get;
      std::string state = "open";
      int64_t news = 0;
      // Where give landed in the receiver's bag and get in the proposer's; only while settling.
      std::array<std::vector<int>, 2> landing;

      bool active() const
      {
        return state == "open" || state == "settling";
      }
      bool involves(const std::string& key) const
      {
        return from == key || to == key;
      }
    };

    struct Log
    {
      int64_t next = 1;
      std::vector<std::pair<std::string, std::string>> friends;
      std::vector<std::pair<std::string, int64_t>> seen;
      std::vector<Letter> mail;
      std::vector<Trade> trades;
    };

    // Names may hold separators or non-ASCII characters. Requests and social.dat
    // carry four hex digits per UTF-16 unit instead (at most 60 for a legal name).
    uint32_t next_code(std::string_view text, size_t& at)
    {
      const auto lead = uint8_t(text[at++]);
      const size_t tail = lead >= 0xf0 ? 3 : lead >= 0xe0 ? 2 : lead >= 0xc0 ? 1 : 0;
      if (!tail || lead >= 0xf8 || at + tail > text.size())
        return lead;
      uint32_t code = lead & (0x3f >> tail);
      for (size_t i = 0; i < tail; ++i)
      {
        const auto byte = uint8_t(text[at + i]);
        if ((byte & 0xc0) != 0x80)
          return lead;
        code = code << 6 | (byte & 0x3f);
      }
      at += tail;
      return code;
    }

    void append_unit(std::string& key, uint32_t unit)
    {
      for (int shift = 12; shift >= 0; shift -= 4)
        key += "0123456789abcdef"[unit >> shift & 15];
    }

    std::string key_of(std::string_view name)
    {
      std::string key;
      for (size_t at = 0; at < name.size();)
      {
        const uint32_t code = next_code(name, at);
        if (code > 0xffff)
        {
          append_unit(key, 0xd800 + ((code - 0x10000) >> 10));
          append_unit(key, 0xdc00 + ((code - 0x10000) & 0x3ff));
        }
        else
          append_unit(key, code);
      }
      return key;
    }

    std::string name_of(std::string_view key)
    {
      std::string name;
      for (size_t at = 0; at < key.size(); at += 4)
      {
        const auto unit = key.substr(at, 4);
        unsigned code = 0;
        const auto end = std::from_chars(unit.data(), unit.data() + unit.size(), code, 16).ptr;
        name += end == unit.data() + unit.size() && code >= 32 && code < 127 ? char(code) : '?';
      }
      return name;
    }

    std::string number(int64_t n)
    {
      return std::to_string(n);
    }

    std::string flag(bool on)
    {
      return on ? "1" : "0";
    }

    std::string phrase_path(const std::vector<int64_t>& code)
    {
      std::string path;
      for (const int64_t step : code)
        path += (path.empty() ? "" : ".") + number(step);
      return path;
    }

    // Leaf phrases by dotted menu path; menus themselves cannot be spoken.
    const std::map<std::string, std::string>& spoken()
    {
      static const auto phrases = []
      {
        std::map<std::string, std::string> leaves;
        for (const Row& row : phrase_tree())
          if (row.at(2) == "1")
            leaves.emplace(row.at(0), row.at(1));
        return leaves;
      }();
      return phrases;
    }

    // Saved pilots by key; ambiguous names cannot be addressed.
    Roster roster(const Session& s)
    {
      Roster names;
      std::set<std::string> repeated;
      for (size_t i = 0; i < s.pilots.size(); ++i)
        if (const auto key = key_of(s.pilots[i].name); !names.emplace(key, i).second)
          repeated.insert(key);
      for (const auto& key : repeated)
        names.erase(key);
      return names;
    }

    Pilot& account(Session& s, const Roster& names, const std::string& key)
    {
      const auto found = names.find(key);
      if (found == names.end())
        throw Refused(name_of(key) + " is no longer saved on this computer.");
      return s.pilots[found->second];
    }

    std::string self(const Session& s)
    {
      if (s.menu || s.selected >= s.pilots.size())
        throw Refused("Enter the town as a pilot first.");
      return key_of(s.current().name);
    }

    // ---- social.dat: every malformed record throws, the caller reports the log as damaged.

    void require(bool ok)
    {
      if (!ok)
        throw std::invalid_argument("invalid social record");
    }

    int64_t whole(const Value& value, int64_t low, int64_t high)
    {
      const int64_t n = value.number();
      require(low <= n && n <= high);
      return n;
    }

    const std::string& address(const Value& value)
    {
      const std::string& key = value.text();
      require(key.size() >= 4 && key.size() <= 60 && key.size() % 4 == 0);
      require(key.find_first_not_of("0123456789abcdef") == key.npos);
      return key;
    }

    const Value::Dict& record(const Value& value, std::initializer_list<const char*> fields)
    {
      const Value::Dict& row = value.dict();
      require(row.size() == fields.size());
      for (const char* field : fields)
        require(row.contains(field));
      return row;
    }

    std::vector<Goods> parse_side(const Value& value)
    {
      std::vector<Goods> goods;
      require(value.list().size() <= trade_cells);
      for (const Value& entry : value.list())
      {
        const auto& pair = entry.list();
        require(pair.size() == 2);
        const int slot = int(whole(pair[0], outfit::bag_begin, outfit::bag_end - 1));
        require(std::ranges::none_of(goods, [slot](const Goods& g) { return g.slot == slot; }));
        require(!unpack_item(pair[1]).empty());
        goods.push_back({slot, pair[1]});
      }
      return goods;
    }

    Letter parse_letter(const Value& value)
    {
      const auto& row = record(value, {"id", "from", "to", "how", "code"});
      Letter letter{.id = row.at("id").number(), .from = address(row.at("from"))};
      for (const Value& key : row.at("to").list())
        letter.to.push_back(address(key));
      letter.how = whole(row.at("how"), whisper, to_friends);
      require(letter.how != whisper || letter.to.size() == 1);
      for (const Value& step : row.at("code").list())
        letter.code.push_back(whole(step, 0, 99));
      require(spoken().contains(phrase_path(letter.code)));
      return letter;
    }

    Trade parse_trade(const Value& value)
    {
      static constexpr std::string_view states[] = {"open", "settling", "done", "declined", "withdrawn", "countered", "void"};
      const auto& row = record(value, {"id", "from", "to", "give", "get", "state", "news", "landing"});
      Trade trade{.id = row.at("id").number(), .from = address(row.at("from")), .to = address(row.at("to"))};
      trade.state = row.at("state").text();
      require(trade.from != trade.to);
      require(std::ranges::find(states, std::string_view(trade.state)) != std::end(states));
      trade.news = whole(row.at("news"), 0, 1);
      trade.give = parse_side(row.at("give"));
      trade.get = parse_side(row.at("get"));
      require(!trade.give.empty() || !trade.get.empty());

      const auto& landing = row.at("landing").list();
      require(landing.size() == 2);
      const size_t moved[] = {trade.give.size(), trade.get.size()};
      for (size_t side = 0; side < 2; ++side)
      {
        const auto& slots = landing[side].list();
        require(slots.size() == (trade.state == "settling" ? moved[side] : 0));
        for (const Value& slot : slots)
          trade.landing[side].push_back(int(whole(slot, outfit::bag_begin, outfit::bag_end - 1)));
      }
      return trade;
    }

    template <typename T> void require_serials(const std::vector<T>& rows, int64_t following)
    {
      int64_t last = 0;
      for (const T& row : rows)
      {
        require(last < row.id && row.id < following);
        last = row.id;
      }
    }

    Log parse_log(std::string_view text)
    {
      Log log;
      if (text.empty())
        return log;
      const Value data = parse_literal(text);
      const auto& root = record(data, {"version", "next", "friends", "seen", "mail", "trades"});
      whole(root.at("version"), 1, 1);
      log.next = whole(root.at("next"), 1, int64_t{1} << 31);
      for (const Value& entry : root.at("friends").list())
      {
        const auto& pair = entry.list();
        require(pair.size() == 2 && pair[0] != pair[1]);
        log.friends.emplace_back(address(pair[0]), address(pair[1]));
      }
      for (const Value& entry : root.at("seen").list())
      {
        const auto& pair = entry.list();
        require(pair.size() == 2);
        log.seen.emplace_back(address(pair[0]), whole(pair[1], 0, log.next - 1));
      }
      for (const Value& letter : root.at("mail").list())
        log.mail.push_back(parse_letter(letter));
      for (const Value& trade : root.at("trades").list())
        log.trades.push_back(parse_trade(trade));
      require_serials(log.mail, log.next);
      require_serials(log.trades, log.next);
      return log;
    }

    template <typename T, typename Encode> Value list_of(const std::vector<T>& rows, Encode encode)
    {
      Value::List list;
      list.reserve(rows.size());
      for (const T& row : rows)
        list.push_back(encode(row));
      return list;
    }

    Value text_value(const std::string& text)
    {
      return text;
    }

    Value slot_value(int slot)
    {
      return slot;
    }

    Value goods_value(const Goods& goods)
    {
      return Value::List{goods.slot, goods.packed};
    }

    Value letter_value(const Letter& letter)
    {
      return Value::Dict{
        {"id", letter.id},
        {"from", letter.from},
        {"to", list_of(letter.to, text_value)},
        {"how", letter.how},
        {"code", list_of(letter.code, [](int64_t step) { return Value(step); })}
      };
    }

    Value trade_value(const Trade& trade)
    {
      return Value::Dict{
        {"id", trade.id},
        {"from", trade.from},
        {"to", trade.to},
        {"give", list_of(trade.give, goods_value)},
        {"get", list_of(trade.get, goods_value)},
        {"state", trade.state},
        {"news", trade.news},
        {"landing", Value::List{list_of(trade.landing[0], slot_value), list_of(trade.landing[1], slot_value)}}
      };
    }

    std::string log_text(const Log& log)
    {
      const auto friends = [](const auto& pair)
      {
        return Value(Value::List{pair.first, pair.second});
      };
      const auto seen = [](const auto& pair)
      {
        return Value(Value::List{pair.first, pair.second});
      };
      return literal_text(Value::Dict{
        {"version", 1},
        {"next", log.next},
        {"friends", list_of(log.friends, friends)},
        {"seen", list_of(log.seen, seen)},
        {"mail", list_of(log.mail, letter_value)},
        {"trades", list_of(log.trades, trade_value)}
      });
    }

    // Oldest chat first, then closed trades, make room; a waiting offer is never dropped.
    void store(Session& s, Log& log)
    {
      for (;;)
      {
        const std::string text = log_text(log);
        if (text.size() <= file_budget)
          return s.write(log_file, text);
        const auto closed = std::ranges::find_if(log.trades, [](const Trade& t) { return !t.active(); });
        if (!log.mail.empty())
          log.mail.erase(log.mail.begin());
        else if (closed != log.trades.end())
          log.trades.erase(closed);
        else
          throw Refused("Too many trade offers are waiting. Answer or withdraw one first.");
      }
    }

    // Keeps the newest lines a pilot sent; rows that still await an answer do not count.
    template <typename T, typename Finished> void trim(std::vector<T>& rows, const std::string& owner, Finished finished)
    {
      const auto old = [&](const T& row)
      {
        return row.from == owner && finished(row);
      };
      const size_t count = std::ranges::count_if(rows, old);
      size_t excess = count > kept_lines ? count - kept_lines : 0;
      for (auto row = rows.begin(); excess && row != rows.end();)
      {
        if (old(*row))
        {
          row = rows.erase(row);
          --excess;
        }
        else
          ++row;
      }
    }

    bool holds(const Bag& bag, int slot, const Value& packed)
    {
      const auto item = bag.find(slot);
      return item != bag.end() && pack_item(item->second) == packed;
    }

    bool holds(const Pilot& pilot, const std::vector<Goods>& goods)
    {
      return std::ranges::all_of(goods, [&](const Goods& g) { return holds(pilot.inventory, g.slot, g.packed); });
    }

    bool holds(const Session& s, const Roster& names, const std::string& key, const std::vector<Goods>& goods)
    {
      const auto found = names.find(key);
      return found != names.end() && holds(s.pilots[found->second], goods);
    }

    bool
    arrived(const Session& s, const Roster& names, const std::string& key, const std::vector<Goods>& goods, const std::vector<int>& landing)
    {
      if (goods.empty())
        return true;
      const auto found = names.find(key);
      if (found == names.end())
        return false;
      const Bag& bag = s.pilots[found->second].inventory;
      for (size_t i = 0; i < goods.size(); ++i)
        if (!holds(bag, landing[i], goods[i].packed))
          return false;
      return true;
    }

    // Closes trades interrupted between the player.dat and social.dat writes.
    //
    // The journal entry precedes the exchange, so its landing slots show whether
    // the goods moved. It never becomes open again, hence cannot run twice.
    void settle(Session& s, Log& log)
    {
      const Roster names = roster(s);
      bool pending = false;
      for (Trade& trade : log.trades)
      {
        if (trade.state != "settling")
          continue;
        const bool moved =
          arrived(s, names, trade.to, trade.give, trade.landing[0]) && arrived(s, names, trade.from, trade.get, trade.landing[1]);
        trade.state = moved ? "done" : "void";
        trade.landing = {};
        pending = true;
      }
      if (pending)
        store(s, log);
    }

    Log load(Session& s)
    {
      const std::string text = s.read(log_file);
      Log log;
      try
      {
        log = parse_log(text);
      }
      catch (const std::exception&)
      {
        throw Refused(damaged);
      }
      settle(s, log);
      return log;
    }

    bool is_friend(const Log& log, const std::string& me, const std::string& key)
    {
      return std::ranges::find(log.friends, std::pair{me, key}) != log.friends.end();
    }

    int64_t last_seen(const Log& log, const std::string& me)
    {
      const auto mark = std::ranges::find(log.seen, me, &std::pair<std::string, int64_t>::first);
      return mark == log.seen.end() ? 0 : mark->second;
    }

    bool addressed(const Letter& letter, const std::string& key)
    {
      return std::ranges::find(letter.to, key) != letter.to.end();
    }

    bool digits(std::string_view text, size_t longest)
    {
      return !text.empty() && text.size() <= longest && text.find_first_not_of("0123456789") == text.npos;
    }

    std::vector<std::string> split(const std::string& text, char separator)
    {
      std::vector<std::string> fields;
      for (size_t at = 0; at <= text.size();)
      {
        const size_t end = std::min(text.find(separator, at), text.size());
        fields.push_back(text.substr(at, end - at));
        at = end + 1;
      }
      return fields;
    }

    // ---- commands

    std::vector<std::string>
    audience(const Session& s, const Log& log, const std::string& me, const std::string& channel, const std::string& partner)
    {
      const Roster names = roster(s);
      std::vector<std::string> keys;
      if (channel == "to")
      {
        if (!names.contains(partner) || partner == me)
          throw Refused("Choose another saved pilot.");
        keys.push_back(partner);
      }
      else if (channel == "friends")
      {
        for (const auto& [owner, key] : log.friends)
          if (owner == me && names.contains(key))
            keys.push_back(key);
        if (keys.empty())
          throw Refused("There is no saved pilot on your friends list.");
      }
      else
      {
        for (const auto& [key, index] : names)
          if (key != me)
            keys.push_back(key);
      }
      return keys;
    }

    void say(Session& s, Log& log, const std::string& me, Args args)
    {
      const std::string& channel = args[0];
      const bool known = channel == "town" || channel == "friends" || channel == "to";
      if (!known || args.size() != (channel == "to" ? 3u : 2u))
        throw Refused("Unknown chat channel.");

      std::vector<int64_t> code;
      for (const std::string& step : split(args.back(), '.'))
      {
        if (!digits(step, 2))
          throw Refused("Unknown phrase.");
        code.push_back(std::stoi(step));
      }
      if (!spoken().contains(phrase_path(code)))
        throw Refused("Unknown phrase.");

      auto to = audience(s, log, me, channel, args[1]);
      const int64_t how = channel == "to" ? whisper : channel == "friends" ? to_friends : yell;
      log.mail.push_back(Letter{log.next++, me, std::move(to), how, std::move(code)});
      trim(log.mail, me, [](const Letter&) { return true; });
      store(s, log);
    }

    void befriend(Session& s, Log& log, const std::string& me, Args args)
    {
      const std::string& key = args[0];
      if (key == me || !roster(s).contains(key))
        throw Refused("Choose another saved pilot.");
      if (is_friend(log, me, key))
        return;
      log.friends.emplace_back(me, key);
      store(s, log);
    }

    void unfriend(Session& s, Log& log, const std::string& me, Args args)
    {
      const auto pair = std::ranges::find(log.friends, std::pair{me, args[0]});
      if (pair == log.friends.end())
        return;
      log.friends.erase(pair);
      store(s, log);
    }

    std::vector<Goods> pick(const Pilot& pilot, const std::string& text)
    {
      std::vector<Goods> goods;
      for (const std::string& field : split(text, ','))
      {
        if (field.empty())
          continue;
        const int slot = digits(field, 3) ? std::stoi(field) : 0;
        const bool repeated = std::ranges::any_of(goods, [slot](const Goods& g) { return g.slot == slot; });
        if (slot < outfit::bag_begin || repeated || goods.size() == trade_cells)
          throw Refused("Choose up to four bag items on each side.");
        goods.push_back({slot, Value{}});
      }
      for (Goods& g : goods)
      {
        const auto item = pilot.inventory.find(g.slot);
        if (item == pilot.inventory.end())
          throw Refused("An item you chose is no longer in the bag.");
        g.packed = pack_item(item->second);
      }
      return goods;
    }

    Trade& open_offer(Log& log, const std::string& me, const std::string& id, bool incoming)
    {
      for (Trade& trade : log.trades)
      {
        if (number(trade.id) != id || !trade.involves(me))
          continue;
        if (trade.state != "open")
          throw Refused("That offer has already been closed.");
        if (incoming && trade.to != me)
          throw Refused("Only the other pilot can answer that offer.");
        return trade;
      }
      throw Refused("That offer no longer exists.");
    }

    void close(Trade& trade, const char* state, int64_t news)
    {
      trade.state = state;
      trade.news = news;
    }

    // The proposer signs exact items; any change of terms is a new offer.
    void offer(Session& s, Log& log, const std::string& me, Args args)
    {
      const std::string& key = args[0];
      const Roster names = roster(s);
      if (key == me)
        throw Refused("Choose another saved pilot.");
      auto mine = pick(account(s, names, me), args[1]);
      auto theirs = pick(account(s, names, key), args[2]);
      if (mine.empty() && theirs.empty())
        throw Refused("Choose at least one item.");
      if (args.size() > 3 && !args[3].empty())
      {
        Trade& old = open_offer(log, me, args[3], false);
        if (!old.involves(key))
          throw Refused("That offer belongs to another pilot.");
        close(old, old.from == me ? "withdrawn" : "countered", 0);
      }
      const auto waiting = [&](const Trade& t)
      {
        return t.from == me && t.state == "open";
      };
      if (size_t(std::ranges::count_if(log.trades, waiting)) >= waiting_offers)
        throw Refused("Withdraw one of your waiting offers first.");
      log.trades.push_back(Trade{.id = log.next++, .from = me, .to = key, .give = std::move(mine), .get = std::move(theirs)});
      trim(log.trades, me, [](const Trade& t) { return !t.active(); });
      store(s, log);
    }

    std::vector<Item> vacate(Bag& bag, const std::vector<Goods>& goods)
    {
      std::vector<Item> items;
      for (const Goods& g : goods)
        items.push_back(std::move(bag.extract(g.slot).mapped()));
      return items;
    }

    std::vector<int> place(Bag& bag, std::vector<Item> items)
    {
      std::vector<int> landing;
      for (Item& item : items)
      {
        const auto slot = outfit::free_slot(bag);
        if (!slot)
          throw Refused("There is not enough room in the bag. Nothing was traded.");
        bag.emplace(*slot, std::move(item));
        landing.push_back(*slot);
      }
      return landing;
    }

    // player.dat is replaced whole; the session keeps the old bags unless that write succeeded.
    void commit(Session& s, Pilot& first, Bag& first_bag, Pilot& second, Bag& second_bag)
    {
      const auto exchange = [&]
      {
        first.inventory.swap(first_bag);
        second.inventory.swap(second_bag);
      };
      exchange();
      try
      {
        s.save();
      }
      catch (...)
      {
        exchange();
        throw;
      }
    }

    void accept(Session& s, Log& log, const std::string& me, Args args)
    {
      Trade& trade = open_offer(log, me, args[0], true);
      const Roster names = roster(s);
      Pilot& source = account(s, names, trade.from);
      Pilot& target = account(s, names, me);
      if (!holds(source, trade.give) || !holds(target, trade.get))
        throw Refused("Some of these items are no longer in the bag. Nothing was traded.");

      // Vacate both sides before placing anything, so full bags can still swap.
      Bag source_bag = source.inventory, target_bag = target.inventory;
      auto given = vacate(source_bag, trade.give);
      auto returned = vacate(target_bag, trade.get);
      trade.landing[0] = place(target_bag, std::move(given));
      trade.landing[1] = place(source_bag, std::move(returned));

      // Making room in the file may shift the journal entry; an active trade is never dropped.
      const int64_t id = trade.id;
      close(trade, "settling", 1);
      store(s, log);
      commit(s, source, source_bag, target, target_bag);
      Trade& settled = *std::ranges::find(log.trades, id, &Trade::id);
      settled.state = "done";
      settled.landing = {};
      store(s, log);
    }

    void decline(Session& s, Log& log, const std::string& me, Args args)
    {
      close(open_offer(log, me, args[0], true), "declined", 1);
      store(s, log);
    }

    void withdraw(Session& s, Log& log, const std::string& me, Args args)
    {
      Trade& trade = open_offer(log, me, args[0], false);
      if (trade.from != me)
        throw Refused("Only the pilot who made that offer can withdraw it.");
      close(trade, "withdrawn", 0);
      store(s, log);
    }

    void mark_read(Session& s, Log& log, const std::string& me, Args)
    {
      bool changed = false;
      int64_t latest = 0;
      for (const Letter& letter : log.mail)
        if (addressed(letter, me))
          latest = std::max(latest, letter.id);
      if (latest > last_seen(log, me))
      {
        auto mark = std::ranges::find(log.seen, me, &std::pair<std::string, int64_t>::first);
        if (mark == log.seen.end())
          mark = log.seen.emplace(mark, me, 0);
        mark->second = latest;
        changed = true;
      }
      for (Trade& trade : log.trades)
      {
        if (trade.from == me && trade.news)
        {
          trade.news = 0;
          changed = true;
        }
      }
      if (changed)
        store(s, log);
    }

    // Replaces an unreadable log at the player's explicit request only.
    void reset(Session& s)
    {
      const std::string text = s.read(log_file);
      try
      {
        parse_log(text);
      }
      catch (const std::exception&)
      {
        Log empty;
        return store(s, empty);
      }
      throw Refused("The social log is readable and was kept.");
    }

    struct Verb
    {
      std::string_view name;
      size_t fewest, most;
      void (*run)(Session&, Log&, const std::string& me, Args);
    };

    constexpr Verb verbs[] = {{"say", 2, 3, say},           {"friend", 1, 1, befriend}, {"unfriend", 1, 1, unfriend},
                              {"offer", 3, 4, offer},       {"accept", 1, 1, accept},   {"decline", 1, 1, decline},
                              {"withdraw", 1, 1, withdraw}, {"read", 0, 0, mark_read}};

    void run(Session& s, const Parts& parts)
    {
      if (const std::string reason = outfit::busy(s); !reason.empty())
        throw Refused(reason);
      if (parts == Parts{"reset"})
        return reset(s);
      const std::string_view name = parts.empty() ? std::string_view{} : parts[0];
      const auto verb = std::ranges::find(verbs, name, &Verb::name);
      if (verb == std::end(verbs) || parts.size() - 1 < verb->fewest || parts.size() - 1 > verb->most)
        throw Refused("Unknown social request.");
      const std::string me = self(s);
      Log log = load(s);
      verb->run(s, log, me, Args(parts).subspan(1));
    }

    // ---- views

    Row inbox(const Log& log, const std::string& me)
    {
      const int64_t seen = last_seen(log, me);
      const auto unread = std::ranges::count_if(log.mail, [&](const Letter& m) { return addressed(m, me) && m.id > seen; });
      const auto offers = std::ranges::count_if(log.trades, [&](const Trade& t) { return t.to == me && t.state == "open"; });
      const auto answers = std::ranges::count_if(log.trades, [&](const Trade& t) { return t.from == me && t.news; });
      return {name_of(me), number(unread), number(offers), number(answers), ""};
    }

    struct Person
    {
      bool stranger;
      std::string lower, key;
      auto operator<=>(const Person&) const = default;
    };

    // Friends first, then by name; a friend whose pilot was deleted stays listed as unsaved.
    Rows people(const Session& s, const Log& log, const std::string& me)
    {
      const Roster names = roster(s);
      std::vector<Person> listed;
      const auto list = [&](const std::string& key)
      {
        std::string lower = name_of(key);
        std::ranges::transform(lower, lower.begin(), [](char c) { return c >= 'A' && c <= 'Z' ? char(c + 32) : c; });
        listed.push_back({!is_friend(log, me, key), std::move(lower), key});
      };
      for (const auto& [key, index] : names)
        if (key != me)
          list(key);
      for (const auto& [owner, key] : log.friends)
        if (owner == me && !names.contains(key))
          list(key);
      std::ranges::sort(listed);

      Rows rows;
      for (const Person& person : listed)
        rows.push_back({person.key, name_of(person.key), flag(!person.stranger), flag(names.contains(person.key))});
      return rows;
    }

    Rows chat_log(const Log& log, const std::string& me)
    {
      const int64_t seen = last_seen(log, me);
      Rows rows;
      for (const Letter& letter : log.mail)
      {
        const bool mine = letter.from == me;
        if (!mine && !addressed(letter, me))
          continue;
        std::string note = letter.how == yell ? "" : letter.how == to_friends ? " (to friends)" : " (to you)";
        if (mine && letter.how == whisper)
          note = " (to " + name_of(letter.to[0]) + ")";
        rows.push_back(
          {number(letter.id), (mine ? "You" : name_of(letter.from)) + note, spoken().at(phrase_path(letter.code)),
           flag(!mine && letter.id > seen)}
        );
      }
      return rows;
    }

    Row item_row(std::initializer_list<std::string> lead, const Item& item)
    {
      Row row = lead;
      const Row card = outfit::describe(item);
      row.insert(row.end(), card.begin(), card.end());
      return row;
    }

    Rows bag(Session& s, const std::string& key)
    {
      Rows rows;
      for (const auto& [slot, item] : account(s, roster(s), key).inventory)
        if (slot >= outfit::bag_begin)
          rows.push_back(item_row({number(slot)}, item));
      return rows;
    }

    std::string stale_reason(const Session& s, const Roster& names, const Trade& trade, const std::string& other)
    {
      if (trade.state != "open")
        return "";
      if (!names.contains(other))
        return name_of(other) + " is no longer saved on this computer.";
      if (!holds(s, names, trade.from, trade.give) || !holds(s, names, trade.to, trade.get))
        return "Some of these items are no longer in the bag.";
      return "";
    }

    // Newest first. Each trade row is followed by its items, seen from this side.
    Rows trades(const Session& s, const Log& log, const std::string& me)
    {
      const Roster names = roster(s);
      Rows rows;
      for (const Trade& trade : log.trades | std::views::reverse)
      {
        if (!trade.involves(me))
          continue;
        const bool mine = trade.from == me;
        const std::string& other = mine ? trade.to : trade.from;
        rows.push_back(
          {"trade", number(trade.id), mine ? "out" : "in", other, name_of(other), trade.state, flag(mine && trade.news),
           stale_reason(s, names, trade, other)}
        );
        for (const Goods& g : mine ? trade.give : trade.get)
          rows.push_back(item_row({"item", "give", number(g.slot)}, unpack_item(g.packed)));
        for (const Goods& g : mine ? trade.get : trade.give)
          rows.push_back(item_row({"item", "get", number(g.slot)}, unpack_item(g.packed)));
      }
      return rows;
    }
  } // namespace

  // "" on success, otherwise a message for the player.
  std::string Session::social_command(const Parts& parts)
  {
    try
    {
      run(*this, parts);
      return "";
    }
    catch (const Refused& refusal)
    {
      return refusal.what();
    }
    catch (const std::exception& failure)
    {
      // The host or the save validator refused a write; both files are
      // replaced whole, so an unfinished trade is resolved by settle.
      return std::string("Could not update the local save: ") + failure.what();
    }
  }

  Rows Session::social_query(const Parts& parts)
  {
    if (parts == Parts{"phrases"})
      return phrase_tree();
    std::string me;
    Log log;
    try
    {
      me = self(*this);
      if (!parts.empty() && parts.size() <= 2 && parts[0] == "items")
        return bag(*this, parts.back() == "items" ? me : parts[1]);
      log = load(*this);
    }
    catch (const Refused& refusal)
    {
      // The summary carries the reason; dependent lists are simply empty.
      if (parts.empty())
        return {{"", "0", "0", "0", refusal.what()}};
      return {};
    }
    if (parts.empty())
      return {inbox(log, me)};
    if (parts == Parts{"pilots"})
      return people(*this, log, me);
    if (parts == Parts{"log"})
      return chat_log(log, me);
    if (parts == Parts{"trades"})
      return trades(*this, log, me);
    throw std::invalid_argument("unknown social query");
  }
} // namespace sky

// Offline save codec: the repr subset the original client wrote to player.dat,
// hangar.dat and social.dat, read as bounded data and never evaluated.
//
#include "session.hpp"
#include <algorithm>
#include <bit>
#include <charconv>
#include <stdexcept>

namespace sky
{
  namespace
  {
    constexpr size_t text_limit = 262144;
    constexpr size_t string_limit = 64;
    constexpr size_t dict_limit = 32;
    constexpr size_t name_limit = 15;
    constexpr int depth_limit = 8;
    constexpr int64_t gold_limit = 4294967295;
    constexpr int worn_slots = 16;
    constexpr int total_slots = 256;

    [[noreturn]] void reject(const char* reason)
    {
      throw std::invalid_argument(reason);
    }

    // -- UTF-8.
    //
    void append_utf8(std::string& out, uint32_t code)
    {
      if (code < 0x80)
        return out.push_back(char(code));
      const int extra = code < 0x800 ? 1 : code < 0x10000 ? 2 : 3;
      out.push_back(char(uint8_t(0xf0 << (3 - extra)) | (code >> (6 * extra))));
      for (int shift = 6 * (extra - 1); shift >= 0; shift -= 6)
        out.push_back(char(0x80 | ((code >> shift) & 0x3f)));
    }

    // Reads one code point. Fails on malformed, overlong and surrogate forms.
    //
    bool decode_utf8(std::string_view text, size_t& pos, uint32_t& code)
    {
      static constexpr uint32_t least[] = {0, 0x80, 0x800, 0x10000};
      const auto lead = uint8_t(text[pos]);
      const size_t extra = lead < 0x80 ? 0 : lead >> 5 == 6 ? 1 : lead >> 4 == 14 ? 2 : lead >> 3 == 30 ? 3 : 4;
      if (extra == 4 || text.size() - pos <= extra)
        return false;
      code = extra ? lead & (0x3f >> extra) : lead;
      for (size_t i = 1; i <= extra; ++i)
      {
        const auto next = uint8_t(text[pos + i]);
        if (next >> 6 != 2)
          return false;
        code = code << 6 | (next & 0x3f);
      }
      pos += extra + 1;
      return code >= least[extra] && code <= 0x10ffff && (code < 0xd800 || code > 0xdfff);
    }

    // Number of code points, or npos when the bytes are not UTF-8.
    //
    size_t utf8_length(std::string_view text)
    {
      size_t count = 0;
      uint32_t code;
      for (size_t pos = 0; pos < text.size(); ++count)
        if (!decode_utf8(text, pos, code))
          return std::string::npos;
      return count;
    }

    // A byte string saved by the 2.5 client holds either UTF-8 or Latin-1.
    //
    std::string from_bytes(std::string bytes)
    {
      if (utf8_length(bytes) != std::string::npos)
        return bytes;
      std::string text;
      for (const char c : bytes)
        append_utf8(text, uint8_t(c));
      return text;
    }

    int hex_digit(char c)
    {
      return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : c >= 'A' && c <= 'F' ? c - 'A' + 10 : -1;
    }

    // -- Literal reader, the limits and grammar of the bridge's profile.literal.
    //
    class Reader
    {
      std::string_view m_text;
      size_t m_pos = 0;

      int peek()
      {
        while (m_pos < m_text.size() && std::string_view(" \t\r\n").find(m_text[m_pos]) != std::string_view::npos)
          ++m_pos;
        return m_pos < m_text.size() ? uint8_t(m_text[m_pos]) : -1;
      }

      bool take(char token)
      {
        if (peek() != uint8_t(token))
          return false;
        ++m_pos;
        return true;
      }

      uint32_t escape(bool wide)
      {
        if (m_pos == m_text.size())
          reject("unterminated string");
        const char code = m_text[m_pos++];
        switch (code)
        {
          case '\\':
          case '\'':
          case '"':
            return code;
          case 'n':
            return '\n';
          case 'r':
            return '\r';
          case 't':
            return '\t';
          case 'a':
            return '\a';
          case 'b':
            return '\b';
          case 'f':
            return '\f';
          case 'v':
            return '\v';
        }
        const size_t width = code == 'x' ? 2 : wide && code == 'u' ? 4 : wide && code == 'U' ? 8 : 0;
        if (!width)
          reject("unsupported string escape");
        if (m_text.size() - m_pos < width)
          reject("invalid string escape");
        uint32_t value = 0;
        for (size_t i = 0; i < width; ++i)
        {
          const int digit = hex_digit(m_text[m_pos++]);
          if (digit < 0)
            reject("invalid string escape");
          value = value << 4 | digit;
        }
        if (value > 0x10ffff || (value >= 0xd800 && value <= 0xdfff))
          reject("invalid Unicode character");
        return value;
      }

      std::string string()
      {
        const bool wide = take('u');
        if (m_pos == m_text.size() || (m_text[m_pos] != '\'' && m_text[m_pos] != '"'))
          reject("expected quoted string");
        const char quote = m_text[m_pos++];
        std::string result;
        for (size_t count = 0; m_pos < m_text.size(); ++count)
        {
          const char c = m_text[m_pos++];
          if (c == quote)
            return wide ? result : from_bytes(std::move(result));
          if (c < ' ' || c > '~' || count >= string_limit)
            reject("invalid profile string");
          const uint32_t code = c == '\\' ? escape(wide) : c;
          if (wide)
            append_utf8(result, code);
          else
            result.push_back(char(code));
        }
        reject("unterminated string");
      }

      int64_t integer()
      {
        const bool negative = take('-');
        const auto prefix = m_text.substr(m_pos, 2);
        const bool hex = prefix == "0x" || prefix == "0X";
        if (hex)
          m_pos += 2;
        const size_t start = m_pos;
        const auto digit = [hex](char c)
        {
          return hex ? hex_digit(c) >= 0 : c >= '0' && c <= '9';
        };
        while (m_pos < m_text.size() && digit(m_text[m_pos]))
          ++m_pos;
        const size_t digits = m_pos - start;
        if (digits < 1 || digits > 20 || (!hex && digits > 1 && m_text[start] == '0'))
          reject("expected integer literal");
        uint64_t magnitude = 0;
        const auto parsed = std::from_chars(m_text.data() + start, m_text.data() + m_pos, magnitude, hex ? 16 : 10);
        if (parsed.ec != std::errc{} || magnitude > uint64_t(INT64_MAX))
          reject("integer literal out of range");
        if (m_pos < m_text.size() && (m_text[m_pos] == 'l' || m_text[m_pos] == 'L'))
          ++m_pos;
        return negative ? -int64_t(magnitude) : int64_t(magnitude);
      }

      // Both containers allow one trailing comma, as repr-compatible input does.
      //
      bool more(char end)
      {
        if (take(end))
          return false;
        if (!take(','))
          reject("missing literal separator");
        return true;
      }

      Value::List list(int depth)
      {
        Value::List result;
        while (!take(']'))
        {
          result.push_back(value(depth + 1));
          if (!more(']'))
            break;
        }
        return result;
      }

      Value::Dict dict(int depth)
      {
        Value::Dict result;
        while (!take('}'))
        {
          std::string key = string();
          if (result.size() >= dict_limit || result.contains(key) || !take(':'))
            reject("invalid or duplicate profile field");
          result.emplace(std::move(key), value(depth + 1));
          if (!more('}'))
            break;
        }
        return result;
      }

      Value value(int depth)
      {
        if (depth > depth_limit)
          reject("profile nesting too deep");
        switch (peek())
        {
          case '\'':
          case '"':
          case 'u':
            return string();
          case '{':
            return ++m_pos, dict(depth);
          case '[':
            return ++m_pos, list(depth);
        }
        return integer();
      }

    public:
      explicit Reader(std::string_view source) : m_text(source)
      {
        if (m_text.size() > text_limit)
          reject("expected a bounded byte string");
      }

      Value document()
      {
        Value result = value(0);
        if (peek() != -1)
          reject("trailing input after literal");
        return result;
      }
    };

    // -- Literal writer. Everything it emits passes the reader's limits.
    //
    void write_hex(std::string& out, char kind, uint32_t code, int width)
    {
      out += '\\';
      out += kind;
      for (int shift = 4 * (width - 1); shift >= 0; shift -= 4)
        out += "0123456789abcdef"[(code >> shift) & 15];
    }

    void write_unit(std::string& out, uint32_t code, char quote)
    {
      if (code == uint8_t(quote) || code == '\\')
        out += '\\', out += char(code);
      else if (code == '\t')
        out += "\\t";
      else if (code == '\n')
        out += "\\n";
      else if (code == '\r')
        out += "\\r";
      else if (code >= ' ' && code <= '~')
        out += char(code);
      else if (code < 0x100)
        write_hex(out, 'x', code, 2);
      else if (code < 0x10000)
        write_hex(out, 'u', code, 4);
      else
        write_hex(out, 'U', code, 8);
    }

    // repr of a str for ASCII and of a unicode object otherwise. Bytes that
    // are not UTF-8 stay a byte string, one \xHH each.
    //
    void write_string(std::string& out, const std::string& text)
    {
      const size_t points = utf8_length(text);
      const bool bytes = points == std::string::npos;
      if ((bytes ? text.size() : points) > string_limit)
        reject("profile string too long");
      if (!bytes && points != text.size())
        out += 'u';
      const char quote = text.find('\'') != text.npos && text.find('"') == text.npos ? '"' : '\'';
      out += quote;
      for (size_t pos = 0; pos < text.size();)
      {
        uint32_t code = uint8_t(text[pos]);
        if (bytes)
          ++pos;
        else
          decode_utf8(text, pos, code);
        write_unit(out, code, quote);
      }
      out += quote;
    }

    void write_value(std::string& out, const Value& value, int depth);

    void write_list(std::string& out, const Value::List& list, int depth)
    {
      out += '[';
      for (const Value& entry : list)
      {
        if (&entry != &list.front())
          out += ", ";
        write_value(out, entry, depth + 1);
      }
      out += ']';
    }

    void write_dict(std::string& out, const Value::Dict& dict, int depth)
    {
      if (dict.size() > dict_limit)
        reject("too many profile fields");
      out += '{';
      for (const auto& [key, entry] : dict)
      {
        if (&entry != &dict.begin()->second)
          out += ", ";
        write_string(out, key);
        out += ": ";
        write_value(out, entry, depth + 1);
      }
      out += '}';
    }

    void write_value(std::string& out, const Value& value, int depth)
    {
      if (depth > depth_limit)
        reject("profile nesting too deep");
      if (const auto* number = std::get_if<int64_t>(&value.data))
      {
        // The 32-bit interpreter wrote anything wider as a long.
        out += std::to_string(*number);
        if (*number < INT32_MIN || *number > INT32_MAX)
          out += 'L';
      }
      else if (const auto* text = std::get_if<std::string>(&value.data))
        write_string(out, *text);
      else if (const auto* list = std::get_if<Value::List>(&value.data))
        write_list(out, *list, depth);
      else
        write_dict(out, value.dict(), depth);
    }

    // -- Items. A socket code is a leading 1 above the path from the root,
    // lowest bit first, exactly as InventoryItem.insert descends it. Codes
    // are stored as read, so a tree never changes shape between saves.
    //
    struct NodeField
    {
      const char* key;
      int ItemNode::* member;
      int low, high;
    };
    constexpr NodeField node_fields[] = {
      {"socketCode", &ItemNode::socket, 1, 255}, {"prototype_id", &ItemNode::prototype, 1, 100}, {"colour1", &ItemNode::colour1, 0, 255},
      {"colour2", &ItemNode::colour2, 0, 255},   {"condition", &ItemNode::condition, 0, 65535},
    };
    using Inventory = std::map<int, Item>;

    // Pre-order of the socket tree: a node, then its kids 0 and 1.
    //
    bool socket_before(const ItemNode& a, const ItemNode& b)
    {
      int left = a.socket, right = b.socket;
      for (; left > 1 && right > 1; left >>= 1, right >>= 1)
        if ((left ^ right) & 1)
          return right & 1;
      return left == 1 && right > 1;
    }

    int parent_socket(int socket)
    {
      const int sentinel = int(std::bit_floor(unsigned(socket)));
      return (socket - sentinel) | (sentinel >> 1);
    }

    void arrange(Item& item)
    {
      // Only codes from 1 up name a place in the tree and can be ordered.
      if (std::any_of(item.begin(), item.end(), [](const ItemNode& node) { return node.socket < 1; }))
        reject("invalid inventory entry");
      std::sort(item.begin(), item.end(), socket_before);
      for (size_t i = 0; i < item.size(); ++i)
      {
        const int socket = item[i].socket;
        if (i && item[i - 1].socket == socket)
          reject("duplicate inventory socket");
        const auto parent = [&](const ItemNode& node)
        {
          return node.socket == parent_socket(socket);
        };
        if (socket > 1 && std::none_of(item.begin(), item.begin() + i, parent))
          reject("missing inventory parent");
      }
    }

    int64_t number(const Value::Dict& fields, const char* key, int64_t low, int64_t high)
    {
      const auto found = fields.find(key);
      const auto* value = found == fields.end() ? nullptr : std::get_if<int64_t>(&found->second.data);
      if (!value || *value < low || *value > high)
        reject("invalid profile field");
      return *value;
    }

    void read_nodes(const Value& items, int first, int last, Inventory& inventory)
    {
      if (!std::holds_alternative<Value::List>(items.data))
        reject("expected serialized inventory list");
      for (const Value& entry : items.list())
      {
        const auto* fields = std::get_if<Value::Dict>(&entry.data);
        if (!fields || fields->size() != std::size(node_fields) + 1)
          reject("invalid inventory entry");
        ItemNode node;
        for (const NodeField& field : node_fields)
          node.*field.member = int(number(*fields, field.key, field.low, field.high));
        inventory[int(number(*fields, "inventoryLocation", first, last))].push_back(node);
      }
    }

    void write_nodes(Value::List& out, int slot, const Item& item)
    {
      for (const ItemNode& node : item)
      {
        Value::Dict fields{{"inventoryLocation", slot}};
        for (const NodeField& field : node_fields)
        {
          if (node.*field.member < field.low || node.*field.member > field.high)
            reject("invalid inventory entry");
          fields.emplace(field.key, node.*field.member);
        }
        out.emplace_back(std::move(fields));
      }
    }

    // -- Pilot records.
    //
    struct LookField
    {
      const char* key;
      int high, fallback;
      int Pilot::* own;
      int Appearance::* look;

      template <typename P> auto& of(P& pilot) const
      {
        return own ? pilot.*own : pilot.look.*look;
      }
    };
    constexpr LookField look_fields[] = {
      {"class", 5, 0, &Pilot::job, nullptr},
      {"species", 2, 0, nullptr, &Appearance::species},
      {"gender", 1, 0, nullptr, &Appearance::gender},
      {"hair", 2, 0, nullptr, &Appearance::hair},
      {"clothes", 2, 0, nullptr, &Appearance::clothes},
      {"eyeColour", 255, 128, nullptr, &Appearance::eyes},
      {"skinColour", 255, 128, nullptr, &Appearance::skin},
      {"hairColour1", 255, 128, nullptr, &Appearance::hair1},
      {"hairColour2", 255, 128, nullptr, &Appearance::hair2},
      {"clothesColour1", 255, 128, nullptr, &Appearance::cloth1},
      {"clothesColour2", 255, 128, nullptr, &Appearance::cloth2},
    };
    constexpr std::string_view offline_fields[] = {"gold", "inventory_equipped", "inventory_bag"};

    bool appearance_field(std::string_view key)
    {
      const auto named = [&](const LookField& field)
      {
        return key == field.key;
      };
      return key == "name" || std::any_of(std::begin(look_fields), std::end(look_fields), named);
    }

    template <typename Allowed> void check_fields(const Value::Dict& fields, Allowed allowed)
    {
      for (const auto& [key, value] : fields)
        if (!allowed(key))
          reject("invalid profile record fields");
    }

    // record.get(key, {}), which has to be a mapping.
    //
    const Value::Dict& branch(const Value::Dict& record, const char* key)
    {
      static const Value::Dict none;
      const auto found = record.find(key);
      if (found == record.end())
        return none;
      if (!std::holds_alternative<Value::Dict>(found->second.data))
        reject("invalid profile record fields");
      return found->second.dict();
    }

    Value::Dict& branch(Value::Dict& record, const char* key)
    {
      return record.try_emplace(key, Value::Dict{}).first->second.dict();
    }

    void check_name(const std::string& name)
    {
      const size_t length = utf8_length(name);
      const auto control = [](char c)
      {
        return uint8_t(c) < ' ' || c == 127;
      };
      if (length == std::string::npos || length > name_limit || name.find_first_not_of(' ') == name.npos ||
          std::any_of(name.begin(), name.end(), control))
        reject("invalid character name");
    }

    void arrange(Inventory& inventory)
    {
      for (auto& [slot, item] : inventory)
        arrange(item);
    }

    // Outer fields override the nested sliders, as CharSelection and RaceInfo
    // read them. The record itself is kept whole for the next save.
    //
    Pilot read_pilot(Value&& parsed)
    {
      if (!std::holds_alternative<Value::Dict>(parsed.data))
        reject("invalid profile record fields");
      Pilot pilot;
      pilot.original = std::move(parsed.dict());
      const Value::Dict& record = pilot.original;
      const Value::Dict& data = branch(record, "data");
      const Value::Dict& offline = branch(record, "offline");
      check_fields(record, [](std::string_view key) { return appearance_field(key) || key == "data" || key == "offline"; });
      check_fields(data, appearance_field);
      check_fields(offline, [](std::string_view key) { return std::ranges::find(offline_fields, key) != std::end(offline_fields); });

      const auto name = record.find("name");
      if (name == record.end() || !std::holds_alternative<std::string>(name->second.data))
        reject("invalid character name");
      pilot.name = name->second.text();
      check_name(pilot.name);
      if (const auto nested = data.find("name"); nested != data.end() && nested->second != name->second)
        reject("inconsistent character name");

      for (const LookField& field : look_fields)
      {
        field.of(pilot) = field.fallback;
        for (const Value::Dict* source : {&data, &record})
          if (source->contains(field.key))
            field.of(pilot) = int(number(*source, field.key, 0, field.high));
      }
      pilot.look.item = 0;

      if (offline.contains("gold"))
        pilot.gold = number(offline, "gold", 0, gold_limit);
      if (const auto worn = offline.find("inventory_equipped"); worn != offline.end())
        read_nodes(worn->second, 0, worn_slots - 1, pilot.inventory);
      if (const auto bag = offline.find("inventory_bag"); bag != offline.end())
        read_nodes(bag->second, worn_slots, total_slots - 1, pilot.inventory);
      arrange(pilot.inventory);
      return pilot;
    }

    // The pilot's values, checked against everything read_pilot would refuse.
    //
    Inventory checked_inventory(const Pilot& pilot)
    {
      check_name(pilot.name);
      for (const LookField& field : look_fields)
        if (field.of(pilot) < 0 || field.of(pilot) > field.high)
          reject("invalid profile field");
      if (pilot.gold < 0 || pilot.gold > gold_limit)
        reject("invalid profile field");
      Inventory inventory = pilot.inventory;
      std::erase_if(inventory, [](const auto& entry) { return entry.second.empty(); });
      if (!inventory.empty() && (inventory.begin()->first < 0 || inventory.rbegin()->first >= total_slots))
        reject("invalid inventory entry");
      arrange(inventory);
      return inventory;
    }

    void write_offline(Value::Dict& offline, int64_t gold, const Inventory& inventory)
    {
      Value::List worn, bag;
      for (const auto& [slot, item] : inventory)
        write_nodes(slot < worn_slots ? worn : bag, slot, item);
      offline.insert_or_assign("gold", gold);
      offline.insert_or_assign("inventory_equipped", std::move(worn));
      offline.insert_or_assign("inventory_bag", std::move(bag));
    }

    // What the creation screen writes for a new pilot.
    //
    Value::Dict new_record(const Pilot& pilot, const Inventory& inventory)
    {
      Value::Dict data{{"name", pilot.name}}, offline;
      for (const LookField& field : look_fields)
        data.emplace(field.key, field.of(pilot));
      write_offline(offline, pilot.gold, inventory);
      return {{"name", pilot.name}, {"class", pilot.job}, {"data", std::move(data)}, {"offline", std::move(offline)}};
    }

    // Only what changed is laid over the record a pilot was read from, so an
    // untouched pilot is written back as it was found.
    //
    Value::Dict write_pilot(const Pilot& pilot)
    {
      const Inventory inventory = checked_inventory(pilot);
      if (pilot.original.empty())
        return new_record(pilot, inventory);

      Pilot saved = read_pilot(Value(pilot.original));
      Value::Dict record = std::move(saved.original);
      if (pilot.name != saved.name)
      {
        record["name"] = pilot.name;
        if (const auto data = record.find("data"); data != record.end() && data->second.dict().contains("name"))
          data->second.dict()["name"] = pilot.name;
      }
      for (const LookField& field : look_fields)
      {
        if (field.of(pilot) == field.of(saved))
          continue;
        branch(record, "data")[field.key] = field.of(pilot);
        if (const auto outer = record.find(field.key); outer != record.end())
          outer->second = field.of(pilot);
      }
      if (pilot.gold != saved.gold || inventory != saved.inventory)
        write_offline(branch(record, "offline"), pilot.gold, inventory);
      return record;
    }

    template <typename It> bool named_before(It first, It current)
    {
      return std::any_of(first, current, [&](const Pilot& other) { return other.name == current->name; });
    }
  }

  Value parse_literal(std::string_view text)
  {
    return Reader(text).document();
  }

  std::string literal_text(const Value& value)
  {
    std::string text;
    write_value(text, value, 0);
    if (text.size() > text_limit)
      reject("expected a bounded byte string");
    return text;
  }

  // InventoryItem.serialize(0, 1): one item and its sockets, without a slot.
  //
  Value pack_item(const Item& item)
  {
    Item nodes = item;
    arrange(nodes);
    Value::List packed;
    write_nodes(packed, 0, nodes);
    return packed;
  }

  Item unpack_item(const Value& packed)
  {
    Inventory inventory;
    read_nodes(packed, 0, 0, inventory);
    if (inventory.empty())
      reject("expected an item");
    arrange(inventory);
    return std::move(inventory.begin()->second);
  }

  // One record per line. Blank lines are skipped, so an empty file is an
  // empty roster or archive.
  //
  std::vector<Pilot> parse_pilots(std::string_view text)
  {
    if (text.size() > text_limit)
      reject("invalid player.dat size or encoding");
    std::vector<Pilot> pilots;
    for (size_t start = 0; start <= text.size();)
    {
      const size_t end = std::min(text.find('\n', start), text.size());
      const auto line = text.substr(start, end - start);
      start = end + 1;
      if (const size_t cr = line.find('\r'); cr != line.npos && cr != line.size() - 1)
        reject("invalid player.dat line ending");
      if (line.find_first_not_of(" \t\r") == line.npos)
        continue;
      pilots.push_back(read_pilot(parse_literal(line)));
      if (named_before(pilots.begin(), pilots.end() - 1))
        reject("duplicate character name");
    }
    return pilots;
  }

  std::string encode_pilots(const std::vector<Pilot>& pilots)
  {
    std::string text;
    for (auto pilot = pilots.begin(); pilot != pilots.end(); ++pilot)
    {
      if (named_before(pilots.begin(), pilot))
        reject("duplicate character name");
      write_value(text, write_pilot(*pilot), 0);
      text += '\n';
    }
    if (text.size() > text_limit)
      reject("invalid player.dat write");
    return text;
  }
}

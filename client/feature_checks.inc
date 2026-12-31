// Input, commands and clocks only. No writes to simulation state or pilot files.
void Driver::features(bool saved)
{
  using Panel = PlayUI::Panel;
  auto command = [&](const std::string& request)
  {
    const auto reason = m_game.command(request);
    if (!reason.empty())
      throw std::runtime_error(request + ": " + reason);
  };
  auto press = [&](unsigned code)
  {
    key(code, true);
    debug_frame();
    key(code, false);
    debug_frame();
  };
  auto open = [&](unsigned code, Panel panel, const char* name)
  {
    press(code);
    expect(m_ui.current() == panel, "wrong active panel");
    capture(name);
    press(VK_ESCAPE);
    expect(m_ui.current() == Panel::none && !m_f.paused, "panel leaked Escape to the world");
  };
  auto login = [&](int id, const char* name)
  {
    if (m_f.mode == "world")
      press('N');
    input(18);
    expect(m_f.mode == "menu", "could not change pilots");
    command("pilots|select|" + std::to_string(id));
    input();
    expect(m_f.name == name, "selected another pilot");
    tap(VK_RETURN);
    input(70);
    expect(m_f.mode == "world" && m_f.name == name && fixtures() == 5, "changed pilot did not reach town");
  };
  auto item = [&](int slot)
  {
    for (const auto& row : m_game.query("wardrobe"))
      if (row.at(0) == "item" && std::stoi(row.at(1)) == slot)
        return std::stoi(row.at(2));
    return 0;
  };
  if (saved)
  {
    const auto roster = m_game.query("pilots");
    expect(roster.size() == 4 && roster.at(2).at(4) == "5" && roster.at(3).at(4) == "1", "saved roster or class missing");
    login(2, "Grit");
    expect(m_f.appearance.species == 2 && m_f.appearance.hair == 1 && item(0) == 2, "Wallop changed after restart");
    login(1, "B");
    expect(m_f.appearance.species == 1, "Merb changed after restart");
    expect(
      m_f.appearance.gender == 0 && m_f.appearance.hair == 2 && m_f.appearance.item == 14 && item(0) == 14,
      "equipped trade did not survive a restart"
    );
    expect(m_game.query("social|log").at(0).at(2) == "Welcome!", "missing local phrase after restart");
    expect(m_game.query("town").at(0).at(1) == "Off", "volume switch not saved");
    command("town|sound|On");
    capture("reload-gear");
    login(0, "Offline");
    expect(item(16) == 3, "other trade participant lost the item");
    const auto balance = m_f.gold;
    const auto home = m_f.player;
    press(VK_F7);
    press(VK_F9);
    debug_frame();
    const auto* document = m_ui.editor().document();
    expect(
      document && document->blank && document->course.gates.size() == 6 && document->course.pickups.size() == 6,
      "custom course did not survive a cold load"
    );
    press(VK_F5);
    debug_frame();
    expect(m_ui.editor().testing() && m_f.trackId == -1 && m_f.gates.size() == 6, "reloaded trial did not start");
    input(200);
    capture("kit-drive");
    expect(m_f.custom == track::racing && m_f.gold == balance, "custom countdown or gold invalid");
    const auto& course = document->course;
    size_t reached = 0;
    bool spent = false;
    for (int frame = 0; frame < 60 * 120 && m_f.mode != "results"; ++frame)
    {
      if (frame % 180 == 0)
        describe(m_log, m_f);
      if (m_f.target < 0)
      {
        input();
        continue;
      }
      if (m_f.crystals && m_f.held && !spent)
      {
        tap('1');
        input();
        expect(!m_f.held && m_f.crystals == 1, "boost did not spend exactly one stored crystal");
        spent = true;
        capture("kit-pickup");
      }
      const auto index = (reached / 2) % course.gates.size();
      const bool pickup = (reached & 1) != 0;
      const Vec3 goal = pickup ? course.pickups[index].position : course.gates[index].position;
      const float error =
        std::remainder(std::atan2(goal.x - m_f.player.x, goal.z - m_f.player.z) - m_f.heading, 2 * std::numbers::pi_v<float>);
      if ((pickup && (dist(m_f.player, goal) < 2.5f || (index != 0 && dist(m_f.player, goal) < 10))) ||
          (!pickup && static_cast<size_t>(m_f.target) != index))
      {
        ++reached;
        continue;
      }
      const float drive = std::abs(error) < .24f ? 1.f : 0.f;
      step(std::abs(error) < .015f ? 0.f : std::clamp(4.f * error, -1.f, 1.f), drive);
    }
    expect(
      m_f.mode == "results" && m_f.message == "FINISH!" && m_f.gold == balance && spent && m_f.boosts > 0,
      "custom finish, pickups or non-credit rule failed"
    );
    capture("kit-finish");
    press(VK_RETURN);
    debug_frame();
    expect(m_f.editing && !m_ui.editor().testing(), "results did not return to the editor");
    press(VK_ESCAPE);
    input(3);
    expect(
      !m_ui.editor().active() && !m_f.custom && dist(home, m_f.player) < .1f && m_f.gold == balance,
      "leaving a custom race changed town or gold"
    );
    capture("kit-return");
    return;
  }

  expect(m_game.query("pilots").size() == 2, "feature checks need a fresh pilot");
  open('N', Panel::pilots, "roster");
  press('N');
  command("pilots|new");
  command("pilots|set|gender|0|hair|2|class|4|clothes|2|hairColour1|214|eyeColour|83");
  command("pilots|turn|18");
  input(17);
  expect(m_f.appearance.gender == 0 && m_f.appearance.hair == 2 && m_f.appearance.clothes == 2, "creation preview did not change");
  expect(!m_game.command("pilots|save|Offline").empty(), "duplicate pilot accepted");
  command("pilots|save|B");
  press(VK_ESCAPE);
  expect(m_f.name == "B" && m_f.appearance.item == 3 && m_f.gold == 0, "new pilot did not start in chosen outfit");
  press('N');
  const auto r = extent(m_hwnd);
  const float fit = std::min(r.bottom / 614.f, r.right / 760.f);
  const float scale = fit < 1 ? fit : std::max(1.f, std::min(r.right / 1280.f, r.bottom / 720.f));
  auto creator_click = [&](float x, float y)
  {
    client_click(static_cast<int>(r.right + (x - 519) * scale), static_cast<int>(r.bottom * .5f + (y - 301) * scale));
    debug_frame();
  };
  const float centre = r.right * .5f - .3226f * std::min(float(r.bottom), r.right / 1.2f);
  const auto stage_click = [&](float x, float from_bottom = 38)
  {
    client_click(static_cast<int>(centre + x * scale), static_cast<int>(r.bottom - from_bottom * scale));
    debug_frame();
  };
  const auto new_pilot = [&](std::string_view name)
  {
    client_click(static_cast<int>(r.right - 69 * scale), static_cast<int>(r.bottom * .5f + 193 * scale));
    debug_frame();
    expect(m_game.query("pilots").at(0).at(1) == "new", "New pilot button did not open creation");
    for (char c : name)
    {
      character(c);
      debug_frame();
    }
  };
  const auto portrait = [&](const char* name)
  {
    move_mouse(0, 0);
    debug_frame();
    expect(m_f.portrait && m_f.preview, "face preview lost focus");
    capture(name);
  };
  new_pilot("Nova");
  const auto hair = m_f.appearance.hair;
  creator_click(194, 424);
  expect(m_f.appearance.hair == (hair + 1) % 3, "hair arrow did not update the preview");
  creator_click(213, 310);
  expect(m_f.appearance.eyes > 60 && m_f.appearance.eyes < 80, "eye colour slider did not update the preview");
  capture("creator");
  stage_click(0);
  portrait("human-face");
  creator_click(483, 200);
  expect(m_f.appearance.species == 1, "next species did not select Merb");
  creator_click(251, 421);
  creator_click(405, 421);
  creator_click(153, 310);
  portrait("merb-face");
  creator_click(483, 200);
  expect(m_f.appearance.species == 2, "next species did not select Wallop");
  creator_click(194, 424);
  creator_click(321, 421);
  creator_click(471, 421);
  creator_click(256, 310);
  portrait("wallop-face");
  stage_click(150, 89);
  stage_click(150, 89);
  portrait("wallop-turn");
  creator_click(194, 424);
  expect(!m_f.appearance.hair, "Wallop hairstyle did not wrap to bald");
  portrait("wallop-bald");
  creator_click(194, 424);
  creator_click(466, 104);
  expect(m_f.appearance.gender == 0 && m_f.appearance.species == 2, "switching gender lost the species");
  portrait("wallop-female");
  creator_click(400, 561);
  expect(m_f.name == "B" && !m_f.appearance.species && !m_f.portrait && m_game.query("pilots").size() == 3, "discarded draft persisted");
  stage_click(0);
  expect(m_game.query("pilots").at(0).at(1) == "edit", "Customize did not open the selected pilot");
  creator_click(269, 200);
  creator_click(483, 200);
  expect(m_f.appearance.species == 1 && m_f.appearance.item == 0, "customization did not preview the base outfit");
  stage_click(-75);
  portrait("merb-female");
  stage_click(-150, 89);
  stage_click(-150, 89);
  portrait("merb-turn");
  stage_click(-75);
  stage_click(75);
  expect(!m_f.portrait && m_f.appearance.item == 3, "equipped preview lost the shirt");
  capture("merb-equipped");
  creator_click(194, 483);
  creator_click(241, 485);
  expect(!m_f.appearance.item && m_f.appearance.clothes == 0 && m_f.appearance.cloth1 < 55, "base outfit edit stayed covered");
  const int base_dye = m_f.appearance.cloth1;
  stage_click(75);
  expect(m_f.appearance.item == 3 && m_f.appearance.cloth1 == 128, "base dye changed the worn shirt");
  stage_click(75);
  expect(!m_f.appearance.item && m_f.appearance.cloth1 == base_dye, "swapping previews discarded the base dye");
  creator_click(348, 310);
  const auto eyes = m_f.appearance.eyes;
  expect(eyes > 216, "edited eye colour was not visible");
  creator_click(210, 561);
  expect(m_game.query("pilots").at(0).at(1).empty() && m_f.appearance.eyes == eyes, "Done lost the edited pilot");
  press(VK_ESCAPE);
  command("pilots|archive|B");
  expect(m_game.query("pilots|archived") == Rows{{"B"}}, "pilot removal lost its backup");
  command("pilots|restore|B");
  expect(m_game.query("pilots|archived").empty(), "restored pilot duplicated");
  const auto restored = m_game.query("pilots").at(2);
  expect(restored.at(4) == "5" && restored.at(5) == "1", "restoring a pilot lost the class or species");
  press('N');
  new_pilot("Grit");
  creator_click(318, 200);
  creator_click(269, 200);
  creator_click(194, 424);
  creator_click(194, 483);
  expect(m_f.appearance.species == 2 && m_f.appearance.hair == 1, "previous species did not wrap to Wallop");
  creator_click(251, 421);
  creator_click(405, 421);
  move_mouse(0, 0);
  debug_frame();
  capture("wallop-creator");
  creator_click(210, 561);
  press(VK_ESCAPE);
  const auto ride = [&](int species, const std::string& name)
  {
    const auto look = m_f.appearance;
    expect(look.species == species && m_f.vehicle == "avatar", "wrong pilot entered town");
    takeoff(name + "-");
    tap('E');
    input();
    tap(VK_HOME);
    input(5);
  };
  login(2, "Grit");
  ride(2, "wallop");
  login(1, "B");
  ride(1, "merb");
  expect(m_f.appearance.item == 3 && m_f.appearance.hair == 2, "world lost chosen pilot appearance");
  command("wardrobe|unequip");
  input();
  expect(item(16) == 3 && !m_f.appearance.item && m_f.appearance.clothes == 0 && m_f.appearance.cloth1 == base_dye,
         "unequip did not restore the edited base outfit");
  capture("new-pilot");
  login(0, "Offline");
  const auto funds = m_f.gold;
  command("wardrobe|equip|16");
  input(15);
  expect(m_f.appearance.item == 14 && !item(16), "wear did not refresh the pilot");
  open('I', Panel::inventory, "inventory");
  command("wardrobe|unequip");
  input();
  expect(item(16) == 14 && !m_f.appearance.item, "return to bag failed");
  open('G', Panel::shop, "shop");
  const auto shop = m_game.query("wardrobe|shop|-1");
  std::string seller, cheapest;
  int cost = 0, stock = 0, credit = 0;
  for (const auto& row : shop)
  {
    if (row.at(0) == "vendor")
      seller = row.at(1);
    if (row.at(0) == "stock")
    {
      ++stock;
      if (!cost || std::stoi(row.at(6)) < cost)
      {
        cost = std::stoi(row.at(6));
        cheapest = row.at(1) + "|" + row.at(2);
      }
    }
  }
  expect(stock == 15 && !seller.empty() && cost > funds, "unexpected stock or starter purse");
  const auto buy = "wardrobe|buy|" + seller + "|" + cheapest;
  expect(!m_game.command(buy).empty(), "purchase with insufficient funds succeeded");
  for (const auto& row : shop)
  {
    if (row.at(0) != "item" || row.at(1) == "16" || funds + credit >= cost)
      continue;
    command("wardrobe|sell|" + seller + "|" + row.at(1));
    credit += std::stoi(row.at(7));
  }
  command(buy);
  input();
  expect(m_f.gold == funds + credit - cost && item(17) != 0, "wrong charge or missing purchase");
  open('H', Panel::social, "community");
  command("social|friend|0042");
  command("social|say|to|0042|6.0.2");
  command("social|offer|0042|16|16");
  expect(item(16) == 14, "an unsigned offer moved the shirt");
  login(1, "B");
  const auto inbox = m_game.query("social").at(0);
  expect(inbox.at(1) == "1" && inbox.at(2) == "1" && item(16) == 3, "recipient state is stale");
  open('H', Panel::social, "trade");
  const auto answer = "social|accept|" + m_game.query("social|trades").at(0).at(1);
  command(answer);
  expect(item(16) == 14 && !m_game.command(answer).empty(), "trade was not atomic and single-use");
  command("wardrobe|equip|16");
  input(4);
  expect(m_f.appearance.item == 14 && m_f.gold == 0, "equipped trade or per-pilot purse invalid");
  login(0, "Offline");
  expect(item(16) == 3 && m_f.gold == funds + credit - cost, "other pilot did not reload trade");
  button(VK_RBUTTON, false, 24, 24);
  debug_frame();
  expect(m_ui.current() == Panel::town, "RMB did not open town actions");
  capture("town-actions");
  press(VK_ESCAPE);
  command("town|gesture|wave001");
  input(9);
  tap(VK_SPACE);
  input(3);
  expect(pilot().clip == "wave001" && std::abs(m_f.player.y) < .1f, "wave interrupted by a jump");
  capture("wave");
  input(110);
  key('V', true);
  key('W', true);
  input(20);
  expect(std::abs(m_f.speed - 1.8f) < .02f && pilot().clip == "walk001", "V did not select walking");
  capture("walking");
  key('V', false);
  input(10);
  expect(pilot().clip == "sprint001" && m_f.speed > 8, "walk key release did not resume sprint");
  key('W', false);
  key('S', true);
  input(9);
  expect(pilot().clip == "walkback001", "missing reverse gait");
  key('S', false);
  input();
  const float heading = m_f.heading;
  button(VK_MBUTTON, true, 330, 160);
  move_mouse(360, 170);
  key('D', true);
  input(6);
  expect(m_f.heading > heading + .1f && pilot().clip == "sidestepright001", "mouse turn or strafe failed");
  key('D', false);
  button(VK_MBUTTON, false, 360, 170);
  tap('T');
  key('W', true);
  input(2);
  expect(m_f.speed > 90, "turbo was not engaged");
  key('W', false);
  tap('T');
  input();
  tap(VK_F2);
  input(5);
  tap('F');
  input();
  const auto start = m_f.player, eye = m_f.camera;
  key('W', true);
  input(20);
  key('W', false);
  expect(m_f.freeCamera && dist(start, m_f.player) < .01f && dist(eye, m_f.camera) > 2, "free camera moved the pilot");
  tap('F');
  input();
  open('L', Panel::races, "times");
  const auto* lists =
    std::find_if(m_f.actors.data(), m_f.actors.data() + m_f.actors.size(), [](const auto& a) { return a.model == "console"; });
  expect(lists != m_f.actors.data() + m_f.actors.size(), "missing race console");
  const auto console = lists->position;
  const float bearing = std::atan2(console.x - m_f.player.x, console.z - m_f.player.z);
  while (std::abs(bearing - m_f.heading) > .025f)
  {
    step(std::clamp((bearing - m_f.heading) * 24.f, -1.f, 1.f));
    expect(m_tick < 900, "cannot face the race console");
  }
  for (int i = 0; i < 6; ++i)
    step(-.9f);
  float x = 0, y = 0, depth = 0;
  const View view(m_f, static_cast<float>(r.right), static_cast<float>(r.bottom));
  expect(view.project({console.x, console.y + 2, console.z}, x, y, depth), "lists console off screen");
  expect(x >= 0 && y >= 0 && x < r.right && y < r.bottom, "camera aim no longer reaches the visible race console");
  move_mouse(static_cast<int>(x), static_cast<int>(y));
  debug_frame();
  capture("console");
  button(VK_LBUTTON, false, static_cast<int>(x), static_cast<int>(y));
  debug_frame();
  expect(m_ui.current() == Panel::races, "left click did not use the targeted console");
  press(VK_ESCAPE);
  command("track|console|race_1");
  input(240);
  expect(m_f.mode == "race" && m_f.trackId == 0, "mission console failed to launch time trial");
  tap('X');
  input(165);
  tap(VK_RETURN);
  input(75);
  expect(m_f.mode == "world" && m_f.gold == funds + credit - cost, "console forfeit paid out");
  command("town|sound|Off");
  press(VK_F7);
  debug_frame();
  expect(m_f.editing && m_ui.editor().document() && !m_ui.editor().document()->blank, "stock scene not editable");
  capture("kit-saharr");
  press(VK_F8);
  expect(m_ui.editor().document()->blank && m_ui.editor().document()->objects.size() == 1, "blank map not created");
  press(VK_INSERT);
  press('K');
  press(VK_DELETE);
  expect(m_ui.editor().document()->objects.size() == 2, "kit add/copy/delete failed");
  press('U');
  expect(m_ui.editor().document()->objects.size() == 3, "undo did not restore deleted model");
  press('U');
  press('U');
  expect(m_ui.editor().document()->objects.size() == 1, "undo did not restore blank ground");
  press('G');
  press('C');
  press('B');
  press('P');
  expect(
    m_ui.editor().document()->course.gates.size() == 1 && m_ui.editor().document()->course.pickups.size() == 2,
    "placing gates and pickups through the editor failed"
  );
  for (int i = 0; i < 4; ++i)
    press('U');
  expect(
    m_ui.editor().document()->course.gates.empty() && m_ui.editor().document()->course.pickups.empty(),
    "undo did not remove the authored race elements"
  );
  press(VK_F5);
  debug_frame();
  const auto origin = m_f.player;
  key('W', true);
  input(20);
  key('W', false);
  expect(
    m_f.custom == track::riding && m_f.actors.size() == 1 && dist(origin, m_f.player) > 1 && std::abs(m_f.player.y - origin.y) < .5f,
    "blank map has no walkable ground or contains hub actors"
  );
  tap('G');
  input();
  expect(m_ui.current() == Panel::none && !m_game.command("wardrobe|equip|16").empty(), "shop or equivalent leaked into playtest");
  capture("kit-walk");
  press(VK_F7);
  debug_frame();
  press('O');
  press(VK_F6);
  debug_frame();
  expect(m_ui.editor().document()->course.gates.size() == 6 && fs::exists("kit-01.map"), "authored course not saved");
  capture("kit-course");
  press(VK_F5);
  debug_frame();
  expect(m_f.playtest && !m_f.gates.empty(), "F5 did not start the saved course");
  press(VK_F7);
  debug_frame();
  expect(m_f.editing && !m_ui.editor().testing(), "F7 did not restore the editable document");
  press(VK_ESCAPE);
  input(5);
  expect(
    !m_f.custom && m_f.mode == "world" && fixtures() == 5 && m_f.gold == funds + credit - cost, "map edits escaped to the original scene"
  );
  capture("restored-town");
}

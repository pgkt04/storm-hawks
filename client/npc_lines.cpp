#include "townsfolk.hpp"
#include <iterator>
#include <span>

namespace sky
{
  namespace
  {
    using Line = const char*;

    constexpr Line town[]{
      "Lovely morning. The dust has almost settled.",
      "Tap Q while you ride and that skimmer unfolds into a plane.",
      "I came for a week. That was three years ago.",
      "Blue crystals are worth a detour. Every one pays at the finish.",
      "Mind the bikes. They mind you a lot less.",
      "Picked up a crystal? Press 1, 2 or 3 and hold on tight.",
      "You have sand in your hair. We all do. Welcome.",
      "Press F7 and you can build a race course of your own.",
      "My tea keeps getting sandy. I have started to like it.",
      "Race times are up on the console. Press L if your legs are tired.",
      "Is that your skimmer? It sounds healthy.",
      "Ride through a boost when you see one. They pay a little gold too.",
      "The wind changes after noon. My washing knows it first.",
      "Out for a ride? Hold on and tap Shift. Best feeling there is.",
      "I used to race. Now I give advice, which is safer.",
      "Finish a race once and your ghost will wait there to race you.",
      "Stay a while. The view is free.",
      "The shopkeepers buy as well as sell. Clear out your bag.",
      "My cousin built a course with nine turns. Nobody has forgiven him.",
      "In the air, I and K tip the nose. Easy does it near the rocks.",
      "You look like someone with somewhere to be. Good luck.",
      "Miss a crystal? Give it ten seconds. It comes back.",
      "I cheer for whoever is last. They need it more.",
      "Stuck in a bad spot? F2 brings you back.",
      "Quiet today. That usually means someone is about to crash.",
      "Two laps out at Saharr, one through the cave. Pace yourself.",
      "I can name every engine by ear. Yours is the cheerful one.",
      "A new jacket will not make you faster. It helps, though.",
      "Did you see that last race? I spilled my lunch.",
      "Set a time, then chase your own ghost. It never lets you win.",
      "The sand gets everywhere. Check your boots twice.",
      "Talk to the racers. Some will take you on, one against one.",
      "I sleep under the stars. The roof is on my list.",
      "Rivals too quick for you? Press L and choose gentler ones.",
      "Good to see a new face. Come back and tell me how you did.",
      "Hold V if you fancy a stroll. No one here is in a hurry.",
      "Someone painted my door blue. I have decided I like it.",
      "Save a crystal for the last straight. Trust me on that one.",
      "Safe skies. And safe ground, that is where the bumps are.",
      "Lost? Follow the gates. They always lead back to the start.",
    };

    constexpr Line racers[][10]{
      {
        "There you are. I was getting bored of winning.",
        "I take the inside line. It is mine. I asked it nicely.",
        "Keep a crystal for the last straight. I always do.",
        "You are quick. I am not worried. Not very.",
        "Brakes are a suggestion.",
        "Race my ghost if I am busy. Press L and pick a time to beat.",
        "I hear someone right behind me and I smile. Then I go faster.",
        "Two crystals at once is greedy. It also works.",
        "Saharr or the cave, you choose. I will be in front.",
        "You might be good. Do not tell anyone I said so.",
      },
      {
        "Smooth is fast. Everyone laughs until the second lap.",
        "Watch the gate after the one in front of you. It helps.",
        "I count crystals the way some people count sheep.",
        "You ride tidily. I notice that sort of thing.",
        "Hit the boost while you point straight. Never in a turn.",
        "I walk every course first. The sand tells you things.",
        "My ghost and I are not speaking. It beat me again.",
        "Try a line of your own. Mine is taken.",
        "Tea first, then a race. I am civilised.",
        "You breathe out in the corners, right? Everyone forgets.",
      },
      {
        "Hm. You have good hands. Keep them light.",
        "I was racing before that rock fell over.",
        "The cave is one lap. No time to fix a mistake.",
        "Young ones spend a crystal the moment they get it. I wait.",
        "Listen to the engine. It complains before it quits.",
        "I still enjoy this. Do not let the face fool you.",
        "Finish first, they say. First you have to finish.",
        "Your ghost shows where you were slow. Ask it kindly.",
        "I have lost more races than you have started. Good ones, too.",
        "Come on, then. Show an old pilot something new.",
      },
      {
        "I timed my breakfast. Personal best.",
        "Ten seconds and a crystal is back. Plan the next lap around it.",
        "I write every lap down. You are on page forty.",
        "You lose half a second in the first turn. So do I. Annoying.",
        "Boosts pay five gold each. I checked. Twice.",
        "By my notes, I should beat you. My notes have been wrong.",
        "Press L for every time set out there. I could read it all day.",
        "A crystal is ten gold at the finish, used or not.",
        "Do you ever race just for fun? How do you measure it?",
        "I would like a race with you. For the data.",
      },
      {
        "Ha! You again! Best part of my day.",
        "I hit that wall on purpose. It started it.",
        "Shift on the open sand. Shift, shift, shift. Sing it with me.",
        "If I pass you upside down, please wave.",
        "I built a course with F7. It is mostly jumps. All jumps.",
        "Slow down? I have heard of it.",
        "Loser buys lunch. I am hungry, so lose.",
        "Every crystal is a tiny rocket. How is that not wonderful?",
        "My mechanic cries when I wave at her.",
        "One more race. I always say that. One more.",
      },
      {
        "Oh! Hello. I was miles away. Nice miles.",
        "Some days I press Q and just drift about up there.",
        "Did you see the light in the cave? I nearly stopped to look.",
        "I named my skimmer. It has not told me if it likes it.",
        "We could race. Or sit. Both are good.",
        "From a plane this town looks like spilled buttons.",
        "I came second and saw a very good cloud. Fair trade.",
        "Press F and wander off with the view. I do it all the time.",
        "You ride like you are humming. What is the song?",
        "Boosts feel like falling sideways. In a nice way.",
      },
      {
        "Careful, champion coming through. That is me, by the way.",
        "The crowd loves me. Both of them.",
        "I let people win now and then. Generous, I know.",
        "New scarf. Worth at least one place on the grid.",
        "I never look back. It ruins the hair.",
        "Pose at the finish, not before. I learned that one slowly.",
        "Those blue crystals match my eyes. Leave me a few.",
        "Beat me and I will tell everyone it was close.",
        "The shops here know my size. You should pay them a visit.",
        "Between us? I practise at night. Every night.",
      },
      {
        "Hi! Is it true you race in the cave? In the dark bits?",
        "I came ninth once. There were only eight of us.",
        "Someone told me keys 1, 2 and 3 use crystals. It changed my life!",
        "I am going to beat you one day. Probably a weekend.",
        "I tried a proper racing line and it worked! Then I hit a tent.",
        "Is it normal to be nervous? My knees are nervous.",
        "I race my own ghost every night. Today I was ahead for a bit!",
        "I missed a gate and had to go back. Do not miss gates.",
        "Can we race? I polished everything. Even the wheels.",
        "You came over to talk to me! Best day ever.",
      },
    };

    // Conversations are counted across the whole town. An odd step over an even list, with
    // people and rounds shifting it by even amounts, keeps neighbouring turns apart for everyone.
    Line choose(std::span<const Line> lines, uint32_t person, uint32_t turn)
    {
      const auto count = static_cast<uint32_t>(lines.size());
      return lines[(turn % count * 3 + turn / count * 2 % count + person % count * 2) % count];
    }
    static_assert(std::size(town) % 2 == 0 && std::size(town) % 3 && std::size(racers[0]) % 2 == 0 && std::size(racers[0]) % 3);
  }

  std::string npc_line(uint32_t id, int turn)
  {
    const auto count = static_cast<uint32_t>(turn);
    if (id >= 1 && id <= std::size(racers))
      return choose(racers[id - 1], 0, count);
    return choose(town, id, count);
  }
}

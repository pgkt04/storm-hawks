#pragma once
#include "game.hpp"
#include <set>

namespace sky
{
	// Phrase chat, friends and signed trades between the pilots saved on this
	// computer. bridge/social.py owns every rule; this panel only shows its rows.
	class Social
	{
	public:
		// False once the player dismisses the panel.
		bool draw( Game& game, const Frame& f );

		void reset()
		{
			*this = {};
		}

	private:
		enum class Page
		{
			Chat,
			Friends,
			Trades
		};

		struct Phrase
		{
			std::string path, label;
			bool leaf;
		};

		struct Pilot
		{
			std::string key, name;
			bool isFriend, saved;
		};

		struct Line
		{
			std::string id, speaker, text;
		};

		struct Item
		{
			std::string slot, title, trim, cost;
			unsigned bright, dark;
		};

		struct Trade
		{
			std::string id, key, name, state, stale;
			bool incoming;
			std::vector<Item> give, get; // from the current pilot's side
		};

		struct Draft
		{
			std::string key, name, replaces;
			std::vector<Item> mine, theirs;
			std::set<std::string> give, get;
		};

		bool loaded = false, drafting = false, scroll = true, select = false;
		Page page = Page::Chat;
		std::string error, notice, request, menu, audience = "town", partner;
		std::vector<Phrase> phrases;
		std::vector<Pilot> pilots;
		std::vector<Line> lines;
		std::vector<Trade> trades;
		std::set<std::string> newLines, newTrades;
		Draft draft;

		void open( Game& game );
		void refresh( Game& game );
		void submit( Game& game );
		void compose( Game& game, const std::string& key, const std::string& name, const Trade* basis = nullptr );

		void show( Page target )
		{
			page = target;
			select = true;
		}

		void chat();
		void friends( Game& game );
		void offers( Game& game );
		void terms();
		static Item item( const std::vector<std::string>& row, size_t first );
		static void describe( const Item& entry );
		static void goods( const char* title, const std::vector<Item>& items );
		static void choose( const char* title, const std::vector<Item>& bag, std::set<std::string>& chosen,
		                    float height );
	};
}

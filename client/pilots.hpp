#pragma once
#include "runtime.hpp"
#include <array>
#include <random>
#include <string>
#include <vector>

namespace sky
{
	class Game;

	// Roster and character creation on the menu. The bridge owns the draft, so the
	// 3D pilot previews it; this class only mirrors what it last reported.
	class Pilots
	{
	public:
		// False once dismissed. "Enter world" also dismisses after requesting play.
		bool draw( Game& game, const Frame& frame );
		// Forget panel state. The caller drops the draft with "pilots|cancel".
		void reset();

	private:
		enum Field
		{
			Class,
			Species,
			Gender,
			Hair,
			Clothes,
			Eyes,
			Skin,
			Hair1,
			Hair2,
			Cloth1,
			Cloth2,
			Fields
		};

		struct Pilot
		{
			std::string name, gold;
			int item = 0;
			std::array<int, Fields> look{};
		};

		std::vector<Pilot> pilots;
		std::vector<std::string> archived;
		Pilot draft;
		std::string mode, error;
		int selected = 0, cap = 0, facing = 0;
		bool stale = true, focusName = false;
		char name[ 16 ]{};
		std::mt19937 random{ std::random_device{}() };

		void refresh( Game& game );
		bool send( Game& game, const std::string& request );
		void set( Game& game, Field field, int value );
		void cycle( Game& game, const char* label, Field field, const char* const* names, int count );
		void slider( Game& game, const char* label, Field field );
		void randomize( Game& game, bool everything );
		void turntable( Game& game );
		void roster( Game& game, bool& open );
		void creation( Game& game );
	};
}

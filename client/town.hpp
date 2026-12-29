#pragma once
#include "runtime.hpp"

namespace sky
{
	class Game;
	// The renderer suppresses vendors between the camera and the pilot.
	bool blocksPilot( const Frame&, const Actor& );

	enum class TownSpot : unsigned char;

	class Town
	{
	public:
		void open( float x, float y );
		void reset();
		bool draw( Game&, const Frame& );
		void hint( Game&, const Frame& ) const;
		int use( Game&, const Frame&, float x, float y ) const;
		static int nearestVendor( const Frame& ); // -1 none, 0 Endo, 1 Arix
		int choice = 0;

	private:
		enum class Page
		{
			world,
			gestures,
			options,
			quit
		} page = Page::world;
		float anchorX = 0, anchorY = 0;
		bool opening = false, sound = false;
		TownSpot selected{}, guide{};
		std::string guidePilot, error;
	};
} // namespace sky

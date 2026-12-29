#pragma once
#include "game.hpp"
#include "effects.hpp"
#include "artwork.hpp"
#include "map_studio.hpp"
#include "pilots.hpp"
#include "rivalry.hpp"
#include "social.hpp"
#include "town.hpp"
#include "wardrobe.hpp"
#include <array>
#include <utility>

namespace sky
{
	struct Controls
	{
		std::array<bool, 256> down{}, pressed{};
		bool resized = false, pause = false, help = false, clicked = false, context = false;
		int clickX = 0, clickY = 0;
		bool looking = false;
		int lastX = 0, lastY = 0, dx = 0, dy = 0;

		void input( unsigned k, bool isDown )
		{
			if ( k >= down.size() )
				return;
			if ( isDown && !down[ k ] )
				pressed[ k ] = true;
			down[ k ] = isDown;
		}

		bool take( unsigned key )
		{
			return std::exchange( pressed[ key ], false );
		}

		void clear()
		{
			down = {};
			pressed = {};
			clicked = context = looking = false;
			dx = dy = 0;
		}
	};

	enum class InputResult
	{
		playing,
		screenshot,
		quit
	};
	void route( Game& game, unsigned key );

	// Game panel events are dispatched on the window thread. Scene changes are
	// queued for advance(), never performed with a draw batch still in use.
	class PlayUI
	{
	public:
		enum class Panel
		{
			none,
			pilots,
			inventory,
			shop,
			social,
			town,
			races,
			confirmQuit
		};
		PlayUI( Game& game, Controls& input, bool interactive );
		~PlayUI();
		InputResult advance( HWND__* hwnd, Frame& frame, float seconds );

		Panel current() const
		{
			return panel;
		}

		const MapStudio& editor() const
		{
			return studio;
		}

		void observe( Frame& f )
		{
			rivalry.update( f );
			artwork.update( f );
		}

	private:
		void draw( const Frame& frame );
		void dismiss();
		void select( Panel next );
		void result( std::string error );
		void townAction( int choice, const Frame& frame );
		void hotkeys( const Frame& frame );
		void pointer( HWND__* hwnd, const Frame& frame );
		void fly( Frame& f, float dt );
		void update( Frame& f, float dt );
		void decorate( Frame& f );
		Game& game;
		Controls& keys;
		Pilots pilots;
		Wardrobe wardrobe;
		Social social;
		Town town;
		Rivalry rivalry;
		Effects effects;
		Artwork artwork;
		MapStudio studio;
		Panel panel = Panel::none;
		int pending = 0, launch = -1;
		bool closing = false, quit = false, freeCamera = false, walking = false, mailWaiting = false;
		Vec3 eye{};
		float yaw = 0, pitch = 0, tilt = 0, noticeTime = 0;
		std::string notice, entered;
	};
}

#include "play_ui.hpp"
#include "debug_menu.hpp"
#include "track.hpp"
#include <imgui.h>
#include <algorithm>
#include <cmath>
#include <format>
#include <stdexcept>

namespace sky
{
	void route( Game& game, unsigned key )
	{
		switch ( key )
		{
			case VK_RETURN:
				game.action( "play" );
				break;
			case 'B':
				game.action( "mount" );
				break;
			case 'Q':
				game.action( "plane" );
				break;
			case 'E':
				game.action( "dismount" );
				break;
			case 'R':
				game.action( "race" );
				break;
			case 'C':
				game.action( "cave" );
				break;
			case 'X':
				game.action( "quit_race" );
				break;
			case VK_F2:
			case VK_HOME:
				game.action( "home" );
				break;
			case 'T':
				game.action( "turbo" );
				break;
			case VK_SHIFT:
				game.action( "boost" );
				break;
			case VK_SPACE:
				game.action( "position" );
				break;
		}
	}

	PlayUI::PlayUI( Game& session, Controls& input, bool interactive )
	    : game( session ), keys( input ), rivalry( interactive ), artwork( game.data() ), studio( game.data() )
	{
		DebugMenu::current()->layers = [ this ]( const Frame& f )
		{
			draw( f );
		};
	}

	PlayUI::~PlayUI()
	{
		DebugMenu::current()->layers = {};
	}

	void PlayUI::result( std::string error )
	{
		if ( error.empty() )
			return;
		notice = std::move( error );
		noticeTime = 3.f;
	}

	void PlayUI::dismiss()
	{
		switch ( panel )
		{
			case Panel::pilots:
				result( game.command( "pilots|cancel" ) );
				pilots.reset();
				break;
			case Panel::town:
				town.reset();
				break;
			case Panel::inventory:
			case Panel::shop:
				wardrobe.reset();
				break;
			case Panel::social:
				social.reset();
				entered.clear();
				break;
			case Panel::races:
				rivalry.reset();
				break;
			case Panel::none:
				return;
			case Panel::confirmQuit:
				break;
		}
		panel = Panel::none;
		keys.clear();
	}

	void PlayUI::select( Panel next )
	{
		dismiss();
		panel = next;
		keys.clear();
		noticeTime = 0;
	}

	void PlayUI::townAction( int choice, const Frame& f )
	{
		switch ( choice )
		{
			case 1:
				select( Panel::inventory );
				break;
			case 2:
			case 3:
				select( Panel::shop );
				wardrobe.openShop( choice - 2 );
				break;
			case 4:
				select( Panel::social );
				break;
			case 5:
				select( Panel::races );
				break;
			case 6:
				keys.help = true;
				break;
			case 7:
				result( game.command( "roster" ) );
				break;
			case 8:
				quit = true;
				break;
			default:
				if ( f.mode == "world" && !f.custom )
					result( "Right-click for actions, or move closer to a shopkeeper." );
				break;
		}
	}

	void PlayUI::pointer( HWND hwnd, const Frame& f )
	{
		if ( std::exchange( keys.context, false ) && f.mode == "world" && !f.custom && !keys.pause && !keys.help )
		{
			select( Panel::town );
			town.open( static_cast<float>( keys.clickX ), static_cast<float>( keys.clickY ) );
			return;
		}
		if ( !std::exchange( keys.clicked, false ) )
			return;
		RECT r{};
		GetClientRect( hwnd, &r );
		const float scale = std::min( r.right / 1280.f, r.bottom / 720.f );
		if ( scale <= 0 )
			return;
		auto& io = ImGui::GetIO();
		io.DisplaySize = { static_cast<float>( r.right ), static_cast<float>( r.bottom ) };
		const float x = keys.clickX / scale, y = keys.clickY / scale, w = r.right / scale, h = r.bottom / scale;
		const auto in = [ & ]( float l, float t, float width, float height )
		{
			return x >= l && x < l + width && y >= t && y < t + height;
		};
		if ( keys.help )
			keys.pressed[ VK_ESCAPE ] = true;
		else if ( keys.pause )
		{
			if ( in( w / 2 + 40, h / 2 + 24, 165, 48 ) )
				keys.pressed[ VK_F1 ] = true;
			else
				keys.pressed[ VK_ESCAPE ] = true;
		}
		else if ( f.mode == "menu" )
		{
			if ( in( 56, h - 121, 425, 66 ) )
				keys.pressed[ VK_RETURN ] = true;
			if ( in( 56, h - 253, 425, 118 ) )
				keys.pressed[ 'N' ] = true;
			if ( in( w - 327, h - 109, 149, 58 ) )
				keys.pressed[ VK_F1 ] = true;
			if ( in( w - 178, h - 109, 150, 58 ) )
				keys.pressed[ VK_ESCAPE ] = true;
		}
		else if ( f.mode == "results" && in( w / 2 - 248, h / 2 + 126, 496, 66 ) )
			keys.pressed[ VK_RETURN ] = true;
		else if ( f.mode == "world" && !f.custom )
		{
			const unsigned button = Artwork::button( f, x, y );
			if ( button == VK_RBUTTON )
			{
				select( Panel::town );
				town.open( static_cast<float>( keys.clickX ), static_cast<float>( keys.clickY ) );
			}
			else if ( button )
				keys.pressed[ button ] = true;
			else if ( in( w - 330, 23, 304, 85 ) )
				keys.pressed[ x < w - 178 ? 'R' : 'C' ] = true;
			else if ( in( 26, 23, 296, 85 ) )
				keys.pressed[ 'I' ] = true;
			else if ( in( 26, 119, 296, 39 ) )
				keys.pressed[ x < 123 ? 'H' : x < 224 ? 'L' : VK_F7 ] = true;
			else
				townAction( town.use( game, f, static_cast<float>( keys.clickX ), static_cast<float>( keys.clickY ) ),
				            f );
		}
	}

	void PlayUI::hotkeys( const Frame& f )
	{
		if ( f.mode == "menu" && keys.take( 'N' ) )
		{
			select( Panel::pilots );
			return;
		}
		if ( f.mode == "menu" )
			return;
		if ( f.mode == "race" || f.custom == track::riding )
		{
			for ( int slot = 0; slot < 3; ++slot )
				if ( keys.take( '1' + slot ) )
					result( game.command( "track|crystal|" + std::to_string( slot ) ) );
		}
		if ( f.custom )
		{
			if ( keys.take( 'R' ) && f.custom >= track::riding )
				result( track::retry( game ) );
			keys.take( 'C' );
			keys.take( 'T' );
			return;
		}
		if ( f.mode != "world" )
			return;
		if ( keys.take( 'F' ) )
		{
			freeCamera = !freeCamera;
			eye = f.camera;
			yaw = std::atan2( f.focus.x - eye.x, f.focus.z - eye.z );
			pitch = std::atan2( f.focus.y - eye.y, std::hypot( f.focus.x - eye.x, f.focus.z - eye.z ) );
			keys.clear();
			return;
		}
		if ( freeCamera )
			return;
		const bool onFoot = f.vehicle == "avatar";
		if ( keys.take( VK_F7 ) )
		{
			if ( !onFoot )
			{
				result( "Dismount with E to open the map studio." );
				return;
			}
			try
			{
				studio.open( f );
			}
			catch ( const std::exception& e )
			{
				result( e.what() );
			}
			keys.clear();
		}
		else if ( keys.take( 'N' ) )
		{
			keys.clear();
			result( game.command( "roster" ) );
		}
		else if ( keys.take( 'H' ) || keys.take( VK_RETURN ) )
			select( Panel::social );
		else if ( keys.take( 'L' ) )
			select( Panel::races );
		else if ( onFoot && keys.take( 'I' ) )
			select( Panel::inventory );
		else if ( keys.take( 'G' ) )
		{
			const int vendor = Town::nearestVendor( f );
			if ( vendor < 0 )
				result( "Approach a shopkeeper on foot to trade." );
			else
				townAction( vendor + 2, f );
		}
	}

	void PlayUI::fly( Frame& f, float dt )
	{
		const auto& d = keys.down;
		yaw += ( d[ VK_RIGHT ] - d[ VK_LEFT ] ) * dt * 1.8f + .005f * keys.dx;
		pitch = std::clamp( pitch + ( d[ VK_UP ] - d[ VK_DOWN ] ) * dt * 1.4f - .005f * keys.dy, -1.52f, 1.52f );
		const float step = dt * ( d[ VK_SHIFT ] ? 60.f : 12.f );
		const float forward = step * ( d[ 'W' ] - d[ 'S' ] ), side = step * ( d[ 'D' ] - d[ 'A' ] );
		const auto sy = std::sin( yaw ), cy = std::cos( yaw ), cp = std::cos( pitch ), sp = std::sin( pitch );
		eye.x += sy * cp * forward + cy * side;
		eye.z += cy * cp * forward - sy * side;
		eye.y += sp * forward + step * ( d[ 'E' ] - d[ 'Q' ] );
		f.camera = eye;
		f.focus = { eye.x + sy * cp, eye.y + sp, eye.z + cy * cp };
	}

	void PlayUI::update( Frame& f, float dt )
	{
		const bool editor = studio.active() && !studio.testing();
		if ( editor )
			return;
		const bool input = panel == Panel::none && !freeCamera && !DebugMenu::current()->typing();
		if ( input )
		{
			for ( unsigned k = 0; k < keys.pressed.size(); ++k )
				if ( keys.pressed[ k ] )
					route( game, k );
		}
		const auto& d = keys.down;
		const bool walk = input && d[ 'V' ] && f.vehicle == "avatar" && f.mode == "world";
		if ( walk != walking )
		{
			walking = walk;
			game.action( walk ? "walk" : "run" );
		}
		const bool aiming = input && f.vehicle == "avatar" && f.mode == "world" && keys.looking;
		const float strafe = aiming ? static_cast<float>( d[ 'D' ] - d[ 'A' ] ) : 0;
		const float turn = input ? static_cast<float>( ( ( !aiming && d[ 'D' ] ) || d[ VK_RIGHT ] ) -
		                                               ( ( !aiming && d[ 'A' ] ) || d[ VK_LEFT ] ) )
		                         : 0;
		const float look = aiming ? .005f * keys.dx : 0;
		if ( aiming )
			tilt = std::clamp( tilt + .005f * keys.dy, -.65f, .95f );
		else
			tilt *= std::max( 0.f, 1.f - 8 * dt );
		const float forward =
		    input ? static_cast<float>( ( d[ 'W' ] || d[ VK_UP ] ) - ( d[ 'S' ] || d[ VK_DOWN ] ) ) : 0;
		const float lift = input ? static_cast<float>( d[ 'I' ] - d[ 'K' ] ) : 0;
		bool jump = input && keys.pressed[ VK_SPACE ];
		float remaining = dt;
		while ( remaining > 0 )
		{
			const float slice = std::min( remaining, 1.f / 50.f );
			f = game.update( slice, turn, forward, lift, jump, strafe, look * slice / dt, tilt );
			jump = false;
			remaining -= slice;
		}
		if ( studio.testing() && f.custom == track::parked )
		{
			studio.stopTest();
			keys.clear();
		}
		if ( freeCamera )
			fly( f, dt );
		if ( !f.custom )
			observe( f );
		else
			artwork.update( f );
		if ( f.mode == "world" && !f.custom && entered != f.name )
		{
			noticeTime = 0;
			entered = f.name;
			mailWaiting = false;
			const auto mail = game.query( "social" );
			if ( !mail.empty() && mail.front().size() >= 4 )
			{
				const auto& row = mail.front();
				mailWaiting = row[ 1 ] != "0" || row[ 2 ] != "0" || row[ 3 ] != "0";
				if ( mailWaiting )
					result( std::format( "H  /  {} unread messages, {} offers, {} replies", row[ 1 ], row[ 2 ],
					                     row[ 3 ] ) );
			}
		}
		else if ( f.mode == "menu" )
		{
			entered.clear();
			noticeTime = 0;
		}
	}

	void PlayUI::decorate( Frame& f )
	{
		f.paused = keys.pause;
		f.help = keys.help;
		f.preview = panel == Panel::pilots;
		f.panel = panel != Panel::none;
		f.freeCamera = freeCamera;
		f.editing = studio.active() && !studio.testing();
		f.playtest = studio.testing();
		f.mailWaiting = mailWaiting;
		if ( f.editing )
			studio.update( f );
		if ( panel == Panel::inventory && f.vehicle == "avatar" )
		{
			const float x = std::sin( f.heading ), z = std::cos( f.heading );
			const float shift = 1.55f;
			f.focus = { f.player.x - shift * z, f.player.y + 1.02f, f.player.z + shift * x };
			f.camera = { f.focus.x + 3.1f * x, f.player.y + 1.3f, f.focus.z + 3.1f * z };
			std::erase_if( f.actors, []( const Actor& actor ) { return !actor.pilot; } );
		}
		if ( noticeTime > 0 && !f.editing && !f.panel )
			f.notice = notice;
		auto& debug = *DebugMenu::current();
		const bool modal = ( f.panel || f.editing ) && !f.paused && !f.help;
		if ( modal != debug.modal )
		{
			auto& io = ImGui::GetIO();
			io.ClearEventsQueue();
			io.ClearInputKeys();
			io.ClearInputMouse();
			debug.modal = modal;
		}
	}

	InputResult PlayUI::advance( HWND hwnd, Frame& f, float dt )
	{
		auto& debug = *DebugMenu::current();
		const bool screenshot = keys.take( VK_F12 );
		noticeTime -= dt;
		if ( closing )
		{
			dismiss();
			closing = false;
			if ( pending )
				townAction( std::exchange( pending, 0 ), f );
			if ( launch >= 0 )
				result( game.command( "track|start|" + std::to_string( std::exchange( launch, -1 ) ) ) );
		}
		if ( keys.take( VK_F3 ) && !studio.active() && panel == Panel::none )
			debug.toggle();
		if ( !debug.visible() && panel == Panel::none && !studio.active() && !freeCamera )
			pointer( hwnd, f );
		if ( keys.take( VK_ESCAPE ) )
		{
			if ( debug.visible() )
				debug.toggle();
			else if ( keys.help )
				keys.help = false;
			else if ( keys.pause )
				keys.pause = false;
			else if ( studio.active() )
				studio.escape();
			else if ( panel != Panel::none )
				dismiss();
			else if ( freeCamera )
				freeCamera = false;
			else if ( f.mode == "menu" )
				select( Panel::confirmQuit );
			else
				keys.pause = true;
			keys.clear();
		}
		if ( panel == Panel::confirmQuit && keys.take( VK_RETURN ) )
			return InputResult::quit;
		if ( panel == Panel::none && !studio.active() && keys.take( VK_F1 ) )
			keys.help = !keys.help;
		if ( debug.typing() )
			keys.clear();
		if ( !keys.pause && !keys.help && !debug.frozen() )
		{
			if ( studio.active() && keys.take( VK_F7 ) )
			{
				if ( studio.testing() )
					studio.stopTest();
				else
					studio.escape();
				keys.clear();
			}
			else if ( panel == Panel::none && ( !studio.active() || studio.testing() ) )
			{
				if ( !debug.visible() )
					hotkeys( f );
			}
			studio.apply( game );
			update( f, dt );
		}
		keys.pressed = {};
		keys.clicked = keys.context = false;
		keys.dx = keys.dy = 0;
		decorate( f );
		if ( quit )
			return InputResult::quit;
		return screenshot ? InputResult::screenshot : InputResult::playing;
	}

	void PlayUI::draw( const Frame& f )
	{
		auto& debug = *DebugMenu::current();
		if ( f.paused || f.help )
			return;
		if ( ImGui::IsMouseReleased( ImGuiMouseButton_Left ) && ( f.panel || f.editing || f.mode == "menu" ) )
			game.click();
		if ( studio.active() )
			studio.draw( f );
		if ( f.editing || debug.hideHud() )
			return;
		if ( !f.panel && !freeCamera )
		{
			if ( effects.active( f ) )
				effects.draw( f );
			artwork.draw( f );
		}
		if ( debug.visible() || studio.active() || freeCamera )
			return;
		bool keep = true;
		switch ( panel )
		{
			case Panel::pilots:
				keep = pilots.draw( game, f );
				break;
			case Panel::inventory:
			case Panel::shop:
				keep = wardrobe.draw( game, f );
				break;
			case Panel::social:
				keep = social.draw( game, f );
				break;
			case Panel::races:
				keep = rivalry.draw( game, f );
				if ( !keep )
					launch = rivalry.choice;
				break;
			case Panel::town:
				keep = town.draw( game, f );
				if ( !keep )
					pending = town.choice;
				break;
			case Panel::confirmQuit:
			{
				const auto size = ImGui::GetIO().DisplaySize;
				ImGui::SetNextWindowPos( { size.x * .5f, size.y * .5f }, ImGuiCond_Always, { .5f, .5f } );
				if ( ImGui::Begin( "Leave Sky Race?", nullptr,
				                   ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoCollapse ) )
				{
					ImGui::TextUnformatted( "Exit to the desktop?" );
					if ( ImGui::Button( "Quit   [Enter]", { 140, 32 } ) )
						quit = true;
					ImGui::SameLine();
					if ( ImGui::Button( "Stay   [Esc]", { 140, 32 } ) )
						keep = false;
				}
				ImGui::End();
				break;
			}
			case Panel::none:
				if ( f.mode == "world" && !f.custom )
					town.hint( game, f );
				break;
		}
		closing = !keep;
	}
}

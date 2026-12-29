#include "artwork.hpp"
#include "route.hpp"
#include <windows.h>
#include <imgui.h>
#include <imgui_internal.h>
#include <backends/imgui_impl_dx11.h>
#include <algorithm>
#include <cmath>
#include <complex>
#include <cstring>
#include <fstream>
#include <stdexcept>
#include <string_view>

namespace sky
{
	namespace
	{
		// Same order as SPRITES in assets/artwork.py.
		enum Art : size_t
		{
			maps,
			dot,
			rivalDot,
			holder,
			connector,
			clothes,
			menuButton,
			bagButton,
			chatButton,
			actionButton,
			helpButton,
			backdrop,
			window,
			progress,
			banner,
			abc,
			bell,
			bigworld,
			bitcasters,
			nerdcorps,
			telefilm,
			keyArt,
			artCount
		};

		constexpr std::string_view names[] = { "map",
		                                       "dot",
		                                       "dot2",
		                                       "cc_holder",
		                                       "cc_connector",
		                                       "object",
		                                       "leftgui_main",
		                                       "leftgui_inventory",
		                                       "leftgui_chat",
		                                       "leftgui_actions",
		                                       "leftgui_help",
		                                       "loading",
		                                       "window",
		                                       "progress",
		                                       "banner",
		                                       "logos_abc",
		                                       "logos_bell",
		                                       "logos_bigworld",
		                                       "logos_bitcasters",
		                                       "logos_nerdcorps",
		                                       "logos_telefilm",
		                                       "splash" };
		static_assert( std::size( names ) == artCount );

		constexpr ImU32 navy = IM_COL32( 5, 21, 33, 238 ), gold = IM_COL32( 255, 203, 77, 255 );
		constexpr ImU32 aqua = IM_COL32( 85, 227, 209, 255 ), ivory = IM_COL32( 255, 250, 229, 255 );
		constexpr ImU32 crystalBlue = IM_COL32( 98, 175, 255, 255 ), white = IM_COL32_WHITE;

		// Seconds on the simulation clock. The original countdown starts 2.2 s after a
		// course has loaded, so the screen is gone well before "Ready".
		constexpr float fillTime = .35f, coverHold = .45f, coverTime = .8f;
		constexpr float titleHold = 1.5f, titleTime = 2.f;

		ImU32 fade( ImU32 color, float alpha )
		{
			const float a = static_cast<float>( color >> IM_COL32_A_SHIFT ) * alpha;
			return ( color & ~IM_COL32_A_MASK ) | static_cast<ImU32>( a + .5f ) << IM_COL32_A_SHIFT;
		}

		// PlayerStatus averages three landmark transforms.
		using Point = std::complex<float>;

		struct Landmark
		{
			Point world, pixel;
		};

		struct Chart
		{
			Point scale, origin;

			explicit Chart( const std::array<Landmark, 3>& marks )
			{
				for ( size_t i = 0; i < marks.size(); ++i )
				{
					const auto& [ a, p ] = marks[ i ];
					const auto& [ b, q ] = marks[ ( i + 1 ) % marks.size() ];
					const Point k = ( p - q ) / ( a - b );
					scale += k / 3.f;
					origin += ( p - k * a ) / 3.f;
				}
			}

			Point operator()( Vec3 v ) const
			{
				return scale * Point( v.x, v.z ) + origin;
			}
		};

		// Landmark pixels count down the map, as authored.
		constexpr Landmark at( float x, float z, float px, float py )
		{
			return { { x, z }, { px, -py } };
		}

		enum Region
		{
			saharr,
			cave,
			town
		};

		const Chart& chart( int region )
		{
			static const Chart charts[] = {
			    // The authored landmarks of this map miss its painted road by up to 40 m,
			    // so these are road corners. The other two are PlayerStatus.py's own.
			    Chart{
			        { { at( -278, 447, 37.5f, 51.5f ), at( 185, 97, 124.5f, 117.2f ), at( -149, 31, 61.8f, 130 ) } } },
			    Chart{ { { at( -417.15f, 198.83f, 36, 71 ), at( 662.51f, 698.67f, 123, 32 ),
			               at( 669.43f, -633.7f, 123, 138 ) } } },
			    Chart{ { { at( -200.74f, 383.71f, 65, 50 ), at( -131.76f, 382.46f, 117, 52 ),
			               at( -170.4f, 303.24f, 88, 110 ) } } } };
			return charts[ region ];
		}

		// The disc on each 173 pixel square, and the painted part inside its rim.
		constexpr float discRadius = 86.5f, paintedRadius = 69;
		constexpr Point discCenter{ discRadius, -discRadius };

		bool inTown( const Frame& f )
		{
			return f.mode == "world" && !f.custom;
		}

		struct Button
		{
			Art art;
			unsigned key;
			const char *label, *tip;
		};

		// leftgui.py, with its tooltips.
		constexpr Button townButtons[] = { { menuButton, VK_ESCAPE, "ESC", "Main menu." },
		                                   { bagButton, 'I', "I", "Check your inventory." },
		                                   { chatButton, 'H', "H", "Say something." },
		                                   { actionButton, VK_RBUTTON, "RMB", "Actions." },
		                                   { helpButton, VK_F1, "F1", "Help." } };
		constexpr float buttonLeft = 26, buttonTop = 172, buttonWidth = 46, buttonHeight = 50, buttonStep = 53;

		bool available( const Button& b, const Frame& f )
		{
			return b.art != bagButton || f.vehicle == "avatar";
		}

		const Button* buttonAt( float x, float y )
		{
			if ( x < buttonLeft || x >= buttonLeft + buttonWidth || y < buttonTop )
				return nullptr;
			const auto row = static_cast<size_t>( ( y - buttonTop ) / buttonStep );
			return row < std::size( townButtons ) &&
			               y < buttonTop + static_cast<float>( row ) * buttonStep + buttonHeight
			           ? &townButtons[ row ]
			           : nullptr;
		}
	}

	const Artwork* Artwork::live = nullptr;

	// Draws in a scaled coordinate system of its own.
	struct Artwork::Canvas
	{
		const Artwork& art;
		ImDrawList& list;
		float scale;
		ImVec2 origin{};

		ImVec2 point( float x, float y ) const
		{
			return { origin.x + x * scale, origin.y + y * scale };
		}

		// Size of the visible part of one tile.
		ImVec2 size( size_t id ) const
		{
			const auto& s = art.sprites[ id ];
			return { static_cast<float>( s.w / s.columns - 2 ), static_cast<float>( s.h / s.rows - 2 ) };
		}

		ImVec2 texel( size_t id, int tile, float u, float v ) const
		{
			const auto& s = art.sprites[ id ];
			const int w = s.w / s.columns, h = s.h / s.rows;
			const ImVec2 extent = size( id );
			return { ( static_cast<float>( s.x + tile % s.columns * w + 1 ) + u * extent.x ) /
			             static_cast<float>( art.atlas->Width ),
			         ( static_cast<float>( s.y + tile / s.columns * h + 1 ) + v * extent.y ) /
			             static_cast<float>( art.atlas->Height ) };
		}

		void image( size_t id, int tile, float x, float y, float zoom = 1, ImU32 tint = white )
		{
			const ImVec2 extent = size( id );
			list.AddImage( art.atlas->GetTexRef(), point( x, y ), point( x + extent.x * zoom, y + extent.y * zoom ),
			               texel( id, tile, 0, 0 ), texel( id, tile, 1, 1 ), tint );
		}

		void centered( size_t id, float x, float y, float zoom )
		{
			const ImVec2 extent = size( id );
			image( id, 0, x - extent.x * zoom / 2, y - extent.y * zoom / 2, zoom );
		}

		void circle( float x, float y, float r, ImU32 color )
		{
			list.AddCircleFilled( point( x, y ), r * scale, color );
		}

		void ring( float x, float y, float r, ImU32 color, float width )
		{
			list.AddCircle( point( x, y ), r * scale, color, 0, width * scale );
		}

		void text( float x, float y, float height, ImU32 color, const char* value )
		{
			list.AddText( ImGui::GetFont(), height * scale, point( x, y ), color, value );
		}

		ImVec2 measure( float height, const char* value ) const
		{
			return ImGui::GetFont()->CalcTextSizeA( height, FLT_MAX, 0, value );
		}
	};

	Artwork::Artwork( const Path& data ) : atlas( std::make_unique<ImTextureData>() )
	{
		static_assert( spriteCount == artCount );

		struct Header
		{
			char magic[ 8 ];
			uint32_t width, height, count;
		};

		struct Record
		{
			char name[ 20 ];
			Sprite sprite;
		};

		static_assert( sizeof( Header ) == 20 && sizeof( Record ) == 32 );
		const auto path = data / "artwork.bin";
		std::ifstream file( path, std::ios::binary );
		const auto read = [ & ]( void* to, size_t bytes )
		{
			if ( !file.read( static_cast<char*>( to ), static_cast<std::streamsize>( bytes ) ) )
				throw std::runtime_error( "Missing or short artwork.bin; prepare the private data cache" );
		};
		Header header;
		read( &header, sizeof( header ) );
		if ( std::memcmp( header.magic, "SKYART01", 8 ) || header.count != artCount || !header.width ||
		     !header.height || header.width > 4096 || header.height > 4096 )
			throw std::runtime_error( "Unknown interface art format" );
		for ( size_t i = 0; i < artCount; ++i )
		{
			Record r;
			read( &r, sizeof( r ) );
			const auto& s = r.sprite;
			if ( std::string_view( r.name, strnlen( r.name, sizeof( r.name ) ) ) != names[ i ] || !s.columns ||
			     !s.rows || s.w / s.columns < 3 || s.h / s.rows < 3 ||
			     static_cast<uint32_t>( s.x + s.w ) > header.width ||
			     static_cast<uint32_t>( s.y + s.h ) > header.height )
				throw std::runtime_error( "Invalid interface sprite" );
			sprites[ i ] = s;
		}
		atlas->Create( ImTextureFormat_RGBA32, static_cast<int>( header.width ), static_cast<int>( header.height ) );
		atlas->UseColors = true;
		read( atlas->Pixels, static_cast<size_t>( atlas->GetSizeInBytes() ) );
		ImGui::RegisterUserTexture( atlas.get() );
		live = this;
	}

	Artwork::~Artwork()
	{
		live = nullptr;
		ImGui::UnregisterUserTexture( atlas.get() );
		// The backend walks last frame's list again when it shuts down.
		ImGui::GetPlatformIO().Textures.find_erase( atlas.get() );
		if ( atlas->BackendUserData )
		{
			atlas->WantDestroyNextFrame = true;
			atlas->UnusedFrames = 1;
			atlas->SetStatus( ImTextureStatus_WantDestroy );
			ImGui_ImplDX11_UpdateTexture( atlas.get() );
		}
	}

	void Artwork::update( const Frame& f )
	{
		if ( mode.empty() && f.mode == "menu" )
			titleStart = f.seconds;
		if ( mode != f.mode )
		{
			if ( f.mode != "menu" )
				titleStart = -1;
			// Entering town and starting a stock race each load a space. Authored
			// courses run in the space that is already there.
			const bool loads = f.mode == "world" ? !mode.empty() : f.mode == "race" && mode == "world";
			coverStart = loads && !f.custom && !custom ? f.seconds : -1;
			mode = f.mode;
		}
		custom = f.custom;
		if ( inTown( f ) )
		{
			// The town map covers 90 m around the tents. Riding further out needs
			// the course map; the gap keeps the border from flickering.
			const float range = std::abs( chart( town )( f.player ) - discCenter );
			nearTown = range < ( nearTown ? paintedRadius : paintedRadius * .88f );
		}
	}

	void Artwork::map( Canvas& c, const Frame& f ) const
	{
		const bool racing = f.mode == "race";
		const int region = f.space == "cave_track" ? cave : racing || !nearTown ? saharr : town;
		const float width = ImGui::GetIO().DisplaySize.x / c.scale, height = ImGui::GetIO().DisplaySize.y / c.scale;
		// In a race the disc takes the place of the radar; in town it sits above the control strip.
		const float radius = racing ? 98.f : 94.5f, zoom = radius / discRadius;
		const float cx = width - ( racing ? 124.f : 120.5f ), cy = height - ( racing ? 126.f : 193.f );
		c.image( maps, region, cx - radius, cy - radius, zoom );

		// Positions beyond the paint stay on the rim, as in the original.
		const auto locate = [ & ]( Vec3 p )
		{
			Point d = chart( region )( p ) - discCenter;
			const float range = std::abs( d ), rim = discRadius * .9f;
			if ( range > rim )
				d *= rim / range;
			return ImVec2{ cx + d.real() * zoom, cy - d.imag() * zoom };
		};
		const auto marker = [ & ]( Vec3 p, float size, ImU32 color )
		{
			const auto m = locate( p );
			c.circle( m.x, m.y, size + 1.5f, navy );
			c.circle( m.x, m.y, size, color );
		};
		const auto me = locate( f.player );
		if ( racing )
		{
			const bool guided = f.target >= 0 && static_cast<size_t>( f.target ) < f.gates.size();
			if ( guided )
			{
				const auto goal = locate( guidance( f ) );
				c.list.AddLine( c.point( me.x, me.y ), c.point( goal.x, goal.y ), navy, 4.5f * c.scale );
				c.list.AddLine( c.point( me.x, me.y ), c.point( goal.x, goal.y ), gold, 2.5f * c.scale );
			}
			for ( size_t i = 0; i < f.gates.size(); ++i )
			{
				const bool next = guided && i == static_cast<size_t>( f.target );
				marker( f.gates[ i ], next ? 5.f : 4.f, next ? gold : aqua );
				const auto m = locate( f.gates[ i ] );
				if ( next )
					c.ring( m.x, m.y, 10 + 1.5f * std::sin( f.seconds * 5 ), gold, 2 );
			}
		}
		for ( const auto& actor : f.actors )
		{
			if ( actor.pilot || actor.ghost )
				continue;
			if ( racing )
			{
				if ( actor.model == "crystal_holder" )
					continue;
				if ( actor.model.starts_with( "crystal" ) )
					marker( actor.position, 2.5f, crystalBlue );
				else if ( actor.model.starts_with( "boost" ) )
					marker( actor.position, 2.5f, gold );
			}
			else if ( region == town && ( actor.model.starts_with( "vendor" ) || actor.model == "console" ) )
				marker( actor.position, 3, actor.model == "console" ? aqua : gold );
		}
		for ( const auto& actor : f.actors )
		{
			if ( !actor.ghost )
				continue;
			const auto m = locate( actor.position );
			c.centered( rivalDot, m.x, m.y, 1.25f );
		}
		// The original dot does not show a direction, so a pointer goes with it.
		const float s = std::sin( f.heading ), k = std::cos( f.heading );
		const auto nose = [ & ]( float across, float ahead )
		{
			return c.point( me.x + across * k + ahead * s, me.y + across * s - ahead * k );
		};
		c.list.AddTriangleFilled( nose( -7, 6 ), nose( 0, 21 ), nose( 7, 6 ), navy );
		c.list.AddTriangleFilled( nose( -4.5f, 7.5f ), nose( 0, 17.5f ), nose( 4.5f, 7.5f ), ivory );
		c.centered( dot, me.x, me.y, 1.25f );
	}

	void Artwork::holders( Canvas& c, const Frame& f ) const
	{
		// RaceStatus.py's row: 77 pixels apart, each joined to the next by a clip.
		constexpr float zoom = .86f, step = 77 * zoom;
		const float left = ImGui::GetIO().DisplaySize.x / c.scale - 219;
		const float top = ImGui::GetIO().DisplaySize.y / c.scale - 312;
		for ( int i = 0; i < 2; ++i )
			c.image( connector, 0, left + static_cast<float>( i ) * step + 49 * zoom, top + 33 * zoom, zoom );
		for ( int i = 0; i < 3; ++i )
		{
			const float x = left + static_cast<float>( i ) * step;
			c.image( holder, f.held & 1 << i ? 0 : 2, x, top, zoom );
			const char digit[] = { static_cast<char>( '1' + i ), 0 };
			const auto extent = c.measure( 15, digit );
			const ImVec2 tile = c.size( holder );
			c.text( x + .4335f * tile.x * zoom - extent.x / 2, top + .158f * tile.y * zoom - extent.y / 2, 15, navy,
			        digit );
		}
	}

	void Artwork::buttons( Canvas& c, const Frame& f ) const
	{
		const auto mouse = ImGui::GetMousePos();
		const Button* hovered = buttonAt( mouse.x / c.scale, mouse.y / c.scale );
		float y = buttonTop;
		for ( const auto& b : townButtons )
		{
			const bool on = available( b, f );
			c.image( b.art, on && hovered == &b ? 1 : 0, buttonLeft, y, 1, on ? white : fade( white, .4f ) );
			const char* text = hovered == &b ? b.tip : b.label;
			const auto extent = c.measure( 14, text );
			const float x = buttonLeft + buttonWidth + 5, middle = y + buttonHeight / 2;
			c.list.AddRectFilled( c.point( x, middle - 11 ), c.point( x + extent.x + 12, middle + 11 ), navy,
			                      5 * c.scale );
			c.text( x + 6, middle - extent.y / 2, 14, on ? hovered == &b ? gold : ivory : fade( ivory, .5f ), text );
			y += buttonStep;
		}
	}

	void Artwork::loading( Canvas& c, float age ) const
	{
		const auto screen = ImGui::GetIO().DisplaySize;
		const float alpha = 1 - std::clamp( ( age - coverHold ) / ( coverTime - coverHold ), 0.f, 1.f );
		const ImU32 tint = fade( white, alpha );
		// Fill the window and keep the proportions of the art.
		const auto extent = c.size( backdrop );
		const float cover = std::max( screen.x / extent.x, screen.y / extent.y );
		const float u = screen.x / ( extent.x * cover ) / 2, v = screen.y / ( extent.y * cover ) / 2;
		c.list.AddImage( atlas->GetTexRef(), {}, screen, c.texel( backdrop, 0, .5f - u, .5f - v ),
		                 c.texel( backdrop, 0, .5f + u, .5f + v ), tint );

		// Loading.py and branding.py lay out an 800 x 600 screen: a child sits at
		// its align fraction of the room left over in the parent.
		const auto place = [ & ]( size_t id, ImVec2 corner, ImVec2 room, float x, float y )
		{
			const auto s = c.size( id );
			return ImVec2{ corner.x + ( room.x - s.x ) * x, corner.y + ( room.y - s.y ) * y };
		};
		c.origin = { ( screen.x - 800 * c.scale ) / 2, ( screen.y - 600 * c.scale ) / 2 };
		const auto frame = place( window, {}, { 800, 600 }, .5f, .5f );
		c.image( window, 0, frame.x, frame.y, 1, tint );
		const auto bar = place( progress, frame, c.size( window ), .449f, .676f );
		c.image( progress, 0, bar.x, bar.y, 1, tint );
		// Gauge.py clips the filled tile along a line slanted by a tenth.
		const float value = std::min( 1.f, age / fillTime ), size = c.size( progress ).x, height = c.size( progress ).y;
		const float slant = .1f * height / size;
		const float upper = std::clamp( value * ( 1 + slant ), 0.f, 1.f );
		const float lower = std::clamp( value * ( 1 + slant ) - slant, 0.f, 1.f );
		c.list.AddImageQuad( atlas->GetTexRef(), c.point( bar.x, bar.y ), c.point( bar.x + upper * size, bar.y ),
		                     c.point( bar.x + lower * size, bar.y + height ), c.point( bar.x, bar.y + height ),
		                     c.texel( progress, 1, 0, 0 ), c.texel( progress, 1, upper, 0 ),
		                     c.texel( progress, 1, lower, 1 ), c.texel( progress, 1, 0, 1 ), tint );

		c.origin.y = screen.y - 600 * c.scale;
		const auto strip = place( banner, {}, { 800, 600 }, .492f, 1 );
		c.image( banner, 0, strip.x, strip.y, 1, tint );

		struct Logo
		{
			Art art;
			float x, y;
		};

		constexpr Logo logos[] = { { abc, .288f, .661f },       { bell, .652f, .711f },
		                           { bigworld, .47f, .667f },   { bitcasters, .073f, .558f },
		                           { nerdcorps, .936f, .923f }, { telefilm, .795f, .635f } };
		for ( const auto& logo : logos )
		{
			const auto p = place( logo.art, strip, c.size( banner ), logo.x, logo.y );
			c.image( logo.art, 0, p.x, p.y, 1, tint );
		}
	}

	void Artwork::title( Canvas& c, float age ) const
	{
		const auto screen = ImGui::GetIO().DisplaySize;
		const float alpha = 1 - std::clamp( ( age - titleHold ) / ( titleTime - titleHold ), 0.f, 1.f );
		c.list.AddRectFilled( {}, screen, fade( IM_COL32( 5, 21, 33, 255 ), alpha ) );
		const auto extent = c.size( keyArt );
		c.origin = { ( screen.x - extent.x * c.scale ) / 2, ( screen.y - extent.y * c.scale ) / 2 };
		c.image( keyArt, 0, 0, 0, 1, fade( white, alpha ) );
	}

	void Artwork::draw( const Frame& f ) const
	{
		const auto screen = ImGui::GetIO().DisplaySize;
		if ( screen.x <= 0 || screen.y <= 0 )
			return;
		Canvas hud{ *this, *ImGui::GetBackgroundDrawList(), std::min( screen.x / 1280, screen.y / 720 ) };
		if ( inTown( f ) )
		{
			map( hud, f );
			buttons( hud, f );
		}
		else if ( f.mode == "race" )
		{
			// Authored courses keep the radar: they need not follow the painted roads.
			if ( !f.custom )
				map( hud, f );
			holders( hud, f );
		}
		// Above every other layer, including whatever is drawn after this call.
		Canvas cover{ *this, *ImGui::GetForegroundDrawList(), std::min( screen.x / 800, screen.y / 600 ) };
		const float loadAge = f.seconds - coverStart, titleAge = f.seconds - titleStart;
		if ( coverStart >= 0 && loadAge >= 0 && loadAge < coverTime )
			loading( cover, loadAge );
		else if ( titleStart >= 0 && titleAge >= 0 && titleAge < titleTime )
			title( cover, titleAge );
	}

	unsigned Artwork::button( const Frame& f, float x, float y )
	{
		if ( !inTown( f ) )
			return 0;
		const Button* b = buttonAt( x, y );
		return b && available( *b, f ) ? b->key : 0;
	}

	bool Artwork::garment( ImDrawList* list, float x, float y, float size, int style, uint32_t bright, uint32_t dark )
	{
		if ( !live )
			return false;
		Canvas c{ *live, *list, 1 };
		const auto extent = c.size( clothes );
		const float zoom = size / std::max( extent.x, extent.y );
		const float left = x + ( size - extent.x * zoom ) / 2, top = y + ( size - extent.y * zoom ) / 2;
		// Inventorybutton.setItem: outline, second dye, first dye, from tile 13 on.
		const int tile = 13 + std::clamp( style, 0, 2 ) * 4;
		c.image( clothes, tile, left, top, zoom );
		c.image( clothes, tile + 1, left, top, zoom, dark );
		c.image( clothes, tile + 2, left, top, zoom, bright );
		return true;
	}
}

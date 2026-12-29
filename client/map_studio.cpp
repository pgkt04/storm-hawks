#include "map_studio.hpp"
#include "map_view.hpp"
#include "game.hpp"
#include "route.hpp"
#include "track.hpp"
#include <imgui.h>
#include <array>
#include <cctype>
#include <chrono>
#include <cstdio>
#include <iterator>
#include <numbers>
#include <stdexcept>
#include <utility>
#include <vector>

namespace sky
{
	using namespace view;

	namespace
	{
		using Clock = std::chrono::steady_clock;
		constexpr float pi = std::numbers::pi_v<float>;
		constexpr ImVec4 gold{ 1.f, .81f, .34f, 1.f }, aqua{ .34f, .91f, .83f, 1.f }, muted{ .62f, .74f, .80f, 1.f },
		    coral{ 1.f, .52f, .42f, 1.f };
		constexpr ImVec4 active{ .09f, .37f, .42f, 1.f };
		constexpr ImU32 axisInk[] = { IM_COL32( 255, 98, 84, 255 ), IM_COL32( 120, 226, 110, 255 ),
		                              IM_COL32( 92, 156, 255, 255 ) };
		constexpr ImU32 goldInk = IM_COL32( 255, 207, 87, 255 ), aquaInk = IM_COL32( 87, 232, 212, 255 ),
		                paleInk = IM_COL32( 225, 240, 245, 220 );
		constexpr size_t undoLimit = 32;
		constexpr const char* spaces[] = { "saharr_test_2", "cave_track" };
		constexpr const char* spaceNames[] = { "Saharr", "Cave" };

		struct ItemKind
		{
			const char* label;
			const char* model;
			float lift;
		};

		// Order of MapPickupKind. Lift puts the shipped model naturally above a clicked surface.
		constexpr ItemKind items[] = { { "Crystal", "crystal", 1.f },
		                               { "Air crystal", "crystal_air", 5.f },
		                               { "Boost", "boost", 0.f },
		                               { "Air boost", "boost_air", 3.f },
		                               { "Wide boost", "boost_2", 0.f } };
		constexpr float gateLift = 3.f;

		// The town recovers a pilot outside these limits, so nothing on a course may be there.
		void keepInWorld( Vec3& p )
		{
			p.x = std::clamp( p.x, -980.f, 980.f );
			p.y = std::clamp( p.y, -85.f, 275.f );
			p.z = std::clamp( p.z, -980.f, 980.f );
		}

		ImVec2 px( Pixel p )
		{
			return { p.x, p.y };
		}

		bool primary( const char* label, bool on = true, ImVec2 size = { 0, 0 } )
		{
			if ( on )
				ImGui::PushStyleColor( ImGuiCol_Button, active );
			const bool hit = ImGui::Button( label, size );
			if ( on )
				ImGui::PopStyleColor();
			return hit;
		}

		void tip( const char* text )
		{
			ImGui::SetItemTooltip( "%s", text );
		}

		// Extends the shared theme to the tabs, lists and popups only this panel uses.
		struct Palette
		{
			static constexpr std::pair<ImGuiCol, ImVec4> colors[] = {
			    { ImGuiCol_PopupBg, { .025f, .10f, .15f, .98f } },
			    { ImGuiCol_ModalWindowDimBg, { .01f, .04f, .07f, .45f } },
			    { ImGuiCol_Header, { .09f, .37f, .42f, 1 } },
			    { ImGuiCol_HeaderHovered, { .10f, .42f, .46f, 1 } },
			    { ImGuiCol_HeaderActive, { .12f, .47f, .48f, 1 } },
			    { ImGuiCol_Tab, { .05f, .14f, .19f, 1 } },
			    { ImGuiCol_TabHovered, { .12f, .47f, .48f, 1 } },
			    { ImGuiCol_TabSelected, { .09f, .37f, .42f, 1 } },
			    { ImGuiCol_TabSelectedOverline, gold } };

			Palette()
			{
				for ( const auto& [ slot, color ] : colors )
					ImGui::PushStyleColor( slot, color );
			}

			~Palette()
			{
				ImGui::PopStyleColor( static_cast<int>( std::size( colors ) ) );
			}

			Palette( const Palette& ) = delete;
			Palette& operator=( const Palette& ) = delete;
		};

		bool contains( const std::string& text, const char* part )
		{
			const auto same = []( char a, char b )
			{
				return std::tolower( static_cast<unsigned char>( a ) ) ==
				       std::tolower( static_cast<unsigned char>( b ) );
			};
			const std::string_view key( part );
			return std::search( text.begin(), text.end(), key.begin(), key.end(), same ) != text.end();
		}
	}

	struct MapStudio::State
	{
		enum class Kind
		{
			Object,
			Gate,
			Pickup,
			Spawn
		};

		struct Pick
		{ // id is an object id, or an index into the course lists
			Kind kind;
			uint32_t id;
			bool operator==( const Pick& ) const = default;
		};
		enum class Mode
		{
			Move,
			Rotate,
			Scale
		};
		enum class Brush
		{
			None,
			Model,
			Gate,
			Pickup,
			Spawn
		};
		enum class Ask
		{
			None,
			Unsaved,
			SaveAs,
			Overwrite,
			Delete
		};
		enum class Next
		{
			None,
			Close,
			Blank,
			Load,
			Original
		};

		struct Drag
		{
			int handle;
			Vec3 anchor, axis, grab;
			float start;
			Pixel mouse;
		};

		static constexpr int centre = 3;

		Path data;
		std::unique_ptr<MapLibrary> library;
		MapEdit edit;
		std::vector<MapEdit> undo, redo;
		std::optional<MapEdit> before; // document as it was when the current drag or field edit began
		bool dirty = false;
		int slot = 0; // 1-based, 0 = never saved
		std::vector<MapSlot> slots;
		std::string home; // space the pilot came from

		std::optional<MapStage::Kind> queued;
		bool stale = false, staged = false, running = false;
		Clock::time_point began{};
		std::optional<float> cost; // seconds for the last swap, once measured
		bool measuring = false;

		Camera cam, view; // view is what this frame was rendered with
		bool looking = false;
		Vec3 pilot{};
		float pilotYaw = 0;
		bool pilotSeen = false;

		std::vector<Pick> selected; // the last one is primary
		Mode mode = Mode::Move;
		Brush brush = Brush::None;
		uint32_t model = 0;
		MapPickupKind item = MapPickupKind::Crystal;
		float brushYaw = 0, gateRadius = 35;
		std::optional<Drag> drag;
		bool armed = false;
		bool snapping = true, surface = true, terrainLocked = true, local = false;
		float grid = 1;

		Ask ask = Ask::None;
		Next next = Next::None;
		int nextArg = 0, target = 0;
		bool closing = false, showSelection = false;
		int groundSize = 1;
		std::string note;
		bool noteBad = false;
		double noteUntil = 0;

		std::vector<std::string> categories;
		int category = 0;
		char filter[ 48 ]{}, imageFilter[ 48 ]{}, title[ 49 ]{};
		std::vector<uint32_t> shown;

		explicit State( const Path& root ) : data( root ) {}

		// ---- document ----
		void say( std::string text, bool bad = false )
		{
			note = std::move( text );
			noteBad = bad;
			noteUntil = ImGui::GetCurrentContext() ? ImGui::GetTime() + ( bad ? 8 : 4 ) : 0;
		}

		template <class F> bool attempt( F f )
		{
			try
			{
				f();
				return true;
			}
			catch ( const std::exception& e )
			{
				say( e.what(), true );
				return false;
			}
		}

		void remember( MapEdit old )
		{
			if ( undo.size() == undoLimit )
				undo.erase( undo.begin() );
			undo.push_back( std::move( old ) );
			redo.clear();
			dirty = true;
		}

		// One undo step per call.
		template <class F> void change( bool scene, F f )
		{
			commit();
			remember( edit );
			f();
			stale |= scene;
		}

		// One undo step for the whole time a widget or gizmo is held.
		template <class F> void live( bool changed, bool scene, F f )
		{
			if ( !changed )
				return;
			if ( !before )
				before = edit;
			f();
			stale |= scene;
		}

		void commit()
		{
			if ( !before )
				return;
			remember( std::move( *before ) );
			before.reset();
			drag.reset();
		}

		bool exists( const Pick& p ) const
		{
			switch ( p.kind )
			{
				case Kind::Object:
					return edit.find( p.id ) != nullptr;
				case Kind::Gate:
					return p.id < edit.course.gates.size();
				case Kind::Pickup:
					return p.id < edit.course.pickups.size();
				default:
					return true;
			}
		}

		void step( std::vector<MapEdit>& from, std::vector<MapEdit>& to, const char* text )
		{
			commit();
			if ( from.empty() )
				return;
			to.push_back( std::move( edit ) );
			edit = std::move( from.back() );
			from.pop_back();
			std::erase_if( selected, [ & ]( const Pick& p ) { return !exists( p ); } );
			dirty = stale = true;
			say( text );
		}

		void setDocument( MapEdit doc, int from )
		{
			edit = std::move( doc );
			slot = from;
			undo.clear();
			redo.clear();
			before.reset();
			drag.reset();
			selected.clear();
			brush = Brush::None;
			dirty = false;
			stale = true;
			lookAtPilot( edit.spawn, edit.spawnYaw );
		}

		void lookAtPilot( Vec3 at, float yaw )
		{
			cam.yaw = yaw;
			cam.pitch = -.32f;
			// Centre the view ahead of the pilot, so key placement never lands on
			// them. Stay close on shipped maps, which may be underground.
			const float ahead = edit.blank ? 16.f : 9.f;
			cam.look( at + Vec3{ ahead * std::sin( yaw ), 1, ahead * std::cos( yaw ) }, edit.blank ? 42.f : 14.f );
		}

		// ---- saving ----
		int firstFree() const
		{
			for ( size_t i = 0; i < slots.size(); ++i )
				if ( !slots[ i ].used )
					return static_cast<int>( i ) + 1;
			return 0;
		}

		bool store( int to )
		{
			return attempt(
			    [ & ]
			    {
				    library->save( to, edit );
				    slot = to;
				    dirty = false;
				    slots = library->slots();
				    say( "Saved to slot " + std::to_string( to ) );
			    } );
		}

		void save()
		{
			commit();
			slots = library->slots();
			const int to = slot ? slot : firstFree();
			if ( !to )
			{
				target = 0;
				ask = Ask::SaveAs;
				say( "Every slot is in use. Choose one to replace.", true );
				return;
			}
			if ( store( to ) )
				resume();
			else
			{
				ask = Ask::None;
				next = Next::None;
			}
		}

		void saveAs()
		{
			commit();
			slots = library->slots();
			target = firstFree();
			ask = Ask::SaveAs;
		}

		void choose( int to )
		{
			if ( slots.at( to - 1 ).used && to != slot )
			{
				target = to;
				ask = Ask::Overwrite;
			}
			else if ( store( to ) )
				resume();
		}

		void resume()
		{
			ask = Ask::None;
			perform( std::exchange( next, Next::None ), nextArg );
		}

		void request( Next what, int arg = 0 )
		{
			commit();
			next = what;
			nextArg = arg;
			if ( dirty )
				ask = Ask::Unsaved;
			else
				resume();
		}

		void perform( Next what, int arg )
		{
			constexpr float sizes[] = { 200, 400, 800 };
			switch ( what )
			{
				case Next::None:
					break;
				case Next::Close:
					closing = true;
					break;
				case Next::Blank:
					attempt(
					    [ & ]
					    {
						    setDocument( library->blank( home, sizes[ groundSize ] ), 0 );
						    say( "New empty map. Insert or click a model to build." );
					    } );
					break;
				case Next::Load:
					attempt(
					    [ & ]
					    {
						    setDocument( library->load( arg ), arg );
						    say( "Opened " + edit.title );
					    } );
					break;
				case Next::Original:
					attempt(
					    [ & ]
					    {
						    setDocument( library->original( spaces[ arg ] ), 0 );
						    say( std::string( "Editing a copy of " ) + spaceNames[ arg ] );
					    } );
					break;
			}
		}

		void openSaved()
		{
			slots = library->slots();
			int from = slot;
			for ( size_t i = 0; i < slots.size() && !from; ++i )
				if ( slots[ i ].used && slots[ i ].error.empty() )
					from = static_cast<int>( i ) + 1;
			if ( from )
				request( Next::Load, from );
			else
				say( "No saved maps yet.", true );
		}

		// ---- selection geometry ----
		void extent( const Pick& p, Vec3& low, Vec3& high ) const
		{
			switch ( p.kind )
			{
				case Kind::Object:
					library->bounds( *edit.find( p.id ), low, high );
					return;
				case Kind::Gate:
					low = high = edit.course.gates[ p.id ].position;
					return;
				case Kind::Pickup:
					low = high = edit.course.pickups[ p.id ].position;
					return;
				case Kind::Spawn:
					low = high = edit.spawn;
					return;
			}
		}

		void extent( Vec3& low, Vec3& high ) const
		{
			extent( selected.front(), low, high );
			for ( const auto& p : selected )
			{
				Vec3 a, b;
				extent( p, a, b );
				low = { std::min( low.x, a.x ), std::min( low.y, a.y ), std::min( low.z, a.z ) };
				high = { std::max( high.x, b.x ), std::max( high.y, b.y ), std::max( high.z, b.z ) };
			}
		}

		// The authored pivot, unless it lies outside the visible model.
		Vec3 anchor() const
		{
			Vec3 low, high;
			extent( selected.back(), low, high );
			if ( selected.back().kind != Kind::Object )
				return low;
			const Vec3 p = edit.find( selected.back().id )->world.position;
			constexpr float slack = .5f;
			const bool inside = p.x >= low.x - slack && p.x <= high.x + slack && p.y >= low.y - slack &&
			                    p.y <= high.y + slack && p.z >= low.z - slack && p.z <= high.z + slack;
			return inside ? p : ( low + high ) * .5f;
		}

		Vec3 axis( int i ) const
		{
			constexpr Vec3 world[] = { { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 } };
			if ( ( local || mode == Mode::Scale ) && selected.back().kind == Kind::Object )
			{
				const auto& t = edit.find( selected.back().id )->world;
				const Vec3 v = i == 0 ? t.x : i == 1 ? t.y : t.z;
				if ( length( v ) > 1e-6f )
					return unit( v );
			}
			return world[ i ];
		}

		bool onlyMarkers() const
		{
			return std::none_of( selected.begin(), selected.end(),
			                     []( const Pick& p ) { return p.kind == Kind::Object; } );
		}

		static float lift( const MapCourse& course, const Pick& p )
		{
			if ( p.kind == Kind::Gate )
				return gateLift;
			if ( p.kind == Kind::Pickup )
				return items[ static_cast<size_t>( course.pickups[ p.id ].kind ) ].lift;
			return 0;
		}

		// Every edit below starts from an unmodified document, so holding a
		// gizmo does not accumulate rounding.
		void moveBy( const MapEdit& from, Vec3 d )
		{
			for ( const auto& p : selected )
			{
				if ( p.kind == Kind::Object )
					edit.find( p.id )->world.position = from.find( p.id )->world.position + d;
				else if ( p.kind == Kind::Gate )
					keepInWorld( edit.course.gates[ p.id ].position = from.course.gates[ p.id ].position + d );
				else if ( p.kind == Kind::Pickup )
					keepInWorld( edit.course.pickups[ p.id ].position = from.course.pickups[ p.id ].position + d );
				else
					keepInWorld( edit.spawn = from.spawn + d );
			}
		}

		void rotateBy( const MapEdit& from, Vec3 about, Vec3 normal, float angle )
		{
			const auto around = [ & ]( Vec3 p )
			{
				return about + turn( p - about, normal, angle );
			};
			const float yaw = normal.y > .999f ? angle : 0;
			for ( const auto& p : selected )
			{
				if ( p.kind == Kind::Object )
					edit.find( p.id )->world = turn( from.find( p.id )->world, about, normal, angle );
				else if ( p.kind == Kind::Gate )
					keepInWorld( edit.course.gates[ p.id ].position = around( from.course.gates[ p.id ].position ) );
				else if ( p.kind == Kind::Pickup )
				{
					auto& it = edit.course.pickups[ p.id ];
					keepInWorld( it.position = around( from.course.pickups[ p.id ].position ) );
					it.yaw = std::remainder( from.course.pickups[ p.id ].yaw + yaw, 2 * pi );
				}
				else
				{
					keepInWorld( edit.spawn = around( from.spawn ) );
					edit.spawnYaw = std::remainder( from.spawnYaw + yaw, 2 * pi );
				}
			}
		}

		void scaleBy( const MapEdit& from, Vec3 about, int handle, float s )
		{
			for ( const auto& p : selected )
			{
				if ( p.kind == Kind::Gate )
					edit.course.gates[ p.id ].radius = std::clamp( from.course.gates[ p.id ].radius * s, 4.f, 60.f );
				if ( p.kind != Kind::Object )
					continue;
				auto& t = edit.find( p.id )->world;
				const auto& o = from.find( p.id )->world;
				if ( handle == centre )
				{
					t = { o.x * s, o.y * s, o.z * s, about + ( o.position - about ) * s };
				}
				else if ( p == selected.back() )
				{
					const Vec3 row = handle == 0 ? o.x : handle == 1 ? o.y : o.z;
					const Vec3 other = handle == 0   ? cross( o.y, o.z )
					                   : handle == 1 ? cross( o.z, o.x )
					                                 : cross( o.x, o.y );
					const float det = dot( row, other );
					// Keep the anchor still even when it is not the model's own pivot.
					const float along = std::abs( det ) > 1e-12f ? dot( about - o.position, other ) / det : 0;
					t = o;
					( handle == 0 ? t.x : handle == 1 ? t.y : t.z ) = row * s;
					t.position = o.position + row * ( along * ( 1 - s ) );
				}
			}
		}

		// ---- actions ----
		void place( Vec3 at )
		{
			switch ( brush )
			{
				case Brush::None:
					return;
				case Brush::Model:
					placeModel( at );
					return;
				case Brush::Gate:
					placeGate( at );
					return;
				case Brush::Pickup:
					placePickup( at, item );
					return;
				case Brush::Spawn:
					placeSpawn( at );
					return;
			}
		}

		Transform brushPose( Vec3 at ) const
		{
			const auto& m = library->models()[ model ];
			MapPose pose;
			pose.yaw = brushYaw * 180 / pi;
			pose.scale = m.size;
			pose.position = { at.x, at.y - m.low.y * pose.scale.y, at.z }; // rest the base on the surface
			return mapTransform( pose );
		}

		void placeModel( Vec3 at )
		{
			if ( edit.objects.size() >= MapLibrary::maxObjects )
			{
				say( "This map has reached its object limit.", true );
				return;
			}
			change( true,
			        [ & ]
			        {
				        MapObject o;
				        o.model = model;
				        o.solid = library->models()[ model ].solid;
				        o.world = brushPose( at );
				        selected = { { Kind::Object, edit.add( o ) } };
			        } );
			say( "Placed " + library->models()[ model ].label );
		}

		void placeGate( Vec3 at )
		{
			auto& gates = edit.course.gates;
			if ( gates.size() >= MapLibrary::maxGates )
			{
				say( "This course has reached its gate limit.", true );
				return;
			}
			change( false,
			        [ & ]
			        {
				        at.y += gateLift;
				        keepInWorld( at );
				        gates.push_back( { at, gateRadius } );
				        selected = { { Kind::Gate, static_cast<uint32_t>( gates.size() - 1 ) } };
			        } );
			say( "Gate " + std::to_string( gates.size() ) );
		}

		void placePickup( Vec3 at, MapPickupKind kind )
		{
			auto& list = edit.course.pickups;
			if ( list.size() >= MapLibrary::maxPickups )
			{
				say( "This course has reached its pickup limit.", true );
				return;
			}
			const auto& info = items[ static_cast<size_t>( kind ) ];
			change( false,
			        [ & ]
			        {
				        at.y += info.lift;
				        keepInWorld( at );
				        list.push_back( { kind, at, view.yaw } );
				        selected = { { Kind::Pickup, static_cast<uint32_t>( list.size() - 1 ) } };
			        } );
			say( std::string( info.label ) + " placed" );
		}

		void placeSpawn( Vec3 at )
		{
			change( false,
			        [ & ]
			        {
				        keepInWorld( at );
				        edit.spawn = at;
				        edit.spawnYaw = std::remainder( view.yaw, 2 * pi );
				        selected = { { Kind::Spawn, 0 } };
			        } );
			say( "Pilot starts here" );
		}

		void erase()
		{
			std::erase_if( selected, []( const Pick& p ) { return p.kind == Kind::Spawn; } );
			if ( selected.empty() )
			{
				say( "Select something to delete. The spawn can only be moved.", true );
				return;
			}
			const size_t n = selected.size();
			change( !onlyMarkers(),
			        [ & ]
			        {
				        // Highest index first: earlier removals must not shift later ones.
				        std::sort( selected.begin(), selected.end(),
				                   []( const Pick& a, const Pick& b ) { return a.id > b.id; } );
				        for ( const auto& p : selected )
				        {
					        if ( p.kind == Kind::Object )
						        edit.erase( p.id );
					        else if ( p.kind == Kind::Gate )
						        edit.course.gates.erase( edit.course.gates.begin() + p.id );
					        else
						        edit.course.pickups.erase( edit.course.pickups.begin() + p.id );
				        }
				        selected.clear();
			        } );
			say( n == 1 ? "Deleted" : "Deleted " + std::to_string( n ) + " items" );
		}

		void duplicate()
		{
			std::erase_if( selected, []( const Pick& p ) { return p.kind == Kind::Spawn; } );
			if ( selected.empty() )
				return;
			const auto count = [ & ]( Kind k )
			{
				return static_cast<size_t>(
				    std::count_if( selected.begin(), selected.end(), [ & ]( const Pick& p ) { return p.kind == k; } ) );
			};
			if ( edit.objects.size() + count( Kind::Object ) > MapLibrary::maxObjects ||
			     edit.course.gates.size() + count( Kind::Gate ) > MapLibrary::maxGates ||
			     edit.course.pickups.size() + count( Kind::Pickup ) > MapLibrary::maxPickups )
			{
				say( "No room for that many copies.", true );
				return;
			}
			// Butt the copy against the original along the axis nearest screen right.
			Vec3 low, high;
			extent( low, high );
			const Vec3 r = view.right();
			const bool alongX = std::abs( r.x ) >= std::abs( r.z );
			const float width = std::max( alongX ? high.x - low.x : high.z - low.z, onlyMarkers() ? 10.f : .5f );
			const Vec3 d =
			    alongX ? Vec3{ std::copysign( width, r.x ), 0, 0 } : Vec3{ 0, 0, std::copysign( width, r.z ) };
			change( !onlyMarkers(),
			        [ & ]
			        {
				        for ( auto& p : selected )
				        {
					        if ( p.kind == Kind::Object )
						        p.id = edit.duplicate( p.id, d );
					        else if ( p.kind == Kind::Gate )
					        {
						        auto g = edit.course.gates[ p.id ];
						        keepInWorld( g.position = g.position + d );
						        edit.course.gates.push_back( g );
						        p.id = static_cast<uint32_t>( edit.course.gates.size() - 1 );
					        }
					        else
					        {
						        auto it = edit.course.pickups[ p.id ];
						        keepInWorld( it.position = it.position + d );
						        edit.course.pickups.push_back( it );
						        p.id = static_cast<uint32_t>( edit.course.pickups.size() - 1 );
					        }
				        }
			        } );
			say( "Duplicated" );
		}

		void quarter()
		{
			if ( brush != Brush::None )
			{
				brushYaw = std::remainder( brushYaw + pi / 12, 2 * pi );
				return;
			}
			if ( selected.empty() )
				return;
			const Vec3 about = anchor();
			change( !onlyMarkers(),
			        [ & ]
			        {
				        const MapEdit from = edit;
				        rotateBy( from, about, { 0, 1, 0 }, pi / 12 );
			        } );
		}

		void drop()
		{
			if ( selected.empty() )
				return;
			Vec3 low, high;
			extent( low, high );
			const uint32_t self = selected.size() == 1 && selected[ 0 ].kind == Kind::Object ? selected[ 0 ].id : 0;
			const Vec3 mid{ ( low.x + high.x ) * .5f, low.y + .5f, ( low.z + high.z ) * .5f };
			auto hit = library->pick( edit, mid, { 0, -1, 0 }, 5000, true, self );
			if ( !hit )
				hit = library->pick( edit, { mid.x, mid.y + 2000, mid.z }, { 0, -1, 0 }, 5000, true, self );
			if ( !hit )
			{
				say( "Nothing underneath to rest on.", true );
				return;
			}
			const float rest = selected.size() == 1 ? lift( edit.course, selected[ 0 ] ) : 0;
			change( !onlyMarkers(),
			        [ & ]
			        {
				        const MapEdit from = edit;
				        moveBy( from, { 0, hit.point.y + rest - low.y, 0 } );
			        } );
		}

		void focus()
		{
			Vec3 low = edit.spawn, high = edit.spawn;
			if ( !selected.empty() )
				extent( low, high );
			const float radius = length( high - low ) * .5f;
			cam.look( ( low + high ) * .5f, std::clamp( radius * 2.1f, 8.f, 900.f ) );
		}

		void play()
		{
			commit();
			if ( !attempt( [ & ] { library->validate( edit ); } ) )
				return;
			const Vec3 from = edit.spawn + Vec3{ 0, 2, 0 };
			if ( !edit.course.plane && !library->pick( edit, from, { 0, -1, 0 }, 80 ) )
			{
				say( "Move the pilot spawn above ground before a test drive.", true );
				return;
			}
			brush = Brush::None;
			looking = armed = false;
			pilotSeen = false;
			queued = MapStage::Kind::Play;
		}

		// A complete course to try and then reshape: the known driving line on a
		// shipped map, an oval on an empty one.
		void example()
		{
			if ( !edit.course.gates.empty() || !edit.course.pickups.empty() )
			{
				say( "The example only goes on a map with an empty course.", true );
				return;
			}
			MapCourse course;
			Vec3 start{};
			float heading = 0;
			if ( edit.blank )
			{
				Vec3 low = edit.spawn - Vec3{ 100, 0, 100 }, high = edit.spawn + Vec3{ 100, 0, 100 };
				for ( const auto& o : edit.objects )
				{
					if ( library->models()[ o.model ].shape == MapShape::Ground )
					{
						library->bounds( o, low, high );
						break;
					}
				}
				const Vec3 mid{ ( low.x + high.x ) * .5f, high.y, ( low.z + high.z ) * .5f };
				const float rx = std::min( ( high.x - low.x ) * .32f, 300.f ),
				            rz = std::min( ( high.z - low.z ) * .32f, 300.f );
				const auto oval = [ & ]( float turnPart, float up )
				{
					const float a = turnPart * 2 * pi;
					return mid + Vec3{ -rx * std::cos( a ), up, rz * std::sin( a ) };
				};
				constexpr int count = 6;
				const float radius = std::clamp( std::min( rx, rz ) * .2f, 8.f, 20.f );
				for ( int i = 0; i < count; ++i )
				{
					const float at = static_cast<float>( i ) / count;
					course.gates.push_back( { oval( at, gateLift ), radius } );
					const Vec3 a = oval( at + .07f, 0 ), b = oval( at + .10f, 0 );
					const float yaw = std::atan2( b.x - a.x, b.z - a.z );
					const bool boost = i % 2 == 1;
					const auto kind = boost ? MapPickupKind::Boost : MapPickupKind::Crystal;
					course.pickups.push_back(
					    { kind, oval( at + .085f, items[ static_cast<size_t>( kind ) ].lift ), yaw } );
				}
				start = oval( -.06f, 0 );
				const Vec3 ahead = course.gates[ 0 ].position;
				heading = std::atan2( ahead.x - start.x, ahead.z - start.z );
			}
			else
			{
				const auto road = ridingLine( edit.space == "cave_track" );
				const size_t last = road.size() - 1; // the line closes on itself
				constexpr size_t count = 6;
				for ( size_t i = 0; i < count; ++i )
				{
					const size_t at = 1 + i * last / count;
					course.gates.push_back( { road[ at ], 20 } );
					const Vec3 a = road[ at ], b = road[ at + 1 ];
					const auto kind = i % 2 ? MapPickupKind::AirBoost : MapPickupKind::Crystal;
					Vec3 p = ( a + b ) * .5f;
					if ( i % 2 )
						p.y -= 1.5f;
					course.pickups.push_back( { kind, p, std::atan2( b.x - a.x, b.z - a.z ) } );
				}
				start = road[ 0 ];
				heading = std::atan2( road[ 1 ].x - road[ 0 ].x, road[ 1 ].z - road[ 0 ].z );
				if ( const auto hit = library->pick( edit, start + Vec3{ 0, 2, 0 }, { 0, -1, 0 }, 80 ) )
					start = hit.point;
			}
			for ( auto& g : course.gates )
				keepInWorld( g.position );
			for ( auto& p : course.pickups )
				keepInWorld( p.position );
			change( false,
			        [ & ]
			        {
				        edit.course = std::move( course );
				        edit.spawn = start;
				        edit.spawnYaw = heading;
				        selected.clear();
			        } );
			lookAtPilot( start, heading );
			say( "Example course added. F5 to drive it." );
		}

		// ---- viewport ----
		// The solid or visible surface under a pixel, else the spawn's level plane.
		Vec3 aim( Pixel at, uint32_t ignore = 0 ) const
		{
			const Ray r = view.ray( at );
			Vec3 p;
			if ( const auto hit = library->pick( edit, r.origin, r.dir, 5000, true, ignore ) )
				p = hit.point;
			else
			{
				const auto level = hitPlane( r, { 0, edit.spawn.y, 0 }, { 0, 1, 0 } );
				p = level && length( *level - r.origin ) < 600 ? *level : r.origin + r.dir * 30;
			}
			if ( snapping )
			{
				p.x = snap( p.x, grid );
				p.z = snap( p.z, grid );
			}
			return p;
		}

		Pixel middle() const
		{
			return { view.width * .5f, view.height * .5f };
		}

		std::optional<Pick> pickAt( Pixel mouse ) const
		{
			std::optional<Pick> best;
			float nearest = 15;
			const auto marker = [ & ]( Pick p, Vec3 at )
			{
				const auto s = view.project( at );
				if ( !s )
					return;
				const float d = std::hypot( s->x - mouse.x, s->y - mouse.y );
				if ( d < nearest )
				{
					nearest = d;
					best = p;
				}
			};
			for ( uint32_t i = 0; i < edit.course.gates.size(); ++i )
				marker( { Kind::Gate, i }, edit.course.gates[ i ].position );
			for ( uint32_t i = 0; i < edit.course.pickups.size(); ++i )
				marker( { Kind::Pickup, i }, edit.course.pickups[ i ].position );
			marker( { Kind::Spawn, 0 }, edit.spawn + Vec3{ 0, 1, 0 } );
			if ( best )
				return best;
			const Ray r = view.ray( mouse );
			// Terrain still blocks the ray when locked; it just cannot be chosen.
			const auto hit = library->pick( edit, r.origin, r.dir );
			if ( !hit )
				return std::nullopt;
			const auto* o = edit.find( hit.id );
			if ( terrainLocked && library->models()[ o->model ].terrain )
				return std::nullopt;
			return Pick{ Kind::Object, hit.id };
		}

		void line( ImDrawList& ink, Vec3 a, Vec3 b, ImU32 color, float width = 1.5f ) const
		{
			Pixel p, q;
			if ( view.segment( a, b, p, q ) )
				ink.AddLine( px( p ), px( q ), color, width );
		}

		void outline( ImDrawList& ink, const Transform& t, Vec3 low, Vec3 high, ImU32 color ) const
		{
			std::array<Vec3, 8> c;
			for ( unsigned i = 0; i < 8; ++i )
				c[ i ] = point( t, { i & 1 ? high.x : low.x, i & 2 ? high.y : low.y, i & 4 ? high.z : low.z } );
			for ( unsigned i = 0; i < 8; ++i )
				for ( unsigned bit = 1; bit < 8; bit <<= 1 )
					if ( !( i & bit ) )
						line( ink, c[ i ], c[ i | bit ], color );
		}

		void ring( ImDrawList& ink, Vec3 at, Vec3 u, Vec3 v, float radius, ImU32 color, float width = 1.5f ) const
		{
			constexpr int n = 48;
			Vec3 last = at + u * radius;
			for ( int i = 1; i <= n; ++i )
			{
				const float a = 2 * pi * static_cast<float>( i ) / n;
				const Vec3 p = at + u * ( radius * std::cos( a ) ) + v * ( radius * std::sin( a ) );
				line( ink, last, p, color, width );
				last = p;
			}
		}

		bool chosen( Pick p ) const
		{
			return std::find( selected.begin(), selected.end(), p ) != selected.end();
		}

		void markers( ImDrawList& ink ) const
		{
			const auto& gates = edit.course.gates;
			for ( size_t i = 0; i < gates.size(); ++i )
			{
				const Vec3 at = gates[ i ].position;
				const Vec3 from = i                                         ? gates[ i - 1 ].position
				                  : edit.course.circuit && gates.size() > 1 ? gates.back().position
				                                                            : edit.spawn;
				const Vec3 d = at - from;
				const Vec3 side = std::hypot( d.x, d.z ) > .01f ? unit( { d.z, 0, -d.x } ) : Vec3{ 1, 0, 0 };
				const bool on = chosen( { Kind::Gate, static_cast<uint32_t>( i ) } );
				ring( ink, at, side, { 0, 1, 0 }, gates[ i ].radius, on ? goldInk : aquaInk, on ? 2.5f : 1.5f );
				if ( i || ( edit.course.circuit && gates.size() > 1 ) )
					line( ink, from, at, IM_COL32( 87, 232, 212, 90 ), 1 );
				if ( const auto s = view.project( at ) )
				{
					char text[ 12 ];
					std::snprintf( text, sizeof( text ), "%zu", i + 1 );
					const ImVec2 size = ImGui::CalcTextSize( text );
					ink.AddCircleFilled( px( *s ), 13, IM_COL32( 5, 24, 38, 220 ) );
					ink.AddCircle( px( *s ), 13, on ? goldInk : aquaInk, 0, 2 );
					ink.AddText( { s->x - size.x / 2, s->y - size.y / 2 }, paleInk, text );
				}
			}
			for ( size_t i = 0; i < edit.course.pickups.size(); ++i )
			{
				const auto s = view.project( edit.course.pickups[ i ].position );
				if ( !s )
					continue;
				const bool on = chosen( { Kind::Pickup, static_cast<uint32_t>( i ) } );
				ink.AddCircle( px( *s ), on ? 9.f : 6.f, on ? goldInk : paleInk, 0, 2 );
			}
			const bool on = chosen( { Kind::Spawn, 0 } );
			const Vec3 nose{ std::sin( edit.spawnYaw ), 0, std::cos( edit.spawnYaw ) };
			const Vec3 base = edit.spawn + Vec3{ 0, .1f, 0 };
			ring( ink, base, { 1, 0, 0 }, { 0, 0, 1 }, 1.4f, on ? goldInk : aquaInk, 2 );
			line( ink, base, base + nose * 4, on ? goldInk : aquaInk, 2 );
			if ( const auto s = view.project( edit.spawn + Vec3{ 0, 1, 0 } ) )
				ink.AddCircle( px( *s ), on ? 9.f : 6.f, on ? goldInk : aquaInk, 0, 2 );
		}

		static void perpendicular( Vec3 n, Vec3& u, Vec3& v )
		{
			u = unit( cross( std::abs( n.y ) < .9f ? Vec3{ 0, 1, 0 } : Vec3{ 1, 0, 0 }, n ) );
			v = cross( n, u );
		}

		// Draw the gizmo and return the handle under the mouse, or -1.
		int gizmo( ImDrawList& ink, Pixel mouse ) const
		{
			const Vec3 at = anchor();
			const auto origin = view.project( at );
			if ( !origin )
				return -1;
			const float reach = view.size( at, 86 );
			int hover = -1;
			float nearest = 9;
			std::array<Vec3, 3> ends;
			for ( int i = 0; i < 3; ++i )
			{
				const Vec3 a = axis( i );
				ends[ i ] = at + a * reach;
				if ( mode == Mode::Rotate )
				{
					if ( i != 1 && onlyMarkers() )
						continue;
					Vec3 u, v;
					perpendicular( a, u, v );
					constexpr int n = 40;
					for ( int k = 0; k < n; ++k )
					{
						const float s = 2 * pi * k / n, t = 2 * pi * ( k + 1 ) / n;
						Pixel p, q;
						if ( !view.segment( at + ( u * std::cos( s ) + v * std::sin( s ) ) * reach,
						                    at + ( u * std::cos( t ) + v * std::sin( t ) ) * reach, p, q ) )
							continue;
						if ( const float d = distance( mouse, p, q ); d < nearest )
						{
							nearest = d;
							hover = i;
						}
					}
				}
				else
				{
					if ( mode == Mode::Scale && onlyMarkers() )
						continue;
					Pixel p, q;
					if ( !view.segment( at, ends[ i ], p, q ) )
						continue;
					if ( const float d = distance( mouse, p, q ); d < nearest )
					{
						nearest = d;
						hover = i;
					}
				}
			}
			if ( mode != Mode::Rotate && std::hypot( mouse.x - origin->x, mouse.y - origin->y ) < 11 )
				hover = centre;
			const int lit = drag ? drag->handle : hover;
			for ( int i = 0; i < 3; ++i )
			{
				const ImU32 color = lit == i ? goldInk : axisInk[ i ];
				if ( mode == Mode::Rotate )
				{
					if ( i != 1 && onlyMarkers() )
						continue;
					Vec3 u, v;
					perpendicular( axis( i ), u, v );
					ring( ink, at, u, v, reach, color, lit == i ? 3.5f : 2.2f );
				}
				else
				{
					if ( mode == Mode::Scale && onlyMarkers() )
						continue;
					line( ink, at, ends[ i ], color, lit == i ? 4.f : 2.6f );
					const auto e = view.project( ends[ i ] );
					if ( !e )
						continue;
					if ( mode == Mode::Move )
						ink.AddCircleFilled( px( *e ), 6, color );
					else
						ink.AddRectFilled( { e->x - 5, e->y - 5 }, { e->x + 5, e->y + 5 }, color );
				}
			}
			if ( mode != Mode::Rotate )
			{
				const ImU32 color = lit == centre ? goldInk : paleInk;
				ink.AddRectFilled( { origin->x - 6, origin->y - 6 }, { origin->x + 6, origin->y + 6 }, color, 2 );
			}
			return hover;
		}

		void begin( int handle, Pixel mouse )
		{
			const Vec3 at = anchor();
			Drag d{ handle, at, handle == centre ? Vec3{ 0, 1, 0 } : axis( handle ), at, 0, mouse };
			const Ray r = view.ray( mouse );
			if ( mode == Mode::Rotate )
			{
				const auto p = hitPlane( r, at, d.axis );
				if ( !p )
				{
					say( "Turn the camera to see that ring from the side.", true );
					return;
				}
				d.grab = unit( *p - at );
			}
			else if ( handle == centre )
			{
				if ( const auto p = hitPlane( r, at, { 0, 1, 0 } ) )
					d.grab = *p;
			}
			else
			{
				const auto t = alongAxis( r, at, d.axis );
				if ( !t )
					return;
				d.start = *t;
			}
			drag = d;
		}

		void pull( Pixel mouse )
		{
			const Drag d = *drag;
			if ( !before && std::hypot( mouse.x - d.mouse.x, mouse.y - d.mouse.y ) < 3 )
				return; // a click is not an edit
			const Ray r = view.ray( mouse );
			const float step = snapping ? grid : 0;
			const bool scene = !onlyMarkers();
			const auto apply = [ & ]( auto f )
			{
				live( true, scene, [ & ] { f( *before ); } );
			};
			if ( mode == Mode::Rotate )
			{
				const auto p = hitPlane( r, d.anchor, d.axis );
				if ( !p )
					return;
				const Vec3 to = unit( *p - d.anchor );
				const float angle =
				    snap( std::atan2( dot( d.axis, cross( d.grab, to ) ), dot( d.grab, to ) ), snapping ? pi / 12 : 0 );
				apply( [ & ]( const MapEdit& from ) { rotateBy( from, d.anchor, d.axis, angle ); } );
			}
			else if ( mode == Mode::Scale )
			{
				float s;
				if ( d.handle == centre )
					s = std::exp( ( mouse.x - d.mouse.x + d.mouse.y - mouse.y ) * .006f );
				else
				{
					const auto t = alongAxis( r, d.anchor, d.axis );
					if ( !t || std::abs( d.start ) < 1e-4f )
						return;
					s = *t / d.start;
				}
				s = std::clamp( snap( s, snapping ? .1f : 0 ), .05f, 40.f );
				apply( [ & ]( const MapEdit& from ) { scaleBy( from, d.anchor, d.handle, s ); } );
			}
			else if ( d.handle != centre )
			{
				const auto t = alongAxis( r, d.anchor, d.axis );
				if ( t )
					apply( [ & ]( const MapEdit& from ) { moveBy( from, d.axis * snap( *t - d.start, step ) ); } );
			}
			else if ( surface && selected.size() == 1 )
			{
				const Pick p = selected[ 0 ];
				if ( !before )
					before = edit;
				Vec3 low, high;
				// Measure the unmoved original: the edited copy is already mid-drag.
				if ( p.kind == Kind::Object )
					library->bounds( *before->find( p.id ), low, high );
				else
					low = p.kind == Kind::Gate     ? before->course.gates[ p.id ].position
					      : p.kind == Kind::Pickup ? before->course.pickups[ p.id ].position
					                               : before->spawn;
				Vec3 to = aim( mouse, p.kind == Kind::Object ? p.id : 0 );
				to.y += lift( edit.course, p );
				apply( [ & ]( const MapEdit& from ) { moveBy( from, to - Vec3{ d.anchor.x, low.y, d.anchor.z } ); } );
			}
			else if ( const auto p = hitPlane( r, d.anchor, { 0, 1, 0 } ); p && length( *p - r.origin ) < 4000 )
			{
				apply( [ & ]( const MapEdit& from )
				       { moveBy( from, { snap( p->x - d.grab.x, step ), 0, snap( p->z - d.grab.z, step ) } ); } );
			}
		}

		void viewport( ImDrawList& ink )
		{
			auto& io = ImGui::GetIO();
			const Pixel mouse{ io.MousePos.x, io.MousePos.y };
			const bool over = !io.WantCaptureMouse && ask == Ask::None;
			markers( ink );
			for ( const auto& p : selected )
			{
				if ( p.kind != Kind::Object )
					continue;
				const auto& o = *edit.find( p.id );
				const auto& m = library->models()[ o.model ];
				outline( ink, o.world, m.low, m.high, p == selected.back() ? goldInk : aquaInk );
			}
			if ( brush != Brush::None )
			{
				armed = false;
				if ( !over || looking )
					return;
				const Vec3 at = aim( mouse );
				if ( brush == Brush::Model )
				{
					const auto& m = library->models()[ model ];
					outline( ink, brushPose( at ), m.low, m.high, goldInk );
				}
				else
				{
					ring( ink, at + Vec3{ 0, .1f, 0 }, { 1, 0, 0 }, { 0, 0, 1 },
					      brush == Brush::Gate ? gateRadius : 1.5f, goldInk, 2 );
				}
				if ( ImGui::IsMouseClicked( ImGuiMouseButton_Left ) )
					place( at );
				return;
			}
			const int handle = selected.empty() ? -1 : gizmo( ink, mouse );
			if ( drag )
			{
				if ( ImGui::IsMouseDown( ImGuiMouseButton_Left ) )
					pull( mouse );
				else
				{
					drag.reset();
					if ( before )
						commit();
				}
				return;
			}
			if ( over && ImGui::IsMouseClicked( ImGuiMouseButton_Left ) )
			{
				if ( handle >= 0 )
				{
					begin( handle, mouse );
					return;
				}
				const auto p = pickAt( mouse );
				armed = false;
				if ( !p )
				{
					if ( !io.KeyCtrl )
						selected.clear();
				}
				else if ( io.KeyCtrl )
				{
					if ( !std::erase( selected, *p ) )
						selected.push_back( *p );
				}
				else if ( chosen( *p ) )
					armed = true;
				else
					selected = { *p };
				showSelection = p.has_value();
			}
			// Pressing on something already selected and pulling moves it, so an
			// ordinary click can never nudge a shipped model.
			if ( armed && !ImGui::IsMouseDown( ImGuiMouseButton_Left ) )
				armed = false;
			else if ( armed && ImGui::IsMouseDragging( ImGuiMouseButton_Left, 6 ) && !selected.empty() )
			{
				armed = false;
				mode = Mode::Move;
				begin( centre, mouse );
			}
		}

		void flight()
		{
			auto& io = ImGui::GetIO();
			const float dt = std::min( io.DeltaTime, .1f );
			const bool over = !io.WantCaptureMouse && ask == Ask::None;
			if ( over && ImGui::IsMouseClicked( ImGuiMouseButton_Right ) )
				looking = true;
			if ( !ImGui::IsMouseDown( ImGuiMouseButton_Right ) )
			{
				if ( looking && io.MouseDragMaxDistanceSqr[ 1 ] < 16 )
					brush = Brush::None;
				looking = false;
			}
			if ( looking )
			{
				cam.yaw = std::remainder( cam.yaw + io.MouseDelta.x * .0045f, 2 * pi );
				cam.pitch = std::clamp( cam.pitch - io.MouseDelta.y * .0045f, -1.5f, 1.5f );
			}
			if ( over && ImGui::IsMouseDown( ImGuiMouseButton_Middle ) )
			{
				const float metres = view.size( view.position + view.forward() * 40, 1 );
				cam.position =
				    cam.position - cam.right() * ( io.MouseDelta.x * metres ) + cam.up() * ( io.MouseDelta.y * metres );
			}
			if ( over && io.MouseWheel != 0 )
				cam.position = cam.position + cam.forward() * ( io.MouseWheel * ( io.KeyShift ? 24.f : 6.f ) );
			if ( io.WantTextInput || io.KeyCtrl || io.KeyAlt || ask != Ask::None )
				return;
			const auto held = []( ImGuiKey a, ImGuiKey b )
			{
				return ImGui::IsKeyDown( a ) || ImGui::IsKeyDown( b ) ? 1.f : 0.f;
			};
			const float ahead = held( ImGuiKey_W, ImGuiKey_UpArrow ) - held( ImGuiKey_S, ImGuiKey_DownArrow );
			const float side = held( ImGuiKey_D, ImGuiKey_RightArrow ) - held( ImGuiKey_A, ImGuiKey_LeftArrow );
			const float rise = held( ImGuiKey_E, ImGuiKey_PageUp ) - held( ImGuiKey_Q, ImGuiKey_PageDown );
			const Vec3 go = cam.forward() * ahead + cam.right() * side + Vec3{ 0, rise, 0 };
			if ( const float n = length( go ); n > .01f )
				cam.position = cam.position + go * ( dt * ( io.KeyShift ? 95.f : 26.f ) / std::max( 1.f, n ) );
			cam.position = { std::clamp( cam.position.x, -3000.f, 3000.f ),
			                 std::clamp( cam.position.y, -300.f, 1500.f ),
			                 std::clamp( cam.position.z, -3000.f, 3000.f ) };
		}

		void shortcuts()
		{
			auto& io = ImGui::GetIO();
			if ( io.WantTextInput || ask != Ask::None || before || io.KeyAlt )
				return;
			const auto hit = [ & ]( ImGuiKey key, bool ctrl = false )
			{
				return io.KeyCtrl == ctrl && ImGui::IsKeyPressed( key, false );
			};
			if ( hit( ImGuiKey_F5 ) )
			{
				play();
				return;
			}
			if ( hit( ImGuiKey_F6 ) || hit( ImGuiKey_S, true ) )
			{
				save();
				return;
			}
			if ( hit( ImGuiKey_F11 ) )
			{
				saveAs();
				return;
			}
			if ( hit( ImGuiKey_F8 ) || hit( ImGuiKey_N, true ) )
			{
				request( Next::Blank );
				return;
			}
			if ( hit( ImGuiKey_F9 ) || hit( ImGuiKey_O, true ) )
			{
				openSaved();
				return;
			}
			if ( hit( ImGuiKey_U ) || hit( ImGuiKey_Z, true ) )
				step( undo, redo, "Undone" );
			if ( hit( ImGuiKey_Y ) || hit( ImGuiKey_Y, true ) )
				step( redo, undo, "Redone" );
			if ( hit( ImGuiKey_K ) || hit( ImGuiKey_D, true ) )
				duplicate();
			if ( hit( ImGuiKey_Delete ) )
				erase();
			if ( hit( ImGuiKey_Insert ) )
				placeModel( aim( middle() ) );
			if ( hit( ImGuiKey_G ) )
				placeGate( aim( middle() ) );
			if ( hit( ImGuiKey_C ) )
				placePickup( aim( middle() ), MapPickupKind::Crystal );
			if ( hit( ImGuiKey_B ) )
				placePickup( aim( middle() ), MapPickupKind::Boost );
			if ( hit( ImGuiKey_P ) )
				placeSpawn( aim( middle() ) );
			if ( hit( ImGuiKey_O ) )
				example();
			if ( hit( ImGuiKey_F ) )
				focus();
			if ( hit( ImGuiKey_R ) )
				quarter();
			if ( hit( ImGuiKey_V ) )
				drop();
			if ( hit( ImGuiKey_X ) )
				snapping = !snapping;
			if ( hit( ImGuiKey_1 ) )
				mode = Mode::Move;
			if ( hit( ImGuiKey_2 ) )
				mode = Mode::Rotate;
			if ( hit( ImGuiKey_3 ) )
				mode = Mode::Scale;
		}

		// ---- windows ----
		static constexpr ImGuiWindowFlags fixed =
		    ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
		    ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus;

		float toolbar( float width )
		{
			ImGui::SetNextWindowPos( { 0, 0 } );
			ImGui::SetNextWindowSize( { width, 0 } );
			ImGui::PushStyleVar( ImGuiStyleVar_WindowRounding, 0.f );
			ImGui::PushStyleVar( ImGuiStyleVar_WindowPadding, ImVec2( 8, 6 ) );
			ImGui::Begin( "##studio_tools", nullptr, fixed | ImGuiWindowFlags_NoScrollbar );
			ImGui::PopStyleVar( 2 );
			ImGui::BeginDisabled( undo.empty() );
			if ( ImGui::Button( "Undo" ) )
				step( undo, redo, "Undone" );
			ImGui::EndDisabled();
			tip( "U or Ctrl+Z" );
			ImGui::SameLine( 0, 4 );
			ImGui::BeginDisabled( redo.empty() );
			if ( ImGui::Button( "Redo" ) )
				step( redo, undo, "Redone" );
			ImGui::EndDisabled();
			tip( "Y or Ctrl+Y" );
			constexpr const char* modes[] = { "Move", "Turn", "Size" };
			constexpr const char* keys[] = { "1. Pull the centre square to slide over surfaces.", "2",
			                                 "3. The centre square scales every axis." };
			for ( int i = 0; i < 3; ++i )
			{
				ImGui::SameLine( 0, i ? 4.f : 14.f );
				if ( primary( modes[ i ], mode == static_cast<Mode>( i ) ) )
					mode = static_cast<Mode>( i );
				tip( keys[ i ] );
			}
			ImGui::SameLine( 0, 14 );
			if ( primary( "Snap", snapping ) )
				snapping = !snapping;
			tip( "X. Grid for moving, 15 degrees for turning." );
			ImGui::SameLine( 0, 4 );
			ImGui::SetNextItemWidth( 72 );
			ImGui::BeginDisabled( !snapping );
			constexpr float steps[] = { .25f, .5f, 1, 2, 5, 10 };
			char preview[ 16 ];
			std::snprintf( preview, sizeof( preview ), "%g m", grid );
			if ( ImGui::BeginCombo( "##grid", preview ) )
			{
				for ( float s : steps )
				{
					std::snprintf( preview, sizeof( preview ), "%g m", s );
					if ( ImGui::Selectable( preview, s == grid ) )
						grid = s;
				}
				ImGui::EndCombo();
			}
			ImGui::EndDisabled();
			ImGui::SameLine( 0, 14 );
			ImGui::PushStyleColor( ImGuiCol_Text, gold );
			if ( primary( "Test drive" ) )
				play();
			ImGui::PopStyleColor();
			tip( "F5" );
			ImGui::SameLine( 0, 4 );
			if ( ImGui::Button( dirty ? "Save *" : "Save" ) )
				save();
			tip( "F6. F11 saves to another slot." );
			ImGui::SameLine( 0, 4 );
			if ( ImGui::Button( "Exit" ) )
				request( Next::Close );
			tip( "F7 or Esc. Returns to town." );
			const float bottom = ImGui::GetWindowPos().y + ImGui::GetWindowSize().y;
			ImGui::End();
			return bottom;
		}

		void refilter()
		{
			shown.clear();
			const auto& list = library->models();
			for ( uint32_t i = 0; i < list.size(); ++i )
			{
				if ( category && list[ i ].category != categories[ category ] )
					continue;
				if ( *filter && !contains( list[ i ].label, filter ) && !contains( list[ i ].name, filter ) )
					continue;
				shown.push_back( i );
			}
		}

		void modelsTab()
		{
			ImGui::SetNextItemWidth( -1 );
			bool changed = false;
			if ( ImGui::BeginCombo( "##category", categories[ category ].c_str(), ImGuiComboFlags_HeightLarge ) )
			{
				for ( int i = 0; i < static_cast<int>( categories.size() ); ++i )
				{
					if ( ImGui::Selectable( categories[ i ].c_str(), i == category ) )
					{
						category = i;
						changed = true;
					}
				}
				ImGui::EndCombo();
			}
			ImGui::SetNextItemWidth( -1 );
			changed |= ImGui::InputTextWithHint( "##models", "Search models...", filter, sizeof( filter ) );
			if ( changed )
				refilter();
			if ( brush == Brush::Model )
				ImGui::TextColored( gold, "Click in the world to place. R turns it." );
			else
				ImGui::TextColored( muted, "%zu models. Pick one, then click.", shown.size() );
			if ( ImGui::BeginChild( "model_list", { 0, 0 }, ImGuiChildFlags_Borders ) )
			{
				ImGuiListClipper clip;
				clip.Begin( static_cast<int>( shown.size() ) );
				while ( clip.Step() )
					for ( int row = clip.DisplayStart; row < clip.DisplayEnd; ++row )
					{
						const uint32_t i = shown[ row ];
						const auto& m = library->models()[ i ];
						ImGui::PushID( static_cast<int>( i ) );
						if ( ImGui::Selectable( m.label.c_str(), i == model ) )
						{
							model = i;
							brush = Brush::Model;
						}
						const Vec3 d = m.high - m.low;
						ImGui::SetItemTooltip( "%s\n%.1f x %.1f x %.1f m%s", m.name.c_str(), d.x, d.y, d.z,
						                       m.solid ? "" : "\nNo collision" );
						ImGui::PopID();
					}
			}
			ImGui::EndChild();
		}

		void objectFields( uint32_t id )
		{
			MapObject o = *edit.find( id );
			const auto& m = library->models()[ o.model ];
			ImGui::TextColored( gold, "%s", m.label.c_str() );
			ImGui::TextColored( muted, "%s", o.original() ? "Shipped placement" : "Added by you" );
			MapPose pose = mapPose( o.world );
			const auto repose = [ & ]
			{
				edit.find( id )->world = mapRepose( o.world, pose );
			};
			ImGui::PushItemWidth( -72 );
			live( ImGui::DragFloat3( "Position", &pose.position.x, .1f, -5000, 5000, "%.2f",
			                         ImGuiSliderFlags_AlwaysClamp ),
			      true, repose );
			float turns[] = { pose.yaw, pose.pitch, pose.roll };
			live( ImGui::DragFloat3( "Turn", turns, .5f, -360, 360, "%.1f", ImGuiSliderFlags_AlwaysClamp ), true,
			      [ & ]
			      {
				      pose.yaw = turns[ 0 ];
				      pose.pitch = turns[ 1 ];
				      pose.roll = turns[ 2 ];
				      repose();
			      } );
			tip( "Yaw, pitch and roll in degrees" );
			live( ImGui::DragFloat3( "Size", &pose.scale.x, .02f, .01f, 1000, "%.2f", ImGuiSliderFlags_AlwaysClamp ),
			      true, repose );
			ImVec4 c = ImGui::ColorConvertU32ToFloat4( ( o.color & 0xff00ff00 ) | ( o.color >> 16 & 0xff ) |
			                                           ( o.color & 0xff ) << 16 );
			live( ImGui::ColorEdit4( "Tint", &c.x, ImGuiColorEditFlags_NoInputs ), true,
			      [ & ]
			      {
				      const ImU32 v = ImGui::ColorConvertFloat4ToU32( c );
				      edit.find( id )->color = ( v & 0xff00ff00 ) | ( v >> 16 & 0xff ) | ( v & 0xff ) << 16;
			      } );
			if ( m.shape != MapShape::None )
			{
				const auto& images = library->textures();
				const auto name = [ & ]( uint32_t i )
				{
					const auto& key = images[ i ];
					return key.empty()
					           ? "Plain"
					           : key.c_str() + ( key.rfind( '/' ) == std::string::npos ? 0 : key.rfind( '/' ) + 1 );
				};
				if ( ImGui::BeginCombo( "Surface", name( o.texture ), ImGuiComboFlags_HeightLarge ) )
				{
					ImGui::SetNextItemWidth( -1 );
					ImGui::InputTextWithHint( "##images", "Search...", imageFilter, sizeof( imageFilter ) );
					for ( uint32_t i = 0; i < images.size(); ++i )
					{
						if ( *imageFilter && !contains( images[ i ], imageFilter ) )
							continue;
						ImGui::PushID( static_cast<int>( i ) );
						if ( ImGui::Selectable( name( i ), i == o.texture ) )
							change( true, [ & ] { edit.find( id )->texture = i; } );
						ImGui::PopID();
					}
					ImGui::EndCombo();
				}
				live( ImGui::DragFloat( "Tile", &o.tile, .1f, .1f, 200, "%.1f m", ImGuiSliderFlags_AlwaysClamp ), true,
				      [ & ] { edit.find( id )->tile = o.tile; } );
			}
			ImGui::PopItemWidth();
			ImGui::BeginDisabled( !m.solid );
			if ( ImGui::Checkbox( "Solid", &o.solid ) )
				change( true, [ & ] { edit.find( id )->solid = o.solid; } );
			ImGui::EndDisabled();
			if ( o.original() )
			{
				ImGui::SameLine();
				if ( ImGui::Button( "Reset to shipped" ) )
				{
					const MapEdit shipped = library->original( edit.space );
					const auto it = std::find_if( shipped.objects.begin(), shipped.objects.end(),
					                              [ & ]( const MapObject& a ) { return a.source == o.source; } );
					if ( it != shipped.objects.end() )
						change( true,
						        [ & ]
						        {
							        MapObject fresh = *it;
							        fresh.id = id;
							        *edit.find( id ) = fresh;
						        } );
				}
			}
		}

		void selectionTab()
		{
			if ( selected.empty() )
			{
				ImGui::TextWrapped( "Click something in the world. Ctrl+click adds to the selection." );
			}
			else if ( selected.size() > 1 )
			{
				ImGui::TextColored( gold, "%zu items selected", selected.size() );
			}
			else
			{
				const Pick p = selected[ 0 ];
				if ( p.kind == Kind::Object )
					objectFields( p.id );
				else
				{
					ImGui::PushItemWidth( -72 );
					if ( p.kind == Kind::Gate )
					{
						auto g = edit.course.gates[ p.id ];
						ImGui::TextColored( gold, "Gate %u", p.id + 1 );
						live( ImGui::DragFloat3( "Position", &g.position.x, .1f, 0, 0, "%.2f" ), false,
						      [ & ]
						      {
							      keepInWorld( g.position );
							      edit.course.gates[ p.id ] = g;
						      } );
						live(
						    ImGui::DragFloat( "Radius", &g.radius, .2f, 4, 60, "%.1f m", ImGuiSliderFlags_AlwaysClamp ),
						    false, [ & ] { edit.course.gates[ p.id ] = g; } );
					}
					else if ( p.kind == Kind::Pickup )
					{
						auto it = edit.course.pickups[ p.id ];
						ImGui::TextColored( gold, "%s", items[ static_cast<size_t>( it.kind ) ].label );
						live( ImGui::DragFloat3( "Position", &it.position.x, .1f, 0, 0, "%.2f" ), false,
						      [ & ]
						      {
							      keepInWorld( it.position );
							      edit.course.pickups[ p.id ] = it;
						      } );
						live( ImGui::SliderAngle( "Heading", &it.yaw, -180, 180 ), false,
						      [ & ] { edit.course.pickups[ p.id ] = it; } );
						if ( ImGui::BeginCombo( "Kind", items[ static_cast<size_t>( it.kind ) ].label ) )
						{
							for ( size_t i = 0; i < std::size( items ); ++i )
							{
								if ( ImGui::Selectable( items[ i ].label, static_cast<size_t>( it.kind ) == i ) )
									change( false, [ & ]
									        { edit.course.pickups[ p.id ].kind = static_cast<MapPickupKind>( i ); } );
							}
							ImGui::EndCombo();
						}
					}
					else
					{
						ImGui::TextColored( gold, "Pilot spawn" );
						Vec3 at = edit.spawn;
						live( ImGui::DragFloat3( "Position", &at.x, .1f, 0, 0, "%.2f" ), false,
						      [ & ]
						      {
							      keepInWorld( at );
							      edit.spawn = at;
						      } );
						float yaw = edit.spawnYaw;
						live( ImGui::SliderAngle( "Heading", &yaw, -180, 180 ), false, [ & ] { edit.spawnYaw = yaw; } );
					}
					ImGui::PopItemWidth();
				}
			}
			if ( !selected.empty() )
			{
				ImGui::Spacing();
				if ( ImGui::Button( "Copy" ) )
					duplicate();
				tip( "K or Ctrl+D" );
				ImGui::SameLine( 0, 4 );
				if ( ImGui::Button( "Delete" ) )
					erase();
				ImGui::SameLine( 0, 4 );
				if ( ImGui::Button( "Drop" ) )
					drop();
				tip( "V. Rest on the surface underneath." );
				ImGui::SameLine( 0, 4 );
				if ( ImGui::Button( "View" ) )
					focus();
				tip( "F" );
			}
			ImGui::SeparatorText( "Tools" );
			ImGui::Checkbox( "Follow surfaces when dragging", &surface );
			ImGui::Checkbox( "Use the model's own axes", &local );
			ImGui::Checkbox( "Lock landscape", &terrainLocked );
			tip( "Untick to move or delete pieces of the shipped terrain." );
		}

		void toolButton( const char* label, Brush kind, MapPickupKind pickup = MapPickupKind::Crystal )
		{
			const bool on = brush == kind && ( kind != Brush::Pickup || item == pickup );
			const float w = ( ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x ) / 2;
			if ( primary( label, on,
			              { ImGui::GetCursorPosX() > ImGui::GetStyle().WindowPadding.x + 1 ? -FLT_MIN : w, 0 } ) )
			{
				brush = on ? Brush::None : kind;
				item = pickup;
			}
		}

		void courseTab()
		{
			ImGui::TextColored( muted, "Choose a tool, then click in the world." );
			toolButton( "Gate", Brush::Gate );
			ImGui::SameLine();
			toolButton( "Pilot spawn", Brush::Spawn );
			toolButton( "Crystal", Brush::Pickup, MapPickupKind::Crystal );
			ImGui::SameLine();
			toolButton( "Air crystal", Brush::Pickup, MapPickupKind::AirCrystal );
			toolButton( "Boost", Brush::Pickup, MapPickupKind::Boost );
			ImGui::SameLine();
			toolButton( "Air boost", Brush::Pickup, MapPickupKind::AirBoost );
			toolButton( "Wide boost", Brush::Pickup, MapPickupKind::WideBoost );
			ImGui::PushItemWidth( -110 );
			ImGui::DragFloat( "New gate size", &gateRadius, .2f, 4, 60, "%.0f m", ImGuiSliderFlags_AlwaysClamp );
			auto& course = edit.course;
			int laps = course.laps;
			ImGui::BeginDisabled( !course.circuit );
			if ( ImGui::InputInt( "Laps", &laps ) && std::clamp( laps, 1, 20 ) != course.laps )
				change( false, [ & ] { course.laps = std::clamp( laps, 1, 20 ); } );
			ImGui::EndDisabled();
			ImGui::PopItemWidth();
			bool circuit = course.circuit, plane = course.plane;
			if ( ImGui::Checkbox( "Finish back at gate 1", &circuit ) )
				change( false,
				        [ & ]
				        {
					        course.circuit = circuit;
					        if ( !circuit )
						        course.laps = 1; // a sprint is one run by definition
				        } );
			tip( "Off: a single run that ends at the last gate." );
			if ( ImGui::Checkbox( "Start in the plane", &plane ) )
				change( false, [ & ] { course.plane = plane; } );
			if ( course.gates.size() < 2 )
				ImGui::TextColored( muted, "Fewer than two gates: a free drive." );
			if ( course.gates.empty() && course.pickups.empty() )
			{
				if ( primary( "Add example course", true, { -1, 0 } ) )
					example();
				tip( "O" );
				return;
			}
			ImGui::SeparatorText( "Gates in order" );
			int remove = -1, swap = -1;
			for ( int i = 0; i < static_cast<int>( course.gates.size() ); ++i )
			{
				ImGui::PushID( i );
				char label[ 32 ];
				std::snprintf( label, sizeof( label ), "Gate %d   %.0f m", i + 1, course.gates[ i ].radius );
				const Pick p{ Kind::Gate, static_cast<uint32_t>( i ) };
				const float w = ImGui::GetContentRegionAvail().x - 92;
				if ( ImGui::Selectable( label, chosen( p ), 0, { w, 0 } ) )
					selected = { p };
				ImGui::SameLine();
				ImGui::BeginDisabled( i == 0 );
				if ( ImGui::ArrowButton( "up", ImGuiDir_Up ) )
					swap = i - 1;
				ImGui::EndDisabled();
				ImGui::SameLine( 0, 3 );
				ImGui::BeginDisabled( i + 1 == static_cast<int>( course.gates.size() ) );
				if ( ImGui::ArrowButton( "down", ImGuiDir_Down ) )
					swap = i;
				ImGui::EndDisabled();
				ImGui::SameLine( 0, 3 );
				if ( ImGui::SmallButton( "x" ) )
					remove = i;
				ImGui::PopID();
			}
			if ( swap >= 0 )
				change( false,
				        [ & ]
				        {
					        std::swap( course.gates[ swap ], course.gates[ swap + 1 ] );
					        selected.clear();
				        } );
			if ( remove >= 0 )
			{
				selected = { { Kind::Gate, static_cast<uint32_t>( remove ) } };
				erase();
			}
			std::array<int, std::size( items )> count{};
			for ( const auto& p : course.pickups )
				++count[ static_cast<size_t>( p.kind ) ];
			ImGui::SeparatorText( "Pickups" );
			for ( size_t i = 0; i < count.size(); ++i )
				if ( count[ i ] )
					ImGui::Text( "%d x %s", count[ i ], items[ i ].label );
			if ( ImGui::Button( "Clear course" ) )
				change( false,
				        [ & ]
				        {
					        course = MapCourse{};
					        selected.clear();
				        } );
		}

		void mapTab()
		{
			ImGui::SetNextItemWidth( -1 );
			const bool typed = ImGui::InputText( "##title", title, sizeof( title ) );
			if ( typed )
			{
				std::string text;
				for ( const char c : std::string_view( title ) )
					if ( c >= 32 && c < 127 )
						text += c;
				live( true, false, [ & ] { edit.title = text; } );
			}
			if ( !ImGui::IsItemActive() )
				std::snprintf( title, sizeof( title ), "%s", edit.title.c_str() );
			const char* base = edit.space == spaces[ 1 ] ? spaceNames[ 1 ] : spaceNames[ 0 ];
			ImGui::TextColored( muted, "%s%s", edit.blank ? "Empty level" : base, dirty ? "   /   unsaved" : "" );
			ImGui::Text( "%zu objects   /   %zu gates", edit.objects.size(), edit.course.gates.size() );
			const float half = ( ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x ) / 2;
			if ( primary( "Save", true, { half, 0 } ) )
				save();
			ImGui::SameLine();
			if ( ImGui::Button( "Save as...", { -1, 0 } ) )
				saveAs();
			ImGui::SeparatorText( "New" );
			ImGui::SetNextItemWidth( half );
			ImGui::Combo( "##size", &groundSize,
			              "200 m ground\0"
			              "400 m ground\0"
			              "800 m ground\0" );
			ImGui::SameLine();
			if ( ImGui::Button( "Empty map", { -1, 0 } ) )
				request( Next::Blank );
			for ( int i = 0; i < 2; ++i )
			{
				if ( i )
					ImGui::SameLine();
				if ( ImGui::Button( i ? "Copy of Cave" : "Copy of Saharr", { i ? -1.f : half, 0 } ) )
					request( Next::Original, i );
			}
			ImGui::SeparatorText( "Saved maps" );
			bool any = false;
			for ( int i = 0; i < static_cast<int>( slots.size() ); ++i )
			{
				const auto& s = slots[ i ];
				if ( !s.used )
					continue;
				any = true;
				ImGui::PushID( i );
				ImGui::BeginDisabled( !s.error.empty() );
				if ( ImGui::Button( "Open" ) )
					request( Next::Load, i + 1 );
				ImGui::EndDisabled();
				ImGui::SameLine( 0, 4 );
				if ( ImGui::Button( "x" ) )
				{
					target = i + 1;
					ask = Ask::Delete;
				}
				ImGui::SameLine();
				if ( s.error.empty() )
					ImGui::TextColored( i + 1 == slot ? gold : aqua, "%d  %s", i + 1, s.title.c_str() );
				else
				{
					ImGui::TextColored( coral, "%d  Unreadable", i + 1 );
					tip( s.error.c_str() );
				}
				ImGui::PopID();
			}
			if ( !any )
				ImGui::TextColored( muted, "None yet." );
		}

		void panel( float width, float height, float top )
		{
			const float w = std::clamp( width * .29f, 272.f, 350.f );
			ImGui::SetNextWindowPos( { width - w, top } );
			ImGui::SetNextWindowSize( { w, height - top } );
			ImGui::PushStyleVar( ImGuiStyleVar_WindowRounding, 0.f );
			ImGui::PushStyleVar( ImGuiStyleVar_WindowPadding, ImVec2( 10, 8 ) );
			ImGui::Begin( "##studio_panel", nullptr, fixed );
			ImGui::PopStyleVar( 2 );
			if ( ImGui::BeginTabBar( "##tabs" ) )
			{
				if ( ImGui::BeginTabItem( "Map" ) )
				{
					mapTab();
					ImGui::EndTabItem();
				}
				if ( ImGui::BeginTabItem( "Models" ) )
				{
					modelsTab();
					ImGui::EndTabItem();
				}
				if ( ImGui::BeginTabItem( "Item", nullptr,
				                          std::exchange( showSelection, false ) ? ImGuiTabItemFlags_SetSelected : 0 ) )
				{
					selectionTab();
					ImGui::EndTabItem();
				}
				if ( ImGui::BeginTabItem( "Course" ) )
				{
					courseTab();
					ImGui::EndTabItem();
				}
				ImGui::EndTabBar();
			}
			ImGui::End();
			// Status sits clear of the panel and never takes the mouse.
			ImGui::SetNextWindowPos( { 10, height - 8 }, 0, { 0, 1 } );
			ImGui::SetNextWindowSizeConstraints( { 0, 0 }, { width - w - 20, height } );
			ImGui::SetNextWindowBgAlpha( .8f );
			ImGui::Begin( "##studio_status", nullptr,
			              fixed | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_AlwaysAutoResize );
			ImGui::PushTextWrapPos( width - w - 34 );
			if ( !note.empty() && ImGui::GetTime() < noteUntil )
				ImGui::TextColored( noteBad ? coral : gold, "%s", note.c_str() );
			ImGui::TextColored( muted, brush == Brush::None
			                               ? "Right-drag look   WASD fly   Q/E down/up   Shift fast   Wheel zoom"
			                               : "Click to place   R turn   Right-click or Esc to stop" );
			ImGui::PopTextWrapPos();
			ImGui::End();
		}

		void dialogs( float width, float height )
		{
			constexpr const char* name = "##studio_ask";
			if ( ask != Ask::None && !ImGui::IsPopupOpen( name ) )
				ImGui::OpenPopup( name );
			ImGui::SetNextWindowPos( { width / 2, height / 2 }, ImGuiCond_Always, { .5f, .5f } );
			ImGui::SetNextWindowSize( { std::min( 400.f, width - 40 ), 0 } );
			if ( !ImGui::BeginPopupModal( name, nullptr,
			                              ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
			                                  ImGuiWindowFlags_NoMove ) )
				return;
			const bool enter =
			    ImGui::IsKeyPressed( ImGuiKey_Enter, false ) || ImGui::IsKeyPressed( ImGuiKey_KeypadEnter, false );
			const auto cancel = [ & ]
			{
				ask = Ask::None;
				next = Next::None;
			};
			switch ( ask )
			{
				case Ask::None:
					break;
				case Ask::Unsaved:
					ImGui::TextColored( gold, "Save changes to %s?", edit.title.c_str() );
					if ( primary( "Save" ) || enter )
						save();
					ImGui::SameLine();
					if ( ImGui::Button( "Discard" ) )
					{
						dirty = false;
						resume();
					}
					ImGui::SameLine();
					if ( ImGui::Button( "Cancel" ) )
						cancel();
					break;
				case Ask::SaveAs:
				{
					ImGui::TextColored( gold, "Save as" );
					ImGui::TextColored( muted, "Press 1-9 or click a slot. Enter uses the marked one." );
					int to = enter ? target : 0;
					if ( ImGui::BeginChild( "slots", { 0, std::min( 250.f, height - 190 ) }, ImGuiChildFlags_Borders ) )
					{
						for ( int i = 1; i <= static_cast<int>( slots.size() ); ++i )
						{
							const auto& s = slots[ i - 1 ];
							const std::string label = std::to_string( i ) + "   " +
							                          ( !s.used           ? "Empty"
							                            : s.error.empty() ? s.title
							                                              : "Unreadable file" ) +
							                          "##" + std::to_string( i );
							if ( ImGui::Selectable( label.c_str(), i == target ) )
								to = i;
							if ( i < 10 && ImGui::IsKeyPressed( static_cast<ImGuiKey>( ImGuiKey_0 + i ), false ) )
								to = i;
						}
					}
					ImGui::EndChild();
					if ( ImGui::Button( "Cancel" ) )
						cancel();
					else if ( to )
						choose( to );
					break;
				}
				case Ask::Overwrite:
					ImGui::TextWrapped( "Slot %d holds \"%s\". Replace it?", target,
					                    slots.at( target - 1 ).title.c_str() );
					if ( ImGui::Button( "Replace" ) )
					{
						if ( store( target ) )
							resume();
						else
							cancel();
					}
					ImGui::SameLine();
					if ( primary( "Choose another" ) )
						saveAs();
					break;
				case Ask::Delete:
					ImGui::TextWrapped( "Delete \"%s\" from slot %d? This cannot be undone.",
					                    slots.at( target - 1 ).title.c_str(), target );
					if ( ImGui::Button( "Delete" ) )
					{
						attempt(
						    [ & ]
						    {
							    library->remove( target );
							    if ( slot == target )
							    {
								    slot = 0;
								    dirty = true;
							    } // the open copy is now the only one
							    slots = library->slots();
						    } );
						cancel();
					}
					ImGui::SameLine();
					if ( primary( "Keep" ) )
						cancel();
					break;
			}
			if ( ask == Ask::None )
				ImGui::CloseCurrentPopup();
			ImGui::EndPopup();
		}

		void testStrip( float width )
		{
			ImGui::SetNextWindowPos( { width / 2, ImGui::GetIO().DisplaySize.y * .16f }, ImGuiCond_Always, { .5f, 0 } );
			ImGui::SetNextWindowBgAlpha( .86f );
			ImGui::Begin( "##studio_test", nullptr,
			              fixed | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoFocusOnAppearing );
			ImGui::AlignTextToFramePadding();
			ImGui::TextColored( gold, "%s", edit.title.c_str() );
			ImGui::SameLine();
			if ( primary( "Back to editor   F7" ) )
				stop();
			ImGui::End();
		}

		void stop()
		{
			running = false;
			queued = MapStage::Kind::Preview;
			if ( pilotSeen )
				lookAtPilot( pilot, pilotYaw ); // carry on editing where the drive ended
		}
	};

	MapStudio::MapStudio( const Path& data ) : state( std::make_unique<State>( data ) ) {}

	MapStudio::~MapStudio() = default;

	bool MapStudio::active() const
	{
		return state->library != nullptr;
	}

	bool MapStudio::testing() const
	{
		return state->running;
	}

	const MapEdit* MapStudio::document() const
	{
		return state->library ? &state->edit : nullptr;
	}

	void MapStudio::open( const Frame& f )
	{
		auto& s = *state;
		if ( s.library )
			return;
		if ( std::find( std::begin( spaces ), std::end( spaces ), f.space ) == std::end( spaces ) )
			throw std::runtime_error( "The map kit opens from Saharr or Cave." );
		auto library = std::make_unique<MapLibrary>( s.data );
		auto edit = library->original( f.space );
		auto slots = library->slots();
		s.library = std::move( library );
		s.slots = std::move( slots );
		s.home = f.space;
		s.setDocument( std::move( edit ), 0 );
		// The unedited shipped map is already on screen, unless a restore is still due.
		const bool pending = s.queued == MapStage::Kind::Restore;
		s.queued.reset();
		s.stale = s.staged = pending;
		s.categories = { "All models" };
		for ( const auto& m : s.library->models() )
			if ( std::find( s.categories.begin(), s.categories.end(), m.category ) == s.categories.end() )
				s.categories.push_back( m.category );
		std::sort( s.categories.begin() + 1, s.categories.end() );
		s.category = 0;
		s.filter[ 0 ] = s.imageFilter[ 0 ] = 0;
		s.model = s.library->model( MapShape::Box );
		s.refilter();
		s.lookAtPilot( f.player, f.heading );
		s.view = s.cam;
		s.ask = State::Ask::None;
		s.next = State::Next::None;
		s.closing = s.looking = s.armed = false;
		s.say( "Map kit. The town stays untouched; edits live in your own saves." );
	}

	void MapStudio::close()
	{
		auto& s = *state;
		if ( !s.library )
			return;
		State fresh( s.data );
		if ( s.staged )
		{
			fresh.queued = MapStage::Kind::Restore;
			fresh.home = std::move( s.home );
		}
		s = std::move( fresh );
	}

	void MapStudio::stopTest()
	{
		if ( state->running )
			state->stop();
	}

	bool MapStudio::escape()
	{
		auto& s = *state;
		if ( !s.library )
			return false;
		if ( s.running )
		{
			s.stop();
			return true;
		}
		if ( s.ask != State::Ask::None )
		{
			s.ask = State::Ask::None;
			s.next = State::Next::None;
			return true;
		}
		if ( s.drag && s.before )
		{ // abandon the pull, keeping no undo step
			s.edit = std::move( *s.before );
			s.before.reset();
			s.drag.reset();
			s.stale = true;
			return true;
		}
		if ( s.brush != State::Brush::None )
		{
			s.brush = State::Brush::None;
			return true;
		}
		if ( !s.selected.empty() )
		{
			s.selected.clear();
			return true;
		}
		s.request( State::Next::Close );
		if ( !s.closing )
			return true;
		close();
		return false;
	}

	void MapStudio::update( Frame& f )
	{
		auto& s = *state;
		if ( !s.library || s.running )
			return;
		if ( std::exchange( s.measuring, false ) )
			s.cost = std::chrono::duration<float>( Clock::now() - s.began ).count();
		s.view = s.cam;
		f.mode = "editor";
		f.vehicle = "avatar";
		f.editing = true;
		f.space = s.edit.space;
		f.camera = s.cam.position;
		f.focus = s.cam.position + s.cam.forward();
		f.heading = s.cam.yaw;
		f.speed = 0;
		f.target = -1;
		f.gates.clear();
		f.message.clear();
		f.result.clear();
		f.notice.clear();
		f.actors.clear();
		const auto show = [ & ]( const char* model, Vec3 at, float yaw )
		{
			Actor a;
			a.model = model;
			a.position = at;
			a.yaw = yaw;
			f.actors.push_back( std::move( a ) );
		};
		show( "avatar", s.edit.spawn, s.edit.spawnYaw );
		for ( const auto& p : s.edit.course.pickups )
			show( items[ static_cast<size_t>( p.kind ) ].model, p.position, p.yaw );
	}

	bool MapStudio::draw( const Frame& f )
	{
		auto& s = *state;
		if ( !s.library )
			return false;
		const auto size = ImGui::GetIO().DisplaySize;
		if ( size.x <= 0 || size.y <= 0 )
			return true;
		const Palette palette;
		if ( s.running )
		{
			s.pilot = f.player;
			s.pilotYaw = f.heading;
			s.pilotSeen = true;
			s.testStrip( size.x );
			return true;
		}
		s.view.width = s.cam.width = size.x;
		s.view.height = s.cam.height = size.y;
		s.shortcuts();
		s.flight();
		s.viewport( *ImGui::GetBackgroundDrawList() );
		const float top = s.toolbar( size.x );
		s.panel( size.x, size.y, top );
		s.dialogs( size.x, size.y );
		if ( s.before && !s.drag && !ImGui::IsAnyItemActive() )
			s.commit();
		if ( s.closing )
			close();
		return active();
	}

	std::optional<MapStage> MapStudio::takeStage()
	{
		auto& s = *state;
		if ( s.queued == MapStage::Kind::Restore )
		{
			s.queued.reset();
			MapStage stage;
			stage.kind = MapStage::Kind::Restore;
			stage.space = s.home;
			stage.scene = loadScene( s.data / ( s.home + ".scene" ) );
			return stage;
		}
		if ( !s.library )
			return std::nullopt;
		if ( !s.queued )
		{
			if ( !s.stale )
				return std::nullopt;
			// While something is held, only small maps rebuild; big ones wait for
			// release and show the outline meanwhile.
			if ( s.before && ( !s.cost || *s.cost > .05f || Clock::now() - s.began < std::chrono::milliseconds( 80 ) ) )
				return std::nullopt;
		}
		const auto kind = s.queued.value_or( MapStage::Kind::Preview );
		s.queued.reset();
		s.stale = false;
		s.began = Clock::now();
		MapStage stage;
		try
		{
			stage.scene = s.library->compose( s.edit );
		}
		catch ( const std::exception& e )
		{
			s.say( e.what(), true );
			return std::nullopt;
		}
		stage.kind = kind;
		stage.space = s.edit.space;
		stage.title = s.edit.title;
		stage.spawn = s.edit.spawn;
		stage.yaw = s.edit.spawnYaw;
		stage.course = s.edit.course;
		s.staged = s.measuring = true;
		s.running = kind == MapStage::Kind::Play;
		return stage;
	}

	void MapStudio::failed( const std::string& message )
	{
		auto& s = *state;
		s.say( message, true );
		// Park the pilot again after a refused start. A refused preview is not
		// retried until the next edit, or it would fail every frame.
		if ( std::exchange( s.running, false ) )
			s.queued = MapStage::Kind::Preview;
	}

	void MapStudio::apply( Game& game )
	{
		auto stage = takeStage();
		if ( !stage )
			return;
		std::string error;
		try
		{
			game.replaceScene( std::move( stage->scene ), stage->space, stage->kind == MapStage::Kind::Restore );
			error = track::apply( game, *stage );
		}
		catch ( const std::exception& e )
		{
			if ( stage->kind == MapStage::Kind::Restore )
				throw;
			error = e.what();
		}
		if ( error.empty() )
			return;
		if ( stage->kind == MapStage::Kind::Restore )
			throw std::runtime_error( error );
		failed( error );
	}
}

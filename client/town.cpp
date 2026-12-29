#include "town.hpp"
#include "effects.hpp"
#include "game.hpp"
#include <DirectXCollision.h>
#include <imgui.h>
#include <algorithm>
#include <cmath>
#include <cstdio>

namespace sky
{
	enum class TownSpot : unsigned char
	{
		ground,
		pilot,
		endo,
		arix,
		lists
	};

	namespace
	{
		using Spot = TownSpot;
		constexpr ImVec4 gold{ 1.f, .81f, .34f, 1.f }, aqua{ .34f, .91f, .83f, 1.f };
		constexpr ImU32 navy = IM_COL32( 5, 21, 33, 238 ), amber = IM_COL32( 255, 206, 87, 255 );
		// PlayerAvatar.enterWorld sets maxDistance; User.setVehicle clears the NPC caps.
		constexpr float reach = 10.f;

		Spot identify( const Actor& actor )
		{
			if ( actor.scale <= 0 )
				return Spot::ground;
			if ( actor.pilot )
				return Spot::pilot;
			if ( actor.model == "vendor" )
				return Spot::endo;
			if ( actor.model == "vendor_human" )
				return Spot::arix;
			if ( actor.model == "console" )
				return Spot::lists;
			return Spot::ground;
		}

		const char* name( Spot spot )
		{
			switch ( spot )
			{
				case Spot::pilot:
					return "Pilot";
				case Spot::endo:
					return "Endo";
				case Spot::arix:
					return "Arix";
				case Spot::lists:
					return "Lists Console";
				default:
					return "Town";
			}
		}

		float distance2( Vec3 a, Vec3 b )
		{
			const float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
			return x * x + y * y + z * z;
		}

		// Two Endos share one shop. Never retain pointers into the previous snapshot.
		const Actor* nearest( const Frame& f, Spot kind )
		{
			const Actor* best = nullptr;
			for ( const auto& a : f.actors )
			{
				if ( identify( a ) != kind )
					continue;
				if ( !best || distance2( a.position, f.player ) < distance2( best->position, f.player ) )
					best = &a;
			}
			return best;
		}

		struct Target
		{
			Spot spot = Spot::ground;
			ImVec2 label;
		};

		Target pick( Game& game, const Frame& f, float x, float y )
		{
			using namespace DirectX;
			const auto size = ImGui::GetIO().DisplaySize;
			if ( x < 0 || y < 0 || x >= size.x || y >= size.y )
				return {};
			const View view( f, size.x, size.y );
			const auto dir = view.ray( x, y );
			const auto eye = XMVectorSet( view.eye.x, view.eye.y, view.eye.z, 0 );
			const auto ray = XMVectorSet( dir.x, dir.y, dir.z, 0 );
			float first = 4800.f;
			Target hit;
			for ( const auto& a : f.actors )
			{
				const Spot kind = identify( a );
				if ( kind == Spot::ground || ( a.pilot && f.insidePilot() ) )
					continue;
				if ( kind != Spot::pilot )
				{
					if ( f.vehicle != "avatar" || distance2( a.position, f.player ) > reach * reach )
						continue;
					if ( kind != Spot::lists && blocksPilot( f, a ) )
						continue;
				}
				// The outlying shopkeepers are rolled in the recovered placements.
				// Transform the whole pick volume, not just the label/feet position.
				XMFLOAT3 half{ .46f, 1.f, .38f };
				if ( kind == Spot::endo )
					half = { .78f, 1.128f, .62f };
				if ( kind == Spot::arix )
					half = { .48f, 1.269f, .38f };
				if ( kind == Spot::lists )
					half = { 1.14f, 1.532f, .60f };
				if ( kind == Spot::pilot && f.vehicle != "avatar" )
					half = { 1.2f, 1.f, 1.7f };
				const auto rot = XMQuaternionRotationRollPitchYaw( -a.pitch, a.yaw, -a.roll );
				const auto rise = XMVector3Rotate( XMVectorSet( 0, half.y * a.scale, 0, 0 ), rot );
				const auto center = XMVectorAdd( XMVectorSet( a.position.x, a.position.y, a.position.z, 0 ), rise );
				BoundingOrientedBox box;
				XMStoreFloat3( &box.Center, center );
				XMStoreFloat4( &box.Orientation, rot );
				box.Extents = { half.x * a.scale, half.y * a.scale, half.z * a.scale };
				float t;
				if ( !box.Intersects( eye, ray, t ) || t < .12f || t >= first )
					continue;
				first = t;
				hit.spot = kind;
				XMFLOAT3 top;
				XMStoreFloat3( &top, XMVectorAdd( center, rise ) );
				float depth;
				if ( !view.project( { top.x, top.y, top.z }, hit.label.x, hit.label.y, depth ) )
					hit.label = { x, y };
			}
			if ( hit.spot != Spot::ground && hit.spot != Spot::pilot )
			{
				const Vec3 end{ view.eye.x + dir.x * first, view.eye.y + dir.y * first, view.eye.z + dir.z * first };
				float wall;
				if ( game.collision().ray( view.eye, end, wall ) )
					return {};
			}
			return hit;
		}

		void badge( const Target& hit )
		{
			if ( hit.spot == Spot::ground || hit.spot == Spot::pilot )
				return;
			char text[ 96 ];
			std::snprintf( text, sizeof( text ), "%s    /    LMB  %s    /    RMB  Actions", name( hit.spot ),
			               hit.spot == Spot::lists ? "Races" : "Buy & sell" );
			const auto extent = ImGui::CalcTextSize( text ), size = ImGui::GetIO().DisplaySize;
			const float x =
			    std::clamp( hit.label.x - extent.x * .5f, 16.f, std::max( 16.f, size.x - extent.x - 16.f ) );
			const float y = std::clamp( hit.label.y - extent.y - 20, 12.f, std::max( 12.f, size.y - extent.y - 12.f ) );
			auto* draw = ImGui::GetBackgroundDrawList();
			draw->AddRectFilled( { x - 10, y - 6 }, { x + extent.x + 10, y + extent.y + 6 }, navy, 6 );
			draw->AddText( { x, y }, amber, text );
		}

		void direction( const Frame& f, Spot kind, const Actor& goal )
		{
			const Vec3 p = goal.position;
			const float distance = std::sqrt( distance2( p, f.player ) );
			char text[ 80 ];
			// The two shops in the south have overlapping 10 m ranges. G only
			// opens the nearest, so direct players to the named tab when needed.
			const char* action = "";
			if ( distance <= reach )
			{
				if ( f.vehicle != "avatar" )
					action = "   /   E  Dismount";
				else if ( kind == Spot::lists )
					action = "   /   L  Races";
				else
					action = Town::nearestVendor( f ) == ( kind == Spot::endo ? 0 : 1 ) ? "   /   G  Shop"
					                                                                    : "   /   RMB  Shops";
			}
			std::snprintf( text, sizeof( text ), "%s    %.1f m%s", name( kind ), distance, action );
			const auto size = ImGui::GetIO().DisplaySize, extent = ImGui::CalcTextSize( text );
			const float x = ( size.x - extent.x - 34 ) * .5f, y = 88 * std::min( size.x / 1280.f, size.y / 720.f ) + 10;
			auto* draw = ImGui::GetBackgroundDrawList();
			draw->AddRectFilled( { x - 6, y - 16 }, { x + extent.x + 44, y + 16 }, navy, 7 );
			draw->AddText( { x + 34, y - extent.y * .5f }, amber, text );
			if ( distance < .5f )
				draw->AddCircleFilled( { x + 12, y }, 5, amber );
			else
			{
				const float angle = std::atan2( p.x - f.player.x, p.z - f.player.z ) - f.heading;
				const float s = std::sin( angle ), c = std::cos( angle );
				draw->AddTriangleFilled( { x + 12 + 11 * s, y - 11 * c }, { x + 12 - 7 * s + 7 * c, y + 7 * c + 7 * s },
				                         { x + 12 - 7 * s - 7 * c, y + 7 * c - 7 * s }, amber );
			}
		}
	} // namespace

	int Town::nearestVendor( const Frame& f )
	{
		if ( f.mode != "world" || f.custom || f.vehicle != "avatar" )
			return -1;
		float best = reach * reach;
		int vendor = -1;
		for ( const auto& a : f.actors )
		{
			const auto kind = identify( a );
			if ( kind != Spot::endo && kind != Spot::arix )
				continue;
			const float d = distance2( a.position, f.player );
			if ( d <= best )
			{
				best = d;
				vendor = kind == Spot::endo ? 0 : 1;
			}
		}
		return vendor;
	}

	int Town::use( Game& game, const Frame& f, float x, float y ) const
	{
		if ( f.mode != "world" || f.custom || f.vehicle != "avatar" )
			return 0;
		switch ( pick( game, f, x, y ).spot )
		{
			case Spot::endo:
				return 2;
			case Spot::arix:
				return 3;
			case Spot::lists:
				return 5;
			default:
				return 0;
		}
	}

	void Town::hint( Game& game, const Frame& f ) const
	{
		if ( f.mode != "world" || f.custom )
			return;
		if ( guide != Spot::ground && guidePilot == f.name )
		{
			if ( const auto* goal = nearest( f, guide ) )
				direction( f, guide, *goal );
		}
		if ( f.vehicle == "avatar" )
		{
			const auto p = ImGui::GetMousePos();
			badge( pick( game, f, p.x, p.y ) );
		}
	}

	void Town::reset()
	{
		choice = 0;
		opening = false;
		page = Page::world;
		selected = Spot::ground;
		error.clear();
	}

	void Town::open( float x, float y )
	{
		reset();
		anchorX = x;
		anchorY = y;
		opening = true;
	}

	bool Town::draw( Game& game, const Frame& f )
	{
		if ( f.mode != "world" || f.custom )
			return false;
		const auto size = ImGui::GetIO().DisplaySize;
		const float w = 360, h = std::min( 326.f, size.y - 16 );
		const float x = anchorX + w + 24 <= size.x ? anchorX + 16 : anchorX - w - 16;
		ImGui::SetNextWindowPos( { std::clamp( x, 8.f, std::max( 8.f, size.x - w - 8 ) ),
		                           std::clamp( anchorY - 40, 8.f, std::max( 8.f, size.y - h - 8 ) ) } );
		ImGui::SetNextWindowSize( { w, h } );
		if ( opening )
		{
			selected = pick( game, f, anchorX, anchorY ).spot;
			ImGui::SetNextWindowFocus();
		}
		bool keep = true;
		if ( ImGui::Begin( "Town    /    Actions", &keep,
		                   ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
		                       ImGuiWindowFlags_NoSavedSettings ) )
		{
			if ( !opening && ( ImGui::IsMouseClicked( ImGuiMouseButton_Right ) ||
			                   ( ImGui::IsMouseClicked( ImGuiMouseButton_Left ) && !ImGui::IsWindowHovered() ) ) )
				keep = false;
			const float width = ImGui::GetContentRegionAvail().x;
			const float gap = ImGui::GetStyle().ItemSpacing.x;
			const ImVec2 half{ ( width - gap ) * .5f, 30 };
			const bool foot = f.vehicle == "avatar";
			const auto button = [ & ]( const char* label, bool enabled = true )
			{
				ImGui::BeginDisabled( !enabled );
				const bool pressed = ImGui::Button( label, half );
				ImGui::EndDisabled();
				return pressed;
			};
			const auto choose = [ & ]( int result )
			{
				choice = result;
				keep = false;
			};
			const auto command = [ & ]( const char* request )
			{
				error = game.command( request );
				if ( error.empty() )
					choose( 0 );
			};
			if ( page == Page::world )
			{
				const Actor* target = nullptr;
				for ( Spot kind : { Spot::pilot, Spot::endo, Spot::arix, Spot::lists } )
				{
					const auto* site = nearest( f, kind );
					if ( kind != Spot::pilot )
						ImGui::SameLine();
					ImGui::BeginDisabled( !site );
					const bool active = selected == kind;
					if ( active )
						ImGui::PushStyleColor( ImGuiCol_Button, ImVec4{ .09f, .37f, .42f, 1 } );
					if ( ImGui::Button( kind == Spot::lists ? "Lists" : name( kind ),
					                    { ( width - gap * 3 ) / 4, 30 } ) )
					{
						selected = kind;
						error.clear();
					}
					if ( active )
						ImGui::PopStyleColor();
					ImGui::EndDisabled();
					if ( selected == kind )
						target = site;
				}
				if ( target && selected != Spot::pilot )
				{
					const float distance = std::sqrt( distance2( target->position, f.player ) );
					const bool ready = foot && distance <= reach;
					const bool console = selected == Spot::lists;
					ImGui::TextColored( gold, "%s%s    /    %.1f m", name( selected ), console ? "" : "  (Shopkeeper)",
					                    distance );
					if ( console )
					{
						if ( button( "Tent City solo", ready ) )
							command( "track|console|race_1" );
						ImGui::SameLine();
						if ( button( "The Tunnels solo", ready ) )
							command( "track|console|race_2" );
						if ( button( "Scores & ghosts", ready ) )
							choose( 5 );
					}
					else
					{
						if ( button( "Buy & sell", ready ) )
							choose( selected == Spot::endo ? 2 : 3 );
					}
					ImGui::SameLine();
					const bool guiding = guide == selected && guidePilot == f.name;
					if ( button( guiding ? "Stop guiding" : "Guide me" ) )
					{
						guide = guiding ? Spot::ground : selected;
						guidePilot = f.name;
						choose( 0 );
					}
					if ( !ready )
						ImGui::TextDisabled( foot ? "Approach within 10 m to interact." : "Dismount to interact." );
					else if ( !console )
						ImGui::TextDisabled( "Trade clothes and gear for gold." );
				}
				else
				{
					ImGui::TextColored( gold, "%s    /    %s    /    %lld gold",
					                    selected == Spot::pilot ? "Pilot" : "Town", f.name.c_str(), f.gold );
					if ( button( foot ? "Ride bike    B" : "Dismount    E" ) )
					{
						game.action( foot ? "mount" : "dismount" );
						choose( 0 );
					}
					ImGui::SameLine();
					if ( button( foot ? "Return home" : "Transform    Q" ) )
					{
						game.action( foot ? "home" : "plane" );
						choose( 0 );
					}
					const int vendor = nearestVendor( f );
					ImGui::BeginDisabled( vendor < 0 );
					if ( ImGui::Button( vendor < 0    ? "No shop in reach"
					                    : vendor == 0 ? "Shop at Endo's    G"
					                                  : "Shop at Arix's    G",
					                    { width, 30 } ) )
						choose( vendor + 2 );
					ImGui::EndDisabled();
				}
				ImGui::Separator();
				if ( button( "Inventory    I", foot ) )
					choose( 1 );
				ImGui::SameLine();
				if ( button( "Community    H" ) )
					choose( 4 );
				if ( button( "Gestures", foot ) )
				{
					page = Page::gestures;
					error.clear();
				}
				ImGui::SameLine();
				if ( button( "Races    L" ) )
					choose( 5 );
				if ( button( "Options" ) )
				{
					const auto rows = game.query( "town" );
					sound = rows.front()[ 1 ] == "On";
					page = Page::options;
					error.clear();
				}
				ImGui::SameLine();
				if ( button( "Resume" ) )
					choose( 0 );
			}
			else if ( page == Page::gestures )
			{
				ImGui::TextColored( aqua, "Gestures    /    %s", f.name.c_str() );
				ImGui::Separator();
				if ( button( "Take a bow" ) )
					command( "town|gesture|bowing001" );
				ImGui::SameLine();
				if ( button( "Wave hello" ) )
					command( "town|gesture|wave001" );
				if ( button( "Fist pump" ) )
					command( "town|gesture|fistpump001" );
				ImGui::SameLine();
				if ( button( "Defeat" ) )
					command( "town|gesture|defeat001" );
				if ( ImGui::Button( "Back", { width, 30 } ) )
				{
					page = Page::world;
					error.clear();
				}
			}
			else if ( page == Page::options )
			{
				ImGui::TextColored( aqua, "Options" );
				ImGui::Separator();
				if ( button( sound ? "Turn sound off" : "Turn sound on" ) )
				{
					error = game.command( sound ? "town|sound|Off" : "town|sound|On" );
					if ( error.empty() )
						sound = !sound;
				}
				ImGui::SameLine();
				if ( button( "Controls    F1" ) )
					choose( 6 );
				if ( button( "Change pilot" ) )
					choose( 7 );
				ImGui::SameLine();
				if ( button( "Quit game" ) )
					page = Page::quit;
				if ( ImGui::Button( "Back", { width, 30 } ) )
				{
					page = Page::world;
					error.clear();
				}
			}
			else
			{
				ImGui::TextColored( gold, "Quit the game?" );
				ImGui::Separator();
				if ( button( "Keep playing" ) )
					page = Page::options;
				ImGui::SameLine();
				if ( button( "Quit" ) )
					choose( 8 );
			}
			if ( !error.empty() )
				ImGui::TextWrapped( "%s", error.c_str() );
		}
		ImGui::End();
		opening = false;
		return keep;
	}
} // namespace sky

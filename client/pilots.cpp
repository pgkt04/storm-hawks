#include "pilots.hpp"
#include "game.hpp"
#include <imgui.h>
#include <algorithm>
#include <span>
#include <utility>

namespace sky
{
	namespace
	{
		constexpr ImVec4 gold{ 1.f, .81f, .34f, 1.f }, aqua{ .34f, .91f, .83f, 1.f }, muted{ .62f, .74f, .80f, 1.f };
		constexpr ImVec4 warning{ 1.f, .56f, .45f, 1.f };
		constexpr const char* classes[] = { "Mechanic",   "Sharpshooter", "Leader",
		                                    "Technician", "Navigator",    "Alchemist" };
		constexpr const char* species[] = { "Human", "Merb", "Wallop" };
		constexpr const char* genders[] = { "Female", "Male" };
		constexpr const char* hairs[] = { "Bald", "Normal", "Mohawk" };
		constexpr const char* outfits[] = { "Civilian", "Armour", "Flightsuit" };
		// Wire names in Field order, as the bridge reports them.
		constexpr const char* fields[] = { "class",       "species",        "gender",        "hair",
		                                   "clothes",     "eyeColour",      "skinColour",    "hairColour1",
		                                   "hairColour2", "clothesColour1", "clothesColour2" };

		// CharCreationColours: evenly spaced stops, blended linearly over 0..255.
		constexpr ImU32 eyes[] = { IM_COL32( 255, 0, 0, 255 ), IM_COL32( 255, 0, 255, 255 ),
		                           IM_COL32( 0, 0, 255, 255 ), IM_COL32( 0, 255, 255, 255 ),
		                           IM_COL32( 0, 255, 0, 255 ), IM_COL32( 255, 255, 0, 255 ),
		                           IM_COL32( 255, 0, 0, 255 ) };
		constexpr ImU32 skin[] = { IM_COL32( 234, 213, 176, 255 ), IM_COL32( 158, 102, 78, 255 ),
		                           IM_COL32( 189, 170, 94, 255 ), IM_COL32( 234, 213, 176, 255 ) };
		constexpr ImU32 hair1[] = { IM_COL32( 244, 181, 94, 255 ), IM_COL32( 148, 63, 27, 255 ),
		                            IM_COL32( 17, 17, 17, 255 ),   IM_COL32( 223, 0, 0, 255 ),
		                            IM_COL32( 255, 167, 0, 255 ),  IM_COL32( 10, 175, 60, 255 ),
		                            IM_COL32( 0, 145, 187, 255 ),  IM_COL32( 40, 54, 147, 255 ),
		                            IM_COL32( 121, 38, 149, 255 ), IM_COL32( 223, 0, 0, 255 ) };
		constexpr ImU32 hair2[] = { IM_COL32( 249, 205, 115, 255 ), IM_COL32( 172, 86, 45, 255 ),
		                            IM_COL32( 63, 63, 91, 255 ),    IM_COL32( 252, 40, 10, 255 ),
		                            IM_COL32( 255, 238, 26, 255 ),  IM_COL32( 55, 213, 28, 255 ),
		                            IM_COL32( 27, 209, 209, 255 ),  IM_COL32( 27, 96, 209, 255 ),
		                            IM_COL32( 193, 56, 239, 255 ),  IM_COL32( 223, 0, 0, 255 ) };
		constexpr ImU32 cloth1[] = {
		    IM_COL32( 133, 83, 58, 255 ),  IM_COL32( 133, 117, 56, 255 ), IM_COL32( 235, 249, 250, 255 ),
		    IM_COL32( 98, 98, 98, 255 ),   IM_COL32( 198, 74, 74, 255 ),  IM_COL32( 198, 198, 74, 255 ),
		    IM_COL32( 74, 198, 74, 255 ),  IM_COL32( 74, 198, 198, 255 ), IM_COL32( 74, 74, 198, 255 ),
		    IM_COL32( 198, 74, 198, 255 ), IM_COL32( 198, 74, 74, 255 ) };
		constexpr ImU32 cloth2[] = {
		    IM_COL32( 107, 44, 44, 255 ),  IM_COL32( 107, 73, 42, 255 ),  IM_COL32( 182, 227, 232, 255 ),
		    IM_COL32( 40, 40, 40, 255 ),   IM_COL32( 132, 23, 23, 255 ),  IM_COL32( 131, 131, 22, 255 ),
		    IM_COL32( 22, 131, 22, 255 ),  IM_COL32( 22, 131, 131, 255 ), IM_COL32( 39, 39, 114, 255 ),
		    IM_COL32( 131, 22, 131, 255 ), IM_COL32( 132, 23, 23, 255 ) };
		constexpr std::span<const ImU32> palettes[] = { eyes, skin, hair1, hair2, cloth1, cloth2 };

		void label( const char* text )
		{
			ImGui::AlignTextToFramePadding();
			ImGui::TextColored( muted, "%s", text );
			ImGui::SameLine( 104 );
		}

		// Matches the names the bridge accepts, so typing cannot build a bad request.
		int nameFilter( ImGuiInputTextCallbackData* data )
		{
			const auto c = data->EventChar;
			const bool ok = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) ||
			                c == ' ' || c == '-' || c == '_' || c == '\'' || c == '.';
			return ok ? 0 : 1;
		}

		float footer( int lines )
		{
			return lines * ImGui::GetFrameHeightWithSpacing() + ImGui::GetStyle().ItemSpacing.y;
		}

		// Messages wrap to at most two lines at the narrowest panel width.
		float messageHeight( const std::string& text )
		{
			return text.empty() ? 0 : footer( 2 );
		}

		void message( const std::string& text )
		{
			if ( text.empty() )
				return;
			ImGui::PushStyleColor( ImGuiCol_Text, warning );
			ImGui::TextWrapped( "%s", text.c_str() );
			ImGui::PopStyleColor();
		}

		float half()
		{
			return ( ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x ) / 2;
		}
	}

	void Pilots::reset()
	{
		pilots.clear();
		archived.clear();
		draft = {};
		mode.clear();
		error.clear();
		stale = true;
		focusName = false;
		name[ 0 ] = 0;
	}

	void Pilots::refresh( Game& game )
	{
		const auto rows = game.query( "pilots" );
		pilots.clear();
		mode.clear();
		// Selection is not ready for the first moments of the menu; ask again.
		if ( rows.empty() )
			return;
		for ( const auto& row : rows )
		{
			if ( row[ 0 ] == "status" )
			{
				mode = row.at( 1 );
				selected = std::stoi( row.at( 2 ) );
				cap = std::stoi( row.at( 3 ) );
				facing = std::stoi( row.at( 4 ) );
				continue;
			}
			Pilot p{ row.at( 1 ), row.at( 2 ), std::stoi( row.at( 3 ) ), {} };
			for ( size_t i = 0; i < p.look.size(); ++i )
				p.look[ i ] = std::stoi( row.at( i + 4 ) );
			if ( row[ 0 ] == "draft" )
				draft = std::move( p );
			else
				pilots.push_back( std::move( p ) );
		}
		archived.clear();
		if ( mode.empty() )
			for ( const auto& r : game.query( "pilots|archived" ) )
				archived.push_back( r.at( 0 ) );
		stale = false;
	}

	bool Pilots::send( Game& game, const std::string& request )
	{
		error = game.command( "pilots|" + request );
		stale = true;
		return error.empty();
	}

	void Pilots::set( Game& game, Field field, int value )
	{
		draft.look[ field ] = value;
		send( game, std::string( "set|" ) + fields[ field ] + "|" + std::to_string( value ) );
	}

	void Pilots::cycle( Game& game, const char* text, Field field, const char* const* names, int count )
	{
		ImGui::PushID( text );
		label( text );
		const float arrow = ImGui::GetFrameHeight();
		const float left = ImGui::GetCursorPosX(), width = ImGui::GetContentRegionAvail().x;
		int step = 0;
		if ( ImGui::ArrowButton( "previous", ImGuiDir_Left ) )
			step = count - 1;
		const char* value = names[ std::clamp( draft.look[ field ], 0, count - 1 ) ];
		ImGui::SameLine( left + ( width - ImGui::CalcTextSize( value ).x ) / 2 );
		ImGui::TextUnformatted( value );
		ImGui::SameLine( left + width - arrow );
		if ( ImGui::ArrowButton( "next", ImGuiDir_Right ) )
			step = 1;
		if ( step )
			set( game, field, ( draft.look[ field ] + step ) % count );
		ImGui::PopID();
	}

	void Pilots::slider( Game& game, const char* text, Field field )
	{
		label( text );
		const auto stops = palettes[ field - Eyes ];
		const ImVec2 at = ImGui::GetCursorScreenPos();
		const float width = ImGui::GetContentRegionAvail().x, height = ImGui::GetFrameHeight();
		auto* canvas = ImGui::GetWindowDrawList();
		const float step = width / static_cast<float>( stops.size() - 1 );
		float x = at.x;
		for ( size_t i = 0; i + 1 < stops.size(); ++i, x += step )
			canvas->AddRectFilledMultiColor( { x, at.y + 4 }, { x + step, at.y + height - 4 }, stops[ i ],
			                                 stops[ i + 1 ], stops[ i + 1 ], stops[ i ] );
		ImGui::PushStyleColor( ImGuiCol_FrameBg, ImVec4{} );
		ImGui::PushStyleColor( ImGuiCol_FrameBgHovered, ImVec4{ 1, 1, 1, .10f } );
		ImGui::PushStyleColor( ImGuiCol_FrameBgActive, ImVec4{ 1, 1, 1, .16f } );
		ImGui::PushStyleColor( ImGuiCol_SliderGrab, ImVec4{ .93f, .97f, .98f, 1 } );
		ImGui::PushStyleColor( ImGuiCol_SliderGrabActive, gold );
		ImGui::SetNextItemWidth( width );
		int value = draft.look[ field ];
		ImGui::PushID( fields[ field ] );
		if ( ImGui::SliderInt( "##colour", &value, 0, 255, "", ImGuiSliderFlags_NoInput ) )
			set( game, field, value );
		ImGui::PopID();
		ImGui::PopStyleColor( 5 );
	}

	void Pilots::randomize( Game& game, bool everything )
	{
		auto below = [ & ]( int count )
		{
			return std::uniform_int_distribution<int>( 0, count - 1 )( random );
		};
		std::string request = "set";
		auto add = [ & ]( Field field, int value )
		{
			request += std::string( "|" ) + fields[ field ] + "|" + std::to_string( value );
		};
		const bool dressed = draft.item != 0;
		add( Eyes, below( 256 ) );
		add( Skin, below( 256 ) );
		// The original rolls both hair dyes as one shade.
		const int dye = below( 256 );
		add( Hair1, dye );
		add( Hair2, dye );
		add( Hair, below( 3 ) );
		if ( !dressed )
		{
			add( Cloth1, below( 256 ) );
			add( Cloth2, below( 256 ) );
			add( Clothes, below( 3 ) );
		}
		if ( everything )
		{
			add( Class, below( 6 ) );
			add( Gender, below( 2 ) );
		}
		send( game, request );
	}

	void Pilots::turntable( Game& game )
	{
		label( "Turn" );
		ImGui::SetNextItemWidth( -1 );
		if ( ImGui::SliderInt( "##turn", &facing, 0, 359, "%d deg", ImGuiSliderFlags_AlwaysClamp ) )
			send( game, "turn|" + std::to_string( facing ) );
	}

	void Pilots::roster( Game& game, bool& open )
	{
		ImGui::TextColored( gold, "Pilots" );
		ImGui::SameLine();
		ImGui::TextColored( muted, "%d saved", static_cast<int>( pilots.size() ) );
		const bool full = static_cast<int>( pilots.size() ) >= cap;
		ImGui::SameLine();
		ImGui::BeginDisabled( pilots.size() < 2 );
		if ( ImGui::SmallButton( "Archive" ) )
			ImGui::OpenPopup( "Archive pilot?" );
		ImGui::EndDisabled();
		if ( ImGui::BeginPopupModal( "Archive pilot?", nullptr, ImGuiWindowFlags_AlwaysAutoResize ) )
		{
			const auto& current = pilots.at( selected ).name;
			ImGui::Text( "Remove %s from the roster?", current.c_str() );
			ImGui::TextDisabled( "Their bag, gold and name are reserved for Restore." );
			if ( ImGui::Button( "Archive pilot" ) )
			{
				send( game, "archive|" + current );
				ImGui::CloseCurrentPopup();
			}
			ImGui::SameLine();
			if ( ImGui::Button( "Keep pilot" ) )
				ImGui::CloseCurrentPopup();
			ImGui::EndPopup();
		}
		if ( !archived.empty() && !full )
		{
			ImGui::SameLine();
			if ( ImGui::SmallButton( "Restore" ) )
				ImGui::OpenPopup( "Archived pilots" );
			if ( ImGui::BeginPopup( "Archived pilots" ) )
			{
				for ( const auto& entry : archived )
				{
					if ( ImGui::Selectable( entry.c_str() ) )
						send( game, "restore|" + entry );
				}
				ImGui::EndPopup();
			}
		}
		if ( ImGui::BeginChild( "roster", { 0, -footer( full ? 4 : 3 ) - messageHeight( error ) } ) )
		{
			const float line = ImGui::GetTextLineHeightWithSpacing();
			for ( int i = 0; i < static_cast<int>( pilots.size() ); ++i )
			{
				const auto& p = pilots[ i ];
				const auto& look = p.look;
				ImGui::PushID( i );
				const ImVec2 at = ImGui::GetCursorScreenPos();
				// A second click on the chosen pilot must not restart anything.
				if ( ImGui::Selectable( "##pilot", i == selected, 0, { 0, line * 2 + 6 } ) && i != selected )
					send( game, "select|" + std::to_string( i ) );
				auto* canvas = ImGui::GetWindowDrawList();
				const float right = at.x + ImGui::GetItemRectSize().x - 10;
				const std::string money = p.gold + " gold";
				const std::string about = std::string( classes[ look[ Class ] ] ) + "  /  " +
				                          species[ look[ Species ] ] + " " + genders[ look[ Gender ] ];
				canvas->AddText( { at.x + 10, at.y + 3 },
				                 ImGui::GetColorU32( i == selected ? gold : ImVec4{ .93f, .97f, .98f, 1 } ),
				                 p.name.c_str() );
				canvas->AddText( { right - ImGui::CalcTextSize( money.c_str() ).x, at.y + 3 },
				                 ImGui::GetColorU32( aqua ), money.c_str() );
				canvas->AddText( { at.x + 10, at.y + 3 + line }, ImGui::GetColorU32( muted ), about.c_str() );
				ImGui::PopID();
			}
		}
		ImGui::EndChild();
		message( error );
		turntable( game );
		if ( full )
			ImGui::TextColored( muted, "Roster full: %d pilots at most.", cap );
		const float width = half();
		ImGui::BeginDisabled( full );
		if ( ImGui::Button( "New pilot", { width, 0 } ) && send( game, "new" ) )
		{
			name[ 0 ] = 0;
			focusName = true;
		}
		ImGui::EndDisabled();
		ImGui::SameLine();
		if ( ImGui::Button( "Customize", { width, 0 } ) )
			send( game, "edit" );
		ImGui::PushStyleColor( ImGuiCol_Text, gold );
		if ( ImGui::Button( "Enter world", { -1, 0 } ) )
		{
			game.action( "play" );
			open = false;
		}
		ImGui::PopStyleColor();
	}

	void Pilots::creation( Game& game )
	{
		const bool fresh = mode == "new", dressed = draft.item != 0;
		ImGui::TextColored( gold, "%s", fresh ? "New pilot" : "Customize" );
		bool save = false;
		if ( ImGui::BeginChild( "look", { 0, -footer( 2 ) - messageHeight( error ) } ) )
		{
			label( "Name" );
			if ( fresh )
			{
				ImGui::SetNextItemWidth( -1 );
				if ( std::exchange( focusName, false ) )
					ImGui::SetKeyboardFocusHere();
				save = ImGui::InputTextWithHint(
				    "##name", "Up to 15 characters", name, sizeof( name ),
				    ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CallbackCharFilter, nameFilter );
				cycle( game, "Class", Class, classes, 6 );
			}
			else
			{
				ImGui::TextUnformatted( draft.name.c_str() );
				label( "Class" );
				ImGui::TextUnformatted( classes[ draft.look[ Class ] ] );
			}
			label( "Species" );
			ImGui::TextUnformatted( species[ draft.look[ Species ] ] );
			ImGui::SetItemTooltip( "Merb and Wallop pilots were never released." );
			cycle( game, "Gender", Gender, genders, 2 );
			ImGui::SeparatorText( "Face and hair" );
			slider( game, "Eyes", Eyes );
			slider( game, "Skin", Skin );
			cycle( game, "Hairstyle", Hair, hairs, 3 );
			slider( game, "Hair", Hair1 );
			slider( game, "Highlights", Hair2 );
			ImGui::SeparatorText( "Outfit" );
			if ( dressed )
			{
				ImGui::PushStyleColor( ImGuiCol_Text, muted );
				ImGui::TextWrapped( "This pilot is wearing an item. Change the outfit from the inventory in town." );
				ImGui::PopStyleColor();
			}
			else
			{
				cycle( game, "Outfit", Clothes, outfits, 3 );
				slider( game, "Main colour", Cloth1 );
				slider( game, "Trim colour", Cloth2 );
			}
			ImGui::Separator();
			turntable( game );
		}
		ImGui::EndChild();
		message( error );
		const float width = half();
		if ( ImGui::Button( "Random look", { fresh ? width : -1.f, 0 } ) )
			randomize( game, false );
		if ( fresh )
		{
			ImGui::SameLine();
			if ( ImGui::Button( "Randomize all", { width, 0 } ) )
				randomize( game, true );
		}
		ImGui::PushStyleColor( ImGuiCol_Text, gold );
		save |= ImGui::Button( fresh ? "Create pilot" : "Save changes", { width, 0 } );
		ImGui::PopStyleColor();
		ImGui::SameLine();
		const bool cancel = ImGui::Button( "Cancel", { width, 0 } );
		if ( cancel )
			send( game, "cancel" );
		else if ( save )
			send( game, fresh ? std::string( "save|" ) + name : "save" );
	}

	bool Pilots::draw( Game& game, const Frame& frame )
	{
		if ( frame.mode != "menu" )
			return false;
		if ( stale )
			refresh( game );
		const auto display = ImGui::GetIO().DisplaySize;
		// The previewed pilot stands right of centre; keep clear of that half.
		const float width = std::clamp( display.x * .40f, 328.f, 500.f );
		ImGui::SetNextWindowPos( { 16, 16 } );
		ImGui::SetNextWindowSize( { width, std::min( display.y - 32, 720.f ) } );
		bool open = true;
		if ( ImGui::Begin( "Pilots    [N]###pilots", &open,
		                   ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
		                       ImGuiWindowFlags_NoSavedSettings ) )
		{
			if ( stale )
				ImGui::TextColored( muted, "Loading pilots..." );
			else if ( mode.empty() )
				roster( game, open );
			else
				creation( game );
		}
		ImGui::End();
		if ( !open )
			game.command( "pilots|cancel" );
		return open;
	}
}

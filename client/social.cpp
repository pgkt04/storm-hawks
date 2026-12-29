#include "social.hpp"
#include <imgui.h>
#include <algorithm>
#include <cstdlib>

namespace sky
{
	namespace
	{
		constexpr ImVec4 gold{ 1.f, .81f, .34f, 1.f }, aqua{ .34f, .91f, .83f, 1.f }, muted{ .62f, .74f, .80f, 1.f };
		constexpr ImVec4 alert{ 1.f, .55f, .42f, 1.f };
		constexpr size_t cells = 4; // the original trade window

		void words( const ImVec4& color, const std::string& text )
		{
			ImGui::PushStyleColor( ImGuiCol_Text, color );
			ImGui::TextWrapped( "%s", text.c_str() );
			ImGui::PopStyleColor();
		}

		unsigned rgb( const std::string& hex )
		{
			return static_cast<unsigned>( std::strtoul( hex.c_str(), nullptr, 16 ) );
		}

		void swatch( const char* id, unsigned color )
		{
			const ImVec4 value{ ( color >> 16 & 255 ) / 255.f, ( color >> 8 & 255 ) / 255.f, ( color & 255 ) / 255.f,
			                    1.f };
			const float side = ImGui::GetTextLineHeight();
			ImGui::ColorButton( id, value, ImGuiColorEditFlags_NoTooltip | ImGuiColorEditFlags_NoDragDrop,
			                    { side, side } );
		}

		std::string join( const std::set<std::string>& values )
		{
			std::string result;
			for ( const auto& value : values )
				result += ( result.empty() ? "" : "," ) + value;
			return result;
		}

		const char* outcome( const std::string& state )
		{
			if ( state == "done" )
				return "Traded";
			if ( state == "declined" )
				return "Declined";
			if ( state == "withdrawn" )
				return "Withdrawn";
			if ( state == "countered" )
				return "Answered with new terms";
			return "Interrupted before anything moved";
		}
	}

	Social::Item Social::item( const std::vector<std::string>& row, size_t first )
	{
		// slot, prototype, title, text, trim, cost, sale value, style, bright, dark, metal
		return { row.at( first ),     row.at( first + 2 ),        row.at( first + 4 ),
		         row.at( first + 5 ), rgb( row.at( first + 8 ) ), rgb( row.at( first + 9 ) ) };
	}

	void Social::refresh( Game& game )
	{
		const auto summary = game.query( "social" ).at( 0 );
		error = summary.at( 4 );
		pilots.clear();
		lines.clear();
		trades.clear();
		for ( const auto& row : game.query( "social|pilots" ) )
			pilots.push_back( { row.at( 0 ), row.at( 1 ), row.at( 2 ) == "1", row.at( 3 ) == "1" } );
		const bool opening = !loaded;
		for ( const auto& row : game.query( "social|log" ) )
		{
			lines.push_back( { row.at( 0 ), row.at( 1 ), row.at( 2 ) } );
			if ( opening && row.at( 3 ) == "1" )
				newLines.insert( row.at( 0 ) );
		}
		for ( const auto& row : game.query( "social|trades" ) )
		{
			if ( row.at( 0 ) == "trade" )
			{
				trades.push_back(
				    { row.at( 1 ), row.at( 3 ), row.at( 4 ), row.at( 5 ), row.at( 7 ), row.at( 2 ) == "in", {}, {} } );
				if ( opening && row.at( 6 ) == "1" )
					newTrades.insert( row.at( 1 ) );
			}
			else
			{
				auto& side = row.at( 1 ) == "give" ? trades.back().give : trades.back().get;
				side.push_back( item( row, 2 ) );
			}
		}
		auto saved = [ & ]( const std::string& key )
		{
			return std::ranges::any_of( pilots, [ & ]( const Pilot& p ) { return p.saved && p.key == key; } );
		};
		if ( audience != "town" && audience != "friends" && !saved( audience ) )
			audience = "town";
		if ( !saved( partner ) )
			partner.clear();
	}

	void Social::open( Game& game )
	{
		for ( const auto& row : game.query( "social|phrases" ) )
			phrases.push_back( { row.at( 0 ), row.at( 1 ), row.at( 2 ) == "1" } );
		refresh( game );
		loaded = true;
		if ( !error.empty() )
			return;
		const bool waiting =
		    std::ranges::any_of( trades, []( const Trade& t ) { return t.incoming && t.state == "open"; } );
		if ( newLines.empty() && ( waiting || !newTrades.empty() ) )
			show( Page::Trades );
		// The panel remembers what was new; the save can count it as delivered.
		if ( !newLines.empty() || !newTrades.empty() )
			notice = game.command( "social|read" );
	}

	void Social::submit( Game& game )
	{
		if ( request.empty() )
			return;
		const bool offered = request.starts_with( "social|offer|" );
		notice = game.command( request );
		request.clear();
		if ( offered && notice.empty() )
			drafting = false;
		refresh( game );
		scroll = true;
	}

	void Social::compose( Game& game, const std::string& key, const std::string& name, const Trade* basis )
	{
		draft = { key, name, basis ? basis->id : "", {}, {}, {}, {} };
		for ( const auto& row : game.query( "social|items" ) )
			draft.mine.push_back( item( row, 0 ) );
		for ( const auto& row : game.query( "social|items|" + key ) )
			draft.theirs.push_back( item( row, 0 ) );
		if ( basis )
		{
			auto carry =
			    []( const std::vector<Item>& items, const std::vector<Item>& bag, std::set<std::string>& chosen )
			{
				for ( const auto& entry : items )
					if ( std::ranges::any_of( bag, [ & ]( const Item& i ) { return i.slot == entry.slot; } ) )
						chosen.insert( entry.slot );
			};
			carry( basis->give, draft.mine, draft.give );
			carry( basis->get, draft.theirs, draft.get );
		}
		drafting = true;
		notice.clear();
		show( Page::Trades );
	}

	void Social::chat()
	{
		const float side = std::min( 270.f, ImGui::GetContentRegionAvail().x * .42f );
		if ( ImGui::BeginChild( "console", { -side - ImGui::GetStyle().ItemSpacing.x, 0 }, ImGuiChildFlags_Borders ) )
		{
			if ( lines.empty() )
				words( muted, "Nobody has said anything yet. Pick a phrase to start." );
			for ( const auto& line : lines )
				words( newLines.contains( line.id ) ? aqua : ImGui::GetStyleColorVec4( ImGuiCol_Text ),
				       line.speaker + ": " + line.text );
			if ( scroll )
				ImGui::SetScrollHereY( 1.f );
			scroll = false;
		}
		ImGui::EndChild();
		ImGui::SameLine();
		if ( !ImGui::BeginChild( "phrases" ) )
		{
			ImGui::EndChild();
			return;
		}
		ImGui::TextColored( muted, "Speak to" );
		std::string label = audience == "town" ? "Everyone in town" : "All friends";
		for ( const auto& p : pilots )
			if ( p.key == audience )
				label = p.name;
		ImGui::SetNextItemWidth( -1 );
		if ( ImGui::BeginCombo( "##audience", label.c_str() ) )
		{
			if ( ImGui::Selectable( "Everyone in town", audience == "town" ) )
				audience = "town";
			if ( ImGui::Selectable( "All friends", audience == "friends" ) )
				audience = "friends";
			for ( const auto& p : pilots )
			{
				if ( !p.saved )
					continue;
				ImGui::PushID( p.key.c_str() );
				if ( ImGui::Selectable( p.name.c_str(), audience == p.key ) )
					audience = p.key;
				ImGui::PopID();
			}
			ImGui::EndCombo();
		}
		words( muted, pilots.empty() ? "You are the only pilot saved on this computer."
		                             : "Delivered when you next fly as that pilot." );
		ImGui::Separator();
		if ( !menu.empty() && ImGui::Button( "< Back", { -1, 0 } ) )
		{
			const auto dot = menu.rfind( '.' );
			menu = dot == std::string::npos ? "" : menu.substr( 0, dot );
		}
		const auto prefix = menu.empty() ? "" : menu + ".";
		std::string next = menu;
		for ( const auto& p : phrases )
		{
			if ( !p.path.starts_with( prefix ) || p.path.find( '.', prefix.size() ) != std::string::npos )
				continue;
			ImGui::PushID( p.path.c_str() );
			ImGui::PushStyleVar( ImGuiStyleVar_ButtonTextAlign, { .04f, .5f } );
			if ( ImGui::Button( p.label.c_str(), { -1, 0 } ) )
			{
				if ( !p.leaf )
					next = p.path;
				else
					request = "social|say|" +
					          ( audience == "town" || audience == "friends" ? audience : "to|" + audience ) + "|" +
					          p.path;
			}
			ImGui::PopStyleVar();
			ImGui::PopID();
		}
		menu = next;
		ImGui::EndChild();
	}

	void Social::friends( Game& game )
	{
		if ( pilots.empty() )
		{
			words( muted, "Friends are the other pilots saved on this computer. Create another pilot at the "
			              "selection screen and they will appear here." );
			return;
		}
		if ( !ImGui::BeginTable( "pilots", 2, ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY ) )
			return;
		ImGui::TableSetupColumn( "Pilot", ImGuiTableColumnFlags_WidthStretch );
		ImGui::TableSetupColumn( "Actions", ImGuiTableColumnFlags_WidthFixed );
		for ( const auto& p : pilots )
		{
			ImGui::PushID( p.key.c_str() );
			ImGui::TableNextColumn();
			ImGui::AlignTextToFramePadding();
			ImGui::TextUnformatted( p.name.c_str() );
			ImGui::SameLine();
			ImGui::TextColored( p.isFriend ? gold : muted, "%s",
			                    !p.saved     ? "no longer saved"
			                    : p.isFriend ? "friend"
			                                 : "" );
			ImGui::TableNextColumn();
			ImGui::BeginDisabled( !p.saved );
			if ( ImGui::Button( "Message" ) )
			{
				audience = p.key;
				show( Page::Chat );
			}
			ImGui::SameLine();
			if ( ImGui::Button( "Trade" ) )
			{
				partner = p.key;
				compose( game, p.key, p.name );
			}
			ImGui::EndDisabled();
			ImGui::SameLine();
			if ( ImGui::Button( p.isFriend ? "Remove friend" : "Add friend" ) )
				request = ( p.isFriend ? "social|unfriend|" : "social|friend|" ) + p.key;
			ImGui::PopID();
		}
		ImGui::EndTable();
	}

	void Social::describe( const Item& entry )
	{
		swatch( "##bright", entry.bright );
		ImGui::SameLine( 0, 3 );
		swatch( "##dark", entry.dark );
		ImGui::SameLine();
		ImGui::TextWrapped( "%s  /  %s gold", entry.title.c_str(), entry.cost.c_str() );
		if ( ImGui::IsItemHovered() )
			ImGui::SetTooltip( "%s", entry.trim.c_str() );
	}

	void Social::goods( const char* title, const std::vector<Item>& items )
	{
		ImGui::TextColored( muted, "%s", title );
		if ( items.empty() )
			ImGui::TextDisabled( "Nothing" );
		for ( const auto& entry : items )
		{
			ImGui::PushID( entry.slot.c_str() );
			describe( entry );
			ImGui::PopID();
		}
	}

	void Social::choose( const char* title, const std::vector<Item>& bag, std::set<std::string>& chosen, float height )
	{
		ImGui::PushID( title );
		ImGui::TextColored( gold, "%s    %zu / %zu", title, chosen.size(), cells );
		if ( ImGui::BeginChild( "bag", { 0, height }, ImGuiChildFlags_Borders ) )
		{
			if ( bag.empty() )
				words( muted, "This bag is empty. Worn clothes cannot be traded." );
			for ( const auto& entry : bag )
			{
				ImGui::PushID( entry.slot.c_str() );
				bool on = chosen.contains( entry.slot );
				ImGui::BeginDisabled( !on && chosen.size() >= cells );
				if ( ImGui::Checkbox( "##pick", &on ) )
				{
					if ( on )
						chosen.insert( entry.slot );
					else
						chosen.erase( entry.slot );
				}
				ImGui::SameLine();
				describe( entry );
				ImGui::EndDisabled();
				ImGui::PopID();
			}
		}
		ImGui::EndChild();
		ImGui::PopID();
	}

	void Social::terms()
	{
		ImGui::TextUnformatted( ( "Trade with " + draft.name ).c_str() );
		// Leave room for the column titles, a two-line note and the buttons.
		const float rest = 3 * ImGui::GetTextLineHeightWithSpacing() + 2 * ImGui::GetFrameHeightWithSpacing();
		const float height = std::max( 80.f, ImGui::GetContentRegionAvail().y - rest );
		if ( ImGui::BeginTable( "terms", 2, ImGuiTableFlags_SizingStretchSame ) )
		{
			ImGui::TableNextColumn();
			choose( "You give", draft.mine, draft.give, height );
			ImGui::TableNextColumn();
			choose( "You receive", draft.theirs, draft.get, height );
			ImGui::EndTable();
		}
		words( muted,
		       "Your signature covers exactly these items. " + draft.name + " must sign before anything moves." );
		ImGui::BeginDisabled( draft.give.empty() && draft.get.empty() );
		if ( ImGui::Button( "Sign and send" ) )
			request = "social|offer|" + draft.key + "|" + join( draft.give ) + "|" + join( draft.get ) +
			          ( draft.replaces.empty() ? "" : "|" + draft.replaces );
		ImGui::EndDisabled();
		ImGui::SameLine();
		if ( ImGui::Button( "Cancel" ) )
		{
			drafting = false;
			notice.clear();
		}
	}

	void Social::offers( Game& game )
	{
		if ( drafting )
		{
			terms();
			return;
		}
		if ( pilots.empty() )
		{
			words( muted, "Trading needs a second pilot saved on this computer." );
			return;
		}
		std::string label = "Choose a pilot";
		for ( const auto& p : pilots )
			if ( p.key == partner )
				label = p.name;
		ImGui::SetNextItemWidth( std::min( 240.f, ImGui::GetContentRegionAvail().x * .5f ) );
		if ( ImGui::BeginCombo( "##partner", label.c_str() ) )
		{
			for ( const auto& p : pilots )
			{
				if ( !p.saved )
					continue;
				ImGui::PushID( p.key.c_str() );
				if ( ImGui::Selectable( p.name.c_str(), partner == p.key ) )
					partner = p.key;
				ImGui::PopID();
			}
			ImGui::EndCombo();
		}
		ImGui::SameLine();
		ImGui::BeginDisabled( partner.empty() );
		if ( ImGui::Button( "New offer" ) )
			compose( game, partner, label );
		ImGui::EndDisabled();
		ImGui::Separator();
		if ( !ImGui::BeginChild( "offers" ) )
		{
			ImGui::EndChild();
			return;
		}
		if ( trades.empty() )
			words( muted, "No offers yet." );
		for ( const auto& t : trades )
		{
			ImGui::PushID( t.id.c_str() );
			const bool waiting = t.state == "open", done = t.state == "done";
			if ( ImGui::BeginChild( "offer", { 0, 0 }, ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY ) )
			{
				words( newTrades.contains( t.id ) ? aqua
				       : waiting                  ? gold
				                                  : muted,
				       ( t.incoming ? "From " : "To " ) + t.name + "    /    " +
				           ( !waiting     ? outcome( t.state )
				             : t.incoming ? "signed by " + t.name + ", waiting for you"
				                          : "signed by you, waiting for " + t.name ) );
				if ( ImGui::BeginTable( "goods", 2, ImGuiTableFlags_SizingStretchSame ) )
				{
					ImGui::TableNextColumn();
					ImGui::PushID( "give" );
					goods( waiting ? "You give" : done ? "You gave" : "You would have given", t.give );
					ImGui::PopID();
					ImGui::TableNextColumn();
					ImGui::PushID( "get" );
					goods( waiting ? "You receive" : done ? "You received" : "You would have received", t.get );
					ImGui::PopID();
					ImGui::EndTable();
				}
				if ( !t.stale.empty() )
					words( alert, t.stale );
				if ( waiting )
				{
					if ( t.incoming )
					{
						ImGui::BeginDisabled( !t.stale.empty() );
						if ( ImGui::Button( "Sign and trade" ) )
							request = "social|accept|" + t.id;
						ImGui::EndDisabled();
						ImGui::SameLine();
						if ( ImGui::Button( "Decline" ) )
							request = "social|decline|" + t.id;
					}
					else if ( ImGui::Button( "Withdraw" ) )
						request = "social|withdraw|" + t.id;
					const bool saved =
					    std::ranges::any_of( pilots, [ & ]( const Pilot& p ) { return p.saved && p.key == t.key; } );
					ImGui::SameLine();
					ImGui::BeginDisabled( !saved );
					if ( ImGui::Button( "Change terms" ) )
						compose( game, t.key, t.name, &t );
					ImGui::EndDisabled();
				}
			}
			ImGui::EndChild();
			ImGui::PopID();
		}
		ImGui::EndChild();
	}

	bool Social::draw( Game& game, const Frame& f )
	{
		if ( !loaded )
			open( game );
		const auto screen = ImGui::GetIO().DisplaySize;
		ImGui::SetNextWindowPos( { screen.x * .5f, screen.y * .5f }, ImGuiCond_Always, { .5f, .5f } );
		ImGui::SetNextWindowSize( { std::min( 820.f, screen.x - 24 ), std::min( 540.f, screen.y - 24 ) } );
		bool keep = true;
		if ( ImGui::Begin( "Community###social", &keep,
		                   ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
		                       ImGuiWindowFlags_NoSavedSettings ) )
		{
			ImGui::TextColored( gold, "%s", f.name.c_str() );
			ImGui::SameLine();
			ImGui::TextColored( muted, "/    pilots on this computer" );
			if ( !notice.empty() )
				words( alert, notice );
			if ( !error.empty() )
			{
				words( alert, error );
				if ( f.mode == "world" && ImGui::Button( "Start a new social log" ) )
					request = "social|reset";
			}
			else if ( ImGui::BeginTabBar( "pages" ) )
			{
				const auto waiting =
				    std::ranges::count_if( trades, []( const Trade& t ) { return t.incoming && t.state == "open"; } );
				const std::string names[] = { "Chat###chat", "Friends###friends",
				                              waiting ? "Trades (" + std::to_string( waiting ) + ")###trades"
				                                      : "Trades###trades" };
				// A button may switch pages; the tab bar itself only follows next frame.
				const bool force = select;
				const Page wanted = page;
				select = false;
				for ( int i = 0; i < 3; ++i )
				{
					const auto tab = static_cast<Page>( i );
					if ( !ImGui::BeginTabItem( names[ i ].c_str(), nullptr,
					                           force && tab == wanted ? ImGuiTabItemFlags_SetSelected : 0 ) )
						continue;
					if ( !force && !select )
						page = tab;
					switch ( tab )
					{
						case Page::Chat:
							chat();
							break;
						case Page::Friends:
							friends( game );
							break;
						case Page::Trades:
							offers( game );
							break;
					}
					ImGui::EndTabItem();
				}
				ImGui::EndTabBar();
			}
		}
		ImGui::End();
		submit( game );
		return keep;
	}
}

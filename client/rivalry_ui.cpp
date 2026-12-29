#include "rivalry.hpp"
#include "route.hpp"
#include <imgui.h>
#include <algorithm>

namespace sky
{
	namespace
	{
		constexpr ImVec4 gold{ 1.f, .81f, .34f, 1.f }, aqua{ .34f, .91f, .83f, 1.f };
		constexpr ImVec4 pale{ .77f, .84f, .92f, 1.f }, bronze{ .98f, .65f, .40f, 1.f };
		constexpr ImVec4 active{ .09f, .37f, .42f, 1.f };
		constexpr const char* names[]{ "Saharr  /  Tent City", "Cave  /  The Tunnels" };
		constexpr const char* details[]{ "2 laps   /   Crystals & boosts", "1 lap   /   Mine tunnels" };
		// Strict cutoffs from RaceInfo.calculateOfflineRank, not leaderboard places.
		constexpr int limits[][ 3 ]{ { 60, 75, 90 }, { 45, 60, 75 } };
		constexpr const char* medals[]{ "Gold", "Silver", "Bronze", "Finish" };
		constexpr ImVec4 ink[]{ gold, pale, bronze, pale };

		void circuit( int id, ImVec2 origin, float size )
		{
			// Show the same steering line as the cockpit, with its start in gold.
			const auto path = ridingLine( id == 1 );
			Vec3 low = path.front(), high = low;
			for ( const auto& v : path )
			{
				low.x = std::min( low.x, v.x );
				low.z = std::min( low.z, v.z );
				high.x = std::max( high.x, v.x );
				high.z = std::max( high.z, v.z );
			}
			const float scale = size / std::max( high.x - low.x, high.z - low.z );
			const auto project = [ & ]( Vec3 v )
			{
				return ImVec2( origin.x + ( v.x - ( low.x + high.x ) * .5f ) * scale,
				               origin.y - ( v.z - ( low.z + high.z ) * .5f ) * scale );
			};
			auto* draw = ImGui::GetWindowDrawList();
			auto last = project( path.front() );
			for ( const auto& point : path.subspan( 1 ) )
			{
				const auto p = project( point );
				draw->AddLine( last, p, ImGui::GetColorU32( aqua ), 2.f );
				last = p;
			}
			draw->AddCircleFilled( project( path.front() ), 4.f, ImGui::GetColorU32( gold ) );
		}

		bool courseButton( int id, bool selected, float width )
		{
			const auto origin = ImGui::GetCursorScreenPos();
			constexpr float height = 76;
			ImGui::PushID( id );
			if ( selected )
				ImGui::PushStyleColor( ImGuiCol_Button, active );
			const bool click = ImGui::Button( "##course", { width, height } );
			if ( selected )
				ImGui::PopStyleColor();
			ImGui::PopID();
			auto* draw = ImGui::GetWindowDrawList();
			if ( selected )
				draw->AddRect( origin, { origin.x + width, origin.y + height }, ImGui::GetColorU32( gold ), 5.f, 0,
				               2.f );
			draw->AddText( nullptr, ImGui::GetFontSize() * 1.22f, { origin.x + 14, origin.y + 12 },
			               ImGui::GetColorU32( selected ? gold : aqua ), names[ id ] );
			draw->AddText( { origin.x + 14, origin.y + 42 }, ImGui::GetColorU32( ImGuiCol_Text ), details[ id ] );
			circuit( id, { origin.x + width - 45, origin.y + height * .5f }, height - 20 );
			return click;
		}
	}

	bool Rivalry::draw( Game&, const Frame& f )
	{
		const auto display = ImGui::GetIO().DisplaySize;
		const ImVec2 size{ std::min( 820.f, display.x - 24 ), std::min( 500.f, display.y - 24 ) };
		ImGui::SetNextWindowPos( { display.x * .5f, display.y * .5f }, ImGuiCond_Always, { .5f, .5f } );
		ImGui::SetNextWindowSize( size );
		bool keep = true;
		if ( ImGui::Begin( "Time trials    /    Local leaderboard    [L]", &keep,
		                   ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse ) )
		{
			const auto& style = ImGui::GetStyle();
			const float width = ImGui::GetContentRegionAvail().x;
			const float half = ( width - style.ItemSpacing.x ) * .5f;
			for ( int i = 0; i < 2; ++i )
			{
				if ( i )
					ImGui::SameLine();
				if ( courseButton( i, page == i, half ) )
				{
					page = i;
					row = 0;
				}
			}
			const auto& b = board( page );
			const float pb = personalBest( page, f.name );
			for ( int i = 0; i < 3; ++i )
			{
				if ( i )
					ImGui::SameLine( 0, 22 );
				const auto time = limits[ page ][ i ];
				ImGui::TextColored( ink[ i ], "%s < %d:%02d", medals[ i ], time / 60, time % 60 );
			}
			ImGui::SameLine( 0, 28 );
			ImGui::TextColored( aqua, "Personal best   %s", pb ? clockText( pb ).c_str() : "--:--.--" );
			ImGui::SeparatorText( b.bests.empty() ? "Best finish per pilot"
			                                      : "Best finish per pilot    /    Select a rival" );
			const float footer = 40.f + ImGui::GetTextLineHeight() + style.ItemSpacing.y * 2;
			const float height = std::max( 76.f, ImGui::GetContentRegionAvail().y - footer );
			const bool recorded = !b.bests.empty();
			ImGui::PushID( page );
			if ( !recorded )
			{
				if ( ImGui::BeginChild( "empty", { 0, height }, ImGuiChildFlags_Borders ) )
				{
					ImGui::TextColored( gold, "No finishes on %s yet", names[ page ] );
					ImGui::TextWrapped(
					    "Finish a time trial to record a ghost. Race your best or another local pilot's time." );
				}
				ImGui::EndChild();
			}
			else if ( ImGui::BeginTable( "standings", 6,
			                             ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY |
			                                 ImGuiTableFlags_SizingStretchProp,
			                             { 0, height } ) )
			{
				ImGui::TableSetupScrollFreeze( 0, 1 );
				ImGui::TableSetupColumn( "#", ImGuiTableColumnFlags_WidthFixed, 28 );
				ImGui::TableSetupColumn( "Pilot", ImGuiTableColumnFlags_WidthStretch );
				ImGui::TableSetupColumn( "Time", ImGuiTableColumnFlags_WidthFixed, 102 );
				ImGui::TableSetupColumn( "Medal", ImGuiTableColumnFlags_WidthFixed, 82 );
				ImGui::TableSetupColumn( "Crystals", ImGuiTableColumnFlags_WidthFixed, 76 );
				ImGui::TableSetupColumn( "Boosts", ImGuiTableColumnFlags_WidthFixed, 66 );
				ImGui::TableHeadersRow();
				for ( int i = 0; i < static_cast<int>( b.bests.size() ); ++i )
				{
					const auto& s = b.bests[ i ].score;
					ImGui::TableNextColumn();
					if ( ImGui::Selectable( std::to_string( i + 1 ).c_str(), row == i,
					                        ImGuiSelectableFlags_SpanAllColumns ) )
						row = i;
					ImGui::TableNextColumn();
					ImGui::TextColored( f.name == s.name ? aqua : pale, "%s", s.name );
					ImGui::TableNextColumn();
					ImGui::TextUnformatted( clockText( s.time ).c_str() );
					int medal = 0;
					while ( medal < 3 && s.time >= limits[ page ][ medal ] )
						++medal;
					ImGui::TableNextColumn();
					ImGui::TextColored( ink[ medal ], "%s", medals[ medal ] );
					ImGui::TableNextColumn();
					ImGui::Text( "%d", s.crystals );
					ImGui::TableNextColumn();
					ImGui::Text( "%d", s.boosts );
				}
				ImGui::EndTable();
			}
			ImGui::PopID();
			const bool ready = f.mode == "world" && f.trackId < 0 && f.gates.empty();
			if ( !ready )
				ImGui::TextColored( gold, "Return to town to start a time trial." );
			else if ( !b.warning.empty() )
				ImGui::TextColored( bronze, "%s", b.warning.c_str() );
			else if ( recorded )
			{
				const auto& target = b.bests[ row ].score;
				ImGui::TextColored( aqua, "Ghost: %s   /   %s     Negative split = ahead.", target.name,
				                    clockText( target.time ).c_str() );
			}
			else
				ImGui::TextDisabled( "Three gates per lap. Follow the arrows and return to the start to finish." );
			const float button = ( width - 90 - style.ItemSpacing.x * 2 ) * .5f;
			ImGui::BeginDisabled( !ready );
			if ( ImGui::Button( "Start time trial", { button, 40 } ) && select( page ) )
				keep = false;
			ImGui::SameLine();
			ImGui::BeginDisabled( !recorded );
			if ( ImGui::Button( "Race ghost", { button, 40 } ) && select( page, row ) )
				keep = false;
			ImGui::EndDisabled();
			ImGui::EndDisabled();
			ImGui::SameLine();
			if ( ImGui::Button( "Close", { 90, 40 } ) )
				keep = false;
		}
		ImGui::End();
		return keep;
	}
}

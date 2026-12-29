#include "wardrobe.hpp"
#include "artwork.hpp"
#include "game.hpp"
#include <imgui.h>
#include <algorithm>
#include <cstdlib>

namespace sky
{
	namespace
	{
		constexpr ImVec4 gilt{ 1.f, .81f, .34f, 1.f }, aqua{ .34f, .91f, .83f, 1.f }, muted{ .62f, .74f, .80f, 1.f },
		    alarm{ 1.f, .55f, .42f, 1.f };
		constexpr ImVec2 tileSize{ 88, 92 };
		// CharCreation's names for the three clothes settings.
		constexpr const char* styles[] = { "Civilian", "Armour", "Flightsuit" };

		uint32_t shade( const std::string& hex )
		{
			if ( hex.empty() )
				return 0;
			const auto rgb = std::strtoul( hex.c_str(), nullptr, 16 );
			return IM_COL32( ( rgb >> 16 ) & 255, ( rgb >> 8 ) & 255, rgb & 255, 255 );
		}

		int whole( const std::string& text )
		{
			return std::atoi( text.c_str() );
		}

		void garment( ImDrawList* draw, ImVec2 at, float size, int style, uint32_t bright, uint32_t dark,
		              uint32_t metal )
		{
			Artwork::garment( draw, at.x, at.y, size, style, bright, dark );
			if ( metal )
				draw->AddCircleFilled( { at.x + size - 4, at.y + 7 }, 4.f, metal );
		}

		void hint( const char* text )
		{
			ImGui::PushStyleColor( ImGuiCol_Text, muted );
			ImGui::TextWrapped( "%s", text );
			ImGui::PopStyleColor();
		}
	}

	void Wardrobe::reset()
	{
		*this = Wardrobe{};
	}

	void Wardrobe::openShop( int who )
	{
		reset();
		shop = true;
		wanted = who;
	}

	Wardrobe::Item Wardrobe::parse( const std::vector<std::string>& row )
	{
		Item item;
		item.slot = whole( row.at( 1 ) );
		item.prototype = whole( row.at( 2 ) );
		item.title = row.at( 3 );
		item.text = row.at( 4 );
		item.trim = row.at( 5 );
		item.cost = whole( row.at( 6 ) );
		item.sale = whole( row.at( 7 ) );
		item.style = whole( row.at( 8 ) );
		item.bright = shade( row.at( 9 ) );
		item.dark = shade( row.at( 10 ) );
		item.metal = shade( row.at( 11 ) );
		return item;
	}

	void Wardrobe::refresh( Game& game )
	{
		const auto rows = game.query( shop ? "wardrobe|shop|" + std::to_string( wanted ) : std::string( "wardrobe" ) );
		bag.clear();
		stock.clear();
		keeper.clear();
		blocked.clear();
		dressed = false;
		for ( const auto& row : rows )
		{
			const auto& tag = row.at( 0 );
			if ( tag == "pilot" )
			{
				pilot = row.at( 1 );
				gold = std::strtoll( row.at( 2 ).c_str(), nullptr, 10 );
				capacity = whole( row.at( 3 ) );
			}
			else if ( tag == "base" )
			{
				base.style = whole( row.at( 1 ) );
				base.bright = shade( row.at( 2 ) );
				base.dark = shade( row.at( 3 ) );
			}
			else if ( tag == "item" )
			{
				auto item = parse( row );
				if ( item.slot >= 16 )
					bag.push_back( std::move( item ) );
				else if ( !item.slot )
				{
					worn = std::move( item );
					dressed = true;
				}
			}
			else if ( tag == "stock" )
				stock.push_back( parse( row ) );
			else if ( tag == "vendor" )
			{
				vendor = whole( row.at( 1 ) );
				keeper = row.at( 3 );
			}
			else if ( tag == "busy" )
				blocked = row.at( 1 );
		}
		stale = false;
	}

	void Wardrobe::send( Game& game, const std::string& request, const std::string& done, Pick next )
	{
		const auto error = game.command( "wardrobe|" + request );
		failed = !error.empty();
		notice = failed ? error : done;
		if ( !failed )
			pick = next;
		stale = true;
	}

	const Wardrobe::Item* Wardrobe::chosen() const
	{
		if ( pick == Pick::None )
			return nullptr;
		if ( pick == Pick::Worn )
			return dressed ? &worn : nullptr;
		const auto& items = pick == Pick::Bag ? bag : stock;
		const auto it =
		    std::find_if( items.begin(), items.end(), [ & ]( const Item& item ) { return item.slot == slot; } );
		return it == items.end() ? nullptr : &*it;
	}

	void Wardrobe::grid( Game& game, Pick side )
	{
		const auto& items = side == Pick::Bag ? bag : stock;
		if ( items.empty() )
		{
			hint( side == Pick::Stock ? "Nothing on the shelves."
			      : shop              ? "Your bag is empty. Only items in your bag can be sold."
			                          : "Your bag is empty. Endo and Arix sell clothing in Tent City." );
			return;
		}
		const float gap = ImGui::GetStyle().ItemSpacing.x;
		const auto columns =
		    static_cast<size_t>( std::max( 1.f, ( ImGui::GetContentRegionAvail().x + gap ) / ( tileSize.x + gap ) ) );
		auto* draw = ImGui::GetWindowDrawList();
		ImGui::PushID( static_cast<int>( side ) );
		for ( size_t i = 0; i < items.size(); ++i )
		{
			const auto& item = items[ i ];
			if ( i % columns )
				ImGui::SameLine();
			ImGui::PushID( item.slot );
			const auto at = ImGui::GetCursorScreenPos();
			const bool clicked = ImGui::InvisibleButton( "item", tileSize );
			const bool hovered = ImGui::IsItemHovered(), selected = pick == side && slot == item.slot;
			const ImVec2 end{ at.x + tileSize.x, at.y + tileSize.y };
			draw->AddRectFilled( at, end, IM_COL32( 12, 38, 54, 255 ), 5 );
			draw->AddRect( at, end,
			               selected  ? ImGui::GetColorU32( gilt )
			               : hovered ? ImGui::GetColorU32( aqua )
			                         : IM_COL32( 48, 107, 117, 255 ),
			               5, 0, selected ? 2.5f : 1.f );
			garment( draw, { at.x + ( tileSize.x - 62 ) / 2, at.y + 4 }, 62, item.style, item.bright, item.dark,
			         item.metal );
			const auto label = shop ? std::to_string( side == Pick::Stock ? item.cost : item.sale )
			                        : "No. " + std::to_string( item.prototype );
			const bool dear = side == Pick::Stock && item.cost > gold;
			draw->AddText( { at.x + ( tileSize.x - ImGui::CalcTextSize( label.c_str() ).x ) / 2, end.y - 22 },
			               ImGui::GetColorU32( dear   ? muted
			                                   : shop ? gilt
			                                          : muted ),
			               label.c_str() );
			if ( hovered && ImGui::BeginTooltip() )
			{
				ImGui::PushTextWrapPos( 300 );
				ImGui::TextColored( gilt, "%s", item.title.c_str() );
				ImGui::TextUnformatted( item.trim.c_str() );
				ImGui::PopTextWrapPos();
				ImGui::EndTooltip();
			}
			if ( clicked )
			{
				pick = side;
				slot = item.slot;
				notice.clear();
			}
			if ( !shop && blocked.empty() && hovered && ImGui::IsMouseDoubleClicked( ImGuiMouseButton_Left ) )
				send( game, "equip|" + std::to_string( item.slot ), "Now wearing " + item.title + ".", Pick::Worn );
			ImGui::PopID();
		}
		ImGui::PopID();
	}

	void Wardrobe::outfit()
	{
		ImGui::TextColored( aqua, "Wearing" );
		const auto at = ImGui::GetCursorScreenPos();
		const float width = ImGui::GetContentRegionAvail().x, size = std::min( width, 104.f );
		if ( ImGui::InvisibleButton( "worn", { width, size + 6 } ) && dressed )
		{
			pick = Pick::Worn;
			notice.clear();
		}
		auto* draw = ImGui::GetWindowDrawList();
		const ImVec2 end{ at.x + width, at.y + size + 6 };
		draw->AddRectFilled( at, end, IM_COL32( 12, 38, 54, 255 ), 5 );
		if ( dressed )
			draw->AddRect( at, end,
			               ImGui::GetColorU32( pick == Pick::Worn       ? gilt
			                                   : ImGui::IsItemHovered() ? aqua
			                                                            : muted ),
			               5, 0, pick == Pick::Worn ? 2.5f : 1.f );
		const auto& look = dressed ? worn : base;
		garment( draw, { at.x + ( width - size ) / 2, at.y + 3 }, size, look.style, look.bright, look.dark,
		         look.metal );
		if ( dressed )
			ImGui::TextWrapped( "%s", worn.title.c_str() );
		else
			ImGui::TextWrapped( "Own clothes (%s)", styles[ std::clamp( base.style, 0, 2 ) ] );
	}

	void Wardrobe::details( Game& game )
	{
		const auto* item = chosen();
		const float column = std::min( 240.f, ImGui::GetContentRegionAvail().x * .4f );
		if ( ImGui::BeginChild( "about", { -column - ImGui::GetStyle().ItemSpacing.x, 0 } ) )
		{
			if ( !item )
				hint( shop ? "Pick something to buy, or an item from your bag to sell. Shopkeepers pay half price."
				           : "Pick an item to look at it. Double-click to wear it." );
			else
			{
				ImGui::TextColored( gilt, "%s", item->title.c_str() );
				ImGui::SameLine();
				ImGui::TextColored( muted, "No. %d", item->prototype );
				ImGui::TextWrapped( "%s", item->text.c_str() );
				hint( item->trim.c_str() );
			}
		}
		ImGui::EndChild();
		ImGui::SameLine();
		if ( ImGui::BeginChild( "act", { 0, 0 } ) )
		{
			if ( item )
			{
				// send() only marks the lists stale, so the item outlives its button.
				const auto id = std::to_string( item->slot ), at = std::to_string( vendor ) + "|";
				ImGui::BeginDisabled( !blocked.empty() || ( pick == Pick::Stock && item->cost > gold ) );
				if ( pick == Pick::Stock )
				{
					if ( ImGui::Button( ( "Buy for " + std::to_string( item->cost ) + " gold" ).c_str(), { -1, 0 } ) )
						send( game, "buy|" + at + id + "|" + std::to_string( item->prototype ),
						      "Bought. It is in your bag.", Pick::Stock );
				}
				else if ( pick == Pick::Worn )
				{
					if ( ImGui::Button( "Take off", { -1, 0 } ) )
						send( game, "unequip", "Back in your own clothes.", Pick::None );
				}
				else
				{
					if ( shop &&
					     ImGui::Button( ( "Sell for " + std::to_string( item->sale ) + " gold" ).c_str(), { -1, 0 } ) )
						send( game, "sell|" + at + id, "Sold for " + std::to_string( item->sale ) + " gold.",
						      Pick::None );
					if ( ImGui::Button( "Wear", { -1, 0 } ) )
						send( game, "equip|" + id, "Now wearing " + item->title + ".", shop ? Pick::None : Pick::Worn );
				}
				ImGui::EndDisabled();
				if ( pick == Pick::Stock && item->cost > gold && notice.empty() )
					hint( ( "You need " + std::to_string( item->cost - gold ) + " more gold." ).c_str() );
			}
			const auto& line = blocked.empty() ? notice : blocked;
			if ( !line.empty() )
			{
				ImGui::PushStyleColor( ImGuiCol_Text, failed || !blocked.empty() ? alarm : aqua );
				ImGui::TextWrapped( "%s", line.c_str() );
				ImGui::PopStyleColor();
			}
		}
		ImGui::EndChild();
	}

	bool Wardrobe::draw( Game& game, const Frame& f )
	{
		if ( f.mode != "world" )
			return false;
		if ( stale )
			refresh( game );
		const auto display = ImGui::GetIO().DisplaySize;
		const ImVec2 size{ std::min( shop ? 980.f : 660.f, display.x - 24 ),
		                   std::min( shop ? 620.f : 540.f, display.y - 24 ) };
		// The inventory keeps to the right so the pilot stays in view while dressing.
		ImGui::SetNextWindowPos(
		    { shop ? ( display.x - size.x ) / 2 : display.x - size.x - 12, ( display.y - size.y ) / 2 } );
		ImGui::SetNextWindowSize( size );
		bool keep = true;
		const auto title = ( shop ? keeper.empty() ? std::string( "Clothing Shop" ) : keeper + "  /  Clothing Shop"
		                          : std::string( "Inventory" ) ) +
		                   "###wardrobe";
		if ( ImGui::Begin( title.c_str(), &keep,
		                   ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
		                       ImGuiWindowFlags_NoSavedSettings ) )
		{
			ImGui::TextUnformatted( pilot.c_str() );
			ImGui::SameLine();
			ImGui::TextColored( gilt, "%lld gold", gold );
			ImGui::SameLine();
			ImGui::TextColored( muted, "Bag %zu / %d", bag.size(), capacity );
			const float foot = ImGui::GetTextLineHeightWithSpacing() * 4 + ImGui::GetStyle().WindowPadding.y * 2;
			const float body =
			    std::max( 120.f, ImGui::GetContentRegionAvail().y - foot - ImGui::GetStyle().ItemSpacing.y );
			if ( shop && keeper.empty() )
			{
				hint( blocked.empty() ? "No shopkeeper is within reach. Walk up to Endo or Arix in Tent City on foot."
				                      : blocked.c_str() );
				if ( ImGui::Button( "Close" ) )
					keep = false;
			}
			else
			{
				const float left =
				    shop ? ( ImGui::GetContentRegionAvail().x - ImGui::GetStyle().ItemSpacing.x ) / 2 : 160.f;
				if ( ImGui::BeginChild( "left", { left, body }, ImGuiChildFlags_Borders ) )
				{
					if ( shop )
					{
						ImGui::TextColored( aqua, "Your bag" );
						grid( game, Pick::Bag );
					}
					else
						outfit();
				}
				ImGui::EndChild();
				ImGui::SameLine();
				if ( ImGui::BeginChild( "right", { 0, body }, ImGuiChildFlags_Borders ) )
				{
					ImGui::TextColored( aqua, "%s", shop ? "For sale" : "In your bag" );
					grid( game, shop ? Pick::Stock : Pick::Bag );
				}
				ImGui::EndChild();
				if ( ImGui::BeginChild( "details", { 0, 0 }, ImGuiChildFlags_Borders ) )
					details( game );
				ImGui::EndChild();
			}
		}
		ImGui::End();
		return keep;
	}
}

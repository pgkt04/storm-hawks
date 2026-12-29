#include "debug_menu.hpp"
#include <imgui.h>
#include <backends/imgui_impl_dx11.h>
#include <backends/imgui_impl_win32.h>
#include <algorithm>
#include <cmath>
#include <numbers>
#include <stdexcept>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler( HWND, UINT, WPARAM, LPARAM );

namespace sky
{
	namespace
	{
		constexpr ImVec4 gold{ 1.f, .81f, .34f, 1.f }, aqua{ .34f, .91f, .83f, 1.f }, muted{ .62f, .74f, .80f, 1.f };
		constexpr ImVec4 slate{ .08f, .20f, .26f, 1.f }, selected{ .09f, .37f, .42f, 1.f };

		void theme()
		{
			auto& style = ImGui::GetStyle();
			style.WindowPadding = { 14, 12 };
			style.FramePadding = { 7, 5 };
			style.ItemSpacing = { 8, 7 };
			style.WindowRounding = 8;
			style.FrameRounding = 4;
			style.ScrollbarSize = 12;
			style.WindowMenuButtonPosition = ImGuiDir_None;
			style.WindowTitleAlign = { .04f, .5f };
			auto* c = style.Colors;
			c[ ImGuiCol_WindowBg ] = { .018f, .076f, .12f, 1.f };
			c[ ImGuiCol_TitleBg ] = c[ ImGuiCol_TitleBgActive ] = { .045f, .16f, .22f, 1.f };
			c[ ImGuiCol_Border ] = { .19f, .42f, .46f, 1.f };
			c[ ImGuiCol_Separator ] = c[ ImGuiCol_Border ];
			c[ ImGuiCol_TextDisabled ] = muted;
			c[ ImGuiCol_CheckMark ] = c[ ImGuiCol_PlotLines ] = aqua;
			c[ ImGuiCol_Button ] = c[ ImGuiCol_FrameBg ] = slate;
			c[ ImGuiCol_ButtonHovered ] = c[ ImGuiCol_FrameBgHovered ] = selected;
			c[ ImGuiCol_ButtonActive ] = c[ ImGuiCol_FrameBgActive ] = { .12f, .47f, .48f, 1.f };
			c[ ImGuiCol_ResizeGrip ] = selected;
			c[ ImGuiCol_TableRowBgAlt ] = { .15f, .46f, .52f, .14f };
		}

		// Use the same Windows face as the cockpit, without opening files or shipping fonts.
		void addFont( ImGuiIO& io )
		{
			HDC dc = CreateCompatibleDC( nullptr );
			if ( !dc )
				return;
			HFONT font = CreateFontW( -17, 0, 0, 0, FW_MEDIUM, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_TT_ONLY_PRECIS,
			                          CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Segoe UI" );
			if ( font )
			{
				const auto old = SelectObject( dc, font );
				const DWORD size = GetFontData( dc, 0, 0, nullptr, 0 );
				if ( size && size != GDI_ERROR )
				{
					// AddFontFromMemoryTTF takes ownership using the ImGui allocator.
					void* bytes = ImGui::MemAlloc( size );
					if ( GetFontData( dc, 0, 0, bytes, size ) == size )
						io.Fonts->AddFontFromMemoryTTF( bytes, static_cast<int>( size ), 18.f );
					else
						ImGui::MemFree( bytes );
				}
				SelectObject( dc, old );
				DeleteObject( font );
			}
			DeleteDC( dc );
		}

		float distance( Vec3 a, Vec3 b )
		{
			return std::hypot( a.x - b.x, a.y - b.y, a.z - b.z );
		}

		void field( const char* label )
		{
			ImGui::TextColored( muted, "%s", label );
			ImGui::SameLine( 128 );
		}

		void coordinates( const char* label, Vec3 v )
		{
			field( label );
			ImGui::Text( "%.2f   /   %.2f   /   %.2f", v.x, v.y, v.z );
		}

		void pilot( const Frame& f )
		{
			field( "Pilot" );
			ImGui::Text( "%s    /    %lld gold", f.name.c_str(), f.gold );
			field( "Vehicle" );
			ImGui::TextUnformatted( f.vehicle.c_str() );
			field( "Speed" );
			ImGui::Text( "%.2f m/s    /    %.1f km/h", f.speed, f.speed * 3.6f );
			field( "Heading" );
			ImGui::Text( "%.1f deg", f.heading * ( 180.f / std::numbers::pi_v<float> ));
			ImGui::SeparatorText( "World coordinates    /    X    Y    Z" );
			coordinates( "Player", f.player );
			coordinates( "Camera", f.camera );
			field( "Scene" );
			ImGui::Text( "%zu actors    /    %zu gates", f.actors.size(), f.gates.size() );
		}

		void race( const Frame& f )
		{
			if ( f.gates.empty() )
			{
				ImGui::TextColored( muted, "No time trial in progress." );
				if ( f.mode == "world" )
					ImGui::TextUnformatted( "R   Saharr          C   Cave" );
				return;
			}
			field( "Lap" );
			ImGui::Text( "%d / %d", f.laps, f.totalLaps );
			field( "Race clock" );
			ImGui::Text( "%.2f s", f.elapsed );
			field( "Pickups" );
			ImGui::Text( "%d crystals    /    %d boosts", f.crystals, f.boosts );
			if ( !f.message.empty() )
				ImGui::TextColored( gold, "%s", f.message.c_str() );
			if ( !f.result.empty() )
				ImGui::TextUnformatted( f.result.c_str() );
			ImGui::SeparatorText( "Gate distances" );
			for ( size_t i = 0; i < f.gates.size(); ++i )
			{
				bool target = static_cast<int>( i ) == f.target;
				ImGui::TextColored( target ? gold : muted, "Gate %zu", i + 1 );
				ImGui::SameLine( 128 );
				ImGui::Text( "%.1f m%s", distance( f.player, f.gates[ i ] ), target ? "     /     Next" : "" );
			}
		}

		void renderStats( const RenderStats& s )
		{
			field( "Direct3D 11" );
			ImGui::TextUnformatted( s.software ? "WARP (software)" : "Hardware" );
			field( "Backbuffer" );
			ImGui::Text( "%d x %d", s.width, s.height );
			field( "Scene target" );
			ImGui::Text( "%d x %d    /    %ux", s.sceneWidth, s.sceneHeight, s.samples );
			field( "Shadow map" );
			ImGui::Text( "%u x %u", s.shadowSize, s.shadowSize );
			ImGui::SeparatorText( "Geometry" );
			field( "Resident" );
			ImGui::Text( "%zu meshes    /    %zu models", s.meshes, s.models );
			field( "In frustum" );
			ImGui::Text( "%zu instances", s.visible );
			field( "Draw batches" );
			ImGui::Text( "%zu scene    /    %zu shadow", s.batches, s.shadowBatches );
		}
	}

	void DebugMenu::init( HWND window, ID3D11Device* device, ID3D11DeviceContext* context )
	{
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();
		auto& io = ImGui::GetIO();
		io.UserData = this;
		io.IniFilename = io.LogFilename = nullptr;
		addFont( io );
		theme();
		if ( !ImGui_ImplWin32_Init( window ) || !ImGui_ImplDX11_Init( device, context ) )
			throw std::runtime_error( "Could not initialize the ImGui debug menu" );
	}

	DebugMenu* DebugMenu::current()
	{
		return ImGui::GetCurrentContext() ? static_cast<DebugMenu*>( ImGui::GetIO().UserData ) : nullptr;
	}

	DebugMenu::~DebugMenu()
	{
		if ( current() != this )
			return;
		if ( ImGui::GetIO().BackendRendererUserData )
			ImGui_ImplDX11_Shutdown();
		if ( ImGui::GetIO().BackendPlatformUserData )
			ImGui_ImplWin32_Shutdown();
		ImGui::DestroyContext();
	}

	void DebugMenu::toggle()
	{
		open = !open;
		freeze = hide = lines = editing = false;
		next = samples = 0;
		total = 0;
		firstFrame = true;
		auto& io = ImGui::GetIO();
		io.ClearEventsQueue();
		io.ClearInputMouse();
		io.ClearInputKeys();
	}

	bool DebugMenu::typing() const
	{
		return open && ( editing || ImGui::GetIO().WantCaptureKeyboard );
	}

	bool DebugMenu::message( HWND hwnd, UINT msg, WPARAM key, LPARAM arg )
	{
		// Consume the release even if the menu closed during a drag.
		if ( !open && !modal && ( msg == WM_KEYDOWN || msg == WM_CHAR || msg == WM_SYSKEYDOWN ) )
			return false;
		if ( ImGui_ImplWin32_WndProcHandler( hwnd, msg, key, arg ) )
			return true;
		if ( msg == WM_LBUTTONDOWN )
			mouseHeld = open || modal;
		if ( msg == WM_LBUTTONUP )
		{
			const bool captured = mouseHeld || open || modal;
			mouseHeld = false;
			return captured;
		}
		if ( msg == WM_RBUTTONUP )
			return open || modal;
		return msg == WM_KEYDOWN && key != VK_F3 && key != VK_F12 && key != VK_ESCAPE && typing();
	}

	void DebugMenu::performance()
	{
		if ( !firstFrame )
		{
			const float dt = ImGui::GetIO().DeltaTime;
			if ( samples == static_cast<int>( times.size() ) )
				total -= times[ next ];
			else
				++samples;
			times[ next ] = dt * 1000.f;
			total += times[ next ];
			next = ( next + 1 ) % static_cast<int>( times.size() );
		}
		ImGui::TextColored( muted, "Frame time" );
		ImGui::SameLine();
		if ( samples && total > 0 )
			ImGui::TextColored( aqua, "%.1f FPS    /    %.2f ms avg", 1000.f * samples / total, total / samples );
		else
			ImGui::TextDisabled( "Sampling..." );
		ImGui::PlotLines( "##history", times.data(), samples, samples == static_cast<int>( times.size() ) ? next : 0,
		                  nullptr, 0.f, FLT_MAX, { -1, 40 } );
	}

	void DebugMenu::actors( const Frame& f )
	{
		ImGui::SetNextItemWidth( -1 );
		ImGui::InputTextWithHint( "##filter", "Filter models...", filter, sizeof( filter ) );
		editing = ImGui::IsItemActive();
		if ( ImGui::BeginTable( "actors", 3, ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchProp ) )
		{
			ImGui::TableSetupColumn( "Model", ImGuiTableColumnFlags_WidthStretch, 1.3f );
			ImGui::TableSetupColumn( "X / Y / Z", ImGuiTableColumnFlags_WidthStretch, 1.6f );
			ImGui::TableSetupColumn( "Range", ImGuiTableColumnFlags_WidthFixed, 64 );
			ImGui::TableHeadersRow();
			for ( const auto& a : f.actors )
			{
				if ( *filter && a.model.find( filter ) == std::string::npos )
					continue;
				ImGui::TableNextColumn();
				ImGui::TextUnformatted( a.model.c_str() );
				ImGui::TableNextColumn();
				ImGui::Text( "%.0f / %.0f / %.0f", a.position.x, a.position.y, a.position.z );
				ImGui::TableNextColumn();
				ImGui::Text( "%.1f m", distance( a.position, f.player ) );
			}
			ImGui::EndTable();
		}
	}

	void DebugMenu::build( const Frame& f, const RenderStats& stats )
	{
		ImGui_ImplDX11_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();
		if ( layers )
			layers( f );
		if ( open )
			diagnostics( f, stats );
		ImGui::Render();
	}

	void DebugMenu::diagnostics( const Frame& f, const RenderStats& stats )
	{
		if ( firstFrame )
			ImGui::SetWindowFocus( nullptr );
		const auto size = ImGui::GetIO().DisplaySize;
		ImGui::SetNextWindowPos( { size.x - 16, 16 }, ImGuiCond_FirstUseEver, { 1, 0 } );
		ImGui::SetNextWindowSize( { 396, std::min( 480.f, size.y - 32 ) }, ImGuiCond_FirstUseEver );
		ImGui::SetNextWindowSizeConstraints( { 360, 230 }, size );
		bool keep = true;
		if ( ImGui::Begin( "Sky Race    /    Debug menu    [F3]", &keep, ImGuiWindowFlags_NoCollapse ) )
		{
			ImGui::TextColored( gold, "%s", f.space.c_str() );
			ImGui::SameLine();
			ImGui::TextColored( muted, "/    %s", f.mode.c_str() );
			ImGui::SameLine();
			ImGui::TextColored( f.paused || f.help || freeze ? gold : aqua, "%.1f s", f.seconds );
			performance();
			ImGui::Checkbox( "Freeze", &freeze );
			ImGui::SameLine();
			ImGui::Checkbox( "Hide HUD", &hide );
			ImGui::SameLine();
			ImGui::Checkbox( "Wireframe", &lines );
			ImGui::Separator();
			constexpr const char* names[] = { "Pilot", "Race", "Actors", "Render" };
			const float w = ( ImGui::GetContentRegionAvail().x - 3 * ImGui::GetStyle().ItemSpacing.x ) / 4;
			for ( int i = 0; i < 4; ++i )
			{
				if ( i )
					ImGui::SameLine();
				const auto item = static_cast<Page>( i );
				ImGui::PushStyleColor( ImGuiCol_Button, page == item ? selected : slate );
				if ( ImGui::Button( names[ i ], { w, 0 } ) )
					page = item;
				ImGui::PopStyleColor();
			}
			ImGui::Spacing();
			editing = false;
			if ( ImGui::BeginChild( "details", { 0, 0 } ) )
			{
				switch ( page )
				{
					case Page::Pilot:
						pilot( f );
						break;
					case Page::Race:
						race( f );
						break;
					case Page::Actors:
						actors( f );
						break;
					case Page::Render:
						renderStats( stats );
						break;
				}
			}
			ImGui::EndChild();
		}
		ImGui::End();
		firstFrame = false;
		if ( !keep )
			toggle();
	}

	void DebugMenu::render()
	{
		ImGui_ImplDX11_RenderDrawData( ImGui::GetDrawData() );
	}
}

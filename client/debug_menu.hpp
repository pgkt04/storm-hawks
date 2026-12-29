#pragma once
#include "runtime.hpp"
#include <windows.h>
#include <array>
#include <functional>

struct ID3D11Device;
struct ID3D11DeviceContext;

namespace sky
{
	struct RenderStats
	{
		int width, height, sceneWidth, sceneHeight;
		bool software;
		unsigned samples, shadowSize;
		size_t meshes, models, visible, batches, shadowBatches;
	};

	// Each renderer owns its ImGui context. Win32 sends messages before the device
	// exists and during teardown, so current() can be null in the window procedure.
	class DebugMenu
	{
	public:
		DebugMenu() = default;
		DebugMenu( const DebugMenu& ) = delete;
		DebugMenu& operator=( const DebugMenu& ) = delete;
		~DebugMenu();
		void init( HWND window, ID3D11Device* device, ID3D11DeviceContext* context );
		static DebugMenu* current();
		bool message( HWND window, UINT msg, WPARAM key, LPARAM arg );
		void toggle();

		bool visible() const
		{
			return open;
		}

		bool active() const
		{
			return open || layers != nullptr;
		}

		bool modal = false;
		std::function<void( const Frame& )> layers;

		bool frozen() const
		{
			return open && freeze;
		}

		bool wireframe() const
		{
			return open && lines;
		}

		bool hideHud() const
		{
			return open && hide;
		}

		bool typing() const;
		void build( const Frame& frame, const RenderStats& stats );
		void render();

	private:
		enum class Page
		{
			Pilot,
			Race,
			Actors,
			Render
		} page = Page::Pilot;
		bool open = false, freeze = false, lines = false, hide = false;
		bool mouseHeld = false, editing = false, firstFrame = true;
		char filter[ 64 ]{};
		std::array<float, 120> times{};
		int next = 0, samples = 0;
		float total = 0;
		void performance();
		void diagnostics( const Frame& f, const RenderStats& stats );
		void actors( const Frame& frame );
	};
}

#include "../../client/map_studio.hpp"
#include "../../client/map_view.hpp"
#include "../../client/game.hpp"
#include "../../client/track.hpp"
#include <imgui.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <process.h>

// The game side of apply() is not under test; takeStage() is.
namespace sky
{
	void Game::replaceScene( Scene, std::string, bool ) {}

	std::string track::apply( Game&, const MapStage& )
	{
		return {};
	}
}

namespace
{
	using namespace sky;
	namespace fs = std::filesystem;
	using Stage = MapStage::Kind;

	void check( bool ok, const char* why )
	{
		if ( !ok )
		{
			std::fprintf( stderr, "map studio: %s\n", why );
			std::exit( 1 );
		}
	}

	std::string slurp( const Path& p )
	{
		std::ifstream in( p, std::ios::binary );
		return { std::istreambuf_iterator<char>( in ), {} };
	}

	// One 2 m post standing on a 2000 m ground tile.
	void fixture( const char* space )
	{
		std::ofstream out( "data/" + std::string( space ) + ".scene", std::ios::binary );
		const auto raw = [ & ]( const void* p, size_t n )
		{
			out.write( static_cast<const char*>( p ), static_cast<std::streamsize>( n ) );
		};
		const auto number = [ & ]( uint32_t n )
		{
			raw( &n, 4 );
		};
		raw( "SKYSCN01", 8 );
		number( 2 );
		number( 2 );
		for ( const bool upright : { true, false } )
		{
			const float half = upright ? 1.f : 1000.f;
			number( 0 );
			number( 0xffffffff );
			number( 2 );
			number( 4 );
			number( 6 );
			for ( int k = 0; k < 4; ++k )
			{
				const float a = k == 1 || k == 2 ? half : -half, b = k > 1 ? half : -half;
				const Vertex v{ upright ? Vec3{ a, b + half, 0 } : Vec3{ a, 0, b },
				                upright ? Vec3{ 0, 0, -1 } : Vec3{ 0, 1, 0 }, 0, 0 };
				raw( &v, sizeof( v ) );
			}
			for ( uint32_t i : { 0u, 1u, 2u, 0u, 2u, 3u } )
				number( i );
		}
		Transform post, ground;
		post.position = { 5, 0, 30 };
		const Instance placed[] = { { 0, post }, { 1, ground } };
		raw( placed, sizeof( placed ) );
		const std::string unit = "1 0 0 0 1 0 0 0 1 ";
		std::ofstream( "data/" + std::string( space ) + ".catalog", std::ios::binary )
		    << "SKYCAT01\nspace " << space << "\nscene 2 2\nmodels 2\nmodel 1 0 props/post.model\npart 0 " << unit
		    << "0 0 0\nmodel 1 1 terrain/" << space << "/0 0\npart 1 " << unit << "0 0 0\nplacements 2\nplace 0 "
		    << unit << "5 0 30\nplace 1 " << unit << "0 0 0\nend\n";
	}

	struct Screen
	{
		MapStudio studio{ "data" };
		Frame frame;

		Screen()
		{
			ImGui::CreateContext();
			auto& io = ImGui::GetIO();
			io.IniFilename = io.LogFilename = nullptr;
			io.BackendFlags |= ImGuiBackendFlags_RendererHasTextures;
			io.DisplaySize = { 1280, 720 };
		}

		~Screen()
		{
			for ( auto* t : ImGui::GetPlatformIO().Textures )
			{
				t->SetTexID( ImTextureID_Invalid );
				t->SetStatus( ImTextureStatus_Destroyed );
			}
			ImGui::DestroyContext();
		}

		void open()
		{
			frame.space = "saharr_test_2";
			frame.camera = { 0, 3, -6 };
			studio.open( frame );
			tick();
		}

		void tick()
		{
			ImGui::GetIO().DeltaTime = 1 / 60.f;
			studio.update( frame );
			ImGui::NewFrame();
			studio.draw( frame );
			ImGui::EndFrame();
		}

		void tap( ImGuiKey key )
		{
			ImGui::GetIO().AddKeyEvent( key, true );
			tick();
			ImGui::GetIO().AddKeyEvent( key, false );
			tick();
		}

		void mouse( view::Pixel p )
		{
			ImGui::GetIO().AddMousePosEvent( p.x, p.y );
			tick();
		}

		void button( bool down )
		{
			ImGui::GetIO().AddMouseButtonEvent( 0, down );
			tick();
		}

		const MapEdit& map() const
		{
			return *studio.document();
		}

		view::Camera camera() const
		{
			view::Camera c;
			const Vec3 d = view::unit( view::operator-( frame.focus, frame.camera ) );
			c.position = frame.camera;
			c.yaw = std::atan2( d.x, d.z );
			c.pitch = std::asin( d.y );
			return c;
		}

		MapStage stage( Stage kind, const char* why )
		{
			auto s = studio.takeStage();
			check( s && s->kind == kind, why );
			return std::move( *s );
		}
	};

	void editing( Screen& s )
	{
		s.open();
		check( s.studio.active() && !s.studio.takeStage(), "an unedited shipped map is not rebuilt" );
		s.tap( ImGuiKey_F8 );
		check( s.map().blank && s.map().objects.size() == 1, "F8 makes a blank map with ground" );
		s.stage( Stage::Preview, "new map is shown" );

		s.tap( ImGuiKey_Insert );
		check( s.map().objects.size() == 2, "Insert places the palette model" );
		const auto id = s.map().objects.back().id;
		const Vec3 origin = s.map().find( id )->world.position;
		check( std::abs( origin.y ) < .01f && std::abs( origin.x ) < 200 && std::abs( origin.z ) < 200,
		       "model rests on the ground" );
		s.tap( ImGuiKey_K );
		check( s.map().objects.size() == 3, "K duplicates" );
		s.tap( ImGuiKey_Delete );
		check( s.map().objects.size() == 2 && s.map().find( id ), "Delete removes only the selected copy" );
		s.tap( ImGuiKey_U );
		s.tap( ImGuiKey_U );
		check( s.map().objects.size() == 2 && s.map().find( id ), "undo walks back one action at a time" );
		s.tap( ImGuiKey_Y );
		check( s.map().objects.size() == 3, "redo returns the copy" );
		s.tap( ImGuiKey_U );

		// A real pointer drag along the red axis: only x changes, one undo step.
		s.mouse( *s.camera().project( view::operator+( origin, { 0, 1, 0 } ) ) );
		s.button( true );
		s.button( false );
		s.tap( ImGuiKey_F );
		s.tick();
		auto camera = s.camera();
		const auto tip = view::operator+( origin, { camera.size( origin, 86 ) * .7f, 0, 0 } );
		s.mouse( *camera.project( tip ) );
		s.button( true );
		s.mouse( *camera.project( view::operator+( tip, { 6, 0, 0 } ) ) );
		s.button( false );
		const Vec3 moved = s.map().find( id )->world.position;
		check( std::abs( moved.x - origin.x - 6 ) < .01f && moved.y == origin.y && moved.z == origin.z,
		       "axis drag follows the pointer" );
		s.stage( Stage::Preview, "finished drag is rebuilt" );
		s.tap( ImGuiKey_U );
		check( s.map().find( id )->world.position.x == origin.x, "a whole drag is one undo step" );
	}

	void saving( Screen& s )
	{
		s.tap( ImGuiKey_O );
		check( s.map().course.gates.size() == 6 && s.map().course.pickups.size() == 6, "example course" );
		for ( const auto& g : s.map().course.gates )
			check( std::abs( g.position.x ) < 200 && std::abs( g.position.z ) < 200, "gates stay on the ground slab" );
		const auto objects = s.map().objects.size();
		s.tap( ImGuiKey_F6 );
		const auto first = slurp( "kit-01.map" );
		check( !first.empty(), "F6 writes the first empty slot" );
		s.tap( ImGuiKey_F8 );
		check( s.map().course.gates.empty(), "a saved map is left without a prompt" );
		s.tap( ImGuiKey_F6 );
		check( slurp( "kit-01.map" ) == first && fs::exists( "kit-02.map" ), "a new map never replaces another slot" );
		s.tap( ImGuiKey_G );
		s.tap( ImGuiKey_F11 );
		s.tap( ImGuiKey_1 );
		check( slurp( "kit-01.map" ) == first, "a used slot asks before it is replaced" );
		s.studio.escape();
		s.tick();
		s.tick();

		s.studio.escape(); // deselect the gate
		check( s.studio.escape() && s.studio.active(), "closing with changes asks first" );
		s.tick();
		s.tick();
		check( s.studio.escape() && s.studio.active(), "Esc cancels that question" );
		s.tick();
		s.tick();
		s.tap( ImGuiKey_F6 );
		s.studio.escape();
		check( !s.studio.active(), "a saved map closes at once" );
		auto back = s.stage( Stage::Restore, "closing restores the shipped map" );
		check( back.space == "saharr_test_2" && back.scene.instances.size() == 2, "restored scene is the shipped one" );

		s.open();
		s.tap( ImGuiKey_F9 );
		check( s.map().course.gates.size() == 6 && s.map().objects.size() == objects,
		       "F9 reopens the first saved map" );
	}

	void driving( Screen& s )
	{
		s.stage( Stage::Preview, "loaded map is shown" );
		s.tap( ImGuiKey_F5 );
		check( !s.studio.testing(), "a drive starts outside drawing" );
		auto play = s.stage( Stage::Play, "F5 starts a drive" );
		check( s.studio.testing() && play.course.gates.size() == 6 && !play.scene.instances.empty() &&
		           play.course.laps == 1,
		       "drive carries the course and its map" );
		s.tick();
		s.tap( ImGuiKey_Delete );
		check( s.map().course.gates.size() == 6, "editor keys are off while driving" );
		s.studio.stopTest();
		s.stage( Stage::Preview, "stopping returns to the edited map" );
		s.tick();
		s.tap( ImGuiKey_F5 );
		s.stage( Stage::Play, "second drive" );
		s.studio.failed( "refused" );
		check( !s.studio.testing(), "a refused drive returns to editing" );
		s.stage( Stage::Preview, "pilot is parked again" );
		s.studio.failed( "refused" );
		check( !s.studio.takeStage(), "a refused preview is not retried every frame" );
		s.studio.close();
		s.stage( Stage::Restore, "close restores" );
		check( !s.studio.takeStage() && !s.studio.active(), "restore happens once" );
	}
}

int main()
{
	const auto start = fs::current_path();
	const auto root = fs::temp_directory_path() / ( "sky-studio-check-" + std::to_string( _getpid() ) );
	fs::create_directories( root / "data" );
	fs::current_path( root );
	fixture( "saharr_test_2" );
	fixture( "cave_track" );
	{
		Screen s;
		editing( s );
		saving( s );
		driving( s );
	}
	fs::current_path( start );
	fs::remove_all( root );
}

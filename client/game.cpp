#include "game.hpp"
#include "python.hpp"
#include "audio.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <string_view>

namespace sky
{
	namespace
	{
		struct Source
		{
			const char* name;
			size_t offset;
		};

#include "scripts.inc"
		constexpr size_t maxSave = 262144;

		const Source* lookup( std::string_view key )
		{
			for ( const auto& source : scripts )
				if ( key == source.name )
					return &source;
			return nullptr;
		}

		std::string readFile( const Path& path )
		{
			plainFile( path );
			auto size = fs::file_size( path );
			if ( size > maxSave || size == 0 )
				throw std::runtime_error( "Invalid character save size" );
			std::string bytes( static_cast<size_t>( size ), '\0' );
			std::ifstream in( path, std::ios::binary );
			if ( !in.read( bytes.data(), bytes.size() ) )
				throw std::runtime_error( "Could not read private profile" );
			return bytes;
		}

		const wchar_t* streamPath( std::string_view key )
		{
			if ( key == "player.dat" )
				return L"player.dat";
			if ( key == "social.dat" )
				return L"social.dat";
			if ( key == "sound.dat" )
				return L"sound.dat";
			if ( key == "hangar.dat" )
				return L"hangar.dat";
			throw std::runtime_error( "Not a profile stream" );
		}

		void saveFile( const wchar_t* file, const char* data, int n )
		{
			if ( n <= 0 || n > static_cast<int>( maxSave ) )
				throw std::runtime_error( "Invalid save size" );
			// A private staging file avoids truncating the live character on an interrupted write.
			const Path tmp = Path( file ).replace_extension( L".new" );
			if ( fs::exists( tmp ) )
			{
				plainFile( tmp );
				fs::remove( tmp );
			}
			{
				Handle h(
				    CreateFileW( tmp.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr ) );
				check( h.h != INVALID_HANDLE_VALUE, "create private save" );
				DWORD written = 0;
				check( WriteFile( h.h, data, n, &written, nullptr ) && written == static_cast<DWORD>( n ) &&
				           FlushFileBuffers( h.h ),
				       "persist private save" );
			}
			check( MoveFileExW( tmp.c_str(), file, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH ) != FALSE,
			       "commit private save" );
		}
	}

	struct Game::Impl
	{
		inline static Impl* running = nullptr;
		Path data;
		Renderer& renderer;
		Audio& audio;
		std::unique_ptr<Level> level;
		std::ofstream log{ "python.log", std::ios::trunc };
		Python py;
		Object* update = nullptr;
		Object* action = nullptr;
		Object* query = nullptr;
		Object* command = nullptr;

		struct Result
		{
			Python& py;
			Object* value;

			~Result()
			{
				py.dec( value );
			}
		};

		using Handler = Object* ( Impl::* )( Object* );

		template <Handler method> static Object* callback( Object*, Object* args )
		{
			try
			{
				return ( running->*method )( args );
			}
			catch ( const std::exception& e )
			{
				running->py.setError( *running->py.runtimeError, e.what() );
				return nullptr;
			}
		}

		Object* contains( Object* args )
		{
			const char* key = nullptr;
			if ( !py.parse( args, "s", &key ) )
				return nullptr;
			return py.build( "i", lookup( key ) != nullptr );
		}

		Object* load( Object* args )
		{
			const char* key = nullptr;
			if ( !py.parse( args, "s", &key ) )
				return nullptr;
			const Source* src = lookup( key );
			if ( !src || !std::strcmp( key, "bootstrap" ) )
				throw std::runtime_error( "Not an approved runtime module" );
			auto code = py.compile( sources + src->offset, key );
			if ( !code )
				return nullptr;
			auto module = py.execute( key, code );
			py.dec( code );
			if ( module )
				log << "[module] " << key << std::endl;
			return module;
		}

		Object* writeLog( Object* args )
		{
			const char* text = nullptr;
			int size = 0;
			if ( !py.parse( args, "s#", &text, &size ) )
				return nullptr;
			if ( size < 0 || size > 65536 || !log.write( text, size ).flush() )
				throw std::runtime_error( "Cannot write script log" );
			return py.build( "" );
		}

		Object* readSave( Object* args )
		{
			const char* key = nullptr;
			if ( !py.parse( args, "s", &key ) )
				return nullptr;
			if ( !std::strcmp( key, "offline.txt" ) )
				return py.build( "s", "saharr_test_2" );
			const auto* file = streamPath( key );
			if ( std::strcmp( key, "player.dat" ) && !fs::exists( file ) )
				return py.build( "s", "" );
			std::string bytes = readFile( file );
			return py.build( "s#", bytes.data(), static_cast<int>( bytes.size() ) );
		}

		Object* writeSave( Object* args )
		{
			const char *key = nullptr, *bytes = nullptr;
			int count = 0;
			if ( !py.parse( args, "ss#", &key, &bytes, &count ) )
				return nullptr;
			saveFile( streamPath( key ), bytes, count );
			return py.build( "" );
		}

		Object* direction( Object* )
		{
			return py.build( "(ddd)", initialDirection[ 0 ], initialDirection[ 1 ], initialDirection[ 2 ] );
		}

		Object* sound( Object* args )
		{
			const char* name = nullptr;
			int on = 0;
			if ( !py.parse( args, "si", &name, &on ) )
				return nullptr;
			if ( on )
				audio.play( name );
			else
				audio.stop( name );
			return py.build( "" );
		}

		Object* volume( Object* args )
		{
			float gain;
			if ( !py.parse( args, "f", &gain ) )
				return nullptr;
			audio.setVolume( gain );
			return py.build( "" );
		}

		Object* scene( Object* args )
		{
			const char* name = nullptr;
			if ( !py.parse( args, "s", &name ) )
				return nullptr;
			if ( strcmp( name, "saharr_test_2" ) && strcmp( name, "cave_track" ) )
				throw std::runtime_error( "Unsupported local map" );
			if ( !level || level->name != name )
			{
				auto next = std::make_unique<Level>( data, name );
				renderer.setScene( next->scene, name );
				log << "[native] mapped " << name << ": " << next->scene.instances.size() << " placements\n"
				    << std::flush;
				level = std::move( next );
			}
			return py.build( "" );
		}

		Object* floor( Object* args )
		{
			Vec3 position;
			float below, above, y;
			if ( !py.parse( args, "fffff", &position.x, &position.y, &position.z, &below, &above ) )
				return nullptr;
			if ( !level )
				throw std::runtime_error( "Missing map" );
			if ( !level->collision.floor( position, below, above, y ) )
				return py.build( "" );
			return py.build( "d", static_cast<double>( y ) );
		}

		Object* move( Object* args )
		{
			Vec3 from, to;
			float radius, height;
			if ( !py.parse( args, "ffffffff", &from.x, &from.y, &from.z, &to.x, &to.y, &to.z, &radius, &height ) )
				return nullptr;
			if ( !level )
				throw std::runtime_error( "Missing map" );
			auto v = level->collision.move( from, to, radius, height );
			return py.build( "(ddd)", v.x, v.y, v.z );
		}

		void failed( const char* message )
		{
			if ( py.error() )
				py.printError();
			throw std::runtime_error( std::string( message ) + ". See python.log" );
		}

		Object* required( Object* r )
		{
			if ( !r )
				failed( "Missing interpreter value" );
			return r;
		}

		Impl( const Path& root, Renderer& render, Audio& a ) : data( root ), renderer( render ), audio( a )
		{
			running = this;
			if ( !log )
				throw std::runtime_error( "Cannot open private Python log" );
			if ( !fs::exists( L"player.dat" ) )
			{
				std::string seed = readFile( data / "initial.dat" );
				saveFile( L"player.dat", seed.data(), static_cast<int>( seed.size() ) );
			}
			log << "[native] " << py.version() << "\n" << std::flush;
			static Method methods[] = { { "contains", callback<&Impl::contains>, positional, nullptr },
			                            { "load", callback<&Impl::load>, positional, nullptr },
			                            { "log", callback<&Impl::writeLog>, positional, nullptr },
			                            { "read_save", callback<&Impl::readSave>, positional, nullptr },
			                            { "write_save", callback<&Impl::writeSave>, positional, nullptr },
			                            { "scene", callback<&Impl::scene>, positional, nullptr },
			                            { "direction", callback<&Impl::direction>, positional, nullptr },
			                            { "move", callback<&Impl::move>, positional, nullptr },
			                            { "floor", callback<&Impl::floor>, positional, nullptr },
			                            { "sound", callback<&Impl::sound>, positional, nullptr },
			                            { "volume", callback<&Impl::volume>, positional, nullptr },
			                            {} };
			required( py.module( "skyhost", methods, nullptr, nullptr, 1013 ) );
			const auto entry = lookup( "bootstrap" );
			if ( !entry || py.run( sources + entry->offset ) != 0 )
				failed( "Script initialization failed" );
			Object* bridge = required( py.get( "compat" ) );
			update = required( py.attr( bridge, "update" ) );
			action = required( py.attr( bridge, "action" ) );
			query = required( py.attr( bridge, "query" ) );
			command = required( py.attr( bridge, "command" ) );
			if ( !level )
				throw std::runtime_error( "Personality did not map a space" );
			if ( fs::current_path().filename() == "test-profile" &&
			     py.run( "import actors, actor_check\nactor_check.run(actors)\n" ) )
				failed( "Actor control failed" );
		}

		~Impl()
		{
			if ( update )
				py.dec( update );
			if ( action )
				py.dec( action );
			if ( query )
				py.dec( query );
			if ( command )
				py.dec( command );
		}

		float scalar( Object* value )
		{
			const auto n = static_cast<float>( py.number( required( value ) ) );
			if ( py.error() || !std::isfinite( n ) )
				failed( "Invalid numeric field" );
			return n;
		}

		Vec3 vector( Object* value )
		{
			required( value );
			return { scalar( py.at( value, 0 ) ), scalar( py.at( value, 1 ) ), scalar( py.at( value, 2 ) ) };
		}

		std::string text( Object* value )
		{
			auto p = py.text( required( value ) );
			if ( !p )
				failed( "Expected text" );
			return p;
		}

		Frame extract( Object* row, float tilt )
		{
			auto field = [ & ]( const char* key )
			{
				return required( py.item( row, key ) );
			};
			auto whole = [ & ]( const char* key )
			{
				return py.integer( field( key ) );
			};
			Frame f;
			f.player = vector( field( "player" ) );
			f.mode = text( field( "mode" ) );
			f.space = text( field( "space" ) );
			f.name = text( field( "name" ) );
			f.vehicle = text( field( "vehicle" ) );
			f.message = text( field( "message" ) );
			f.result = text( field( "result" ) );
			f.notice = text( field( "notice" ) );
			f.seconds = scalar( field( "seconds" ) );
			f.speed = scalar( field( "speed" ) );
			f.heading = scalar( field( "heading" ) );
			f.elapsed = scalar( field( "elapsed" ) );
			f.gold = static_cast<int64_t>( py.number( field( "gold" ) ) );
			f.laps = whole( "laps" );
			f.totalLaps = whole( "totalLaps" );
			f.boosts = whole( "boosts" );
			f.crystals = whole( "crystals" );
			f.target = whole( "target" );
			f.trackId = whole( "trackId" );
			f.raceFinished = whole( "raceFinished" ) != 0;
			f.raceClock = scalar( field( "raceClock" ) );
			f.custom = whole( "custom" );
			f.held = whole( "held" );
			auto radii = field( "gateRadii" );
			for ( int j = 0, n = py.length( radii ); j < n; ++j )
				f.gateRadii.push_back( scalar( py.index( radii, j ) ) );
			auto appearance = field( "appearance" );
			auto setting = [ & ]( const char* key )
			{
				return static_cast<int>( py.integer( required( py.item( appearance, key ) ) ) );
			};
			f.appearance = { setting( "gender" ),      setting( "hair" ),           setting( "clothes" ),
			                 setting( "skinColour" ),  setting( "eyeColour" ),      setting( "hairColour1" ),
			                 setting( "hairColour2" ), setting( "clothesColour1" ), setting( "clothesColour2" ),
			                 setting( "item" ) };
			auto gates = field( "gates" );
			for ( int j = 0, n = py.length( gates ); j < n; ++j )
				f.gates.push_back( vector( py.index( gates, j ) ) );
			if ( f.target >= 0 && f.target < static_cast<int>( f.gates.size() ) )
				f.next = f.gates[ f.target ];
			auto actors = field( "actors" );
			for ( int j = 0, n = py.length( actors ); j < n; ++j )
			{
				auto item = required( py.index( actors, j ) );
				f.actors.push_back( { text( py.at( item, 0 ) ), vector( py.at( item, 1 ) ), scalar( py.at( item, 2 ) ),
				                      scalar( py.at( item, 3 ) ), scalar( py.at( item, 4 ) ), 1.f,
				                      text( py.at( item, 5 ) ), scalar( py.at( item, 6 ) ),
				                      py.integer( required( py.at( item, 7 ) ) ) != 0 } );
			}
			if ( py.error() )
				failed( "Invalid entity state" );
			if ( f.mode == "menu" )
			{
				f.camera = { f.player.x - 0.85f, 1.35f, f.player.z - 3.1f };
				f.focus = { f.player.x - 0.85f, 0.99f, f.player.z };
			}
			else
			{
				const bool mounted = f.vehicle != "avatar";
				const float behind = mounted ? 8.7f : 5.1f;
				const float angle = mounted ? scalar( field( "pitch" ) ) * .6f : -tilt;
				const float distance = behind * std::cos( angle );
				f.focus = { f.player.x, f.player.y + ( mounted ? 1.55f : 1.25f ), f.player.z };
				Vec3 offset{ -distance * std::sin( f.heading ), ( mounted ? 2.75f : 1.5f ) - behind * std::sin( angle ),
				             -distance * std::cos( f.heading ) };
				f.camera = { f.focus.x + offset.x, f.focus.y + offset.y, f.focus.z + offset.z };
				float range;
				if ( level->collision.ray( f.focus, f.camera, range ) )
				{
					const float desired = std::hypot( offset.x, offset.y, offset.z );
					// Preserve the aim ray even in a tight corner. Inside the
					// near-body zone rendering and picking both omit the pilot.
					const float factor = std::max( .02f, ( range - .18f ) / desired );
					f.camera = { f.focus.x + factor * offset.x, f.focus.y + factor * offset.y,
					             f.focus.z + factor * offset.z };
				}
			}
			return f;
		}
	};

	Game::Game( const Path& data, Renderer& renderer, Audio& audio )
	    : impl( std::make_unique<Impl>( data, renderer, audio ) )
	{
	}

	Game::~Game() = default;

	void Game::action( const char* key )
	{
		auto& s = *impl;
		s.py.dec( s.required( s.py.call( s.action, "(s)", key ) ) );
	}

	void Game::click()
	{
		impl->audio.play( "UI/clickbutton" );
	}

	Rows Game::query( const std::string& request )
	{
		auto& s = *impl;
		Impl::Result outer{ s.py, s.required( s.py.call( s.query, "(s)", request.c_str() ) ) };
		Rows rows;
		const auto count = s.py.length( outer.value );
		if ( count < 0 )
			s.failed( "Expected panel data" );
		rows.reserve( count );
		for ( int i = 0; i < count; ++i )
		{
			auto* fields = s.required( s.py.index( outer.value, i ) );
			auto& row = rows.emplace_back();
			const auto columns = s.py.length( fields );
			if ( columns < 0 )
				s.failed( "Expected panel row" );
			row.reserve( columns );
			for ( int k = 0; k < columns; ++k )
				row.push_back( s.text( s.py.index( fields, k ) ) );
		}
		return rows;
	}

	std::string Game::command( const std::string& request )
	{
		auto& s = *impl;
		Impl::Result response{ s.py, s.required( s.py.call( s.command, "(s)", request.c_str() ) ) };
		return s.text( response.value );
	}

	void Game::replaceScene( Scene scene, std::string key, bool shipped )
	{
		auto next = std::make_unique<Level>( std::move( scene ), std::move( key ) );
		impl->renderer.setScene( next->scene, shipped ? next->name : std::string{} );
		impl->level = std::move( next );
	}

	const Path& Game::data() const
	{
		return impl->data;
	}

	Frame Game::update( float dt, float turn, float forward, float pitch, bool jump, float strafe, float look,
	                    float tilt )
	{
		auto& s = *impl;
		Impl::Result row{ s.py, s.required( s.py.call( s.update, "(ddddidd)", dt, turn, forward, pitch,
		                                               static_cast<int>( jump ), strafe, look ) ) };
		return s.extract( row.value, tilt );
	}

	const Collision& Game::collision() const
	{
		return impl->level->collision;
	}
}

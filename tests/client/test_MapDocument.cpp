#include "../../client/map_document.hpp"
#include "../../client/scene.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <functional>
#include <iterator>
#include <process.h>

namespace
{
	using namespace sky;
	namespace fs = std::filesystem;

	void check( bool ok, const char* why )
	{
		if ( !ok )
		{
			std::fprintf( stderr, "map document: %s\n", why );
			std::exit( 1 );
		}
	}

	bool near( float a, float b, float eps = 0.002f )
	{
		return std::abs( a - b ) <= eps;
	}

	bool near( Vec3 a, Vec3 b, float eps = 0.002f )
	{
		return near( a.x, b.x, eps ) && near( a.y, b.y, eps ) && near( a.z, b.z, eps );
	}

	bool near( const Transform& a, const Transform& b )
	{
		return near( a.x, b.x ) && near( a.y, b.y ) && near( a.z, b.z ) && near( a.position, b.position );
	}

	void rejects( const char* why, const std::function<void()>& work )
	{
		try
		{
			work();
		}
		catch ( const std::runtime_error& )
		{
			return;
		}
		check( false, why );
	}

	std::string slurp( const Path& p )
	{
		std::ifstream in( p, std::ios::binary );
		return { std::istreambuf_iterator<char>( in ), {} };
	}

	void put( const Path& p, const std::string& s )
	{
		std::ofstream( p, std::ios::binary ) << s;
	}

	struct File
	{
		std::ofstream out;

		explicit File( const Path& p ) : out( p, std::ios::binary ) {}

		void raw( const void* p, size_t n )
		{
			out.write( static_cast<const char*>( p ), static_cast<std::streamsize>( n ) );
		}

		void number( uint32_t n )
		{
			raw( &n, 4 );
		}
	};

	Transform at( float x, float y, float z )
	{
		Transform t;
		t.position = { x, y, z };
		return t;
	}

	// Mesh 0 is a visible 2 m square, mesh 1 its invisible collider, mesh 2 a
	// 2000 m ground tile. "Post" owns meshes 0 and 1 and is placed twice.
	void fixture( const Path& data, const char* space, const char* extra )
	{
		File f( data / ( std::string( space ) + ".scene" ) );
		f.raw( "SKYSCN01", 8 );
		f.number( 3 );
		f.number( 5 );
		const auto mesh = [ & ]( const char* texture, uint32_t color, uint32_t flags, float half, bool upright )
		{
			const auto n = static_cast<uint32_t>( std::strlen( texture ) );
			f.number( n );
			f.raw( texture, n );
			f.number( color );
			f.number( flags );
			f.number( 4 );
			f.number( 6 );
			for ( int k = 0; k < 4; ++k )
			{
				const float a = ( k == 1 || k == 2 ) ? half : -half, b = k > 1 ? half : -half;
				const Vertex v{ upright ? Vec3{ a, b + half, 0 } : Vec3{ a, 0, b },
				                upright ? Vec3{ 0, 0, -1 } : Vec3{ 0, 1, 0 }, 0, 0 };
				f.raw( &v, sizeof( v ) );
			}
			for ( uint32_t i : { 0u, 1u, 2u, 0u, 2u, 3u } )
				f.number( i );
		};
		mesh( "props/post.dds", 0xffffffff, 0, 1, true );
		mesh( "", 0, 2, 1, true );
		mesh( "ground/sand.dds", 0xffffffff, 2, 1000, false );
		const Instance placed[] = { { 0, at( 5, 0, 0 ) },
		                            { 1, at( 5, 0, 0 ) },
		                            { 0, at( -5, 0, 0 ) },
		                            { 1, at( -5, 0, 0 ) },
		                            { 2, at( 0, 0, 0 ) } };
		f.raw( placed, sizeof( placed ) );
		const std::string unit = "1 0 0 0 1 0 0 0 1 ";
		put( data / ( std::string( space ) + ".catalog" ),
		     "SKYCAT01\nspace " + std::string( space ) + "\nscene 3 5\nmodels 2\nmodel 2 0 environments/shared/props/" +
		         extra + "\npart 0 " + unit + "0 0 0\npart 1 " + unit + "0 0 0\nmodel 1 1 terrain/" + space +
		         "/0 0\npart 2 " + unit + "0 0 0\nplacements 3\nplace 0 " + unit + "5 0 0\nplace 0 " + unit +
		         "-5 0 0\nplace 1 " + unit + "0 0 0\nend\n" );
	}

	constexpr const char* post = "environments/shared/props/old_post.model";

	void poses()
	{
		const auto t = mapTransform( { { 1, 2, 3 }, 90, 0, 0, { 1, 2, 3 } } );
		check( near( t.z, { 3, 0, 0 } ) && near( t.x, { 0, 0, -1 } ) && near( t.y, { 0, 2, 0 } ),
		       "yaw turns +z towards +x" );
		check( near( mapTransform( { {}, 0, 90, 0 } ).z, { 0, 1, 0 } ), "positive pitch raises the nose" );
		for ( float yaw : { -170.f, 0.f, 35.f } )
			for ( float pitch : { -90.f, -40.f, 0.f, 80.f } )
				for ( float side : { 1.f, -1.f } )
				{
					const auto a = mapTransform( { { 4, 5, 6 }, yaw, pitch, 25, { side * 2, 3, .5f } } );
					check( near( mapTransform( mapPose( a ) ), a ),
					       "pose round trip, including mirrored and vertical objects" );
				}
		Transform shear;
		shear.x = { 1, .5f, 0 };
		shear.y = { 0, 2, .25f };
		shear.position = { 7, 8, 9 };
		auto pose = mapPose( shear );
		const auto kept = mapRepose( shear, pose );
		check( std::memcmp( &kept, &shear, sizeof( shear ) ) == 0, "unchanged pose leaves matrix exact" );
		pose.yaw += 90;
		auto turned = mapRepose( shear, pose );
		check( near( turned.x, { 0, .5f, -1 } ) && near( turned.y, { .25f, 2, 0 } ) &&
		           near( turned.position, shear.position ),
		       "turning keeps shear and pivot" );
		const auto child = mapCompose( at( 0, 0, 2 ), t );
		check( near( child.position, { 7, 2, 3 } ), "child offset uses parent scale and rotation" );
	}

	void editing( const MapLibrary& lib )
	{
		const auto base = loadScene( "data/saharr_test_2.scene" );
		auto e = lib.original( "saharr_test_2" );
		check( e.objects.size() == 3, "parts of a compound model are one object" );
		const auto same = lib.compose( e );
		check( same.instances.size() == base.instances.size() && same.meshes.size() == 3,
		       "unedited map keeps every instance" );
		for ( size_t i = 0; i < base.instances.size(); ++i )
			check( std::memcmp( &same.instances[ i ].world, &base.instances[ i ].world, sizeof( Transform ) ) == 0 &&
			           same.meshes[ same.instances[ i ].mesh ].vertices.size() == 4,
			       "unedited transforms are exact" );

		const auto first = e.objects[ 0 ].id;
		e.find( first )->world.position = { 50, 0, 0 };
		const auto copy = e.duplicate( first, { 0, 0, 10 } );
		check( copy && copy != first && !e.find( copy )->original() && e.find( first )->original(),
		       "duplicate is a new object" );
		check( e.erase( e.objects[ 1 ].id ) && !e.erase( 9999 ), "erase reports whether an object existed" );
		auto s = lib.compose( e );
		int visible = 0, solid = 0;
		for ( const auto& i : s.instances )
		{
			if ( s.meshes[ i.mesh ].texture == "props/post.dds" )
			{
				++visible;
				check( near( i.world.position.x, 50 ), "edited and copied instances follow the object" );
			}
			if ( s.meshes[ i.mesh ].solid && !s.meshes[ i.mesh ].color )
				++solid;
		}
		check( visible == 2 && solid == 2, "collider travels with its model" );
		e.find( first )->solid = false;
		e.find( first )->color = 0xff800000;
		s = lib.compose( e );
		float d = 0;
		Collision walls( s );
		check( !walls.ray( { 50, 1, -5 }, { 50, 1, 5 }, d ) && walls.ray( { 50, 1, 5 }, { 50, 1, 15 }, d ) &&
		           near( d, 5 ),
		       "object collision is switched off without affecting its copy" );
		bool red = false;
		for ( const auto& m : s.meshes )
			red |= m.color == 0xff800000 && m.texture == "props/post.dds";
		check( red, "tint applies to one object only" );

		auto hit = lib.pick( e, { 50, 1, -20 }, { 0, 0, 7 } );
		check( hit.id == first && near( hit.distance, 20 ) && near( hit.point, { 50, 1, 0 } ),
		       "pick nearest visible triangle in metres" );
		hit = lib.pick( e, { 50, 1, -20 }, { 0, 0, 1 }, 5000, true, first );
		check( hit.id == copy && near( hit.distance, 30 ), "pick can ignore the dragged object" );
		check( !lib.pick( e, { 50, 50, 3 }, { 0, -1, 0 }, 5000, false ) && lib.pick( e, { 50, 50, 3 }, { 0, -1, 0 } ),
		       "terrain picks are optional" );
		Vec3 low, high;
		lib.bounds( *e.find( copy ), low, high );
		check( near( low, { 49, 0, 10 } ) && near( high, { 51, 2, 10 } ), "world bounds" );

		e.title = "Dune run";
		e.course.laps = 3;
		e.course.gates = { { { 10, 2, 30 }, 12.5f }, { { -10, 2, 30 } } };
		e.course.pickups = { { MapPickupKind::AirBoost, { 1, 20, 3 }, 1.25f } };
		e.spawn = { 1.1f, .3f, -7 };
		e.spawnYaw = .1f;
		MapObject foreign;
		foreign.model = lib.model( "environments/shared/props/lamp.model" );
		foreign.world = mapTransform( { { 0, 0, 80 }, 33, 4, 5, { 1, 2, 1 } } );
		e.add( foreign );
		MapObject wall;
		wall.model = lib.model( MapShape::Box );
		wall.world = mapTransform( { { 0, 0, 90 }, 0, 0, 0, { 8, 3, 2 } } );
		wall.tile = 2;
		for ( uint32_t i = 0; i < lib.textures().size(); ++i )
			if ( lib.textures()[ i ] == "ground/sand.dds" )
				wall.texture = i;
		check( wall.texture != 0, "original textures are offered for shapes" );
		e.add( wall );
		const auto text = lib.encode( e );
		check( text.find( "terrain/" ) == text.npos, "save contains changes, not the shipped map" );
		const auto r = lib.decode( text );
		check( lib.encode( r ) == text, "saved map is stable" );
		check( r.title == e.title && r.course.laps == 3 && r.course.gates.size() == 2 &&
		           r.course.gates[ 0 ].radius == 12.5f && r.course.gates[ 1 ].radius == 35 &&
		           r.course.pickups[ 0 ].kind == MapPickupKind::AirBoost && r.spawn.x == 1.1f && r.spawnYaw == .1f &&
		           r.objects.size() == e.objects.size(),
		       "course and spawn survive" );
		const auto a = lib.compose( e ), b = lib.compose( r );
		check( a.instances.size() == b.instances.size() && a.meshes.size() == b.meshes.size(),
		       "reloaded map has the same scene" );
		for ( size_t i = 0; i < a.instances.size(); ++i )
			check( std::memcmp( &a.instances[ i ], &b.instances[ i ], sizeof( Instance ) ) == 0,
			       "reloaded placements are exact" );
		float repeat = 0;
		for ( const auto& m : b.meshes )
			if ( m.texture == "ground/sand.dds" && m.vertices.size() == 24 )
				for ( const auto& v : m.vertices )
					repeat = std::max( repeat, v.u );
		check( near( repeat, 4 ), "shape texture repeats by metres, not by scale" );
	}

	void levels( const MapLibrary& lib )
	{
		auto e = lib.blank( "cave_track", 200 );
		check( e.objects.size() == 1 && !e.objects[ 0 ].original(), "new level has only its ground" );
		const auto make = [ & ]( MapShape shape, MapPose pose )
		{
			MapObject o;
			o.model = lib.model( shape );
			o.world = mapTransform( pose );
			e.add( o );
		};
		make( MapShape::Ramp, { { 20, 0, 0 }, 0, 0, 0, { 6, 3, 12 } } );
		make( MapShape::Stairs, { { -20, 0, 0 }, 0, 0, 0, { 6, 2, 5 } } );
		make( MapShape::Arch, { { 0, 0, 40 }, 0, 0, 0, { 20, 10, 2 } } );
		make( MapShape::Cylinder, { { 0, 0, -40 }, 0, 0, 0, { 6, 5, 6 } } );
		const auto s = lib.compose( e );
		for ( const auto& m : s.meshes )
		{
			check( !m.vertices.empty() && m.indices.size() % 3 == 0, "shape is a triangle mesh" );
			for ( auto i : m.indices )
				check( i < m.vertices.size(), "shape index in range" );
		}
		Collision world( s );
		float h = 99;
		check( world.floor( { 90, 0, 90 }, 1, 1, h ) && near( h, 0 ) && !world.floor( { 110, 0, 0 }, 5, 5, h ),
		       "ground has the requested size" );
		check( world.floor( { 20, 1.5f, 0 }, 1, 1, h ) && near( h, 1.5f ), "ramp rises evenly towards +z" );
		Vec3 top{ -20, 0, -4 };
		for ( int i = 0; i < 62; ++i )
			top = world.move( top, { top.x, top.y, top.z + .1f }, .35f, 1.8f ); // frame-sized strides
		check( near( top.y, 2, .01f ) && top.z > 2.1f, "suggested stairs can be walked up" );
		const auto through = world.move( { 0, 0, 35 }, { 0, 0, 45 }, .35f, 1.8f );
		check( near( through.z, 45 ), "gate arch is open in the middle" );
		float d = 0;
		check( world.ray( { 0, 2, -50 }, { 0, 2, -40 }, d ) && near( d, 7 ), "cylinder is solid" );
		const auto r = lib.decode( lib.encode( e ) );
		check( r.blank && r.space == "cave_track" && r.objects.size() == 5, "new level round trip" );
		e.objects.clear();
		rejects( "empty scene", [ & ] { lib.compose( e ); } );
	}

	void refusals( const MapLibrary& lib )
	{
		const auto good = lib.original( "saharr_test_2" );
		const auto invalid = [ & ]( const char* why, const std::function<void( MapEdit& )>& change )
		{
			auto e = good;
			change( e );
			rejects( why, [ & ] { lib.validate( e ); } );
		};
		invalid( "duplicate id", []( MapEdit& e ) { e.objects.push_back( e.objects[ 0 ] ); } );
		invalid( "flat object", []( MapEdit& e ) { e.objects[ 0 ].world.y = {}; } );
		invalid( "non-finite object", []( MapEdit& e ) { e.objects[ 0 ].world.position.x = NAN; } );
		invalid( "wrong model for original", []( MapEdit& e ) { e.objects[ 0 ].model = 0; } );
		invalid( "title with line break", []( MapEdit& e ) { e.title = "a\nend"; } );
		invalid( "unreachable gate", []( MapEdit& e ) { e.course.gates = { { { 990, 0, 0 } } }; } );
		invalid( "sprint with laps",
		         []( MapEdit& e )
		         {
			         e.course.circuit = false;
			         e.course.laps = 2;
		         } );
		const auto text = lib.encode( good );
		for ( size_t n = 0; n < text.size(); ++n )
			rejects( "truncated save", [ & ] { lib.decode( text.substr( 0, n ) ); } );
		const auto body = text.substr( 0, text.rfind( "end" ) );
		for ( const char* extra :
		      { "hide 1234\nend\n", "add 0 0 ffffffff 1 4 1 0 0 0 1 0 0 0 1 0 0 0\nend\n", "model ../../outside\nend\n",
		        "texture C:/other.dds\nend\n", "gate 1 2 nan 10\nend\n", "gate 1 2 3 10 11\nend\n",
		        "run something\nend\n", "end\nend\n" } )
			rejects( "malformed record", [ & ] { lib.decode( body + extra ); } );
	}

	void files( const MapLibrary& lib )
	{
		auto e = lib.original( "cave_track" );
		e.title = "First";
		lib.save( 1, e );
		e.title = "Second";
		e.erase( e.objects[ 0 ].id );
		lib.save( 1, e );
		check( lib.load( 1 ).title == "Second" && lib.load( 1 ).objects.size() == 2 && !fs::exists( "kit-01.new" ),
		       "save replaces its slot" );
		rejects( "empty slot", [ & ] { lib.load( 2 ); } );
		rejects( "slot zero", [ & ] { lib.save( 0, e ); } );
		rejects( "slot out of range", [ & ] { lib.load( MapLibrary::slotCount + 1 ); } );
		put( "kit-03.map", "broken" );
		auto slots = lib.slots();
		check( slots.size() == MapLibrary::slotCount && slots[ 0 ].used && slots[ 0 ].title == "Second" &&
		           slots[ 0 ].error.empty() && !slots[ 1 ].used && slots[ 2 ].used && !slots[ 2 ].error.empty(),
		       "slot list reports used, free and damaged slots" );
		put( "private.txt", "keep" );
		fs::create_hard_link( "private.txt", "kit-04.map" );
		rejects( "read through hard link", [ & ] { lib.load( 4 ); } );
		rejects( "replace hard link", [ & ] { lib.save( 4, e ); } );
		rejects( "delete hard link", [ & ] { lib.remove( 4 ); } );
		fs::create_hard_link( "private.txt", "kit-05.new" );
		rejects( "staging hard link", [ & ] { lib.save( 5, e ); } );
		check( slurp( "private.txt" ) == "keep" && fs::exists( "kit-04.map" ), "linked file is untouched" );
		lib.remove( 1 );
		check( !fs::exists( "kit-01.map" ) && !lib.slots()[ 0 ].used, "slot removed" );
		lib.remove( 1 );
	}

	void mismatch()
	{
		const auto file = Path( "data/cave_track.catalog" );
		const auto text = slurp( file );
		auto changed = text;
		changed.replace( changed.find( "scene 3 5" ), 9, "scene 3 6" );
		put( file, changed );
		rejects( "catalog from another scene", [] { MapLibrary lib( "data" ); } );
		put( file, text );
	}
}

int main()
{
	const auto start = fs::current_path();
	const auto root = fs::temp_directory_path() / ( "sky-map-check-" + std::to_string( _getpid() ) );
	fs::create_directories( root / "data" );
	fs::current_path( root );
	fixture( "data", "saharr_test_2", "old_post.model" );
	fixture( "data", "cave_track", "lamp.model" );
	{
		const MapLibrary lib( "data" );
		const auto& m = lib.models()[ lib.model( post ) ];
		check( m.label == "Old post" && m.category == "Props" && m.solid && !m.terrain && near( m.high, { 1, 2, 0 } ),
		       "palette entry" );
		poses();
		editing( lib );
		levels( lib );
		refusals( lib );
		files( lib );
		mismatch();
	}
	fs::current_path( start );
	fs::remove_all( root );
}

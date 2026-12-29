#include "map_document.hpp"
#include "isolation.hpp"
#include "route.hpp"
#include "scene.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <cstring>
#include <fstream>
#include <limits>
#include <map>
#include <string_view>
#include <tuple>
#include <unordered_set>
#include <utility>

namespace sky
{
	namespace
	{
		constexpr size_t maxText = 8u << 20, maxGeometry = 256u << 20;
		constexpr float farthest = 100000, degrees = 57.29577951308232f;
		constexpr std::string_view mapHeader = "SKYMAP01", catalogHeader = "SKYCAT01";
		constexpr const char* spaceNames[] = { "saharr_test_2", "cave_track" };
		constexpr uint32_t absent = std::numeric_limits<uint32_t>::max();

		[[noreturn]] void fail( const std::string& what )
		{
			throw std::runtime_error( what );
		}

		void require( bool ok, const char* what )
		{
			if ( !ok )
				fail( what );
		}

		struct D
		{
			double x, y, z;
		};

		D wide( Vec3 v )
		{
			return { v.x, v.y, v.z };
		}

		Vec3 slim( D v )
		{
			return { static_cast<float>( v.x ), static_cast<float>( v.y ), static_cast<float>( v.z ) };
		}

		D operator+( D a, D b )
		{
			return { a.x + b.x, a.y + b.y, a.z + b.z };
		}

		D operator-( D a, D b )
		{
			return { a.x - b.x, a.y - b.y, a.z - b.z };
		}

		D operator*( D a, double s )
		{
			return { a.x * s, a.y * s, a.z * s };
		}

		double dot( D a, D b )
		{
			return a.x * b.x + a.y * b.y + a.z * b.z;
		}

		D cross( D a, D b )
		{
			return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
		}

		double norm( D a )
		{
			return std::sqrt( dot( a, a ) );
		}

		D turn( const Transform& t, D v )
		{
			return wide( t.x ) * v.x + wide( t.y ) * v.y + wide( t.z ) * v.z;
		}

		D point( const Transform& t, D v )
		{
			return wide( t.position ) + turn( t, v );
		}

		bool within( Vec3 v, float limit )
		{
			return std::abs( v.x ) <= limit && std::abs( v.y ) <= limit && std::abs( v.z ) <= limit;
		}

		// The play area enforced by the world's own fall recovery and flight ceiling.
		bool reachable( Vec3 v )
		{
			return std::abs( v.x ) < 985 && std::abs( v.z ) < 985 && v.y > -90 && v.y < 280;
		}

		bool same( const Transform& a, const Transform& b )
		{
			return std::memcmp( &a, &b, sizeof( Transform ) ) == 0;
		}

		void grow( Vec3& low, Vec3& high, Vec3 p )
		{
			low = { std::min( low.x, p.x ), std::min( low.y, p.y ), std::min( low.z, p.z ) };
			high = { std::max( high.x, p.x ), std::max( high.y, p.y ), std::max( high.z, p.z ) };
		}

		// Enclose a transformed box; never larger than the box of its eight corners.
		void enclose( const Transform& t, Vec3 low, Vec3 high, Vec3& outLow, Vec3& outHigh )
		{
			const D mid = point( t, ( wide( low ) + wide( high ) ) * .5 ), half = ( wide( high ) - wide( low ) ) * .5;
			const D x = wide( t.x ) * half.x, y = wide( t.y ) * half.y, z = wide( t.z ) * half.z;
			const D reach{ std::abs( x.x ) + std::abs( y.x ) + std::abs( z.x ),
			               std::abs( x.y ) + std::abs( y.y ) + std::abs( z.y ),
			               std::abs( x.z ) + std::abs( y.z ) + std::abs( z.z ) };
			outLow = slim( mid - reach );
			outHigh = slim( mid + reach );
		}

		constexpr Vec3 nowhere{ std::numeric_limits<float>::max(), std::numeric_limits<float>::max(),
		                        std::numeric_limits<float>::max() };
		constexpr Vec3 lowest{ -nowhere.x, -nowhere.y, -nowhere.z };

		bool printable( std::string_view s, size_t limit )
		{
			return !s.empty() && s.size() <= limit && s.front() != ' ' && s.back() != ' ' &&
			       std::all_of( s.begin(), s.end(), []( char c ) { return c >= 32 && c < 127; } );
		}

		// One record per line, fields separated by a single space. No escapes: the
		// only free text is a trailing field and cannot contain a line break.
		class Record
		{
			std::string_view rest;
			bool more;

		public:
			explicit Record( std::string_view line ) : rest( line ), more( true ) {}

			std::string_view word()
			{
				require( more, "Map data: missing field" );
				const auto n = rest.find( ' ' );
				const auto w = rest.substr( 0, n );
				more = n != rest.npos;
				rest = more ? rest.substr( n + 1 ) : std::string_view{};
				require( !w.empty(), "Map data: empty field" );
				return w;
			}

			template <class T> T number( T low, T high, int base = 10 )
			{
				const auto w = word();
				T v{};
				std::from_chars_result r;
				if constexpr ( std::is_floating_point_v<T> )
					r = std::from_chars( w.data(), w.data() + w.size(), v );
				else
					r = std::from_chars( w.data(), w.data() + w.size(), v, base );
				require( r.ec == std::errc{} && r.ptr == w.data() + w.size() && v >= low && v <= high,
				         "Map data: number out of range" );
				return v;
			}

			float real( float limit )
			{
				return number( -limit, limit );
			}

			Vec3 vec( float limit )
			{
				Vec3 v;
				v.x = real( limit );
				v.y = real( limit );
				v.z = real( limit );
				return v;
			}

			Transform transform( float limit )
			{
				Transform t;
				t.x = vec( limit );
				t.y = vec( limit );
				t.z = vec( limit );
				t.position = vec( limit );
				return t;
			}

			std::string text()
			{
				require( more && printable( rest, 1024 ), "Map data: invalid text" );
				more = false;
				return std::string( rest );
			}

			void end() const
			{
				require( !more, "Map data: unexpected field" );
			}
		};

		class Lines
		{
			std::string_view rest;

		public:
			explicit Lines( std::string_view text ) : rest( text ) {}

			Record next()
			{
				const auto n = rest.find( '\n' );
				require( n != rest.npos, "Map data: incomplete file" );
				auto line = rest.substr( 0, n );
				rest.remove_prefix( n + 1 );
				if ( !line.empty() && line.back() == '\r' )
					line.remove_suffix( 1 );
				return Record( line );
			}

			Record next( std::string_view key )
			{
				auto r = next();
				if ( r.word() != key )
					fail( "Map data: expected " + std::string( key ) );
				return r;
			}

			void end() const
			{
				require( rest.empty(), "Map data: content after the end" );
			}
		};

		class Writer
		{
		public:
			std::string out;

			Writer& word( std::string_view s )
			{
				if ( !out.empty() && out.back() != '\n' )
					out += ' ';
				out += s;
				return *this;
			}

			template <class T> Writer& number( T v )
			{
				char b[ 48 ];
				const auto r = std::to_chars( b, b + sizeof( b ), v );
				return word( { b, static_cast<size_t>( r.ptr - b ) } );
			}

			Writer& hex( uint64_t v )
			{
				char b[ 20 ];
				const auto r = std::to_chars( b, b + sizeof( b ), v, 16 );
				return word( { b, static_cast<size_t>( r.ptr - b ) } );
			}

			Writer& vec( Vec3 v )
			{
				return number( v.x ).number( v.y ).number( v.z );
			}

			Writer& transform( const Transform& t )
			{
				return vec( t.x ).vec( t.y ).vec( t.z ).vec( t.position );
			}

			void line()
			{
				out += '\n';
			}
		};

		// Identifies a shipped placement by content, so saves survive a different
		// placement order. The caller resolves exact duplicates by rehashing.
		uint64_t digest( std::string_view name, const Transform& t, uint64_t h = 0xcbf29ce484222325u )
		{
			const auto mix = [ & ]( const void* p, size_t n )
			{
				for ( auto* b = static_cast<const unsigned char*>( p ); n--; ++b )
					h = ( h ^ *b ) * 0x100000001b3u;
			};
			mix( name.data(), name.size() );
			mix( &t, sizeof( t ) );
			return h;
		}

		std::string describe( const std::string& name, std::string& category )
		{
			const auto dye = name.find( '|' );
			const auto path = name.substr( 0, dye );
			const auto slash = path.rfind( '/' );
			const auto stem = slash == path.npos ? 0 : slash + 1;
			std::string label = path.substr( stem, path.rfind( '.' ) - stem );
			std::replace( label.begin(), label.end(), '_', ' ' );
			if ( !label.empty() && label[ 0 ] >= 'a' && label[ 0 ] <= 'z' )
				label[ 0 ] -= 32;
			if ( dye != name.npos )
				label += " (" + name.substr( name.find( '=', dye ) + 1 ) + ")";
			size_t start = 0;
			int used = 0;
			while ( start < stem && used < 2 )
			{
				const auto end = path.find( '/', start );
				auto part = path.substr( start, end - start );
				start = end + 1;
				if ( part == "environments" || part == "shared" )
					continue;
				if ( part[ 0 ] >= 'a' && part[ 0 ] <= 'z' )
					part[ 0 ] -= 32;
				if ( used++ )
					category += " / ";
				category += part;
			}
			if ( category.empty() )
				category = "Other";
			return label;
		}

		// Unit shapes stand on y=0, centred in x/z; Ground hangs below y=0. Texture
		// coordinates depend on the final size so that paint is never stretched.
		Mesh shapeMesh( MapShape shape, Vec3 size = { 1, 1, 1 }, float tile = 1 )
		{
			Mesh m;
			const auto measure = [ & ]( Vec3 a, Vec3 b )
			{
				return std::hypot( ( b.x - a.x ) * size.x, ( b.y - a.y ) * size.y, ( b.z - a.z ) * size.z ) / tile;
			};
			const auto quad = [ & ]( Vec3 a, Vec3 b, Vec3 c, Vec3 d, Vec3 n )
			{
				const auto i = static_cast<uint32_t>( m.vertices.size() );
				const float u = measure( a, b ), v = measure( a, d );
				m.vertices.insert( m.vertices.end(),
				                   { { a, n, 0, 0 }, { b, n, u, 0 }, { c, n, u, v }, { d, n, 0, v } } );
				m.indices.insert( m.indices.end(), { i, i + 1, i + 2, i, i + 2, i + 3 } );
			};
			const auto box = [ & ]( Vec3 l, Vec3 h )
			{
				quad( { l.x, h.y, l.z }, { h.x, h.y, l.z }, { h.x, h.y, h.z }, { l.x, h.y, h.z }, { 0, 1, 0 } );
				quad( { l.x, l.y, h.z }, { h.x, l.y, h.z }, { h.x, l.y, l.z }, { l.x, l.y, l.z }, { 0, -1, 0 } );
				quad( { l.x, h.y, l.z }, { h.x, h.y, l.z }, { h.x, l.y, l.z }, { l.x, l.y, l.z }, { 0, 0, -1 } );
				quad( { h.x, h.y, h.z }, { l.x, h.y, h.z }, { l.x, l.y, h.z }, { h.x, l.y, h.z }, { 0, 0, 1 } );
				quad( { l.x, h.y, h.z }, { l.x, h.y, l.z }, { l.x, l.y, l.z }, { l.x, l.y, h.z }, { -1, 0, 0 } );
				quad( { h.x, h.y, l.z }, { h.x, h.y, h.z }, { h.x, l.y, h.z }, { h.x, l.y, l.z }, { 1, 0, 0 } );
			};
			switch ( shape )
			{
				case MapShape::Box:
					box( { -.5f, 0, -.5f }, { .5f, 1, .5f } );
					break;
				case MapShape::Ground:
					box( { -.5f, -1, -.5f }, { .5f, 0, .5f } );
					break;
				case MapShape::Ramp:
				{
					constexpr float r = .70710678f;
					quad( { -.5f, 1, .5f }, { .5f, 1, .5f }, { .5f, 0, -.5f }, { -.5f, 0, -.5f }, { 0, r, -r } );
					quad( { .5f, 1, .5f }, { -.5f, 1, .5f }, { -.5f, 0, .5f }, { .5f, 0, .5f }, { 0, 0, 1 } );
					quad( { -.5f, 0, .5f }, { .5f, 0, .5f }, { .5f, 0, -.5f }, { -.5f, 0, -.5f }, { 0, -1, 0 } );
					for ( float x : { -.5f, .5f } )
					{
						const auto i = static_cast<uint32_t>( m.vertices.size() );
						for ( Vec3 p : { Vec3{ x, 0, -.5f }, Vec3{ x, 1, .5f }, Vec3{ x, 0, .5f } } )
							m.vertices.push_back( { p, { 2 * x, 0, 0 }, p.z * size.z / tile, -p.y * size.y / tile } );
						m.indices.insert( m.indices.end(), { i, i + 1, i + 2 } );
					}
					break;
				}
				case MapShape::Stairs:
					m.solid = false; // see stairSlope
					for ( int i = 0; i < 10; ++i )
						box( { -.5f, 0, -.41f + i * .09f },
						     { .5f, ( i + 1 ) * .1f, i == 9 ? .5f : -.41f + ( i + 1 ) * .09f } );
					break;
				case MapShape::Arch:
					box( { -.5f, 0, -.5f }, { -.4f, .86f, .5f } );
					box( { .4f, 0, -.5f }, { .5f, .86f, .5f } );
					box( { -.5f, .86f, -.5f }, { .5f, 1, .5f } );
					break;
				case MapShape::Cylinder:
				{
					constexpr int sides = 24;
					const float around = std::max( 1.f, std::round( 1.5707963f * ( size.x + size.z ) / tile ) );
					for ( int i = 0; i <= sides; ++i )
					{
						const float a = 6.2831853f * i / sides, x = std::sin( a ), z = std::cos( a ),
						            u = around * i / sides;
						m.vertices.push_back( { { x / 2, 1, z / 2 }, { x, 0, z }, u, 0 } );
						m.vertices.push_back( { { x / 2, 0, z / 2 }, { x, 0, z }, u, size.y / tile } );
						if ( i < sides )
						{
							const auto k = static_cast<uint32_t>( 2 * i );
							m.indices.insert( m.indices.end(), { k, k + 2, k + 3, k, k + 3, k + 1 } );
						}
					}
					for ( float y : { 0.f, 1.f } )
					{
						const auto first = static_cast<uint32_t>( m.vertices.size() );
						for ( int i = 0; i < sides; ++i )
						{
							const float a = 6.2831853f * i / sides, x = std::sin( a ) / 2, z = std::cos( a ) / 2;
							m.vertices.push_back(
							    { { x, y, z }, { 0, 2 * y - 1, 0 }, x * size.x / tile, z * size.z / tile } );
							if ( i > 1 )
								m.indices.insert( m.indices.end(), { first, first + i - 1, first + i } );
						}
					}
					break;
				}
				case MapShape::None:
					fail( "Unknown kit shape" );
			}
			return m;
		}

		// Short strides cannot climb risers, so stairs collide as an invisible slope
		// through the edges of their treads.
		Mesh stairSlope()
		{
			Mesh m;
			m.color = 0;
			for ( float x : { -.5f, .5f } )
				for ( Vec3 p : { Vec3{ x, 0, -.5f }, Vec3{ x, 1, .4f }, Vec3{ x, 1, .5f }, Vec3{ x, 0, .5f } } )
					m.vertices.push_back( { p, { 0, 1, 0 }, 0, 0 } );
			m.indices = { 0, 1, 5, 0, 5, 4, 1, 2, 6, 1, 6, 5, 2, 3, 7, 2, 7, 6,
			              3, 0, 4, 3, 4, 7, 0, 2, 1, 0, 3, 2, 4, 5, 6, 4, 6, 7 };
			return m;
		}

		uint32_t tint( uint32_t a, uint32_t b )
		{
			if ( b == 0xffffffff )
				return a;
			uint32_t out = 0;
			for ( int k = 0; k < 32; k += 8 )
				out |= ( ( ( a >> k & 255 ) * ( b >> k & 255 ) + 127 ) / 255 ) << k;
			return out;
		}

		size_t bytes( const Mesh& m )
		{
			return m.vertices.size() * sizeof( Vertex ) + m.indices.size() * sizeof( uint32_t );
		}

		Path slotFile( int slot, const char* suffix )
		{
			require( slot >= 1 && slot <= MapLibrary::slotCount, "Unknown map slot" );
			char name[ 16 ];
			std::snprintf( name, sizeof( name ), "kit-%02d.%s", slot, suffix );
			return name;
		}

		// The handle, not the name, is checked: links to other files are refused
		// before a byte is read or deleted. Returns false only for an absent file.
		bool openSlot( const Path& path, DWORD access, Handle& file, uint64_t& size )
		{
			file.h = CreateFileW( path.c_str(), access, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
			                      FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OPEN_REPARSE_POINT, nullptr );
			if ( file.h == INVALID_HANDLE_VALUE && GetLastError() == ERROR_FILE_NOT_FOUND )
				return false;
			check( file.h != INVALID_HANDLE_VALUE, "open map slot" );
			BY_HANDLE_FILE_INFORMATION info{};
			check( GetFileInformationByHandle( file.h, &info ) != FALSE, "inspect map slot" );
			require( !( info.dwFileAttributes & ( FILE_ATTRIBUTE_REPARSE_POINT | FILE_ATTRIBUTE_DIRECTORY ) ) &&
			             info.nNumberOfLinks == 1 && GetFileType( file.h ) == FILE_TYPE_DISK,
			         "This map slot is a link, not a saved map" );
			size = ( static_cast<uint64_t>( info.nFileSizeHigh ) << 32 ) | info.nFileSizeLow;
			return true;
		}

		bool readSlot( int slot, std::string& text )
		{
			Handle file;
			uint64_t size = 0;
			if ( !openSlot( slotFile( slot, "map" ), GENERIC_READ, file, size ) )
				return false;
			require( size > 0 && size <= maxText, "Saved map has an invalid size" );
			text.resize( static_cast<size_t>( size ) );
			DWORD n = 0;
			check( ReadFile( file.h, text.data(), static_cast<DWORD>( size ), &n, nullptr ) && n == size,
			       "read map slot" );
			return true;
		}

		void discard( const Path& path )
		{
			Handle file;
			uint64_t size = 0;
			if ( !openSlot( path, DELETE, file, size ) )
				return;
			FILE_DISPOSITION_INFO info{ TRUE };
			check( SetFileInformationByHandle( file.h, FileDispositionInfo, &info, sizeof( info ) ) != FALSE,
			       "delete map slot" );
		}
	}

	uint32_t MapEdit::add( MapObject object )
	{
		object.id = nextId++;
		object.source = 0;
		objects.push_back( object );
		return object.id;
	}

	MapObject* MapEdit::find( uint32_t id )
	{
		return const_cast<MapObject*>( std::as_const( *this ).find( id ) );
	}

	const MapObject* MapEdit::find( uint32_t id ) const
	{
		const auto it =
		    std::find_if( objects.begin(), objects.end(), [ = ]( const MapObject& o ) { return o.id == id; } );
		return it == objects.end() ? nullptr : &*it;
	}

	bool MapEdit::erase( uint32_t id )
	{
		return std::erase_if( objects, [ = ]( const MapObject& o ) { return o.id == id; } ) != 0;
	}

	uint32_t MapEdit::duplicate( uint32_t id, Vec3 offset )
	{
		const auto* from = find( id );
		if ( !from )
			return 0;
		auto copy = *from;
		copy.world.position = slim( wide( copy.world.position ) + wide( offset ) );
		return add( copy );
	}

	Transform mapCompose( const Transform& local, const Transform& parent )
	{
		return { slim( turn( parent, wide( local.x ) ) ), slim( turn( parent, wide( local.y ) ) ),
		         slim( turn( parent, wide( local.z ) ) ), slim( point( parent, wide( local.position ) ) ) };
	}

	MapPose mapPose( const Transform& t )
	{
		MapPose p;
		p.position = t.position;
		D x = wide( t.x ), y = wide( t.y ), z = wide( t.z );
		const double sx = norm( x ), sy = norm( y ), sz = norm( z );
		const bool mirror = dot( cross( x, y ), z ) < 0;
		p.scale = slim( { mirror ? -sx : sx, sy, sz } );
		// Orthonormalize from z then y; authored shear stays in the matrix.
		if ( sz < 1e-12 || sy < 1e-12 )
			return p;
		z = z * ( 1 / sz );
		y = y - z * dot( y, z );
		const double flat = norm( y );
		if ( flat < 1e-12 )
			return p;
		y = y * ( 1 / flat );
		x = cross( y, z );
		const double sine = std::clamp( z.y, -1., 1. );
		p.pitch = static_cast<float>( std::asin( sine ) * degrees );
		if ( std::abs( sine ) < 0.999999 )
		{
			p.yaw = static_cast<float>( std::atan2( z.x, z.z ) * degrees );
			p.roll = static_cast<float>( std::atan2( -x.y, y.y ) * degrees );
		}
		else
			p.yaw = static_cast<float>( std::atan2( -x.z, x.x ) * degrees );
		return p;
	}

	Transform mapTransform( const MapPose& p )
	{
		const double yaw = p.yaw / degrees, pitch = p.pitch / degrees, roll = p.roll / degrees;
		const double cy = std::cos( yaw ), sy = std::sin( yaw ), cp = std::cos( pitch ), sp = std::sin( pitch ),
		             cr = std::cos( roll ), sr = std::sin( roll );
		// Row vectors: roll about z, pitch about x (nose up), then heading.
		const D x{ cr * cy + sr * sp * sy, -sr * cp, -cr * sy + sr * sp * cy };
		const D y{ sr * cy - cr * sp * sy, cr * cp, -sr * sy - cr * sp * cy };
		const D z{ cp * sy, sp, cp * cy };
		return { slim( x * p.scale.x ), slim( y * p.scale.y ), slim( z * p.scale.z ), p.position };
	}

	Transform mapRepose( const Transform& before, const MapPose& to )
	{
		const auto from = mapPose( before );
		Transform out = before;
		out.position = to.position;
		const auto resize = []( Vec3 row, float old, float now )
		{
			return old == now ? row : slim( wide( row ) * ( static_cast<double>( now ) / old ) );
		};
		if ( from.scale.x == 0 || from.scale.y == 0 || from.scale.z == 0 )
			return mapTransform( to );
		out.x = resize( out.x, from.scale.x, to.scale.x );
		out.y = resize( out.y, from.scale.y, to.scale.y );
		out.z = resize( out.z, from.scale.z, to.scale.z );
		if ( from.yaw == to.yaw && from.pitch == to.pitch && from.roll == to.roll )
			return out;
		const auto was = mapTransform( { {}, from.yaw, from.pitch, from.roll } ),
		           now = mapTransform( { {}, to.yaw, to.pitch, to.roll } );
		const auto rotate = [ & ]( Vec3 row )
		{
			const D v = wide( row );
			return slim( turn( now, { dot( v, wide( was.x ) ), dot( v, wide( was.y ) ), dot( v, wide( was.z ) ) } ) );
		};
		out.x = rotate( out.x );
		out.y = rotate( out.y );
		out.z = rotate( out.z );
		return out;
	}

	MapLibrary::MapLibrary( const Path& data )
	{
		shapes();
		for ( const char* name : spaceNames )
			read( data, name );
		images.emplace_back();
		for ( const Mesh& m : geometry )
			if ( !m.texture.empty() && !m.texture.starts_with( "generated/" ) )
				images.push_back( m.texture );
		std::sort( images.begin(), images.end() );
		images.erase( std::unique( images.begin(), images.end() ), images.end() );
	}

	void MapLibrary::shapes()
	{
		constexpr struct
		{
			MapShape shape;
			const char* name;
			const char* label;
			Vec3 size;
		} kit[] = { { MapShape::Box, "kit/box", "Box", { 4, 4, 4 } },
		            { MapShape::Ramp, "kit/ramp", "Ramp", { 8, 3, 14 } },
		            { MapShape::Cylinder, "kit/cylinder", "Cylinder", { 4, 6, 4 } },
		            { MapShape::Stairs, "kit/stairs", "Stairs", { 6, 2, 5 } },
		            { MapShape::Arch, "kit/arch", "Gate arch", { 24, 12, 2 } },
		            { MapShape::Ground, "kit/ground", "Ground slab", { 40, 1, 40 } } };

		for ( const auto& k : kit )
		{
			MapModel m;
			m.name = k.name;
			m.label = k.label;
			m.category = "Kit shapes";
			m.shape = k.shape;
			m.size = k.size;
			m.parts.push_back( { static_cast<uint32_t>( geometry.size() ), {} } );
			geometry.push_back( shapeMesh( k.shape ) );
			if ( k.shape == MapShape::Stairs )
			{
				m.parts.push_back( { static_cast<uint32_t>( geometry.size() ), {} } );
				geometry.push_back( stairSlope() );
			}
			m.low = nowhere;
			m.high = lowest;
			for ( const auto& v : geometry.back().vertices )
				grow( m.low, m.high, v.position );
			names.emplace( m.name, static_cast<uint32_t>( palette.size() ) );
			palette.push_back( std::move( m ) );
		}
	}

	void MapLibrary::read( const Path& data, const std::string& name )
	{
		const auto file = data / ( name + ".catalog" );
		plainFile( file );
		const auto size = std::filesystem::file_size( file );
		require( size > 0 && size <= maxText, "Map catalog has an invalid size" );
		std::string text( static_cast<size_t>( size ), '\0' );
		std::ifstream in( file, std::ios::binary );
		require( static_cast<bool>( in.read( text.data(), static_cast<std::streamsize>( size ) ) ),
		         "Could not read the map catalog" );
		auto scene = loadScene( data / ( name + ".scene" ) );

		Lines lines( text );
		lines.next( catalogHeader ).end();
		auto r = lines.next( "space" );
		if ( r.text() != name )
			fail( "Map catalog belongs to another space" );
		r = lines.next( "scene" );
		const auto meshCount = r.number<size_t>( 1, 65536 ), instanceCount = r.number<size_t>( 1, 524288 );
		r.end();
		if ( meshCount != scene.meshes.size() || instanceCount != scene.instances.size() )
			fail( "Map catalog does not match " + name + ".scene; prepare the map data again" );

		// Both spaces share many props. A model already loaded keeps its first
		// geometry, and the second copy is released with the scene.
		std::vector<uint32_t> moved( scene.meshes.size(), absent ), local;
		r = lines.next( "models" );
		const auto modelCount = r.number<uint32_t>( 1, 65536 );
		r.end();
		local.reserve( modelCount );
		std::vector<std::vector<uint32_t>> expected( modelCount );
		for ( uint32_t i = 0; i < modelCount; ++i )
		{
			r = lines.next( "model" );
			const auto parts = r.number<uint32_t>( 1, 16384 );
			MapModel m;
			m.terrain = r.number( 0, 1 ) != 0;
			m.name = r.text();
			const auto known = names.find( m.name );
			const bool fresh = known == names.end();
			m.low = nowhere;
			m.high = lowest;
			m.solid = false;
			for ( uint32_t k = 0; k < parts; ++k )
			{
				r = lines.next( "part" );
				const auto mesh = r.number<uint32_t>( 0, static_cast<uint32_t>( meshCount - 1 ) );
				const auto pose = r.transform( 1e7f );
				r.end();
				expected[ i ].push_back( mesh );
				if ( !fresh )
					continue;
				if ( moved[ mesh ] == absent )
				{
					moved[ mesh ] = static_cast<uint32_t>( geometry.size() );
					geometry.push_back( std::move( scene.meshes[ mesh ] ) );
				}
				const Mesh& g = geometry[ moved[ mesh ] ];
				m.solid |= g.solid;
				for ( const auto& v : g.vertices )
					grow( m.low, m.high, slim( point( pose, wide( v.position ) ) ) );
				m.parts.push_back( { moved[ mesh ], pose } );
			}
			if ( !fresh )
			{
				require( palette[ known->second ].parts.size() == parts, "Map catalogs disagree about a shared model" );
				local.push_back( known->second );
				continue;
			}
			if ( m.terrain )
			{
				m.label = "Terrain " + m.name.substr( m.name.rfind( '/' ) + 1 );
				m.category = "Terrain";
			}
			else
				m.label = describe( m.name, m.category );
			local.push_back( static_cast<uint32_t>( palette.size() ) );
			names.emplace( m.name, local.back() );
			palette.push_back( std::move( m ) );
		}

		Space s;
		s.name = name;
		r = lines.next( "placements" );
		const auto placementCount = r.number<uint32_t>( 1, static_cast<uint32_t>( maxObjects ) );
		r.end();
		s.placements.reserve( placementCount );
		s.instances.reserve( scene.instances.size() );
		for ( const auto& i : scene.instances )
			s.instances.push_back( i.world );
		std::unordered_set<uint64_t> keys;
		uint32_t first = 0;
		for ( uint32_t i = 0; i < placementCount; ++i )
		{
			r = lines.next( "place" );
			const auto model = r.number<uint32_t>( 0, modelCount - 1 );
			const auto world = r.transform( 1e7f );
			r.end();
			const auto& parts = expected[ model ];
			require( parts.size() <= scene.instances.size() - first, "Map catalog has too many placements" );
			for ( size_t k = 0; k < parts.size(); ++k )
				require( scene.instances[ first + k ].mesh == parts[ k ], "Map catalog does not match its scene" );
			const auto& modelName = palette[ local[ model ] ].name;
			auto key = digest( modelName, world );
			while ( !keys.insert( key ).second )
				key = digest( modelName, world, key );
			s.placements.push_back( { local[ model ], first, key, world } );
			first += static_cast<uint32_t>( parts.size() );
		}
		require( first == scene.instances.size(), "Map catalog does not cover its scene" );
		lines.next( "end" ).end();
		lines.end();
		spaces.push_back( std::move( s ) );
	}

	const MapLibrary::Space& MapLibrary::space( const std::string& name ) const
	{
		for ( const auto& s : spaces )
			if ( s.name == name )
				return s;
		fail( "Unknown map space" );
	}

	uint32_t MapLibrary::model( const std::string& name ) const
	{
		const auto it = names.find( name );
		if ( it == names.end() )
			fail( "Model is not part of the installed game: " + name );
		return it->second;
	}

	uint32_t MapLibrary::model( MapShape shape ) const
	{
		require( shape > MapShape::None && shape <= MapShape::Ground, "Unknown kit shape" );
		return static_cast<uint32_t>( shape ) - 1;
	}

	MapEdit MapLibrary::original( const std::string& name ) const
	{
		const auto& s = space( name );
		MapEdit e;
		e.space = name;
		e.title = name == "cave_track" ? "Cave Track" : "Saharr";
		e.objects.reserve( s.placements.size() );
		for ( const auto& p : s.placements )
		{
			MapObject o;
			o.id = o.source = e.nextId++;
			o.model = p.model;
			o.world = p.world;
			e.objects.push_back( o );
		}
		const auto line = ridingLine( name == "cave_track" );
		e.spawn = line[ 0 ];
		e.spawnYaw = std::atan2( line[ 1 ].x - line[ 0 ].x, line[ 1 ].z - line[ 0 ].z );
		// The riding line floats above the road. Put the feet on the surface below it.
		if ( const auto hit = pick( e, { line[ 0 ].x, line[ 0 ].y + 2, line[ 0 ].z }, { 0, -1, 0 }, 40 ) )
			e.spawn = hit.point;
		return e;
	}

	MapEdit MapLibrary::blank( const std::string& name, float groundSize ) const
	{
		require( groundSize >= 10 && groundSize <= 4000, "Ground must be 10 to 4000 metres wide" );
		space( name );
		MapEdit e;
		e.space = name;
		e.title = "New map";
		e.blank = true;
		MapObject ground;
		ground.model = model( MapShape::Ground );
		ground.world = mapTransform( { {}, 0, 0, 0, { groundSize, 2, groundSize } } );
		ground.color = 0xffc9a878;
		for ( const auto& m : palette )
		{
			if ( !m.terrain )
				continue;
			const auto& texture = geometry[ m.parts[ 0 ].mesh ].texture;
			const auto it = std::lower_bound( images.begin(), images.end(), texture );
			if ( texture.empty() || it == images.end() || *it != texture )
				continue;
			ground.texture = static_cast<uint32_t>( it - images.begin() );
			ground.color = 0xffffffff;
			ground.tile = 10;
			break;
		}
		e.add( ground );
		return e;
	}

	void MapLibrary::validate( const MapEdit& e ) const
	{
		const auto& s = space( e.space );
		require( printable( e.title, 48 ), "Map title must be 1 to 48 plain characters" );
		require( e.objects.size() <= maxObjects, "This map has too many objects" );
		std::unordered_set<uint32_t> ids;
		ids.reserve( e.objects.size() );
		std::vector<bool> used( s.placements.size() );
		for ( const auto& o : e.objects )
		{
			require( o.id && o.id < e.nextId && ids.insert( o.id ).second, "Map object identifiers are inconsistent" );
			require( o.model < palette.size() && o.texture < images.size(),
			         "Map object uses an unknown model or texture" );
			require( o.tile >= .1f && o.tile <= 1000, "Texture repeat must be 0.1 to 1000 metres" );
			if ( o.source )
			{
				require( !e.blank && o.source <= s.placements.size() && !used[ o.source - 1 ] &&
				             s.placements[ o.source - 1 ].model == o.model,
				         "Map object does not match the original map" );
				used[ o.source - 1 ] = true;
				if ( same( o.world, s.placements[ o.source - 1 ].world ) )
					continue;
			}
			const D x = wide( o.world.x ), y = wide( o.world.y ), z = wide( o.world.z );
			require( within( o.world.position, farthest ), "An object is too far from the map centre" );
			require( within( o.world.x, 10000 ) && within( o.world.y, 10000 ) && within( o.world.z, 10000 ) &&
			             std::abs( dot( cross( x, y ), z ) ) > 1e-9,
			         "An object has an invalid size" );
		}
		require( reachable( e.spawn ),
		         "The spawn point is outside the playable area (985 m from the centre, height -90 to 280 m)" );
		require( std::abs( e.spawnYaw ) <= 1000, "Invalid spawn direction" );
		const auto& c = e.course;
		require( c.laps >= 1 && c.laps <= 20, "Laps must be 1 to 20" );
		require( c.circuit || c.laps == 1, "A sprint course has one lap" );
		require( c.gates.size() <= maxGates, "This course has too many gates" );
		require( c.pickups.size() <= maxPickups, "This course has too many pickups" );
		for ( const auto& g : c.gates )
		{
			require( reachable( g.position ), "A gate is outside the playable area" );
			require( g.radius >= 2 && g.radius <= 200, "Gate radius must be 2 to 200 metres" );
		}
		for ( const auto& p : c.pickups )
		{
			require( reachable( p.position ), "A pickup is outside the playable area" );
			require( std::abs( p.yaw ) <= 1000 && p.kind <= MapPickupKind::WideBoost, "Invalid pickup" );
		}
	}

	Scene MapLibrary::compose( const MapEdit& e ) const
	{
		validate( e );
		const auto& s = space( e.space );
		using Key = std::tuple<uint32_t, uint32_t, bool, uint32_t, float, float, float, float>;
		std::map<Key, uint32_t> made;
		Scene out;
		size_t total = 0;
		for ( const auto& o : e.objects )
		{
			const auto& m = palette[ o.model ];
			const Transform* shipped = nullptr;
			if ( o.source )
			{
				const auto& p = s.placements[ o.source - 1 ];
				// Untouched objects keep the exact staged instance matrices.
				if ( same( p.world, o.world ) )
					shipped = &s.instances[ p.first ];
			}
			for ( size_t k = 0; k < m.parts.size(); ++k )
			{
				const auto& part = m.parts[ k ];
				const Mesh& source = geometry[ part.mesh ];
				const bool solid = source.solid && o.solid;
				const uint32_t color = tint( source.color, o.color );
				if ( !solid && !( color >> 24 ) )
					continue;
				Key key{ part.mesh, color, solid, 0, 0.f, 0.f, 0.f, 0.f };
				const bool textured = m.shape != MapShape::None && o.texture && source.color;
				if ( textured )
					key = { part.mesh,
					        color,
					        solid,
					        o.texture,
					        o.tile,
					        static_cast<float>( norm( wide( o.world.x ) ) ),
					        static_cast<float>( norm( wide( o.world.y ) ) ),
					        static_cast<float>( norm( wide( o.world.z ) ) ) };
				const auto [ it, fresh ] = made.try_emplace( key, static_cast<uint32_t>( out.meshes.size() ) );
				if ( fresh )
				{
					require( out.meshes.size() < 65536 && ( total += bytes( source ) ) <= maxGeometry,
					         "This map needs too much memory" );
					if ( textured )
					{
						out.meshes.push_back( shapeMesh(
						    m.shape, { std::get<5>( key ), std::get<6>( key ), std::get<7>( key ) }, o.tile ) );
						out.meshes.back().texture = images[ o.texture ];
					}
					else
						out.meshes.push_back( source );
					out.meshes.back().color = color;
					out.meshes.back().solid = solid;
				}
				require( out.instances.size() < 524288, "This map has too many model parts" );
				out.instances.push_back( { it->second, shipped ? shipped[ k ] : mapCompose( part.world, o.world ) } );
			}
		}
		require( !out.instances.empty(), "Place at least one object first" );
		return out;
	}

	void MapLibrary::bounds( const MapObject& o, Vec3& low, Vec3& high ) const
	{
		const auto& m = palette.at( o.model );
		enclose( o.world, m.low, m.high, low, high );
	}

	MapHit MapLibrary::pick( const MapEdit& e, Vec3 origin, Vec3 direction, float range, bool terrain,
	                         uint32_t ignore ) const
	{
		MapHit best;
		const D start = wide( origin );
		const double size = norm( wide( direction ) );
		if ( !( size > 0 ) || !std::isfinite( size ) || !( range > 0 ) )
			return best;
		const D ray = wide( direction ) * ( 1 / size );
		double nearest = range;
		for ( const auto& o : e.objects )
		{
			const auto& m = palette.at( o.model );
			if ( o.id == ignore || ( m.terrain && !terrain ) )
				continue;
			Vec3 low, high;
			enclose( o.world, m.low, m.high, low, high );
			double enter = 0, leave = nearest;
			const auto slab = [ & ]( double from, double dir, double a, double b )
			{
				// Flat models have no thickness; tolerate the float rounding of the box.
				const double pad = 1e-3 + 1e-6 * std::max( std::abs( a ), std::abs( b ) );
				a -= pad;
				b += pad;
				if ( dir == 0 )
				{
					if ( from < a || from > b )
						leave = -1;
					return;
				}
				const double t0 = ( a - from ) / dir, t1 = ( b - from ) / dir;
				enter = std::max( enter, std::min( t0, t1 ) );
				leave = std::min( leave, std::max( t0, t1 ) );
			};
			slab( start.x, ray.x, low.x, high.x );
			slab( start.y, ray.y, low.y, high.y );
			slab( start.z, ray.z, low.z, high.z );
			if ( enter > leave )
				continue;
			const bool visible = std::any_of( m.parts.begin(), m.parts.end(),
			                                  [ & ]( const Instance& p ) { return geometry[ p.mesh ].color >> 24; } );
			for ( const auto& part : m.parts )
			{
				const Mesh& g = geometry[ part.mesh ];
				if ( visible && !( g.color >> 24 ) )
					continue;
				const auto world = mapCompose( part.world, o.world );
				for ( size_t i = 0; i < g.indices.size(); i += 3 )
				{
					const D a = point( world, wide( g.vertices[ g.indices[ i ] ].position ) );
					const D ab = turn( world, wide( g.vertices[ g.indices[ i + 1 ] ].position ) -
					                              wide( g.vertices[ g.indices[ i ] ].position ) );
					const D ac = turn( world, wide( g.vertices[ g.indices[ i + 2 ] ].position ) -
					                              wide( g.vertices[ g.indices[ i ] ].position ) );
					const D p = cross( ray, ac );
					const double det = dot( ab, p );
					if ( det == 0 )
						continue;
					const D from = start - a;
					const double u = dot( from, p ) / det;
					if ( !( u >= 0 && u <= 1 ) )
						continue;
					const D q = cross( from, ab );
					const double v = dot( ray, q ) / det, t = dot( ac, q ) / det;
					if ( !( v >= 0 && u + v <= 1 && t >= 0 && t < nearest ) )
						continue;
					nearest = t;
					best = { o.id, static_cast<float>( t ), slim( start + ray * t ) };
				}
			}
		}
		return best;
	}

	std::string MapLibrary::encode( const MapEdit& e ) const
	{
		validate( e );
		const auto& s = space( e.space );
		Writer w;
		w.word( mapHeader ).line();
		w.word( "title" ).word( e.title ).line();
		w.word( "space" ).word( e.space ).number( e.blank ? 1 : 0 ).line();
		w.word( "spawn" ).vec( e.spawn ).number( e.spawnYaw ).line();
		w.word( "course" )
		    .number( e.course.laps )
		    .number( e.course.circuit ? 1 : 0 )
		    .number( e.course.plane ? 1 : 0 )
		    .line();
		for ( const auto& g : e.course.gates )
			w.word( "gate" ).vec( g.position ).number( g.radius ).line();
		for ( const auto& p : e.course.pickups )
			w.word( "pickup" ).number( static_cast<int>( p.kind ) ).vec( p.position ).number( p.yaw ).line();
		const auto style = [ & ]( const MapObject& o )
		{
			w.hex( o.color ).number( o.solid ? 1 : 0 ).number( o.tile );
		};
		std::vector<bool> kept( s.placements.size() );
		std::map<uint32_t, uint32_t> models, textures;
		for ( const auto& o : e.objects )
		{
			const uint32_t texture = palette[ o.model ].shape == MapShape::None ? 0 : o.texture;
			if ( !o.source )
			{
				if ( models.try_emplace( o.model, static_cast<uint32_t>( models.size() ) ).second )
					w.word( "model" ).word( palette[ o.model ].name ).line();
				if ( texture && textures.try_emplace( texture, static_cast<uint32_t>( textures.size() + 1 ) ).second )
					w.word( "texture" ).word( images[ texture ] ).line();
				w.word( "add" ).number( models[ o.model ] ).number( texture ? textures[ texture ] : 0u );
				style( o );
				w.transform( o.world ).line();
				continue;
			}
			kept[ o.source - 1 ] = true;
			const auto& p = s.placements[ o.source - 1 ];
			if ( same( p.world, o.world ) && o.color == 0xffffffff && o.solid )
				continue;
			w.word( "move" ).hex( p.key );
			style( o );
			w.transform( o.world ).line();
		}
		if ( !e.blank )
			for ( size_t i = 0; i < kept.size(); ++i )
				if ( !kept[ i ] )
					w.word( "hide" ).hex( s.placements[ i ].key ).line();
		w.word( "end" ).line();
		require( w.out.size() <= maxText, "This map is too large to save" );
		return std::move( w.out );
	}

	MapEdit MapLibrary::decode( const std::string& text ) const
	{
		require( text.size() <= maxText, "Saved map has an invalid size" );
		Lines lines( text );
		lines.next( mapHeader ).end();
		const auto title = lines.next( "title" ).text();
		auto r = lines.next( "space" );
		const std::string name( r.word() );
		const bool blankMap = r.number( 0, 1 ) != 0;
		r.end();
		MapEdit e;
		if ( blankMap )
		{
			e.space = name;
			e.blank = true;
		}
		else
			e = original( name );
		const auto& s = space( name );
		e.title = title;
		r = lines.next( "spawn" );
		e.spawn = r.vec( farthest );
		e.spawnYaw = r.real( 1000 );
		r.end();
		r = lines.next( "course" );
		e.course.laps = r.number( 1, 20 );
		e.course.circuit = r.number( 0, 1 ) != 0;
		e.course.plane = r.number( 0, 1 ) != 0;
		r.end();
		std::unordered_map<uint64_t, uint32_t> index;
		if ( !blankMap )
			for ( uint32_t i = 0; i < s.placements.size(); ++i )
				index.emplace( s.placements[ i ].key, i );
		std::vector<uint32_t> models, textures{ 0 };
		std::vector<bool> hidden( s.placements.size() ), changed( s.placements.size() );
		const auto placement = [ & ]
		{
			const auto it = index.find( r.number<uint64_t>( 0, std::numeric_limits<uint64_t>::max(), 16 ) );
			require( it != index.end(), "This map changes an original object that is not in the installed game" );
			require( !hidden[ it->second ] && !changed[ it->second ], "Map data: object changed twice" );
			return it->second;
		};
		const auto style = [ & ]( MapObject& o )
		{
			o.color = r.number<uint32_t>( 0, 0xffffffffu, 16 );
			o.solid = r.number( 0, 1 ) != 0;
			o.tile = r.number( .1f, 1000.f );
			o.world = r.transform( farthest );
			r.end();
		};
		for ( ;; )
		{
			r = lines.next();
			const auto kind = r.word();
			if ( kind == "end" )
			{
				r.end();
				break;
			}
			if ( kind == "gate" )
			{
				require( e.course.gates.size() < maxGates, "This course has too many gates" );
				MapGate g;
				g.position = r.vec( farthest );
				g.radius = r.number( 2.f, 200.f );
				r.end();
				e.course.gates.push_back( g );
			}
			else if ( kind == "pickup" )
			{
				require( e.course.pickups.size() < maxPickups, "This course has too many pickups" );
				MapPickup p;
				p.kind = static_cast<MapPickupKind>( r.number( 0, static_cast<int>( MapPickupKind::WideBoost ) ) );
				p.position = r.vec( farthest );
				p.yaw = r.real( 1000 );
				r.end();
				e.course.pickups.push_back( p );
			}
			else if ( kind == "model" )
			{
				require( models.size() < palette.size(), "Map data: too many models" );
				models.push_back( model( r.text() ) );
			}
			else if ( kind == "texture" )
			{
				require( textures.size() <= images.size(), "Map data: too many textures" );
				const auto key = r.text();
				const auto it = std::lower_bound( images.begin(), images.end(), key );
				if ( it == images.end() || *it != key )
					fail( "Texture is not part of the installed game: " + key );
				textures.push_back( static_cast<uint32_t>( it - images.begin() ) );
			}
			else if ( kind == "add" )
			{
				require( e.objects.size() < maxObjects, "This map has too many objects" );
				require( !models.empty(), "Map data: object without a model" );
				MapObject o;
				o.model = models[ r.number<size_t>( 0, models.size() - 1 ) ];
				o.texture = textures[ r.number<size_t>( 0, textures.size() - 1 ) ];
				style( o );
				e.add( o );
			}
			else if ( kind == "move" )
			{
				const auto i = placement();
				changed[ i ] = true;
				style( e.objects[ i ] ); // originals still occupy their placement order here
			}
			else if ( kind == "hide" )
			{
				const auto i = placement();
				hidden[ i ] = true;
				r.end();
			}
			else
				fail( "Map data: unknown record" );
		}
		lines.end();
		std::erase_if( e.objects, [ & ]( const MapObject& o ) { return o.source && hidden[ o.source - 1 ]; } );
		validate( e );
		return e;
	}

	void MapLibrary::save( int slot, const MapEdit& e ) const
	{
		const auto text = encode( e );
		const auto file = slotFile( slot, "map" ), staged = slotFile( slot, "new" );
		{
			Handle current;
			uint64_t size = 0;
			openSlot( file, GENERIC_READ, current, size ); // refuse to replace a link
		}
		discard( staged );
		{
			Handle out(
			    CreateFileW( staged.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, nullptr ) );
			check( out.h != INVALID_HANDLE_VALUE, "create map save" );
			DWORD n = 0;
			check( WriteFile( out.h, text.data(), static_cast<DWORD>( text.size() ), &n, nullptr ) &&
			           n == text.size() && FlushFileBuffers( out.h ),
			       "write map save" );
		}
		check( MoveFileExW( staged.c_str(), file.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH ) != FALSE,
		       "commit map save" );
	}

	MapEdit MapLibrary::load( int slot ) const
	{
		std::string text;
		require( readSlot( slot, text ), "This map slot is empty" );
		return decode( text );
	}

	void MapLibrary::remove( int slot ) const
	{
		discard( slotFile( slot, "map" ) );
	}

	std::vector<MapSlot> MapLibrary::slots() const
	{
		std::vector<MapSlot> out( slotCount );
		for ( int i = 0; i < slotCount; ++i )
		{
			auto& slot = out[ i ];
			try
			{
				std::string text;
				if ( !readSlot( i + 1, text ) )
					continue;
				slot.used = true;
				auto e = decode( text );
				slot.title = std::move( e.title );
				slot.space = std::move( e.space );
				slot.blank = e.blank;
			}
			catch ( const std::exception& error )
			{
				slot.used = true;
				slot.error = error.what();
			}
		}
		return out;
	}
}

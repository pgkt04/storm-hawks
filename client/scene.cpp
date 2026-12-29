#include "scene.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <stdexcept>

namespace sky
{
	namespace
	{
		class Reader
		{
			std::ifstream file;
			uint64_t remaining;

		public:
			explicit Reader( const Path& path )
			    : file( path, std::ios::binary ), remaining( std::filesystem::file_size( path ) )
			{
				if ( !file || remaining > ( 512u << 20 ) )
					throw std::runtime_error( "Missing or oversized scene" );
			}

			void bytes( void* p, size_t count )
			{
				if ( count > remaining || !file.read( static_cast<char*>( p ), count ) )
					throw std::runtime_error( "Truncated scene" );
				remaining -= count;
			}

			uint32_t number()
			{
				uint32_t n;
				bytes( &n, sizeof( n ) );
				return n;
			}

			uint32_t count( uint32_t limit )
			{
				auto n = number();
				if ( n == 0 || n > limit )
					throw std::runtime_error( "Invalid scene count" );
				return n;
			}

			std::string texture()
			{
				auto n = number();
				if ( n == 0 )
					return {};
				if ( n > 255 )
					throw std::runtime_error( "Texture key size" );
				std::string name( n, '\0' );
				bytes( name.data(), n );
				if ( !name.ends_with( ".dds" ) || name[ 0 ] == '/' || name.find( ".." ) != std::string::npos ||
				     name.find_first_of( ":\\" ) != std::string::npos || name.find( '\0' ) != std::string::npos )
					throw std::runtime_error( "Invalid texture key" );
				return name;
			}

			void finish() const
			{
				if ( remaining )
					throw std::runtime_error( "Trailing scene data" );
			}
		};

		bool valid( Vec3 v )
		{
			return std::abs( v.x ) < 1e7f && std::abs( v.y ) < 1e7f && std::abs( v.z ) < 1e7f;
		}
	}

	Scene loadScene( const Path& path )
	{
		static_assert( sizeof( Vertex ) == 32 && sizeof( Transform ) == 48 && sizeof( Instance ) == 52 );
		Reader file( path );
		char header[ 8 ];
		file.bytes( header, sizeof( header ) );
		if ( std::string_view( header, 8 ) != "SKYSCN01" )
			throw std::runtime_error( "Unknown scene format" );
		Scene s;
		s.meshes.resize( file.count( 65536 ) );
		s.instances.resize( file.count( 524288 ) );
		for ( Mesh& mesh : s.meshes )
		{
			mesh.texture = file.texture();
			mesh.color = file.number();
			const auto flags = file.number();
			if ( flags > 3 )
				throw std::runtime_error( "Unknown mesh flags" );
			mesh.additive = ( flags & 1 ) != 0;
			mesh.solid = ( flags & 2 ) != 0;
			mesh.vertices.resize( file.count( 1000000 ) );
			mesh.indices.resize( file.count( 3000000 ) );
			file.bytes( mesh.vertices.data(), mesh.vertices.size() * sizeof( Vertex ) );
			file.bytes( mesh.indices.data(), mesh.indices.size() * sizeof( uint32_t ) );
			for ( const Vertex& v : mesh.vertices )
			{
				if ( !valid( v.position ) || !valid( v.normal ) || !std::isfinite( v.u ) || !std::isfinite( v.v ) )
					throw std::runtime_error( "Invalid vertex" );
			}
			if ( mesh.indices.size() % 3 ||
			     *std::max_element( mesh.indices.begin(), mesh.indices.end() ) >= mesh.vertices.size() )
				throw std::runtime_error( "Invalid triangle" );
		}
		file.bytes( s.instances.data(), s.instances.size() * sizeof( Instance ) );
		for ( const Instance& i : s.instances )
		{
			const auto& w = i.world;
			if ( i.mesh >= s.meshes.size() || !valid( w.x ) || !valid( w.y ) || !valid( w.z ) || !valid( w.position ) )
				throw std::runtime_error( "Invalid placement" );
		}
		file.finish();
		return s;
	}

	Level::Level( const Path& data, const std::string& key ) : Level( loadScene( data / ( key + ".scene" ) ), key ) {}

	Level::Level( Scene source, std::string key )
	    : name( std::move( key ) ), scene( std::move( source ) ), collision( scene )
	{
	}
}

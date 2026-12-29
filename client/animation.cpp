#include "animation.hpp"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string_view>

namespace sky
{
	namespace
	{
		constexpr uint32_t none = 0xffffffff;
		constexpr float framesPerSecond = 30;
		constexpr size_t limit = 64u << 20;

		struct Track
		{
			uint32_t joint, first, count;
		};

		struct Clip
		{
			float blend = 0;
			uint32_t frames = 1;
			std::vector<Track> tracks;
			std::vector<Joint> keys;
		};

		struct Rig
		{
			std::vector<int32_t> parents;
			std::vector<Joint> rest;
			std::unordered_map<std::string, uint32_t> joints;
			std::unordered_map<std::string, Clip> clips;
			std::vector<SkinPiece> pieces;
			std::unordered_map<int, std::vector<uint32_t>> outfits; // item -> piece options
			float reach = 0; // farthest vertex from a joint it follows, in bone space

			uint32_t joint( const char* name ) const
			{
				const auto it = joints.find( name );
				if ( it == joints.end() )
					throw std::runtime_error( std::string( "Rig has no joint " ) + name );
				return it->second;
			}
		};

		class Reader
		{
			const std::vector<char>& data;
			size_t pos = 0;

		public:
			explicit Reader( const std::vector<char>& bytes ) : data( bytes ) {}

			void bytes( void* p, size_t count )
			{
				if ( count > data.size() - pos )
					throw std::runtime_error( "Truncated animation packet" );
				if ( count )
					std::memcpy( p, data.data() + pos, count );
				pos += count;
			}

			template <class T> T read()
			{
				T value;
				bytes( &value, sizeof( value ) );
				return value;
			}

			// A count can never promise more records than the bytes that remain.
			uint32_t count( size_t record )
			{
				const auto n = read<uint32_t>();
				if ( n > ( data.size() - pos ) / record )
					throw std::runtime_error( "Invalid animation count" );
				return n;
			}

			std::string text()
			{
				std::string value( count( 1 ), '\0' );
				if ( value.size() > 255 )
					throw std::runtime_error( "Invalid animation name" );
				bytes( value.data(), value.size() );
				return value;
			}

			bool done() const
			{
				return pos == data.size();
			}
		};

		bool valid( Vec3 v )
		{
			return std::abs( v.x ) < 1e6f && std::abs( v.y ) < 1e6f && std::abs( v.z ) < 1e6f;
		}

		bool valid( const Joint& j )
		{
			float n = 0;
			for ( float q : j.turn )
				n += q * q;
			return valid( j.scale ) && valid( j.position ) && std::abs( n - 1 ) < 1e-3f;
		}

		float length( Vec3 v )
		{
			return std::hypot( v.x, v.y, v.z );
		}

		Vec3 mix( Vec3 a, Vec3 b, float t )
		{
			return { a.x + ( b.x - a.x ) * t, a.y + ( b.y - a.y ) * t, a.z + ( b.z - a.z ) * t };
		}

		Joint mix( const Joint& a, const Joint& b, float t )
		{
			Joint out{ mix( a.scale, b.scale, t ), mix( a.position, b.position, t ), {} };
			float dot = 0, size = 0;
			for ( int i = 0; i < 4; ++i )
				dot += a.turn[ i ] * b.turn[ i ];
			const float near = 1 - t, far = dot < 0 ? -t : t; // q and -q are one rotation; take the short way
			for ( int i = 0; i < 4; ++i )
			{
				out.turn[ i ] = near * a.turn[ i ] + far * b.turn[ i ];
				size += out.turn[ i ] * out.turn[ i ];
			}
			const float unit = 1 / std::sqrt( size );
			for ( float& q : out.turn )
				q *= unit;
			return out;
		}

		Transform local( const Joint& j )
		{
			const auto [ x, y, z, w ] = j.turn;
			const auto row = []( float s, float a, float b, float c )
			{
				return Vec3{ s * a, s * b, s * c };
			};
			return { row( j.scale.x, 1 - 2 * ( y * y + z * z ), 2 * ( x * y + z * w ), 2 * ( x * z - y * w ) ),
			         row( j.scale.y, 2 * ( x * y - z * w ), 1 - 2 * ( x * x + z * z ), 2 * ( y * z + x * w ) ),
			         row( j.scale.z, 2 * ( x * z + y * w ), 2 * ( y * z - x * w ), 1 - 2 * ( x * x + y * y ) ),
			         j.position };
		}

		Vec3 cross( Vec3 a, Vec3 b )
		{
			return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
		}

		float dot( Vec3 a, Vec3 b )
		{
			return a.x * b.x + a.y * b.y + a.z * b.z;
		}

		Transform inverse( const Transform& m )
		{
			const Vec3 a = cross( m.y, m.z ), b = cross( m.z, m.x ), c = cross( m.x, m.y );
			const float det = dot( m.x, a );
			if ( !( std::abs( det ) > 1e-12f ) )
				return {}; // a joint scaled to nothing has no seat
			Transform out{ { a.x / det, b.x / det, c.x / det },
			               { a.y / det, b.y / det, c.y / det },
			               { a.z / det, b.z / det, c.z / det },
			               {} };
			const Vec3 p = rotate( m.position, out );
			out.position = { -p.x, -p.y, -p.z };
			return out;
		}

		void sample( const Rig& rig, const Clip& clip, float phase, std::vector<Joint>& out )
		{
			out = rig.rest;
			const float at = std::clamp( phase, 0.f, 1.f ) * static_cast<float>( clip.frames - 1 );
			const auto frame = std::min( static_cast<uint32_t>( at ), clip.frames - 1 );
			const float part = at - static_cast<float>( frame );
			for ( const Track& t : clip.tracks )
			{
				const Joint* key = clip.keys.data() + t.first;
				out[ t.joint ] = t.count == 1 ? *key
				                 : part > 0   ? mix( key[ frame ], key[ frame + 1 ], part )
				                              : key[ frame ];
			}
		}

		void place( const Rig& rig, const std::vector<Joint>& joints, const Transform& root,
		            std::vector<Transform>& out )
		{
			out.resize( joints.size() );
			for ( size_t i = 0; i < joints.size(); ++i )
				out[ i ] = compose( local( joints[ i ] ),
				                    rig.parents[ i ] < 0 ? root : out[ static_cast<size_t>( rig.parents[ i ] ) ] );
		}

		float loop( const Clip& clip, float seconds )
		{
			if ( clip.frames < 2 )
				return 0;
			const float turns = seconds * framesPerSecond / static_cast<float>( clip.frames - 1 );
			return turns - std::floor( turns );
		}

		struct Family
		{
			const char *rig, *idle;
			uint32_t option;
		};

		const std::unordered_map<std::string_view, Family> families = {
		    { "vendor", { "vendor", "anim_wallop_m_idleaction001", 0 } },
		    { "vendor_human", { "human_m", "idle001", 1 } }, // the shopkeeper wears hair001
		    { "console", { "console", "cycle_flippers", 0 } },
		    { "crystal", { "crystal", "crystal_rotate", 0 } },
		    { "crystal_holder", { "crystal_holder", "idle", 0 } },
		    { "crystal_air", { "crystal_holder", "idle", 1 } }, // holding its crystal
		    { "boost_air", { "boost_air", "idle", 0 } },
		    { "fx_crystal", { "fx_crystal", "crystalpickup", 0 } },
		    { "fx_boost", { "fx_boost", "groundboostposts", 0 } },
		    { "fx_boost_air", { "fx_boost_air", "vfx", 0 } },
		    { "fx_boost_2", { "fx_boost_2", "vfx", 0 } },
		};

		bool pilot( const std::string& model )
		{
			return model == "avatar" || model == "bike" || model == "plane";
		}
	}

	struct Animator::State
	{
		std::array<std::array<Vec3, 256>, 6> palettes;
		std::vector<SkinMaterial> materials;
		std::unordered_map<std::string, Rig> rigs;

		// One playing skeleton. A clip change fades from whatever pose was on screen.
		struct Player
		{
			const Rig* rig = nullptr;
			std::string clip;
			std::vector<Joint> now, from;
			float started = 0, last = 0, fade = 0;
		};

		std::vector<std::array<Player, 2>> slots; // vehicle or prop, then rider or walker
		std::vector<Joint> scratch;

		const Rig& rig( const std::string& name ) const
		{
			const auto it = rigs.find( name );
			if ( it == rigs.end() )
				throw std::runtime_error( "Actor rig not staged: " + name );
			return it->second;
		}

		void load( const Path& path );
		bool play( Player& p, const Rig& rig, const std::string& name, float phase, float seconds );
		void show( const Rig& rig, size_t pose, uint32_t option, size_t outfit, size_t mood, int item,
		           Figure& out ) const;
		static void enclose( const Rig& rig, const std::vector<Transform>& pose, Vec3& low, Vec3& high );
	};

	void Animator::State::load( const Path& path )
	{
		std::ifstream file( path, std::ios::binary | std::ios::ate );
		const auto size = file.tellg();
		if ( !file || size < 8 || size > static_cast<std::streamoff>( limit ) )
			throw std::runtime_error( "Missing or oversized actors.anim" );
		std::vector<char> bytes( static_cast<size_t>( size ) );
		file.seekg( 0 );
		if ( !file.read( bytes.data(), size ) )
			throw std::runtime_error( "Truncated actors.anim" );
		Reader in( bytes );
		const auto magic = in.read<std::array<char, 8>>();
		if ( std::string_view( magic.data(), 8 ) != "SKYANM01" )
			throw std::runtime_error( "Unknown animation format" );
		for ( auto& table : palettes )
			for ( Vec3& tint : table )
			{
				const auto rgb = in.read<std::array<uint8_t, 3>>();
				tint = { rgb[ 0 ] / 255.f, rgb[ 1 ] / 255.f, rgb[ 2 ] / 255.f };
			}
		materials.resize( in.count( 28 ) );
		for ( SkinMaterial& m : materials )
		{
			m.texture = in.text();
			m.mask = in.text();
			m.color = in.read<uint32_t>();
			const auto flags = in.read<uint32_t>();
			m.additive = ( flags & 1 ) != 0;
			m.facing = ( flags & 2 ) != 0;
			m.dyes = in.read<std::array<uint32_t, 3>>();
			if ( flags > 3 || ( !m.mask.empty() && std::any_of( m.dyes.begin(), m.dyes.end(), [ & ]( uint32_t d )
			                                                    { return d >= palettes.size() && d >> 24 != 255; } ) ) )
				throw std::runtime_error( "Invalid actor material" );
		}
		for ( uint32_t n = in.count( 20 ); n; --n )
		{
			const std::string key = in.text();
			Rig& rig = rigs[ key ];
			if ( !rig.rest.empty() )
				throw std::runtime_error( "Duplicate actor rig" );
			const uint32_t joints = in.count( 48 );
			if ( !joints || joints > 4096 )
				throw std::runtime_error( "Invalid actor rig" );
			for ( uint32_t i = 0; i < joints; ++i )
			{
				rig.joints.emplace( in.text(), i );
				rig.parents.push_back( in.read<int32_t>() );
				rig.rest.push_back( in.read<Joint>() );
				if ( rig.parents[ i ] < -1 || rig.parents[ i ] >= static_cast<int32_t>( i ) || !valid( rig.rest[ i ] ) )
					throw std::runtime_error( "Invalid joint" );
			}
			for ( uint32_t c = in.count( 16 ); c; --c )
			{
				Clip& clip = rig.clips[ in.text() ];
				if ( !clip.tracks.empty() )
					throw std::runtime_error( "Duplicate clip" );
				clip.blend = in.read<float>();
				clip.frames = in.read<uint32_t>();
				if ( !( clip.blend >= 0 && clip.blend <= 5 ) || !clip.frames || clip.frames > 65536 )
					throw std::runtime_error( "Invalid clip" );
				clip.tracks.resize( in.count( 8 + sizeof( Joint ) ) );
				for ( Track& t : clip.tracks )
				{
					t.joint = in.read<uint32_t>();
					t.count = in.count( sizeof( Joint ) );
					t.first = static_cast<uint32_t>( clip.keys.size() );
					if ( t.joint >= joints || ( t.count != 1 && t.count != clip.frames ) )
						throw std::runtime_error( "Invalid clip track" );
					clip.keys.resize( clip.keys.size() + t.count );
					in.bytes( clip.keys.data() + t.first, t.count * sizeof( Joint ) );
				}
				if ( !std::all_of( clip.keys.begin(), clip.keys.end(), []( const Joint& j ) { return valid( j ); } ) )
					throw std::runtime_error( "Invalid clip key" );
			}
			rig.pieces.resize( in.count( 32 ) );
			for ( SkinPiece& piece : rig.pieces )
			{
				piece.option = in.read<uint32_t>();
				piece.selector = in.read<uint32_t>();
				piece.materials = in.read<std::array<uint32_t, 4>>();
				const auto vertices = in.read<uint32_t>(), indices = in.read<uint32_t>();
				if ( piece.selector > 1 || !vertices || vertices > 1000000 || !indices || indices > 3000000 ||
				     indices % 3 )
					throw std::runtime_error( "Invalid actor geometry" );
				bool facing = false;
				for ( uint32_t m : piece.materials )
				{
					if ( m == none )
						continue;
					if ( m >= materials.size() )
						throw std::runtime_error( "Invalid piece material" );
					facing |= materials[ m ].facing;
				}
				piece.vertices.resize( vertices );
				piece.indices.resize( indices );
				in.bytes( piece.vertices.data(), vertices * sizeof( SkinVertex ) );
				in.bytes( piece.indices.data(), indices * sizeof( uint32_t ) );
				for ( const SkinVertex& v : piece.vertices )
				{
					const bool bones =
					    facing
					        ? v.joint[ 0 ] < joints && v.joint[ 1 ] < 3 && v.joint[ 2 ] < 3
					        : std::all_of( v.joint.begin(), v.joint.end(), [ & ]( uint16_t j ) { return j < joints; } );
					if ( !valid( v.position ) || !valid( v.normal ) || !std::isfinite( v.u ) || !std::isfinite( v.v ) ||
					     !bones || v.weight[ 0 ] + v.weight[ 1 ] > 255 )
						throw std::runtime_error( "Invalid actor vertex" );
					rig.reach = std::max( rig.reach, length( v.position ) + ( facing ? length( v.normal ) : 0 ) );
				}
				if ( *std::max_element( piece.indices.begin(), piece.indices.end() ) >= vertices )
					throw std::runtime_error( "Invalid actor triangle" );
			}
			for ( uint32_t o = in.count( 8 ); o; --o )
			{
				auto& options = rig.outfits[ in.read<int32_t>() ];
				options.resize( in.count( 4 ) );
				in.bytes( options.data(), options.size() * 4 );
			}
		}
		if ( !in.done() )
			throw std::runtime_error( "Trailing animation data" );
		// Everything the families below name must exist before the first frame needs it.
		const auto require = [ & ]( const char* key, const char* clip )
		{
			if ( !rig( key ).clips.contains( clip ) )
				throw std::runtime_error( std::string( "Actor clip not staged: " ) + clip );
		};
		for ( const auto& [ model, family ] : families )
			require( family.rig, family.idle );
		for ( const char* key : { "human_m", "human_f" } )
		{
			require( key, "idle001" );
			require( key, "onbike_idle001" );
			rig( key ).joint( "HP_base" );
		}
		require( "skimmer", "bike" );
		require( "skimmer", "fly" );
		require( "crystal_holder", "blades" );
		for ( const char* joint : { "HP_base", "HP_pipejet_L", "HP_pipejet_R", "HP_thrustjet_L", "HP_thrustjet_R" } )
			rig( "skimmer" ).joint( joint );
		for ( const char* jet : { "pipejet", "thrustjet" } )
		{
			require( jet, "mediumspeed" );
			for ( const char* side : { "_L", "_R" } )
				rig( jet ).joint( ( std::string( "HP_" ) + jet + side ).c_str() );
		}
	}

	// Leaves the pose in p.now and returns whether a crossfade is still running.
	bool Animator::State::play( Player& p, const Rig& rig, const std::string& name, float phase, float seconds )
	{
		const Clip& clip = rig.clips.at( name );
		if ( p.rig != &rig || !( seconds >= p.last && seconds - p.last < .5f ) )
		{
			p.rig = &rig;
			p.clip = name;
			p.fade = 0;
		}
		else if ( p.clip != name )
		{
			p.from.swap( p.now );
			p.clip = name;
			p.started = seconds;
			p.fade = clip.blend;
		}
		p.last = seconds;
		sample( rig, clip, phase, p.now );
		if ( p.fade <= 0 )
			return false;
		const float t = ( seconds - p.started ) / p.fade;
		if ( t >= 1 )
		{
			p.fade = 0;
			return false;
		}
		for ( size_t i = 0; i < p.now.size(); ++i )
			p.now[ i ] = mix( p.from[ i ], p.now[ i ], t );
		return true;
	}

	void Animator::State::show( const Rig& rig, size_t pose, uint32_t option, size_t outfit, size_t mood, int item,
	                            Figure& out ) const
	{
		const auto trim = rig.outfits.find( item );
		for ( const SkinPiece& piece : rig.pieces )
		{
			if ( piece.option && piece.option != option &&
			     ( trim == rig.outfits.end() ||
			       std::find( trim->second.begin(), trim->second.end(), piece.option ) == trim->second.end() ) )
				continue;
			const uint32_t material = piece.materials[ piece.selector ? mood : outfit ];
			if ( material != none )
				out.parts.push_back( { &piece, &materials[ material ], pose } );
		}
	}

	void Animator::State::enclose( const Rig& rig, const std::vector<Transform>& pose, Vec3& low, Vec3& high )
	{
		for ( const Transform& m : pose )
		{
			const float r = rig.reach * std::sqrt( dot( m.x, m.x ) + dot( m.y, m.y ) + dot( m.z, m.z ) );
			const Vec3 p = m.position;
			low = { std::min( low.x, p.x - r ), std::min( low.y, p.y - r ), std::min( low.z, p.z - r ) };
			high = { std::max( high.x, p.x + r ), std::max( high.y, p.y + r ), std::max( high.z, p.z + r ) };
		}
	}

	Animator::Animator( const Path& file ) : state( nullptr )
	{
		auto loaded = std::make_unique<State>();
		loaded->load( file );
		state = loaded.release();
	}

	Animator::~Animator()
	{
		delete state;
	}

	bool Animator::plays( const std::string& model ) const
	{
		return pilot( model ) || families.contains( model );
	}

	size_t Animator::rigs() const
	{
		return state->rigs.size();
	}

	void Animator::pose( const Actor& actor, size_t slot, const Appearance& look, float seconds, Figure& out )
	{
		auto& s = *state;
		if ( s.slots.size() <= slot )
			s.slots.resize( slot + 1 );
		auto& [ prop, body ] = s.slots[ slot ];
		out.parts.clear();
		out.fading = false;
		size_t used = 0;
		Vec3 low{ 1e9f, 1e9f, 1e9f }, high{ -1e9f, -1e9f, -1e9f };
		const auto pose = [ & ]( const Rig& rig, const std::vector<Joint>& joints,
		                         const Transform& root ) -> const std::vector<Transform>&
		{
			if ( out.poses.size() <= used )
				out.poses.emplace_back();
			auto& world = out.poses[ used++ ];
			place( rig, joints, root, world );
			State::enclose( rig, world, low, high );
			return world;
		};
		// An unknown clip name plays the idle loop, so a caller never freezes a figure.
		const auto play = [ & ]( State::Player& p, const Rig& rig, const std::string& idle )
		{
			const bool known = rig.clips.contains( actor.clip );
			const std::string& name = known ? actor.clip : idle;
			const float phase =
			    known && std::isfinite( actor.phase ) ? actor.phase : loop( rig.clips.at( name ), seconds );
			out.fading |= s.play( p, rig, name, phase, seconds );
		};

		if ( !pilot( actor.model ) )
		{
			const Family& family = families.at( actor.model );
			const Rig& rig = s.rig( family.rig );
			play( prop, rig, family.idle );
			if ( const auto blades = rig.clips.find( "blades" ); blades != rig.clips.end() )
			{
				// The rotor plays on its own authored track, under idle and hit alike.
				sample( rig, blades->second, loop( blades->second, seconds ), s.scratch );
				for ( const Track& t : blades->second.tracks )
					if ( t.count > 1 )
						prop.now[ t.joint ] = s.scratch[ t.joint ];
			}
			pose( rig, prop.now, {} );
			s.show( rig, 0, family.option, 0, 0, 0, out );
		}
		else
		{
			const Rig& human = s.rig( look.gender ? "human_m" : "human_f" );
			const bool mounted = actor.model != "avatar";
			Transform seat;
			if ( mounted )
			{
				const Rig& craft = s.rig( "skimmer" );
				play( prop, craft, actor.model == "bike" ? "bike" : "fly" );
				const size_t hull = used;
				const auto anchors = pose( craft, prop.now, {} );
				s.show( craft, hull, 0, 0, 0, 0, out );
				for ( const char* name : { "pipejet", "thrustjet" } )
				{
					const Rig& jet = s.rig( name );
					const Clip& burn = jet.clips.at( "mediumspeed" );
					sample( jet, burn, loop( burn, seconds ), s.scratch );
					for ( const char* side : { "_L", "_R" } )
					{
						const std::string nozzle = std::string( "HP_" ) + name + side;
						// Seat the jet's own hardpoint on the hull's, whatever offset it is authored with.
						auto& own = out.poses.size() > used ? out.poses[ used ] : out.poses.emplace_back();
						place( jet, s.scratch, {}, own );
						const Transform root = compose( inverse( own[ jet.joint( nozzle.c_str() ) ] ),
						                                anchors[ craft.joint( nozzle.c_str() ) ] );
						const size_t index = used;
						pose( jet, s.scratch, root );
						s.show( jet, index, 0, 0, 0, 0, out );
					}
				}
				seat = anchors[ craft.joint( "HP_base" ) ];
			}
			play( body, human, mounted ? "onbike_idle001" : "idle001" );
			if ( mounted )
			{
				auto& own = out.poses.size() > used ? out.poses[ used ] : out.poses.emplace_back();
				place( human, body.now, {}, own );
				seat = compose( inverse( own[ human.joint( "HP_base" ) ] ), seat );
			}
			const size_t index = used;
			pose( human, body.now, seat );
			const std::string& act = body.clip;
			const size_t mood = act == "wave001" || act == "fistpump001" ? 2 : act == "defeat001" ? 3 : 1;
			s.show( human, index, static_cast<uint32_t>( std::clamp( look.hair, 0, 2 ) ),
			        static_cast<size_t>( std::clamp( look.clothes, 0, 2 ) ) + 1, mood, look.item, out );
		}
		out.box = { { ( low.x + high.x ) / 2, ( low.y + high.y ) / 2, ( low.z + high.z ) / 2 },
		            { ( high.x - low.x ) / 2, ( high.y - low.y ) / 2, ( high.z - low.z ) / 2 } };
	}

	std::array<Vec3, 3> Animator::dyes( const SkinMaterial& material, const Appearance& look ) const
	{
		const std::array<int, 6> chosen{ look.eyes, look.skin, look.hair1, look.hair2, look.cloth1, look.cloth2 };
		std::array<Vec3, 3> out;
		for ( size_t i = 0; i < 3; ++i )
		{
			const uint32_t d = material.dyes[ i ];
			out[ i ] = d < chosen.size()
			               ? state->palettes[ d ][ static_cast<size_t>( std::clamp( chosen[ d ], 0, 255 ) ) ]
			               : Vec3{ ( d >> 16 & 255 ) / 255.f, ( d >> 8 & 255 ) / 255.f, ( d & 255 ) / 255.f };
		}
		return out;
	}

	void Animator::skin( const Part& part, std::span<const Transform> pose, Vertex* out )
	{
		const auto at = []( Vec3 v, const Transform& m )
		{
			const Vec3 p = rotate( v, m );
			return Vec3{ p.x + m.position.x, p.y + m.position.y, p.z + m.position.z };
		};
		if ( part.material->facing )
		{
			for ( const SkinVertex& v : part.piece->vertices )
			{
				const Transform& m = pose[ v.joint[ 0 ] ];
				const Vec3* rows[] = { &m.x, &m.y, &m.z };
				const float offset[] = { v.normal.x, v.normal.y, v.normal.z };
				*out++ = { at( v.position, m ),
				           { offset[ v.joint[ 1 ] ] * length( *rows[ v.joint[ 1 ] ] ),
				             offset[ v.joint[ 2 ] ] * length( *rows[ v.joint[ 2 ] ] ), 0 },
				           v.u,
				           v.v };
			}
			return;
		}
		for ( const SkinVertex& v : part.piece->vertices )
		{
			const int weights[] = { v.weight[ 0 ], v.weight[ 1 ], 255 - v.weight[ 0 ] - v.weight[ 1 ] };
			Vec3 p{}, n{};
			for ( size_t i = 0; i < 3; ++i )
			{
				if ( !weights[ i ] )
					continue;
				const Transform& m = pose[ v.joint[ i ] ];
				const float w = static_cast<float>( weights[ i ] ) / 255.f;
				const Vec3 a = at( v.position, m ), b = rotate( v.normal, m );
				p = { p.x + a.x * w, p.y + a.y * w, p.z + a.z * w };
				n = { n.x + b.x * w, n.y + b.y * w, n.z + b.z * w };
			}
			const float size = length( n );
			if ( size > 1e-12f )
				n = { n.x / size, n.y / size, n.z / size };
			*out++ = { p, n, v.u, v.v };
		}
	}
}

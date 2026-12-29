#include "effects.hpp"
#include "track.hpp"
#include <imgui.h>
#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

namespace sky
{
	namespace
	{
		constexpr float pi = std::numbers::pi_v<float>;
		constexpr float nearPlane = .12f;

		// Particle timings use the 30 Hz crystal pickup and boost actions.
		constexpr float crystalFlash = 32.f / 30, boostFlash = 1.f, shiftTime = .5f;
		constexpr float moteDelay = .6f, moteRate = 4, motePeriod = 1.5f, moteLife = .9f;
		constexpr float trailTime = 1.5f, trailLife = 1.5f, trailWidth = .15f;
		constexpr float dustLife = 2, bikeGravity = 45, reach = 5;
		// Neither vehicle can exceed this on ordinary thrust (3.5 * 13.5 m/s).
		constexpr float cruise = 48.5f, topSpeed = 85;

		constexpr ImU32 energy = IM_COL32( 0, 166, 231, 255 ), jet = IM_COL32( 81, 191, 255, 255 );
		constexpr ImU32 white = IM_COL32( 226, 246, 255, 255 ), sand = IM_COL32( 222, 158, 104, 255 );
		constexpr ImU32 gold = IM_COL32( 255, 207, 87, 255 );

		Vec3 plus( Vec3 a, Vec3 b )
		{
			return { a.x + b.x, a.y + b.y, a.z + b.z };
		}

		Vec3 minus( Vec3 a, Vec3 b )
		{
			return { a.x - b.x, a.y - b.y, a.z - b.z };
		}

		Vec3 scale( Vec3 a, float s )
		{
			return { a.x * s, a.y * s, a.z * s };
		}

		Vec3 mix( Vec3 a, Vec3 b, float t )
		{
			return plus( a, scale( minus( b, a ), t ) );
		}

		float dot( Vec3 a, Vec3 b )
		{
			return a.x * b.x + a.y * b.y + a.z * b.z;
		}

		float length( Vec3 a )
		{
			return std::sqrt( dot( a, a ) );
		}

		Vec3 cross( Vec3 a, Vec3 b )
		{
			return { a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x };
		}

		Vec3 unit( Vec3 a, Vec3 fallback )
		{
			const float d = dot( a, a );
			return d > 1e-12f ? scale( a, 1 / std::sqrt( d ) ) : fallback;
		}

		float ramp( float low, float high, float v )
		{
			const float t = std::clamp( ( v - low ) / ( high - low ), 0.f, 1.f );
			return t * t * ( 3 - 2 * t );
		}

		ImU32 fade( ImU32 color, float alpha )
		{
			const float a = static_cast<float>( color >> IM_COL32_A_SHIFT ) * std::clamp( alpha, 0.f, 1.f );
			return ( color & ~IM_COL32_A_MASK ) | static_cast<ImU32>( a + .5f ) << IM_COL32_A_SHIFT;
		}

		// Distance from the segment travelled this frame, so fast passes still count.
		float passed( Vec3 from, Vec3 to, Vec3 p )
		{
			const Vec3 d = minus( to, from );
			const float d2 = dot( d, d );
			const float t = d2 > 0 ? std::clamp( dot( minus( p, from ), d ) / d2, 0.f, 1.f ) : 0;
			return length( minus( plus( from, scale( d, t ) ), p ) );
		}
	}

	View::View( const Frame& f, float w, float h ) : eye( f.camera ), width( w ), height( h )
	{
		const Vec3 heading{ std::sin( f.heading ), 0, std::cos( f.heading ) };
		forward = unit( minus( f.focus, f.camera ), heading );
		right = unit( cross( { 0, 1, 0 }, forward ), { heading.z, 0, -heading.x } );
		up = cross( forward, right );
		const float aspect = w / h;
		const float lens = ( f.vehicle == "bike" || f.vehicle == "plane" ) ? .42279322f : .55f;
		tanY = std::min( 1.f, lens * std::max( 1.f, 1.2f / aspect ) );
		tanX = tanY * aspect;
	}

	bool View::project( Vec3 p, float& x, float& y, float& depth ) const
	{
		const Vec3 d = minus( p, eye );
		depth = dot( d, forward );
		if ( depth < nearPlane )
			return false;
		x = width * .5f * ( 1 + dot( d, right ) / ( depth * tanX ) );
		y = height * .5f * ( 1 - dot( d, up ) / ( depth * tanY ) );
		return true;
	}

	Vec3 View::ray( float x, float y ) const
	{
		return unit( plus( forward, plus( scale( right, tanX * ( 2 * x / width - 1 ) ),
		                                  scale( up, tanY * ( 1 - 2 * y / height ) ) ) ),
		             forward );
	}

	// Soft-edged geometry on the background list. The list is composited after
	// the cockpit, so everything fades out before it reaches a readout.
	struct Effects::Canvas
	{
		ImDrawList& list;
		View view;

		struct Zone
		{
			float left, top, right, bottom;
		};

		std::array<Zone, 5> zones{};
		size_t zoneCount = 0;
		ImVec2 uv;

		Canvas( ImDrawList& l, const Frame& f, ImVec2 size )
		    : list( l ), view( f, size.x, size.y ), uv( ImGui::GetFontTexUvWhitePixel() )
		{
			const float s = std::min( size.x / 1280, size.y / 720 ), mid = size.x / 2;
			// Offscreen vertices count too: their alpha interpolates onto the edge.
			constexpr float beyond = 1e6f;
			zones[ zoneCount++ ] = { -beyond, -beyond, beyond, 112 * s };
			zones[ zoneCount++ ] = { -beyond, size.y - 118 * s, beyond, beyond };
			if ( f.mode == "race" )
			{
				zones[ zoneCount++ ] = { size.x - 226 * s, size.y - 228 * s, beyond, beyond };
				if ( !f.message.empty() )
					zones[ zoneCount++ ] = { mid - 164 * s, .29f * size.y - 46 * s, mid + 164 * s,
					                         .29f * size.y + 50 * s };
			}
			if ( !f.notice.empty() )
				zones[ zoneCount++ ] = { mid - 310 * s, size.y - 179 * s, mid + 310 * s, size.y - 125 * s };
		}

		float clearance( float x, float y ) const
		{
			const float soft = view.height * .05f;
			float a = 1;
			for ( size_t i = 0; i < zoneCount; ++i )
			{
				const auto& z = zones[ i ];
				const float dx = std::max( { z.left - x, x - z.right, 0.f } ),
				            dy = std::max( { z.top - y, y - z.bottom, 0.f } );
				a *= ramp( 0, soft, std::hypot( dx, dy ) );
			}
			return a;
		}

		void vertex( float x, float y, ImU32 color, float alpha )
		{
			list.PrimWriteVtx( { x, y }, uv, fade( color, alpha * clearance( x, y ) ) );
		}

		void sprite( Vec3 at, float metres, ImU32 color, float alpha )
		{
			float x, y, depth;
			if ( alpha <= .004f || !view.project( at, x, y, depth ) )
				return;
			const float r = std::max( view.pixels( metres, depth ), .75f );
			// Sprites reaching the lens would wash out the view without depth clipping.
			alpha *= ramp( .6f, 3.f, depth ) * ( 1 - ramp( .18f, .45f, r / view.height ) );
			if ( alpha <= .004f || x + r < 0 || y + r < 0 || x - r > view.width || y - r > view.height )
				return;
			constexpr int sides = 12;
			list.PrimReserve( sides * 9, 1 + sides * 2 );
			const unsigned base = list._VtxCurrentIdx;
			const auto index = [ & ]( int i )
			{
				list.PrimWriteIdx( static_cast<ImDrawIdx>( base + static_cast<unsigned>( i ) ) );
			};
			for ( int i = 0; i < sides; ++i )
			{
				const int a = 1 + i, b = 1 + ( i + 1 ) % sides;
				for ( int n : { 0, a, b, a, a + sides, b + sides, a, b + sides, b } )
					index( n );
			}
			vertex( x, y, color, alpha );
			for ( const float ring : { .42f, 1.f } )
				for ( int i = 0; i < sides; ++i )
				{
					const float t = static_cast<float>( i ) * 2 * pi / sides;
					vertex( x + ring * r * std::cos( t ), y + ring * r * std::sin( t ), color,
					        ring < 1 ? alpha * .46f : 0 );
				}
		}

		void ribbon( Vec3 a, Vec3 b, float wa, float wb, ImU32 ca, ImU32 cb, float aa, float ab )
		{
			float x, y, depth, endX, endY;
			if ( std::max( aa, ab ) <= .004f || !view.project( a, x, y, depth ) ||
			     !view.project( b, endX, endY, depth ) )
				return;
			// Trails cross several metres near the lens. Sample the readout and
			// lens fades along the way instead of only at both far ends.
			const float span = std::hypot( endX - x, endY - y );
			const int pieces = std::clamp( static_cast<int>( std::ceil( span / ( view.height * .04f ) ) ), 1, 20 );
			for ( int i = 0; i < pieces; ++i )
			{
				const float t = static_cast<float>( i ) / static_cast<float>( pieces );
				const float u = static_cast<float>( i + 1 ) / static_cast<float>( pieces );
				strip( mix( a, b, t ), mix( a, b, u ), wa + ( wb - wa ) * t, wa + ( wb - wa ) * u, t < .5f ? ca : cb,
				       u < .5f ? ca : cb, aa + ( ab - aa ) * t, aa + ( ab - aa ) * u );
			}
		}

		void strip( Vec3 a, Vec3 b, float wa, float wb, ImU32 ca, ImU32 cb, float aa, float ab )
		{
			float x[ 2 ], y[ 2 ], z[ 2 ];
			if ( std::max( aa, ab ) <= .004f || !view.project( a, x[ 0 ], y[ 0 ], z[ 0 ] ) ||
			     !view.project( b, x[ 1 ], y[ 1 ], z[ 1 ] ) )
				return;
			const float dx = x[ 1 ] - x[ 0 ], dy = y[ 1 ] - y[ 0 ], d = std::hypot( dx, dy );
			if ( d < .01f )
				return;
			const float half[] = { std::clamp( view.pixels( wa, z[ 0 ] ), .8f, view.height * .06f ),
			                       std::clamp( view.pixels( wb, z[ 1 ] ), .8f, view.height * .06f ) };
			const float edge = std::max( half[ 0 ], half[ 1 ] );
			if ( std::max( x[ 0 ], x[ 1 ] ) + edge < 0 || std::max( y[ 0 ], y[ 1 ] ) + edge < 0 ||
			     std::min( x[ 0 ], x[ 1 ] ) - edge > view.width || std::min( y[ 0 ], y[ 1 ] ) - edge > view.height )
				return;
			list.PrimReserve( 12, 6 );
			const unsigned base = list._VtxCurrentIdx;
			for ( unsigned i : { 0u, 1u, 4u, 0u, 4u, 3u, 1u, 2u, 5u, 1u, 5u, 4u } )
				list.PrimWriteIdx( static_cast<ImDrawIdx>( base + i ) );
			for ( int i = 0; i < 2; ++i )
			{
				const float nx = -dy / d * half[ i ], ny = dx / d * half[ i ];
				const float alpha = ( i ? ab : aa ) * ramp( .6f, 3.f, z[ i ] );
				vertex( x[ i ] - nx, y[ i ] - ny, i ? cb : ca, 0 );
				vertex( x[ i ], y[ i ], i ? cb : ca, alpha );
				vertex( x[ i ] + nx, y[ i ] + ny, i ? cb : ca, 0 );
			}
		}

		// Ellipse in the pose's local XY plane.
		void hoop( const Pose& pose, Vec3 middle, float rx, float ry, float width, ImU32 color, float alpha )
		{
			constexpr int sides = 36;
			Vec3 last = place( pose, plus( middle, { rx, 0, 0 } ) );
			for ( int i = 1; i <= sides; ++i )
			{
				const float t = static_cast<float>( i ) * 2 * pi / sides;
				const Vec3 next = place( pose, plus( middle, { rx * std::cos( t ), ry * std::sin( t ), 0 } ) );
				ribbon( last, next, width, width, color, color, alpha, alpha );
				last = next;
			}
		}
	};

	// Same order as the renderer's row-vector RollPitchYaw(-pitch, yaw, -roll).
	Vec3 Effects::place( const Pose& pose, Vec3 p )
	{
		const float cr = std::cos( pose.roll ), sr = std::sin( pose.roll );
		const float cp = std::cos( pose.pitch ), sp = std::sin( pose.pitch );
		const float cy = std::cos( pose.yaw ), sy = std::sin( pose.yaw );
		p = scale( p, pose.scale );
		const float x = p.x * cr + p.y * sr, y = p.y * cr - p.x * sr;
		const float lift = y * cp + p.z * sp, z = p.z * cp - y * sp;
		return plus( pose.position, { x * cy + z * sy, lift, z * cy - x * sy } );
	}

	Vec3 Effects::heart( const Item& item )
	{
		if ( item.boost )
			return item.air ? place( item.pose, { .43f, 3.36f, 0 } ) : item.pose.position;
		return place( item.pose, { 0, item.air ? 1.02f : .87f, item.air ? -.13f : 0 } );
	}

	bool Effects::playing( const Frame& f )
	{
		return ( f.mode == "world" || f.mode == "race" ) && !f.editing && !f.preview;
	}

	bool Effects::active( const Frame& f ) const
	{
		return playing( f ) ? !f.paused && !f.help : synced;
	}

	void Effects::reset()
	{
		particleCount = pulseCount = trailCount = trailNext = 0;
		items.clear();
		boostUntil = climb = dustLeft = 0;
		shiftedAt = -1;
		synced = falling = shifting = false;
	}

	Effects::Mount Effects::mounted( const Frame& f )
	{
		Mount m{ { f.player, f.heading } };
		const Actor* pilot = nullptr;
		for ( const auto& a : f.actors )
		{
			if ( !a.pilot || a.ghost )
				continue;
			if ( !pilot || a.model == f.vehicle )
				pilot = &a;
		}
		m.riding = f.vehicle == "bike" || f.vehicle == "plane";
		m.fold = f.vehicle == "plane" ? 1.f : 0.f;
		if ( pilot )
		{
			m.pose = { pilot->position, pilot->yaw, pilot->pitch, pilot->roll, pilot->scale };
			const bool opens = pilot->clip.find( "bike_to_fly" ) != std::string::npos;
			const bool closes = pilot->clip.find( "fly_to_bike" ) != std::string::npos;
			m.shifting = m.riding && ( opens || closes );
			if ( m.shifting )
				m.fold = opens ? pilot->phase : 1 - pilot->phase;
		}
		return m;
	}

	float Effects::chance( float low, float high )
	{
		random ^= random << 13;
		random ^= random >> 17;
		random ^= random << 5;
		return low + ( high - low ) * static_cast<float>( random >> 8 ) / 16777216.f;
	}

	void Effects::add( const Particle& p )
	{
		if ( particleCount < particles.size() )
			particles[ particleCount++ ] = p;
	}

	void Effects::pulse( const Pulse& p )
	{
		if ( pulseCount == pulses.size() )
		{
			std::move( pulses.begin() + 1, pulses.end(), pulses.begin() );
			--pulseCount;
		}
		pulses[ pulseCount++ ] = p;
	}

	void Effects::burst( Vec3 at, Vec3 drift, uint32_t color, int count, float force, float now )
	{
		for ( int i = 0; i < count; ++i )
		{
			const float y = chance( -.35f, 1 ), turn = chance( -pi, pi ), flat = std::sqrt( 1 - y * y );
			const Vec3 out{ flat * std::cos( turn ), y, flat * std::sin( turn ) };
			add( { Particle::Kind::spark, plus( at, scale( out, .4f ) ),
			       plus( drift, scale( out, force * chance( .5f, 1 ) ) ), now, chance( .35f, .65f ),
			       chance( .05f, .1f ), color } );
		}
	}

	// Loading, respawns, Home and track changes move the pilot without travelling.
	// The hub and the first course share a map, so the name alone is not enough.
	bool Effects::continuous( const Frame& f ) const
	{
		const float dt = f.seconds - seconds;
		return synced && f.space == space && f.mode == mode && dt >= 0 && dt < 1 &&
		       length( minus( f.player, player ) ) <= 6 + 130 * dt;
	}

	void Effects::observe( const Frame& f, const Mount& mount, float dt )
	{
		const float now = f.seconds;
		const Vec3 moved = minus( f.player, player );
		const Vec3 velocity = dt > 0 ? scale( moved, 1 / dt ) : Vec3{};
		const Vec3 body = place( mount.pose, { 0, 1, 0 } );
		// Sparks keep most of the pilot's velocity, or a rider never sees them.
		const Vec3 drift = scale( velocity, .8f );

		bool shown = false;
		for ( const Item& item : items )
		{
			if ( item.boost || !item.ready || passed( player, f.player, heart( item ) ) > reach + 1 )
				continue;
			const bool stays = std::any_of( seen.begin(), seen.end(),
			                                [ & ]( const Item& other )
			                                {
				                                return !other.boost && other.ready &&
				                                       length( minus( other.pose.position, item.pose.position ) ) < .5f;
			                                } );
			if ( stays )
				continue;
			Pose pose = item.pose;
			if ( item.air )
				pose.position = place( pose, { .02f, .16f, -.13f } );
			pulse( { Pulse::Shape::crystal, pose, now, moteDelay + motePeriod } );
			shown = true;
		}
		if ( shown || f.crystals > crystals )
			burst( body, drift, energy, 14, 4.5f, now );

		const bool charged = f.boosts > boosts;
		if ( charged )
		{
			const Item* used = nullptr;
			float nearest = reach + 2;
			for ( const Item& item : seen )
			{
				const float d = item.boost ? passed( player, f.player, heart( item ) ) : nearest;
				if ( d < nearest )
				{
					nearest = d;
					used = &item;
				}
			}
			if ( used )
				pulse( { used->air ? Pulse::Shape::ring : Pulse::Shape::posts, used->pose, now, boostFlash } );
			burst( body, drift, jet, 10, 3.5f, now );
		}
		if ( mount.riding && ( charged || ( f.speed > cruise && f.speed > speed + .25f ) ) )
			boostUntil = now + trailTime;
		if ( !mount.riding )
			boostUntil = 0;

		// The mode only swaps when the fold ends. Without a clip, use the swap.
		const bool swapped = mount.riding && f.vehicle != vehicle && ( vehicle == "bike" || vehicle == "plane" );
		if ( ( mount.shifting && !shifting ) || ( swapped && ( shiftedAt < 0 || now - shiftedAt > 1 ) ) )
		{
			pulse( { Pulse::Shape::shift, mount.pose, now, shiftTime } );
			shiftedAt = now;
		}

		// A forfeit clears the target as well, and ends a custom course in the same phase.
		const bool finished = f.raceFinished || ( f.custom == track::finished && f.message != "GAVE UP" );
		if ( !f.gates.empty() && target >= 0 && f.target != target && ( f.target >= 0 || finished ) )
		{
			pulse( { Pulse::Shape::gate, mount.pose, now, .55f } );
			burst( body, drift, gold, 12, 5, now );
		}

		if ( dt <= 0 )
			return;
		// Sand needs contact. An unsupported bike accelerates at exactly gravity;
		// slopes change its height too, but not at that constant rate.
		const float previous = std::exchange( climb, velocity.y );
		falling = std::abs( ( climb - previous ) / dt + bikeGravity ) < 12;
		if ( f.vehicle == "bike" && !mount.shifting && !falling && f.speed > .5f )
		{
			const float distance = length( moved ), step = std::max( .5f, f.speed * .022f );
			const Vec3 tail = place( mount.pose, { 0, .12f, -1.73f } );
			dustLeft += distance;
			for ( int i = 0; dustLeft >= step && i < 8; ++i )
			{
				dustLeft -= step;
				const float back = distance > 0 ? std::min( 1.f, dustLeft / distance ) : 0;
				const Vec3 offset{ chance( -.45f, .45f ), chance( 0, .2f ), chance( -.45f, .45f ) };
				add( { Particle::Kind::dust,
				       plus( minus( tail, scale( moved, back ) ), offset ),
				       { chance( -.3f, .3f ), chance( .1f, .4f ), chance( -.3f, .3f ) },
				       now,
				       dustLife,
				       chance( .35f, .5f ),
				       sand } );
			}
			dustLeft = std::min( dustLeft, step );
		}
		else
			dustLeft = 0;

		if ( now < boostUntil )
		{
			const size_t newest = ( trailNext + trail.size() - 1 ) % trail.size();
			if ( !trailCount || now - trail[ newest ].born >= trailLife / static_cast<float>( trail.size() ) )
			{
				const float y = 1.4f - .31f * mount.fold, z = -1.43f + .085f * mount.fold;
				trail[ trailNext ] = { place( mount.pose, { -.58f, y, z } ), place( mount.pose, { .59f, y, z } ), now };
				trailNext = ( trailNext + 1 ) % trail.size();
				trailCount = std::min( trailCount + 1, trail.size() );
			}
		}
	}

	void Effects::remember( const Frame& f, const Mount& mount )
	{
		items.swap( seen );
		space = f.space;
		mode = f.mode;
		vehicle = f.vehicle;
		player = f.player;
		seconds = f.seconds;
		speed = f.speed;
		crystals = f.crystals;
		boosts = f.boosts;
		target = f.target;
		shifting = mount.shifting;
		synced = true;
	}

	void Effects::advance( float now, float dt )
	{
		for ( size_t i = 0; i < particleCount; )
		{
			auto& p = particles[ i ];
			if ( now - p.born >= p.life )
			{
				p = particles[ --particleCount ];
				continue;
			}
			if ( p.kind == Particle::Kind::mote )
				p.velocity.y += ( .2f - p.velocity.y ) * ( 1 - std::exp2( -dt / .5f ) );
			else
				p.velocity = scale( p.velocity, std::exp2( -dt / ( p.kind == Particle::Kind::spark ? .3f : 1.f ) ) );
			p.position = plus( p.position, scale( p.velocity, dt ) );
			++i;
		}
		for ( size_t i = 0; i < pulseCount; )
		{
			auto& p = pulses[ i ];
			const float age = now - p.born;
			if ( p.shape == Pulse::Shape::crystal && age >= moteDelay )
			{
				const int due = static_cast<int>( std::min( age - moteDelay, motePeriod ) * moteRate ) + 1;
				for ( ; p.emitted < std::min( due, static_cast<int>( moteRate * motePeriod ) ); ++p.emitted )
				{
					const float turn = chance( -pi, pi ), r = .69f * std::sqrt( chance( 0, 1 ) );
					add( { Particle::Kind::mote,
					       plus( p.pose.position, { r * std::cos( turn ), 0, r * std::sin( turn ) } ),
					       { 0, 6.654f, 0 },
					       now,
					       moteLife,
					       chance( .1f, .2f ),
					       energy } );
				}
			}
			if ( age < p.life )
			{
				++i;
				continue;
			}
			std::move( pulses.begin() + i + 1, pulses.begin() + pulseCount, pulses.begin() + i );
			--pulseCount;
		}
		while ( trailCount )
		{
			const size_t oldest = ( trailNext + trail.size() - trailCount ) % trail.size();
			if ( now - trail[ oldest ].born < trailLife )
				break;
			--trailCount;
		}
	}

	void Effects::paint( Canvas& c, const Mount& mount ) const
	{
		for ( size_t i = 0; i < particleCount; ++i )
		{
			const auto& p = particles[ i ];
			if ( p.kind != Particle::Kind::dust )
				continue;
			const float age = seconds - p.born;
			const float tint = age < .395f ? .521f + ( .282f - .521f ) * age / .395f
			                               : .282f * ( 1 - ( age - .395f ) / ( dustLife - .395f ) );
			c.sprite( p.position, std::min( 1.5f, p.size + age * .5f ), p.color, tint * .55f );
		}

		const bool boosting = seconds < boostUntil;
		const Vec3 tail = unit( minus( place( mount.pose, { 0, 0, -1 } ), mount.pose.position ), { 0, 0, -1 } );
		for ( const float side : { -1.f, 1.f } )
		{
			const float fold = mount.fold;
			const Vec3 nozzle = place( mount.pose, { .585f * side, 1.4f - .31f * fold, -1.43f + .085f * fold } );
			Vec3 newer = nozzle;
			float born = seconds;
			// A gap in time separates two boosts; it is not a segment to fill.
			for ( size_t k = 0; k < trailCount; ++k )
			{
				const auto& t = trail[ ( trailNext + trail.size() - 1 - k ) % trail.size() ];
				const Vec3 at = side < 0 ? t.left : t.right;
				const float a = 1 - ( seconds - born ) / trailLife, b = 1 - ( seconds - t.born ) / trailLife;
				if ( born - t.born < .2f && ( k || boosting ) )
				{
					c.ribbon( newer, at, trailWidth * 1.6f, trailWidth * 1.6f, energy, energy, a * .5f, b * .5f );
					c.ribbon( newer, at, trailWidth * .5f, trailWidth * .5f, white, white, a * .75f, b * .75f );
				}
				newer = at;
				born = t.born;
			}
			if ( !mount.riding )
				continue;
			// No depth test here: hide the plume once the body is in front of it.
			const float facing = ramp( -.05f, .3f, dot( unit( minus( c.view.eye, nozzle ), tail ), tail ) );
			const float power = std::min( 1.f, speed / topSpeed );
			const float flicker = .88f + .12f * std::sin( seconds * 2 * pi * 7.5f + side );
			const float plume = ( .3f + 1.5f * power ) * flicker * mount.pose.scale;
			c.ribbon( nozzle, plus( nozzle, scale( tail, plume ) ), .15f, .03f, jet, energy,
			          facing * ( .3f + .4f * power ), 0 );
			c.sprite( nozzle, .2f + .2f * power, jet, facing * flicker * ( .22f + .38f * power ) );
			if ( speed > 1 )
				c.sprite( place( mount.pose, { .245f * side, 1.49f, -1.3f } ), .1f, jet,
				          facing * flicker * ( .15f + .25f * power ) );
		}

		for ( size_t i = 0; i < pulseCount; ++i )
		{
			const auto& p = pulses[ i ];
			const float age = seconds - p.born;
			switch ( p.shape )
			{
				case Pulse::Shape::crystal:
				{
					const float t = age / crystalFlash, out = 1 - ( 1 - t ) * ( 1 - t );
					if ( t >= 1 )
						break;
					const Vec3 middle = plus( p.pose.position, { 0, .85f, 0 } );
					c.sprite( middle, .7f + 1.1f * out, energy, .7f * ( 1 - t ) );
					c.sprite( middle, .5f * ( 1 - t ), white, .9f * ( 1 - t ) );
					Pose flat = p.pose;
					flat.pitch = pi / 2;
					flat.position = middle;
					c.hoop( flat, {}, .4f + 1.8f * out, .4f + 1.8f * out, .09f, energy, .8f * ( 1 - t ) );
					break;
				}
				case Pulse::Shape::posts:
				{
					const float t = age / p.life, rise = 2.12f * ramp( 0, .35f, t ), a = 1 - t * t;
					for ( const float x : { -2.25f, 2.25f } )
					{
						const Vec3 foot = place( p.pose, { x, 0, -.17f } ), top = place( p.pose, { x, rise, -.17f } );
						c.ribbon( foot, top, .22f, .1f, energy, white, a * .7f, a * .8f );
						c.sprite( top, .5f, energy, a * .7f );
					}
					break;
				}
				case Pulse::Shape::ring:
				{
					const float t = age / p.life, grow = .75f + .25f * ramp( 0, .5f, t );
					c.hoop( p.pose, { .43f, 3.1f, 0 }, 7 * grow, 3 * grow, .16f, energy, .75f * ( 1 - t ) );
					c.hoop( p.pose, { .43f, 3.1f, 0 }, 6.4f * grow, 2.7f * grow, .06f, white, .6f * ( 1 - t ) );
					break;
				}
				// These two belong to the pilot and travel along.
				case Pulse::Shape::shift:
				{
					const float t = age / p.life, a = std::sin( pi * t );
					c.hoop( mount.pose, { 0, .95f, -1.5f + 3 * t }, .9f + .35f * mount.fold, .8f, .07f, energy,
					        .7f * a );
					c.sprite( place( mount.pose, { 0, .95f, 0 } ), 1.3f, energy, .2f * a );
					break;
				}
				case Pulse::Shape::gate:
				{
					const float t = age / p.life, r = 1.2f + 2.6f * ( 1 - ( 1 - t ) * ( 1 - t ) );
					c.hoop( mount.pose, { 0, 1, 0 }, r, r, .07f, gold, .65f * ( 1 - t ) );
					break;
				}
			}
		}

		for ( size_t i = 0; i < particleCount; ++i )
		{
			const auto& p = particles[ i ];
			const float age = seconds - p.born, left = 1 - age / p.life;
			if ( p.kind == Particle::Kind::spark )
			{
				c.sprite( p.position, p.size * 2.2f, p.color, left * .6f );
				c.sprite( p.position, p.size * .8f, white, left );
			}
			else if ( p.kind == Particle::Kind::mote )
			{
				// Authored tint: blue, cyan at .65 s, then black on an additive pass.
				const float t = std::min( 1.f, age / .65f ), size = std::max( .03f, p.size - .1f * age );
				const auto channel = [ & ]( float a, float b )
				{
					return static_cast<int>( a + ( b - a ) * t );
				};
				c.sprite( p.position, size * 1.6f,
				          IM_COL32( channel( 15, 37 ), channel( 106, 255 ), channel( 255, 251 ), 255 ),
				          1 - ramp( .744f, moteLife, age ) );
			}
		}
	}

	void Effects::draw( const Frame& f )
	{
		if ( !playing( f ) )
		{
			reset();
			return;
		}
		// The clock is held here, so live effects simply resume afterwards.
		if ( f.paused || f.help )
			return;
		// Whatever changed while a panel, editor or hidden HUD suppressed the
		// effects is no event: a deleted crystal was not collected.
		const bool skipped = ImGui::GetFrameCount() != serial + 1;
		serial = ImGui::GetFrameCount();
		const ImVec2 size = ImGui::GetIO().DisplaySize;
		if ( size.x <= 0 || size.y <= 0 )
			return;

		const Mount mount = mounted( f );
		seen.clear();
		for ( const auto& a : f.actors )
		{
			const bool crystal = a.model.starts_with( "crystal" ), boost = a.model.starts_with( "boost" );
			if ( crystal || boost )
				seen.push_back( { { a.position, a.yaw, a.pitch, a.roll, a.scale },
				                  boost,
				                  a.model == "crystal_air" || a.model == "crystal_holder" || a.model == "boost_air",
				                  a.model != "crystal_holder" } );
		}
		if ( continuous( f ) )
		{
			const float dt = f.seconds - seconds;
			advance( f.seconds, dt );
			if ( !skipped )
				observe( f, mount, dt );
		}
		else
			reset();
		remember( f, mount );
		if ( !particleCount && !pulseCount && !trailCount && !mount.riding )
			return;
		Canvas canvas( *ImGui::GetBackgroundDrawList(), f, size );
		paint( canvas, mount );
	}
}

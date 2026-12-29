#include "runtime.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <numeric>
#include <stdexcept>

namespace sky
{
	namespace
	{
		// Retain the compact model-space vertex data. Do geometric predicates in double,
		// including the instance transform (which need not be orthogonal or invertible).
		struct D
		{
			double x, y, z;
		};

		D widen( Vec3 p )
		{
			return { p.x, p.y, p.z };
		}

		Vec3 narrow( D p )
		{
			return { static_cast<float>( p.x ), static_cast<float>( p.y ), static_cast<float>( p.z ) };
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

		double length( D a )
		{
			return std::sqrt( dot( a, a ) );
		}

		bool finite( D a )
		{
			return std::isfinite( a.x ) && std::isfinite( a.y ) && std::isfinite( a.z );
		}

		D lo( D a, D b )
		{
			return { std::min( a.x, b.x ), std::min( a.y, b.y ), std::min( a.z, b.z ) };
		}

		D hi( D a, D b )
		{
			return { std::max( a.x, b.x ), std::max( a.y, b.y ), std::max( a.z, b.z ) };
		}

		double component( D v, int n )
		{
			return n == 0 ? v.x : n == 1 ? v.y : v.z;
		}

		D place( const Transform& t, D v )
		{
			return widen( t.position ) + widen( t.x ) * v.x + widen( t.y ) * v.y + widen( t.z ) * v.z;
		}

		constexpr double inf = std::numeric_limits<double>::infinity();
		constexpr double walkY = 0.65;   // about 49 degrees
		constexpr double skin = 0.00025; // metres, well below a visible gap

		struct Box
		{
			D min{ inf, inf, inf }, max{ -inf, -inf, -inf };

			void add( Box b )
			{
				min = lo( min, b.min );
				max = hi( max, b.max );
			}
		};

		Box bounds( D a, D b, D c )
		{
			return { lo( lo( a, b ), c ), hi( hi( a, b ), c ) };
		}

		Box placed( const Transform& t, Box b )
		{
			const D a = widen( t.x ) * b.min.x, x = widen( t.x ) * b.max.x;
			const D e = widen( t.y ) * b.min.y, y = widen( t.y ) * b.max.y;
			const D f = widen( t.z ) * b.min.z, z = widen( t.z ) * b.max.z;
			return { widen( t.position ) + lo( a, x ) + lo( e, y ) + lo( f, z ),
			         widen( t.position ) + hi( a, x ) + hi( e, y ) + hi( f, z ) };
		}

		struct Cast
		{
			D start, dir, extent; // point/ray or centre of the moving body and its half extents
			double end;

			bool box( Box b, double& first ) const
			{
				first = 0;
				double last = end;
				const D low = ( b.min - extent ) - start, high = ( b.max + extent ) - start;
				for ( int i = 0; i < 3; ++i )
				{
					const double v = component( dir, i ), l = component( low, i ), h = component( high, i );
					if ( v == 0 )
					{
						if ( l > 0 || h < 0 )
							return false;
					}
					else
					{
						const double t0 = l / v, t1 = h / v;
						first = std::max( first, std::min( t0, t1 ) );
						last = std::min( last, std::max( t0, t1 ) );
						if ( first > last )
							return false;
					}
				}
				return true;
			}
		};

		// One balanced hierarchy over placed instances, one reusable hierarchy per
		// referenced mesh. Leaves index a permutation, not copies of transformed faces.
		struct Index
		{
			struct Node
			{
				Box box;
				uint32_t begin, count;
			}; // branch: begin = right child; left follows node

			std::vector<Node> nodes;
			std::vector<uint32_t> ids;

			uint32_t split( const std::vector<Box>& boxes, uint32_t start, uint32_t count )
			{
				Box box, centers;
				for ( uint32_t k = start; k < start + count; ++k )
				{
					const Box& b = boxes[ ids[ k ] ];
					box.add( b );
					const D mid = b.min + b.max;
					centers.add( { mid, mid } );
				}
				const uint32_t n = static_cast<uint32_t>( nodes.size() );
				nodes.push_back( { box, start, count } );
				if ( count > 8 )
				{
					const D span = centers.max - centers.min;
					const int axis = span.x >= span.y && span.x >= span.z ? 0 : span.y >= span.z ? 1 : 2;
					const uint32_t half = count / 2;
					const auto begin = ids.begin() + start;
					std::nth_element( begin, begin + half, begin + count,
					                  [ & ]( uint32_t i, uint32_t j )
					                  {
						                  return component( boxes[ i ].min, axis ) + component( boxes[ i ].max, axis ) <
						                         component( boxes[ j ].min, axis ) + component( boxes[ j ].max, axis );
					                  } );
					split( boxes, start, half );
					const uint32_t right = split( boxes, start + half, count - half );
					nodes[ n ].begin = right;
					nodes[ n ].count = 0;
				}
				return n;
			}

			void build( const std::vector<Box>& boxes )
			{
				if ( boxes.empty() )
					return;
				if ( boxes.size() > std::numeric_limits<uint32_t>::max() )
					throw std::length_error( "collision index too large" );
				ids.resize( boxes.size() );
				std::iota( ids.begin(), ids.end(), uint32_t( 0 ) );
				split( boxes, 0, static_cast<uint32_t>( boxes.size() ) );
			}

			template <class WorldBox, class Visit>
			void visit( uint32_t n, Cast& cast, const WorldBox& worldBox, const Visit& visitItem ) const
			{
				const Node& node = nodes[ n ];
				if ( node.count != 0 )
				{
					for ( uint32_t k = node.begin; k < node.begin + node.count; ++k )
						visitItem( ids[ k ] );
					return;
				}
				uint32_t a = n + 1, b = node.begin;
				double ta, tb;
				const bool hitA = cast.box( worldBox( nodes[ a ].box ), ta ),
				           hitB = cast.box( worldBox( nodes[ b ].box ), tb );
				if ( hitA && hitB )
				{
					if ( tb < ta )
					{
						std::swap( a, b );
						std::swap( ta, tb );
					}
					visit( a, cast, worldBox, visitItem );
					if ( tb <= cast.end )
						visit( b, cast, worldBox, visitItem );
				}
				else if ( hitA )
					visit( a, cast, worldBox, visitItem );
				else if ( hitB )
					visit( b, cast, worldBox, visitItem );
			}
		};

		struct Geometry
		{
			struct Face
			{
				uint32_t a, b, c;
			};

			std::vector<Vec3> positions;
			std::vector<Face> faces;
			Index index;

			void build( const Mesh& m )
			{
				if ( m.indices.size() % 3 != 0 )
					throw std::invalid_argument( "incomplete collision triangle" );
				if ( m.indices.empty() )
					return;
				positions.reserve( m.vertices.size() );
				for ( const Vertex& v : m.vertices )
				{
					if ( !finite( widen( v.position ) ) )
						throw std::invalid_argument( "non-finite collision vertex" );
					positions.push_back( v.position );
				}
				const size_t count = m.indices.size() / 3;
				faces.reserve( count );
				std::vector<Box> boxes;
				boxes.reserve( count );
				for ( size_t j = 0; j < m.indices.size(); j += 3 )
				{
					const Face f{ m.indices[ j ], m.indices[ j + 1 ], m.indices[ j + 2 ] };
					if ( std::max( { f.a, f.b, f.c } ) >= positions.size() )
						throw std::invalid_argument( "collision vertex index out of range" );
					const D a = widen( positions[ f.a ] ), b = widen( positions[ f.b ] ), c = widen( positions[ f.c ] );
					const D norm = cross( b - a, c - a );
					if ( dot( norm, norm ) == 0 )
						continue;
					faces.push_back( f );
					boxes.push_back( bounds( a, b, c ) );
				}
				index.build( boxes );
			}
		};

		// Cast against the triangle itself, without trusting visual normals or winding.
		// For floor queries dir = -Y; this also works for a zero-width height window.
		bool rayFace( const Cast& cast, D a, D b, D c, bool floorOnly, double& t )
		{
			const D e = b - a, f = c - a, n = cross( e, f );
			const double n2 = dot( n, n ), den = dot( n, cast.dir );
			if ( den == 0 || ( floorOnly && n.y * n.y < walkY * walkY * n2 ) )
				return false;
			t = dot( n, a - cast.start ) / den;
			if ( t < 0 || t > cast.end )
				return false;
			const D p = ( cast.start - a ) + cast.dir * t;
			const double u = dot( cross( p, f ), n ), v = dot( cross( e, p ), n );
			const double tol = 1e-12 * n2;
			return u >= -tol && v >= -tol && u + v <= n2 + tol;
		}

		// The tapered sole keeps the feet on a slope without intersecting it.
		struct Body
		{
			static constexpr double diagonal = 0.7071067811865475244;
			static constexpr double sin8 = 0.3826834323650897717, cos8 = 0.9238795325112867561;
			double radius, halfHeight, bevel;
			std::array<D, 12> normals{};
			std::array<D, 13> edges{};

			Body( double r, double h ) : radius( r ), halfHeight( h / 2 ), bevel( std::min( h / 2, 1.25 * r ) )
			{
				static constexpr D side[ 4 ] = {
				    { cos8, 0, sin8 }, { sin8, 0, cos8 }, { -sin8, 0, cos8 }, { -cos8, 0, sin8 } };
				static constexpr D radial[ 8 ] = {
				    { 1, 0, 0 },  { diagonal, 0, diagonal },   { 0, 0, 1 },  { -diagonal, 0, diagonal },
				    { -1, 0, 0 }, { -diagonal, 0, -diagonal }, { 0, 0, -1 }, { diagonal, 0, -diagonal } };
				for ( size_t i = 0; i < 4; ++i )
				{
					const D s = side[ i ];
					normals[ i ] = s;
					normals[ 4 + i ] = { s.x * bevel, r * cos8, s.z * bevel };
					normals[ 8 + i ] = { s.x * bevel, -r * cos8, s.z * bevel };
					edges[ i ] = { -s.z, 0, s.x };
				}
				for ( size_t i = 0; i < 8; ++i )
					edges[ i + 4 ] = { r * radial[ i ].x, bevel, r * radial[ i ].z };
				edges[ 12 ] = { 0, 1, 0 };
			}

			double support( D n ) const
			{
				const double x = std::abs( n.x ), y = std::abs( n.y ), z = std::abs( n.z );
				const double ring = radius * std::max( std::max( x, z ), ( x + z ) * diagonal );
				return std::max( y * halfHeight, y * ( halfHeight - bevel ) + ring );
			}
		};

		struct Hit
		{
			bool found = false;
			D normal{};
			double penetration = 0;
		};

		// Translation preserves the separating axes, so one sweep covers the whole step.
		bool sweepFace( const Cast& cast, const Body& body, D a, D b, D c, double& t, D& normal, double& penetration )
		{
			a = a - cast.start;
			b = b - cast.start;
			c = c - cast.start;
			const D edge[ 3 ] = { b - a, c - b, a - c };
			const D face = cross( edge[ 0 ], c - a );
			if ( dot( face, face ) == 0 )
				return false;
			double enter = -inf, exit = cast.end, depth = inf;
			D entryNormal{}, overlapNormal{};
			const auto axis = [ & ]( D n )
			{
				const double len = length( n );
				if ( len == 0 )
					return true; // parallel edges
				n = n * ( 1 / len );
				const double p = dot( a, n ), q = dot( b, n ), s = dot( c, n ), r = body.support( n );
				const double low = std::min( { p, q, s } ) - r, high = std::max( { p, q, s } ) + r;
				const double speed = dot( cast.dir, n );
				const double overlap = std::min( -low, high );
				if ( overlap < depth )
				{
					depth = overlap;
					overlapNormal = -low < high ? n * ( -1 ) : n;
				}
				if ( std::abs( speed ) < 1e-12 )
				{
					// If the moving shape only grazes the triangle on a static separating
					// plane it cannot enter it. This is important for coplanar mesh seams.
					return low < -skin && high > skin;
				}
				const bool positive = speed > 0;
				const double in = ( positive ? low : high ) / speed;
				const double out = ( positive ? high : low ) / speed;
				if ( in > enter )
				{
					enter = in;
					entryNormal = positive ? n * ( -1 ) : n;
				}
				exit = std::min( exit, out );
				return exit >= 0 && enter <= exit;
			};
			if ( !axis( face ) )
				return false;
			for ( D n : body.normals )
				if ( !axis( n ) )
					return false;
			for ( D e : edge )
				for ( D k : body.edges )
					if ( !axis( cross( e, k ) ) )
						return false;
			if ( enter < 0 )
			{
				// Permit motion out of a contact (including overlapping starts); never
				// eject or teleport the player across an adjoining face.
				if ( dot( cast.dir, overlapNormal ) >= -1e-12 )
					return false;
				t = 0;
				normal = overlapNormal;
				penetration = depth;
			}
			else
			{
				t = enter;
				normal = entryNormal;
				penetration = 0;
			}
			return true;
		}
	} // namespace

	struct Collision::State
	{
		std::vector<Geometry> geometry;
		std::vector<Instance> instances;
		Index space;

		explicit State( const Scene& s ) : geometry( s.meshes.size() )
		{
			std::vector<bool> built( geometry.size() );
			std::vector<Box> boxes;
			instances.reserve( s.instances.size() );
			boxes.reserve( s.instances.size() );
			for ( const auto& item : s.instances )
			{
				if ( item.mesh >= geometry.size() )
					throw std::invalid_argument( "collision mesh index out of range" );
				if ( !s.meshes[ item.mesh ].solid )
					continue;
				const Transform& t = item.world;
				if ( !finite( widen( t.position ) ) || !finite( widen( t.x ) ) || !finite( widen( t.y ) ) ||
				     !finite( widen( t.z ) ) )
					throw std::invalid_argument( "non-finite collision instance" );
				Geometry& g = geometry[ item.mesh ];
				if ( !built[ item.mesh ] )
				{
					g.build( s.meshes[ item.mesh ] );
					built[ item.mesh ] = true;
				}
				if ( g.index.nodes.empty() )
					continue;
				boxes.push_back( placed( t, g.index.nodes.front().box ) );
				instances.push_back( item );
			}
			space.build( boxes );
		}

		template <class Face> void query( Cast& cast, Face face ) const
		{
			double nearT;
			if ( space.nodes.empty() || !cast.box( space.nodes.front().box, nearT ) )
				return;
			space.visit(
			    0, cast, []( Box b ) { return b; },
			    [ & ]( uint32_t i )
			    {
				    const Instance& item = instances[ i ];
				    const Geometry& g = geometry[ item.mesh ];
				    const auto worldBox = [ & ]( Box b )
				    {
					    return placed( item.world, b );
				    };
				    if ( !cast.box( worldBox( g.index.nodes.front().box ), nearT ) )
					    return;
				    const auto vertex = [ & ]( uint32_t j )
				    {
					    return place( item.world, widen( g.positions[ j ] ) );
				    };
				    g.index.visit( 0, cast, worldBox,
				                   [ & ]( uint32_t j )
				                   {
					                   const auto tri = g.faces[ j ];
					                   face( vertex( tri.a ), vertex( tri.b ), vertex( tri.c ) );
				                   } );
			    } );
		}

		bool line( Cast& cast, bool floorOnly ) const
		{
			bool found = false;
			query( cast,
			       [ & ]( D a, D b, D c )
			       {
				       double t;
				       if ( rayFace( cast, a, b, c, floorOnly, t ) )
				       {
					       cast.end = t;
					       found = true;
				       }
			       } );
			return found;
		}

		Hit sweep( D feet, D delta, const Body& body, double& fraction ) const
		{
			Cast cast{ feet + D{ 0, body.halfHeight, 0 }, delta, { body.radius, body.halfHeight, body.radius }, 1 };
			Hit hit;
			query( cast,
			       [ & ]( D a, D b, D c )
			       {
				       double t, penetration;
				       D n;
				       if ( sweepFace( cast, body, a, b, c, t, n, penetration ) &&
				            ( !hit.found || t < cast.end || dot( delta, n ) < dot( delta, hit.normal ) ) )
				       {
					       hit = { true, n, penetration };
					       cast.end = t;
				       }
			       } );
			fraction = cast.end;
			return hit;
		}

		// Advance to just before contact, never through it; the tiny path-space
		// clearance survives conversion back to floats at the supplied world scale.
		static D advance( D p, D delta, double t )
		{
			const double len = length( delta );
			return len == 0 ? p : p + delta * std::max( 0.0, t - skin / len );
		}

		D slide( D p, D delta, const Body& body, bool grounded, bool& wall ) const
		{
			std::array<D, 5> planes{};
			for ( size_t i = 0; i < planes.size() && dot( delta, delta ) > 1e-16; ++i )
			{
				double t;
				const Hit hit = sweep( p, delta, body, t );
				if ( !hit.found )
					return p + delta;
				p = advance( p, delta, t );
				delta = delta * ( 1 - t );
				D n = hit.normal;
				if ( n.y < walkY && n.y > -walkY )
					wall = true;
				if ( grounded && n.y > 0 && n.y < walkY && delta.y <= 0 && ( delta.x * n.x + delta.z * n.z ) < 0 )
				{
					n.y = 0;
					n = n * ( 1 / length( n ) ); // don't climb steep walls by pushing horizontally
				}
				planes[ i ] = n;
				const D incoming = delta;
				const double inward = dot( delta, n );
				if ( inward < 0 )
				{
					if ( grounded && n.y >= walkY )
						delta.y -= inward / n.y; // keep requested ground-plane speed
					else
						delta = delta - n * inward;
				}
				for ( size_t j = 0; j < i; ++j )
				{
					if ( dot( delta, planes[ j ] ) >= -1e-10 )
						continue;
					const D crease = cross( n, planes[ j ] );
					const double l2 = dot( crease, crease );
					if ( l2 < 1e-12 )
						return p;
					delta = crease * ( dot( incoming, crease ) / l2 );
					for ( size_t k = 0; k < i; ++k )
						if ( dot( delta, planes[ k ] ) < -1e-10 )
							return p;
				}
			}
			return p;
		}
	};

	Collision::Collision( const Scene& scene ) : state( new State( scene ) ) {}

	Collision::~Collision()
	{
		delete state;
	}

	bool Collision::floor( Vec3 pos, float below, float above, float& height ) const
	{
		if ( !finite( widen( pos ) ) || !std::isfinite( below ) || !std::isfinite( above ) || below < 0 || above < 0 )
			return false;
		Cast cast{ widen( pos ) + D{ 0, above, 0 }, { 0, -1, 0 }, {}, static_cast<double>( above ) + below };
		if ( !state->line( cast, true ) )
			return false;
		height = static_cast<float>( cast.start.y - cast.end );
		return true;
	}

	bool Collision::ray( Vec3 from, Vec3 to, float& distance ) const
	{
		if ( !finite( widen( from ) ) || !finite( widen( to ) ) )
			return false;
		const D d = widen( to ) - widen( from );
		const double len = length( d );
		if ( len == 0 )
			return false;
		Cast cast{ widen( from ), d, {}, 1 };
		if ( !state->line( cast, false ) )
			return false;
		distance = static_cast<float>( cast.end * len );
		return true;
	}

	Vec3 Collision::move( Vec3 from, Vec3 to, float radius, float height ) const
	{
		if ( !finite( widen( from ) ) || !finite( widen( to ) ) || !std::isfinite( radius ) ||
		     !std::isfinite( height ) || radius < 0 || height < 0 )
			throw std::invalid_argument( "invalid collision movement" );
		D p = widen( from );
		const D d = widen( to ) - p;
		if ( dot( d, d ) == 0 || state->space.nodes.empty() )
			return to;
		const Body body( radius, height );
		const double step = std::min( 0.35, 0.24 * height );
		const bool lateral = d.x != 0 || d.z != 0;
		double groundT;
		constexpr double supportGap = 0.02;
		const Hit foot = d.y <= 0 ? state->sweep( p, { 0, -supportGap, 0 }, body, groundT ) : Hit{};
		const bool supported = foot.found && foot.normal.y >= walkY;
		if ( supported && foot.penetration > 0 && foot.penetration <= supportGap * foot.normal.y )
		{
			// Some spawn points round a few millimetres into the road.
			const D repair{ 0, foot.penetration / foot.normal.y + skin, 0 };
			double t;
			if ( !state->sweep( p, repair, body, t ).found )
				p = p + repair;
		}
		const bool grounded = lateral && supported;
		D travel = d;
		if ( grounded )
		{
			// Keep downhill motion tangent to the actual support, even for a long
			// stride. At a convex edge the next query simply loses support.
			const double tangentY = -( d.x * foot.normal.x + d.z * foot.normal.z ) / foot.normal.y;
			travel.y = std::min( travel.y, tangentY );
		}
		bool wall = false;
		D dest = state->slide( p, travel, body, grounded, wall );
		if ( !grounded || step == 0 )
			return narrow( dest );
		if ( wall )
		{
			double t;
			const D lift{ 0, step, 0 };
			const Hit ceiling = state->sweep( p, lift, body, t );
			const D raised = ceiling.found ? State::advance( p, lift, t ) : p + lift;
			bool blocked = false;
			D over = state->slide( raised, { d.x, 0, d.z }, body, true, blocked );
			const D down{ 0, -( std::max( 0.0, over.y - p.y ) + step ), 0 };
			const Hit land = state->sweep( over, down, body, t );
			if ( land.found && land.normal.y >= walkY )
			{
				over = State::advance( over, down, t );
				if ( over.y <= p.y + step + skin &&
				     ( over.x - dest.x ) * d.x + ( over.z - dest.z ) * d.z > skin * std::hypot( d.x, d.z ) )
					dest = over;
			}
		}
		// Follow an actual descending tread/ramp only when previously supported.
		// Walking off a cliff or moving in flight doesn't manufacture a floor.
		const D down{ 0, -step, 0 };
		double t;
		const Hit support = state->sweep( dest, down, body, t );
		if ( support.found && support.normal.y >= walkY )
			dest = State::advance( dest, down, t );
		return narrow( dest );
	}
} // namespace sky

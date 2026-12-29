#include "../../client/runtime.hpp"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <utility>

namespace
{
	using namespace sky;

	void check( bool ok, const char* why )
	{
		if ( !ok )
		{
			std::fprintf( stderr, "collision: %s\n", why );
			std::exit( 1 );
		}
	}

	bool near( float a, float b, float eps = 0.002f )
	{
		return std::abs( a - b ) <= eps;
	}

	uint32_t add( Scene& s, std::initializer_list<Vec3> points, std::initializer_list<uint32_t> indices )
	{
		Mesh m;
		for ( Vec3 p : points )
			m.vertices.push_back( { p, { 0, 0, 0 }, 0, 0 } ); // shading normals are NOT collision normals
		m.indices.assign( indices.begin(), indices.end() );
		s.meshes.push_back( std::move( m ) );
		return static_cast<uint32_t>( s.meshes.size() - 1 );
	}

	void quad( Scene& s, Vec3 a, Vec3 b, Vec3 c, Vec3 d )
	{
		// Deliberately mixed winding across the same surface.
		s.instances.push_back( { add( s, { a, b, c, d }, { 0, 1, 2, 0, 3, 2 } ), {} } );
	}

	void pad( Scene& s, float left, float right, float y )
	{
		quad( s, { left, y, -20 }, { right, y, -20 }, { right, y, 20 }, { left, y, 20 } );
	}

	void wall( Scene& s, float x, float bottom, float top )
	{
		quad( s, { x, bottom, -20 }, { x, bottom, 20 }, { x, top, 20 }, { x, top, -20 } );
	}

	void queries()
	{
		Scene s;
		const auto mesh = add( s, { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 0, 1 } }, { 0, 1, 2 } );
		Transform t;
		// Mirrored, nonuniform, sheared and mildly sloping; centroid y = 7+1/3.
		t.x = { 0, 1, 3 };
		t.z = { 2, 0, 1 };
		t.position = { 10, 7, 20 };
		s.instances.push_back( { mesh, t } );
		t.position.y = 2;
		s.instances.push_back( { mesh, t } );
		// Also force hierarchical traversal; none of these copies may contribute.
		for ( int j = 0; j < 30; ++j )
		{
			t.position.x += 10;
			s.instances.push_back( { mesh, t } );
		}
		add( s, { { -100, 60, -100 }, { 100, 60, -100 }, { 0, 60, 100 } }, { 0, 1, 2 } ); // unplaced
		quad( s, { -50, 8, -50 }, { 50, 8, -50 }, { 50, 8, 50 }, { -50, 8, 50 } );
		s.meshes.back().solid = false; // detailed visual above its authored collider
		s.meshes[ mesh ].color = 0;    // collider is invisible but still solid
		Collision coll( s );
		s = {}; // index owns its geometry; no dependence on source lifetime
		const Vec3 sample{ 10 + 2.0f / 3, 8, 20 + 4.0f / 3 };
		float h = -99, d = -99;
		check( coll.floor( sample, 8, 100, h ) && near( h, 7 + 1.0f / 3 ),
		       "highest transformed floor, excluding unplaced mesh" );
		check( coll.floor( { sample.x, 3, sample.z }, 1, 1, h ) && near( h, 2 + 1.0f / 3 ),
		       "lower deck selected with bounded window" );
		check( !coll.floor( { sample.x, 5, sample.z }, 1, 1, h ), "floor window between decks must miss" );
		check( !coll.floor( { 50, 0, -100 }, 20, 20, h ), "no invented floor in empty world" );
		check( coll.ray( { sample.x, 0, sample.z }, { sample.x, 10, sample.z }, d ) && near( d, 2 + 1.0f / 3 ),
		       "nearest underside, distance in metres" );
		check( coll.ray( { sample.x, 9, sample.z }, { sample.x, 0, sample.z }, d ) && near( d, 9 - ( 7 + 1.0f / 3 ) ),
		       "nearest topside, reverse direction" );
		check( !coll.ray( { sample.x, 9, sample.z }, { sample.x, 8, sample.z }, d ),
		       "no ray hit beyond segment endpoint" );
		check( !coll.ray( { 11.9f, 9, 22.5f }, { 11.9f, 0, 22.5f }, d ), "empty half of triangle bounds must miss" );
		Scene steep;
		quad( steep, { 0, 0, 0 }, { 2, 10, 0 }, { 2, 10, 2 }, { 0, 0, 2 } );
		Collision ramp( steep );
		check( !ramp.floor( { 1, 5, 1 }, 1, 1, h ) && ramp.ray( { 1, 6, 1 }, { 1, 4, 1 }, d ) && near( d, 1 ),
		       "steep face is an occluder, not a floor" );
		Scene plane;
		pad( plane, -2, 2, 3 );
		Collision deck( plane );
		check( deck.floor( { 0, 3, 0 }, 0, 0, h ) && near( h, 3 ), "closed zero-width floor window at triangle seam" );
	}

	void movement()
	{
		constexpr float r = .35f, h = 1.8f;
		Scene s;
		pad( s, -200, 200, 0 );
		wall( s, 2, 0, 6 );
		Collision c( s );
		Vec3 p = c.move( { 0, 0, 0 }, { 100, 0, 5 }, r, h );
		check( near( p.x, 2 - r ) && near( p.z, 5 ) && near( p.y, 0 ),
		       "swept radius, no thin-wall tunnelling, full tangential slide" );
		p = c.move( { -4, 30, 0 }, { -4, -30, 0 }, r, h );
		check( near( p.y, 0 ), "fast fall lands on actual deck" );
		p = c.move( { -2, -.00001f, 1 }, { 1, -.00001f, -1 }, r, h );
		check( near( p.x, 1 ) && near( p.z, -1 ), "tiny initial floor penetration must not snag on shared seam" );
		p = c.move( { -2, -.004f, 1 }, { -2, -.010f, 1 }, r, h );
		check( p.y >= 0 && p.y < .001f, "rounded spawn settles on measured road instead of remaining embedded" );
		p = c.move( { 30, 4, 30 }, { 30, -8, 30 }, r, h );
		check( near( p.y, -8 ), "fall through genuine void" );
		p = c.move( { 0, 8, 0 }, { 5, 8, 0 }, r, h );
		check( near( p.x, 5 ) && near( p.y, 8 ), "flight clears barrier without a synthetic ground snap" );
		Scene roof;
		pad( roof, -10, 10, 3 );
		Collision ceiling( roof );
		p = ceiling.move( { 0, 0, 0 }, { 0, 10, 0 }, r, h );
		check( near( p.y, 3 - h ), "ceiling clips head, not feet" );
		p = ceiling.move( p, { 0, -1, 0 }, r, h );
		check( near( p.y, -1 ), "can move away from ceiling" );
	}

	void walkway()
	{
		constexpr float r = .35f, h = 1.8f;
		Scene s;
		pad( s, -4, 4, 0 );
		wall( s, 0, 0, .22f );
		pad( s, 0, 4, .22f );
		Collision step( s );
		Vec3 p = step.move( { -1, 0, 0 }, { 1, 0, 0 }, r, h );
		check( near( p.x, 1 ) && near( p.y, .22f ), "climb real low riser" );
		p = step.move( p, { -1, .22f, 0 }, r, h );
		check( near( p.x, -1 ) && near( p.y, 0 ), "descend real low riser" );
		pad( s, -3, 3, 1.90f );
		Collision low( s );
		p = low.move( { -1, 0, 0 }, { 1, 0, 0 }, r, h );
		check( p.x < 0 && p.y < .11f, "step-up must not pass through low ceiling" );
		Scene slopes;
		quad( slopes, { -3, -1.5f, -4 }, { 4, 2, -4 }, { 4, 2, 4 }, { -3, -1.5f, 4 } );
		Collision ramp( slopes );
		p = ramp.move( { 0, 0, 0 }, { 2, 0, 0 }, r, h );
		check( near( p.x, 2 ) && near( p.y, 1 ), "ascend ramp without catching on triangle edge" );
		p = ramp.move( p, { 0, p.y, 0 }, r, h );
		check( near( p.x, 0 ) && near( p.y, 0 ), "walk downhill along actual supporting plane" );
	}
}

int main()
{
	queries();
	movement();
	walkway();
}

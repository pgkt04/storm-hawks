#pragma once
#include "runtime.hpp"
#include <span>
#include <algorithm>
#include <cmath>
#include <limits>

namespace sky
{
	// Steering references from the shipped road and mine geometry, not race
	// objectives. Only RaceInfo's own three pots can advance a lap or pay a prize.
	inline constexpr Vec3 saharrLine[] = {
	    { -185, 18, 443 }, { -107, 17, 448 }, { -77, 17, 448 },  { -20, 22, 443 },  { 4, 22, 439 },
	    { 20, 22, 417 },   { 43, 22, 403 },   { 73, 24, 402 },   { 129, 25, 402 },  { 154, 25, 393 },
	    { 168, 27, 373 },  { 183, 28, 321 },  { 181, 31, 267 },  { 185, 35, 207 },  { 185, 35, 159 },
	    { 171, 36, 123 },  { 150, 36, 104 },  { 120, 36, 98 },   { 83, 36, 94 },    { 37, 39, 78 },
	    { 0, 39, 83 },     { -28, 39, 80 },   { -44, 39, 68 },   { -55, 40, 38 },   { -69, 40, 21 },
	    { -104, 30, 19 },  { -149, 29, 32 },  { -175, 29, 39 },  { -196, 33, 50 },  { -198, 35, 90 },
	    { -217, 33, 138 }, { -226, 33, 151 }, { -251, 33, 155 }, { -270, 32, 165 }, { -278, 32, 181 },
	    { -278, 28, 275 }, { -278, 26, 395 }, { -267, 25, 421 }, { -247, 24, 438 }, { -220, 23, 442 },
	    { -175, 21, 443 } };
	inline constexpr Vec3 caveLine[] = {
	    { -416, 14, 300 },  { -416, 14, 106 },  { -416, 17, -75 },  { -416, 24, -194 }, { -416, 16, -306 },
	    { -416, 16, -393 }, { -408, 16, -431 }, { -374, 16, -467 }, { -341, 16, -479 }, { -202, 16, -480 },
	    { -161, 16, -477 }, { -121, 16, -456 }, { -30, 16, -452 },  { 9, 16, -448 },    { 41, 16, -427 },
	    { 60, 16, -397 },   { 64, 15, -360 },   { 64, 11, -297 },   { 64, 3, -267 },    { 64, 3, -229 },
	    { 64, 12, -205 },   { 64, 15, -175 },   { 56, 15, -148 },   { 30, 15, -136 },   { -56, 15, -136 },
	    { -84, 15, -124 },  { -96, 15, -99 },   { -82, 15, -69 },   { -64, 15, -56 },   { 102, 15, -56 },
	    { 176, 6, -56 },    { 250, 14, -56 },   { 320, 14, -56 },   { 350, 16, -60 },   { 380, 16, -80 },
	    { 447, 16, -76 },   { 480, 16, -70 },   { 511, 16, -55 },   { 533, 16, -32 },   { 544, 16, 6 },
	    { 544, 16, 120 },   { 555, 16, 145 },   { 584, 16, 160 },   { 614, 16, 144 },   { 624, 16, 119 },
	    { 624, 14, 65 },    { 624, 8, -20 },    { 624, 12, -143 },  { 624, 16, -201 },  { 610, 16, -248 },
	    { 591, 16, -286 },  { 591, 16, -360 },  { 613, 16, -396 },  { 624, 16, -425 },  { 624, 16, -596 },
	    { 636, 16, -627 },  { 668, 16, -640 },  { 694, 16, -622 },  { 704, 16, -596 },  { 704, 15, -504 },
	    { 704, 4, -445 },   { 704, 4, -360 },   { 692, 4, -305 },   { 692, 4, -264 },   { 704, 4, -211 },
	    { 704, 12, -150 },  { 704, 12, -51 },   { 704, 11, 139 },   { 716, 5, 256 },    { 716, 5, 352 },
	    { 704, 5, 407 },    { 704, 13, 467 },   { 704, 17, 654 },   { 693, 17, 683 },   { 667, 17, 696 },
	    { 640, 17, 684 },   { 624, 18, 655 },   { 624, 26, 497 },   { 610, 30, 469 },   { 589, 31, 456 },
	    { 503, 31, 456 },   { 463, 31, 473 },   { 422, 31, 476 },   { 373, 31, 456 },   { 348, 31, 456 },
	    { 315, 31, 445 },   { 303, 31, 412 },   { 288, 31, 390 },   { 267, 32, 376 },   { 125, 30, 374 },
	    { -28, 31, 366 },   { -252, 33, 360 },  { -378, 23, 358 },  { -409, 22, 343 },  { -416, 18, 300 } };

	inline std::span<const Vec3> ridingLine( bool cave )
	{
		if ( cave )
			return caveLine;
		return saharrLine;
	}

	// Follow the nearest segment, not a chord between gates through solid rock.
	// This is a display cue only; scripts remain responsible for advancement.
	inline Vec3 guidance( const Frame& f )
	{
		const auto gate = f.gates.at( f.target );
		if ( f.trackId < 0 || f.gates.size() != 3 )
			return gate;
		auto line = ridingLine( f.space == "cave_track" );
		const auto distance = []( Vec3 a, Vec3 b )
		{
			return std::hypot( b.x - a.x, b.z - a.z );
		};
		if ( distance( gate, f.player ) < 40 && f.target != 0 )
			return gate;
		float nearest = std::numeric_limits<float>::max();
		size_t corner = 1;
		for ( size_t i = 1; i < line.size(); ++i )
		{
			const auto a = line[ i - 1 ], b = line[ i ];
			const float dx = b.x - a.x, dz = b.z - a.z;
			const float t = std::clamp(
			    ( ( f.player.x - a.x ) * dx + ( f.player.z - a.z ) * dz ) / ( dx * dx + dz * dz ), 0.f, 1.f );
			float d = distance( f.player, { a.x + t * dx, 0, a.z + t * dz } );
			if ( d < nearest )
			{
				nearest = d;
				corner = i;
			}
		}
		const auto goal = line[ corner ];
		if ( distance( goal, f.player ) < std::clamp( .48f * f.speed, 6.f, 21.f ) )
			return line[ corner + 1 < line.size() ? corner + 1 : 1 ];
		return goal;
	}
}

#include "audio.hpp"
#include "runtime.hpp"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <mmsystem.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdint>
#include <fstream>
#include <mutex>
#include <stdexcept>
#include <string_view>
#include <system_error>
#include <thread>
#include <utility>
#include <vector>

#ifdef _MSC_VER
#pragma comment( lib, "winmm.lib" )
#endif

namespace sky
{
	namespace
	{
		constexpr unsigned sampleRate = 48000;
		constexpr float dt = 1.0f / sampleRate;
		constexpr size_t blockFrames = 480; // ten milliseconds, four buffers in flight at most
		constexpr unsigned releaseFrames = 240;

		enum class Cue
		{
			unknown,
			music,
			idle,
			running,
			skyride,
			walk,
			run,
			step,
			left,
			right,
			crystal,
			transform,
			boost,
			jump,
			click,
			countdown,
			go,
			chickens,
			total
		};

		Cue identify( std::string_view key )
		{
			if ( key.starts_with( "music/" ) )
				return Cue::music; // includes the result fanfare

			struct Entry
			{
				std::string_view key;
				Cue cue;
			};

			static constexpr Entry events[] = { { "effects/engineidle", Cue::idle },
			                                    { "effects/enginerunning", Cue::running },
			                                    { "effects/engineskyride", Cue::skyride },
			                                    { "effects/walk", Cue::walk },
			                                    { "effects/run", Cue::run },
			                                    { "effects/step", Cue::step },
			                                    { "effects/footstep1", Cue::left },
			                                    { "effects/footstep2", Cue::right },
			                                    { "effects/gotcrystal", Cue::crystal },
			                                    { "effects/transform", Cue::transform },
			                                    { "effects/boost", Cue::boost },
			                                    { "effects/jump", Cue::jump },
			                                    { "UI/clickbutton", Cue::click },
			                                    { "effects/countdown", Cue::countdown },
			                                    { "effects/go", Cue::go },
			                                    { "effects/chickens", Cue::chickens } };
			for ( const auto& entry : events )
				if ( entry.key == key )
					return entry.cue;
			return Cue::unknown;
		}

		// Events which sound until they are stopped. The first three are engines, then the two gaits.
		constexpr std::array loopCues{ Cue::idle, Cue::running, Cue::skyride, Cue::walk, Cue::run };
		constexpr size_t engineCount = 3, walkLoop = 3, runLoop = 4;

		int loopIndex( Cue cue )
		{
			const auto it = std::find( loopCues.begin(), loopCues.end(), cue );
			return it == loopCues.end() ? -1 : static_cast<int>( it - loopCues.begin() );
		}

		struct Stereo
		{
			float left, right;
		};

		// An original recording with its authored event level. Empty when the event is procedural.
		struct Clip
		{
			std::vector<int16_t> pcm;
			uint32_t rate{}, channels{}, frames{};
			float volume{}, variation{};

			unsigned length() const
			{ // in output samples
				return static_cast<unsigned>( ( uint64_t{ frames } * sampleRate + rate - 1 ) / rate );
			}
		};

		// Exact rational position, so that a loop of any length never drifts.
		struct Cursor
		{
			uint32_t frame{}, phase{};

			Stereo next( const Clip& clip, bool loop )
			{
				const int16_t* a = &clip.pcm[ size_t{ frame } * clip.channels ];
				static constexpr int16_t silence[ 2 ]{};
				const int16_t* b = frame + 1 < clip.frames ? a + clip.channels : loop ? clip.pcm.data() : silence;
				const float t = static_cast<float>( phase ) * dt;
				const auto at = [ & ]( size_t c )
				{
					return ( static_cast<float>( a[ c ] ) + t * static_cast<float>( b[ c ] - a[ c ] ) ) *
					       ( 1.0f / 32768.0f );
				};
				const Stereo out{ at( 0 ), at( clip.channels - 1 ) };
				phase += clip.rate; // never above the output rate
				if ( phase >= sampleRate )
				{
					phase -= sampleRate;
					if ( ++frame == clip.frames && loop )
						frame = 0;
				}
				return out;
			}
		};

		using Bank = std::array<Clip, static_cast<size_t>( Cue::total )>;

		// Format: see assets/sounds.py.
		Bank loadBank( const std::filesystem::path& path )
		{
			std::ifstream file( path, std::ios::binary | std::ios::ate );
			if ( !file )
				throw std::runtime_error( "Cannot read data/sounds.bank; prepare the private data cache" );
			auto remaining = static_cast<uint64_t>( file.tellg() );
			file.seekg( 0 );
			const auto bytes = [ & ]( void* out, size_t size )
			{
				if ( size > remaining || !file.read( static_cast<char*>( out ), static_cast<std::streamsize>( size ) ) )
					throw std::runtime_error( "Truncated sound bank" );
				remaining -= size;
			};
			const auto number = [ & ]
			{
				uint32_t n;
				bytes( &n, sizeof( n ) );
				return n;
			};
			const auto level = [ & ]
			{
				float n;
				bytes( &n, sizeof( n ) );
				return n;
			};
			char magic[ 8 ];
			bytes( magic, sizeof( magic ) );
			if ( std::string_view( magic, sizeof( magic ) ) != "SKYSND01" )
				throw std::runtime_error( "Unknown sound bank format" );
			Bank bank;
			for ( uint32_t count = number(); count; --count )
			{
				char name[ 64 ];
				const uint32_t size = number();
				if ( size > sizeof( name ) )
					throw std::runtime_error( "Invalid sound event name" );
				bytes( name, size );
				const Cue cue = identify( { name, size } );
				if ( cue == Cue::unknown || cue == Cue::music )
					throw std::runtime_error( "Unexpected sound event" );
				Clip& clip = bank[ static_cast<size_t>( cue ) ];
				const uint32_t once = number();
				if ( !clip.pcm.empty() || once != ( loopIndex( cue ) < 0 ? 1u : 0u ) )
					throw std::runtime_error( "Conflicting sound event" );
				clip.volume = level();
				clip.variation = level();
				clip.rate = number();
				clip.channels = number();
				clip.frames = number();
				if ( !( clip.volume >= 0.0f && clip.volume <= 1.0f && clip.variation >= 0.0f &&
				        clip.variation <= clip.volume ) ||
				     clip.rate < 8000 || clip.rate > sampleRate || ( clip.channels != 1 && clip.channels != 2 ) ||
				     !clip.frames || clip.frames > remaining / ( sizeof( int16_t ) * clip.channels ) )
					throw std::runtime_error( "Invalid sound recording" );
				clip.pcm.resize( size_t{ clip.frames } * clip.channels );
				bytes( clip.pcm.data(), clip.pcm.size() * sizeof( int16_t ) );
			}
			if ( remaining )
				throw std::runtime_error( "Trailing sound bank data" );
			return bank;
		}

		uint32_t bits( uint32_t& state )
		{
			state ^= state << 13;
			state ^= state >> 17;
			state ^= state << 5;
			return state;
		}

		float noise( uint32_t& state )
		{
			return static_cast<float>( bits( state ) >> 8 ) * ( 1.0f / 8388608.0f ) - 1.0f;
		}

		float oscillator( float& phase, float hz )
		{
			phase += hz * dt;
			if ( phase >= 1.0f )
				phase -= 1.0f;
			return phase;
		}

		float sine( float phase )
		{
			return std::sin( 6.28318530718f * phase );
		}

		float triangle( float phase )
		{
			return 1.0f - 4.0f * std::abs( phase - 0.5f );
		}

		float decay( float time, float seconds )
		{
			const float x = std::max( 0.0f, 1.0f - time / seconds );
			return x * x;
		}

		struct Voice
		{
			Cue cue{};
			unsigned age{}, length{}, releasing{};
			uint32_t seed{};
			float p{}, q{}, r{}, low{}, tune{}, pan{};
			Cursor at; // recordings only, as is gain
			float gain{};

			// Advance one sample and return the fade applied by an early stop.
			float advance()
			{
				float fade = 1.0f;
				if ( releasing != 0 )
				{
					fade = static_cast<float>( releasing ) / releaseFrames;
					if ( --releasing == 0 )
						age = length;
				}
				++age;
				return fade;
			}
		};

		unsigned lengthOf( Cue cue )
		{
			switch ( cue )
			{
				case Cue::walk:
				case Cue::run:
				case Cue::left:
				case Cue::right:
				case Cue::step:
					return 8544;
				case Cue::crystal:
					return 17760;
				case Cue::transform:
					return 29280;
				case Cue::boost:
					return 36000;
				case Cue::jump:
					return 12960;
				case Cue::click:
					return 1824;
				case Cue::countdown:
					return 5040;
				case Cue::go:
					return 10320;
				default:
					return 0;
			}
		}

		// Each procedural voice is a finite physical/UI gesture, without pitched sequences.
		float sampleVoice( Voice& v )
		{
			const float t = static_cast<float>( v.age ) * dt;
			const float u = static_cast<float>( v.age ) / static_cast<float>( v.length );
			const float tail = 1.0f - u;
			float signal = 0.0f;
			switch ( v.cue )
			{
				case Cue::walk:
				case Cue::run:
				case Cue::step:
				case Cue::left:
				case Cue::right:
				{
					const float grain = noise( v.seed );
					v.low += 0.12f * ( grain - v.low );
					const float heel = sine( oscillator( v.p, ( 62.0f + 76.0f * decay( t, 0.085f ) ) * v.tune ) );
					signal = heel * 0.30f * decay( t, 0.105f ) +
					         ( 0.60f * v.low + 0.095f * grain * decay( t, 0.040f ) ) * tail * tail;
					break;
				}
				case Cue::crystal:
				{
					// A small struck object: inharmonic resonances damp at different rates.
					const float a = sine( oscillator( v.p, 1260.0f * v.tune ) );
					const float b = sine( oscillator( v.q, 2137.0f * v.tune ) );
					const float c = sine( oscillator( v.r, 3409.0f * v.tune ) );
					signal = 0.20f * a * tail * tail + 0.13f * b * decay( t, 0.194f ) + 0.077f * c * decay( t, 0.088f );
					break;
				}
				case Cue::transform:
				{
					const float grain = noise( v.seed );
					v.low += 0.24f * ( grain - v.low );
					const float teeth = triangle( oscillator( v.p, ( 187.0f + 640.0f * tail ) * v.tune ) );
					const float wheel = triangle( oscillator( v.q, 26.0f + 16.0f * tail ) );
					const float latch = std::max( 0.0f, 1.0f - std::abs( t - 0.435f ) * 21.0f );
					signal = ( 0.12f * teeth + 0.22f * v.low ) * ( 0.7f + 0.3f * wheel ) * tail +
					         latch * latch * ( 0.32f * v.low + 0.19f * sine( oscillator( v.r, 123.0f ) ) );
					break;
				}
				case Cue::boost:
				{
					const float grain = noise( v.seed );
					const float swell = std::min( 1.0f, t * 20.0f ) * tail;
					v.low += ( 0.06f + 0.20f * swell ) * ( grain - v.low );
					const float jet = sine( oscillator( v.p, 136.0f + 890.0f * swell ) );
					signal = swell * ( 0.67f * v.low + 0.105f * grain + 0.12f * jet );
					break;
				}
				case Cue::jump:
				{
					const float grain = noise( v.seed );
					v.low += ( 0.05f + 0.16f * tail ) * ( grain - v.low );
					const float push = sine( oscillator( v.p, ( 104.0f - 49.0f * u ) * v.tune ) );
					signal = 0.24f * push * decay( t, 0.115f ) + 0.55f * v.low * tail * tail;
					break;
				}
				case Cue::click:
				{
					const float grain = noise( v.seed );
					v.low += 0.40f * ( grain - v.low );
					signal =
					    ( 0.23f * ( grain - v.low ) + 0.18f * triangle( oscillator( v.p, 1100.0f ) ) ) * tail * tail;
					break;
				}
				case Cue::countdown:
				case Cue::go:
				{
					const float hz = v.cue == Cue::go ? 1040.0f : 740.0f;
					const float phase = oscillator( v.p, hz );
					signal = ( 0.20f * sine( phase ) + 0.065f * triangle( phase ) ) * std::min( 1.0f, tail * 4.0f );
					break;
				}
				default:
					break;
			}
			signal *= std::min( 1.0f, static_cast<float>( v.age ) / 60.0f );
			return signal * v.advance();
		}

		struct Loop
		{
			bool requested{};
			float gain{};
			Cursor at; // recordings only

			// Fade towards the requested state. False once silent.
			bool advance( bool allowed )
			{
				const bool on = requested && allowed;
				if ( !on && gain == 0.0f )
					return false;
				gain += 0.0014f * ( ( on ? 1.0f : 0.0f ) - gain );
				if ( on || gain >= 0.00015f )
					return true;
				gain = 0.0f;
				at = {};
				return false;
			}
		};

		struct Engine
		{
			float crank{}, turbine{}, low{};
			uint32_t seed{};

			float sample( size_t model, float speed )
			{
				const float air = noise( seed );
				low += ( model == 2 ? 0.11f : 0.055f ) * ( air - low );
				if ( model == 2 )
				{
					const float speedHz = 67.0f + 1.02f * speed;
					const float blade = sine( oscillator( crank, speedHz ) );
					const float whine = sine( oscillator( turbine, 3.0f * speedHz + 152.0f ) );
					return 0.094f * blade + 0.039f * whine +
					       ( 0.17f + 0.0017f * speed ) * low * ( 0.78f + 0.22f * blade );
				}
				const bool idle = model == 0;
				const float hz = idle ? 16.8f + 0.08f * speed : 31.0f + 0.96f * speed;
				const float cycle = oscillator( crank, hz * ( 1.0f + low * 0.035f ) );
				const float x = std::max( 0.0f, 1.0f - 4.0f * cycle );
				const float pulse = x * x;
				const float bore = triangle( oscillator( turbine, 2.01f * hz ) );
				return ( idle ? 0.76f : 1.0f ) * ( 0.31f * ( pulse - 1.0f / 12.0f ) + 0.082f * sine( cycle ) +
				                                   0.046f * bore + ( 0.12f + 0.46f * pulse ) * low );
			}
		};

		// Keep one full scale recording below the knee in pcm(), so it plays undistorted.
		constexpr float recordingLevel = 0.75f;

		int16_t pcm( float signal )
		{
			const float a = std::abs( signal );
			// Unity slope at the knee. Preserve quiet effects when several overlap.
			if ( a > 0.78f )
				signal = std::copysign( 1.0f - 0.22f / ( 1.0f + ( a - 0.78f ) / 0.22f ), signal );
			return static_cast<int16_t>( signal * 32767.0f );
		}

		struct Mixer
		{
			Bank bank;
			std::array<Voice, 16> voices{};
			std::array<Loop, loopCues.size()> loops{};
			std::array<Engine, engineCount> engines{};
			size_t used{};
			uint32_t seed = 0x83b291c7u;
			float speed{}, targetSpeed{}, master = 1.0f, volume = 1.0f;
			bool paused{}, inWorld{}, odd{};
			unsigned strideWait{};
			int raceMessage{};

			explicit Mixer( Bank recordings = {} ) : bank( std::move( recordings ) )
			{
				for ( auto& engine : engines )
					engine.seed = bits( seed );
			}

			const Clip& clip( Cue cue ) const
			{
				return bank[ static_cast<size_t>( cue ) ];
			}

			bool recorded( Cue cue ) const
			{
				return !clip( cue ).pcm.empty();
			}

			bool procedural( size_t gait ) const
			{
				return loops[ gait ].requested && !recorded( loopCues[ gait ] );
			}

			void strike( Cue cue )
			{
				const bool original = recorded( cue );
				const unsigned length = original ? clip( cue ).length() : lengthOf( cue );
				if ( !length )
					return;
				// The original events allow a single playback each: a new one takes over.
				if ( original )
					releaseVoices( cue, false );
				size_t slot = used;
				if ( used == voices.size() )
				{
					// Bounded polyphony: replace the transient nearest completion, not a loop.
					slot = 0;
					for ( size_t i = 1; i < used; ++i )
					{
						if ( voices[ i ].length - voices[ i ].age < voices[ slot ].length - voices[ slot ].age )
							slot = i;
					}
				}
				else
				{
					++used;
				}
				Voice& v = voices[ slot ];
				v = {};
				v.cue = cue;
				v.length = length;
				v.seed = bits( seed );
				if ( original )
				{
					const Clip& c = clip( cue );
					v.gain = recordingLevel * ( c.volume - c.variation * ( 0.5f + 0.5f * noise( seed ) ) );
					return;
				}
				v.tune = 1.0f + 0.064f * noise( seed );
				if ( cue == Cue::left )
					v.pan = -0.16f;
				else if ( cue == Cue::right )
					v.pan = 0.16f;
				else if ( cue == Cue::step || cue == Cue::run || cue == Cue::walk )
				{
					odd = !odd;
					v.pan = odd ? 0.16f : -0.16f;
				}
			}

			void play( Cue cue )
			{
				const int loop = loopIndex( cue );
				if ( loop >= 0 )
					loops[ static_cast<size_t>( loop ) ].requested = true;
				else if ( !paused && volume > 0.0f )
					strike( cue );
			}

			void releaseVoices( Cue cue, bool all )
			{
				for ( size_t i = 0; i < used; ++i )
					if ( ( all || voices[ i ].cue == cue ) && !voices[ i ].releasing )
						voices[ i ].releasing = releaseFrames;
			}

			void stop( Cue cue )
			{
				const int loop = loopIndex( cue );
				if ( loop >= 0 )
					loops[ static_cast<size_t>( loop ) ].requested = false;
				if ( !loops[ walkLoop ].requested && !loops[ runLoop ].requested )
					strideWait = 0;
				releaseVoices( cue, false );
			}

			bool update( const Frame& f )
			{
				const bool wasAllowed = inWorld && !paused;
				if ( f.paused && !paused )
					releaseVoices( Cue::unknown, true );
				paused = f.paused;
				inWorld = f.mode == "world" || f.mode == "race";
				targetSpeed = std::isfinite( f.speed ) ? std::min( 120.0f, std::abs( f.speed ) ) : 0.0f;
				// These are the actual strings assigned by RaceInfo.countdown, not a second clock.
				const int message = f.mode != "race"       ? 0
				                    : f.message == "Ready" ? 1
				                    : f.message == "Set"   ? 2
				                    : f.message == "Go!"   ? 3
				                                           : 0;
				const bool cue = message && message != raceMessage;
				if ( cue )
					play( message == 3 ? Cue::go : Cue::countdown );
				raceMessage = message;
				return cue || wasAllowed != ( inWorld && !paused );
			}

			bool render( int16_t* dest )
			{
				const bool loopsAllowed = inWorld && !paused && volume > 0.0f;
				const bool looping = std::any_of( loops.begin(), loops.end(), [ loopsAllowed ]( const Loop& loop )
				                                  { return ( loopsAllowed && loop.requested ) || loop.gain != 0.0f; } );
				if ( !used && !looping )
				{
					master = volume;
					return false;
				}
				const bool run = procedural( runLoop );
				const bool gait = loopsAllowed && ( run || procedural( walkLoop ) );
				for ( size_t n = 0; n < blockFrames; ++n )
				{
					float left = 0.0f, right = 0.0f;
					if ( looping )
					{
						speed += 0.00045f * ( targetSpeed - speed );
						for ( size_t i = 0; i < loops.size(); ++i )
						{
							Loop& loop = loops[ i ];
							const bool original = recorded( loopCues[ i ] );
							if ( ( !original && i >= engineCount ) || !loop.advance( loopsAllowed ) )
								continue;
							if ( original )
							{
								const Clip& c = clip( loopCues[ i ] );
								const Stereo s = loop.at.next( c, true );
								left += s.left * loop.gain * c.volume * recordingLevel;
								right += s.right * loop.gain * c.volume * recordingLevel;
							}
							else
							{
								const float s = loop.gain * engines[ i ].sample( i, speed );
								left += s;
								right += s;
							}
						}
					}
					if ( gait )
					{
						if ( !strideWait )
						{
							strike( run ? Cue::run : Cue::walk );
							const float rate = ( run ? 2.8f : 1.65f ) + std::min( 0.85f, speed * 0.055f );
							strideWait = static_cast<unsigned>( static_cast<float>( sampleRate ) / rate );
						}
						--strideWait;
					}
					for ( size_t i = 0; i < used; )
					{
						Voice& v = voices[ i ];
						if ( recorded( v.cue ) )
						{
							const Stereo s = v.at.next( clip( v.cue ), false );
							const float gain = v.gain * v.advance();
							left += s.left * gain;
							right += s.right * gain;
						}
						else
						{
							const float s = sampleVoice( v );
							left += s * ( 1.0f - v.pan );
							right += s * ( 1.0f + v.pan );
						}
						if ( v.age >= v.length )
						{
							--used;
							if ( i != used )
								v = voices[ used ];
						}
						else
						{
							++i;
						}
					}
					master += ( volume - master ) * 0.004f;
					dest[ n * 2 ] = pcm( left * master );
					dest[ n * 2 + 1 ] = pcm( right * master );
				}
				return true;
			}
		};

		void audioError( const char* operation, unsigned long code )
		{
			char text[ 160 ]{};
			std::snprintf( text, sizeof( text ), "Sky Race audio: %s failed (code %lu)\n", operation, code );
			OutputDebugStringA( text );
			std::fputs( text, stderr );
		}
	}

	struct Audio::State
	{
		struct Block
		{
			WAVEHDR header{};
			std::array<int16_t, blockFrames * 2> samples{};
		};

		std::array<Block, 4> blocks{};
		size_t prepared{};
		HANDLE wake{};
		HWAVEOUT device{};
		std::mutex lock;
		Mixer mixer;
		std::thread feeder;
		std::atomic<bool> ready{ false }, closing{ false };
		bool unknownReported{};

		explicit State( Bank bank ) : mixer( std::move( bank ) ) {}

		bool open()
		{
			wake = CreateEventW( nullptr, FALSE, FALSE, nullptr );
			if ( !wake )
			{
				audioError( "CreateEvent", GetLastError() );
				return false;
			}
			WAVEFORMATEX format{};
			format.wFormatTag = WAVE_FORMAT_PCM;
			format.nChannels = 2;
			format.nSamplesPerSec = sampleRate;
			format.wBitsPerSample = 16;
			format.nBlockAlign = 4;
			format.nAvgBytesPerSec = sampleRate * format.nBlockAlign;
			MMRESULT result =
			    waveOutOpen( &device, WAVE_MAPPER, &format, reinterpret_cast<DWORD_PTR>( wake ), 0, CALLBACK_EVENT );
			if ( result != MMSYSERR_NOERROR )
			{
				device = nullptr;
				audioError( "waveOutOpen", result );
				return false;
			}
			for ( auto& block : blocks )
			{
				block.header.lpData = reinterpret_cast<LPSTR>( block.samples.data() );
				block.header.dwBufferLength = static_cast<DWORD>( sizeof( block.samples ) );
				result = waveOutPrepareHeader( device, &block.header, sizeof( WAVEHDR ) );
				if ( result != MMSYSERR_NOERROR )
				{
					audioError( "waveOutPrepareHeader", result );
					return false;
				}
				++prepared;
			}
			ready = true;
			try
			{
				feeder = std::thread( &State::feed, this );
			}
			catch ( const std::system_error& error )
			{
				ready = false;
				audioError( "audio feeder thread", static_cast<unsigned long>( error.code().value() ) );
				return false;
			}
			return true;
		}

		~State()
		{
			closing = true;
			if ( feeder.joinable() )
			{
				SetEvent( wake );
				feeder.join();
			}
			if ( device )
			{
				MMRESULT r = waveOutReset( device );
				if ( r != MMSYSERR_NOERROR )
					audioError( "waveOutReset", r );
				for ( size_t i = 0; i < prepared; ++i )
				{
					r = waveOutUnprepareHeader( device, &blocks[ i ].header, sizeof( WAVEHDR ) );
					if ( r != MMSYSERR_NOERROR )
						audioError( "waveOutUnprepareHeader", r );
				}
				r = waveOutClose( device );
				if ( r != MMSYSERR_NOERROR )
					audioError( "waveOutClose", r );
			}
			if ( wake )
				CloseHandle( wake );
		}

		void feed()
		{
			size_t next = 0;
			for ( ;; )
			{
				if ( WaitForSingleObject( wake, INFINITE ) != WAIT_OBJECT_0 )
				{
					ready = false;
					audioError( "audio wait", GetLastError() );
					return;
				}
				if ( closing )
					return;
				for ( size_t i = 0; i < blocks.size(); ++i )
				{
					Block& block = blocks[ next ];
					if ( block.header.dwFlags & WHDR_INQUEUE )
						break; // the driver still owns it
					{
						const std::lock_guard guard( lock );
						if ( !mixer.render( block.samples.data() ) )
							break;
					}
					const MMRESULT r = waveOutWrite( device, &block.header, sizeof( WAVEHDR ) );
					if ( r != MMSYSERR_NOERROR )
					{
						ready = false;
						audioError( "waveOutWrite", r );
						return;
					}
					next = ( next + 1 ) % blocks.size();
				}
			}
		}
	};

	Audio::Audio() : state( std::make_unique<State>( Bank{} ) )
	{
		if ( !state->open() )
			state.reset(); // release any partially prepared driver buffers now
	}

	Audio::Audio( const std::filesystem::path& data )
	    : state( std::make_unique<State>( loadBank( data / "sounds.bank" ) ) )
	{
		if ( !state->open() )
			state.reset();
	}

	Audio::~Audio() = default;

	bool Audio::available() const noexcept
	{
		return state && state->ready.load();
	}

	void Audio::play( const std::string& key )
	{
		if ( !available() )
			return;
		const Cue cue = identify( key );
		if ( cue == Cue::music )
			return;
		{
			const std::lock_guard guard( state->lock );
			if ( cue == Cue::unknown )
			{
				if ( !state->unknownReported )
				{
					state->unknownReported = true;
					OutputDebugStringA( "Sky Race audio: unsupported event (not a file path)\n" );
				}
				return;
			}
			state->mixer.play( cue );
		}
		SetEvent( state->wake );
	}

	void Audio::stop( const std::string& key )
	{
		if ( !available() )
			return;
		const Cue cue = identify( key );
		if ( cue == Cue::music || cue == Cue::unknown )
			return;
		const std::lock_guard guard( state->lock );
		state->mixer.stop( cue );
	}

	void Audio::update( const Frame& frame )
	{
		if ( !available() )
			return;
		bool kick;
		{
			const std::lock_guard guard( state->lock );
			kick = state->mixer.update( frame );
		}
		if ( kick )
			SetEvent( state->wake );
	}

	void Audio::setVolume( float volume )
	{
		if ( !available() || !std::isfinite( volume ) )
			return;
		{
			const std::lock_guard guard( state->lock );
			Mixer& m = state->mixer;
			volume = std::clamp( volume, 0.0f, 1.0f );
			if ( m.volume == volume )
				return;
			m.volume = volume;
			if ( !volume )
				m.releaseVoices( Cue::unknown, true );
		}
		SetEvent( state->wake );
	}
}

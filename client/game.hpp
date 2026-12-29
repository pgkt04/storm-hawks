#pragma once
#include "runtime.hpp"
#include "scene.hpp"
#include <memory>

namespace sky
{
	class Audio;
	using Rows = std::vector<std::vector<std::string>>;

	// The only simulation thread is the window thread. Python owns entity state,
	// while C++ owns the renderer, surface queries and all local file access.
	class Game
	{
	public:
		Game( const Path& data, Renderer& renderer, Audio& sound );
		~Game();
		Game( const Game& ) = delete;
		Game& operator=( const Game& ) = delete;
		void action( const char* key );
		void click();
		Rows query( const std::string& request );
		std::string command( const std::string& request );
		void replaceScene( Scene scene, std::string key, bool shipped = false );
		const Path& data() const;
		Frame update( float dt, float turn, float forward, float pitch, bool jump, float strafe = 0, float look = 0,
		              float tilt = 0 );
		const Collision& collision() const;

	private:
		struct Impl;
		std::unique_ptr<Impl> impl;
	};
}

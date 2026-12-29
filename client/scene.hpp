#pragma once
#include "runtime.hpp"
#include <memory>

namespace sky
{
	Scene loadScene( const Path& path );

	// Collision holds a reference to the scene it indexes. Keep geometry alive
	// across draws and replace scene and index together on a map change.
	struct Level
	{
		std::string name;
		Scene scene;
		Collision collision;
		Level( const Path& data, const std::string& name );
		Level( Scene source, std::string key );
	};
}

#pragma once
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <appmodel.h>
#include <sddl.h>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

namespace sky
{
	namespace fs = std::filesystem;

	inline void check( bool ok, const char* operation )
	{
		if ( !ok )
			throw std::runtime_error( std::string( operation ) + " (Win32 " + std::to_string( GetLastError() ) + ")" );
	}

	struct Handle
	{
		HANDLE h = nullptr;
		Handle() = default;

		explicit Handle( HANDLE h_ ) : h( h_ ) {}

		Handle( const Handle& ) = delete;
		Handle& operator=( const Handle& ) = delete;

		~Handle()
		{
			if ( h && h != INVALID_HANDLE_VALUE )
				CloseHandle( h );
		}
	};

	inline fs::path binaryDir()
	{
		wchar_t file[ 32768 ];
		DWORD len = GetModuleFileNameW( nullptr, file, _countof( file ) );
		check( len && len < _countof( file ), "locate application" );
		return fs::path( file ).parent_path();
	}

	inline std::vector<BYTE> tokenInfo( HANDLE token, TOKEN_INFORMATION_CLASS field )
	{
		DWORD size = 0;
		GetTokenInformation( token, field, nullptr, 0, &size );
		check( size > 0 && size < 65536, "measure token" );
		std::vector<BYTE> bytes( size );
		check( GetTokenInformation( token, field, bytes.data(), size, &size ) != FALSE, "read token" );
		return bytes;
	}

	inline void confined( HANDLE process, PSID expected = nullptr )
	{
		Handle token;
		check( OpenProcessToken( process, TOKEN_QUERY, &token.h ) != FALSE, "query game token" );
		auto app = tokenInfo( token.h, TokenIsAppContainer );
		auto caps = tokenInfo( token.h, TokenCapabilities );
		auto id = tokenInfo( token.h, TokenAppContainerSid );
		auto sid = reinterpret_cast<TOKEN_APPCONTAINER_INFORMATION*>( id.data() )->TokenAppContainer;
		if ( !*reinterpret_cast<DWORD*>( app.data() ) || !sid || ( expected && !EqualSid( expected, sid ) ) ||
		     reinterpret_cast<TOKEN_GROUPS*>( caps.data() )->GroupCount != 0 )
			throw std::runtime_error( "Refusing startup outside the zero-capability AppContainer" );
		PROCESS_MITIGATION_CHILD_PROCESS_POLICY children{};
		check( GetProcessMitigationPolicy( process, ProcessChildProcessPolicy, &children, sizeof( children ) ) != FALSE,
		       "query child process restriction" );
		if ( !children.NoChildProcessCreation || children.AllowSecureProcessCreation )
			throw std::runtime_error( "Child process creation must be disabled" );
		BOOL inJob = FALSE;
		check( IsProcessInJob( process, nullptr, &inJob ) && inJob, "require process job" );
	}

	inline void plainFile( const fs::path& file )
	{
		const DWORD attrib = GetFileAttributesW( file.c_str() );
		check( attrib != INVALID_FILE_ATTRIBUTES && !( attrib & FILE_ATTRIBUTE_REPARSE_POINT ),
		       "reject link or missing file" );
	}
}

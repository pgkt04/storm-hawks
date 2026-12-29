#pragma once
#include "isolation.hpp"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>
#include <string_view>

// CPython 2.5.2 is linked into the executable. Its headers predate C++17 and
// rename snprintf, so contain both effects here.
#ifndef Py_NO_ENABLE_SHARED
#error "Link the PythonCore target; the host never imports CPython from a DLL"
#endif
#pragma warning( push )
#pragma warning( disable : 5033 )
#include <Python.h>
#pragma warning( pop )
#undef snprintf
#undef vsnprintf

namespace sky
{
	static_assert( sizeof( void* ) == 4 && sizeof( Py_ssize_t ) == 4 && sizeof( Py_UNICODE ) == 2 );
	static_assert( PY_VERSION_HEX == 0x020502F0 && PYTHON_API_VERSION == 1013 );
	using Object = PyObject;
	using Method = PyMethodDef;
	inline constexpr int positional = METH_VARARGS;

	// The interpreter must live inside this image: no Python or C runtime DLL
	// among its imports, and no Python API offered to anything else.
	inline void selfContained()
	{
		const auto base = reinterpret_cast<const BYTE*>( GetModuleHandleW( nullptr ) );
		const auto dos = reinterpret_cast<const IMAGE_DOS_HEADER*>( base );
		const auto pe = reinterpret_cast<const IMAGE_NT_HEADERS*>( base + dos->e_lfanew );
		const auto& tables = pe->OptionalHeader.DataDirectory;
		if ( tables[ IMAGE_DIRECTORY_ENTRY_EXPORT ].Size != 0 )
			throw std::runtime_error( "Unexpected exported symbols" );
		auto dll = reinterpret_cast<const IMAGE_IMPORT_DESCRIPTOR*>(
		    base + tables[ IMAGE_DIRECTORY_ENTRY_IMPORT ].VirtualAddress );
		for ( ; dll->Name; ++dll )
		{
			const auto name = reinterpret_cast<const char*>( base + dll->Name );
			for ( std::string_view prefix : { "python", "msvcr", "msvcp", "vcruntime", "ucrtbase", "api-ms-win-crt-" } )
				if ( _strnicmp( name, prefix.data(), prefix.size() ) == 0 )
					throw std::runtime_error( std::string( "Unexpected runtime dependency: " ) + name );
		}
	}

	struct Python
	{
		using Obj = Object*;

		// CPython 2.5 omits const on some parameters that it only reads.
		template <typename... Args> static Obj call( Obj function, const char* format, Args... args )
		{
			return PyObject_CallFunction( function, const_cast<char*>( format ), args... );
		}

		static Obj compile( const char* source, const char* name )
		{
			return Py_CompileString( source, name, Py_file_input );
		}

		static Obj execute( const char* name, Obj code )
		{
			return PyImport_ExecCodeModule( const_cast<char*>( name ), code );
		}

		static int run( const char* source )
		{
			return PyRun_SimpleString( source );
		}

		static constexpr auto parse = &PyArg_ParseTuple;
		static constexpr auto build = &Py_BuildValue;
		static constexpr auto module = &Py_InitModule4;
		static constexpr auto version = &Py_GetVersion;
		static constexpr auto get = &PyImport_AddModule;
		static constexpr auto attr = &PyObject_GetAttrString;
		static constexpr auto item = &PyDict_GetItemString;
		static constexpr auto asString = &PyObject_Str;
		static constexpr auto at = &PyTuple_GetItem;
		static constexpr auto index = &PyList_GetItem;
		static constexpr auto length = &PyList_Size;
		static constexpr auto number = &PyFloat_AsDouble;
		static constexpr auto integer = &PyInt_AsLong;
		static constexpr auto text = &PyString_AsString;
		static constexpr auto dec = &Py_DecRef;
		static constexpr auto printError = &PyErr_Print;
		static constexpr auto setError = &PyErr_SetString;
		static constexpr auto error = &PyErr_Occurred;
		static constexpr Obj* runtimeError = &PyExc_RuntimeError;

		Python()
		{
			selfContained();
			if ( !std::string_view( version() ).starts_with( "2.5.2 " ) )
				throw std::runtime_error( "Unexpected CPython version" );
			if ( Py_IsInitialized() )
				throw std::runtime_error( "CPython is already running" );
			Py_IgnoreEnvironmentFlag = 1;
			Py_NoSiteFlag = 1;
			Py_InitializeEx( 0 );
			if (
			    run(
			        "import sys\nsys.path[:] = []\nsys.path_hooks[:] = []\nsys.path_importer_cache.clear()\n"
			        "assert sys.version_info[:3] == (2,5,2) and sys.maxint == 2147483647 and sys.maxunicode == 65535\n"
			        "assert not set(sys.builtin_module_names) - set(('__builtin__', '__main__', '_random', 'exceptions', 'math', 'sys'))\n"
			        "assert not [m for m in sys.modules.values() if getattr(m, '__file__', None)]\n" ) )
				throw std::runtime_error( "Unexpected Python environment" );
		}

		~Python()
		{
			Py_Finalize();
		}

		Python( const Python& ) = delete;
		Python& operator=( const Python& ) = delete;
	};

	inline void isolatedSession()
	{
		// Check the actual, running token again before loading any script engine.
		confined( GetCurrentProcess() );
		check( SetDefaultDllDirectories( LOAD_LIBRARY_SEARCH_SYSTEM32 ) != FALSE, "restrict library directories" );
		const auto app = binaryDir();
		auto profile = fs::current_path();
		if ( profile.parent_path() != app.parent_path() ||
		     ( profile.filename() != "profile" && profile.filename() != "test-profile" &&
		       profile.filename() != "feature-profile" ) )
			throw std::runtime_error( "Wrong profile directory" );
		// The launcher checks the parent; it deliberately grants this token no access to it.
		for ( const auto& p : { app, profile } )
			plainFile( p );
		// The game executable contains the script runtime and must be read-only to the game.
		// Only a denied ACL counts: a sharing violation would say nothing about access.
		Handle denied( CreateFileW( ( app / L"SkyClient.exe" ).c_str(), FILE_WRITE_DATA, FILE_SHARE_READ, nullptr,
		                            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr ) );
		check( denied.h == INVALID_HANDLE_VALUE && GetLastError() == ERROR_ACCESS_DENIED, "runtime is writable" );
		Handle save( CreateFileW( L"write.probe", GENERIC_WRITE | DELETE, 0, nullptr, CREATE_ALWAYS,
		                          FILE_ATTRIBUTE_TEMPORARY | FILE_FLAG_DELETE_ON_CLOSE, nullptr ) );
		check( save.h != INVALID_HANDLE_VALUE, "private storage unavailable" );
	}
}

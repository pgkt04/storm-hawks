/* SkyRace embedding configuration for the vendored CPython 2.5.2 core.

   Written for this project; replaces PC/config.c, Python/frozen.c and
   PC/getpathp.c of the upstream Windows build. The interpreter gets a fixed
   builtin table, no frozen modules and no module search path: nothing here
   reads the registry, the environment or the filesystem. */

#include "Python.h"

extern void initmath(void);
extern void init_random(void);

struct _inittab _PyImport_Inittab[] = {
	{"math", initmath},
	{"_random", init_random},

	/* Created by Py_InitializeEx; listed for sys.builtin_module_names. */
	{"__main__", NULL},
	{"__builtin__", NULL},
	{"sys", NULL},
	{"exceptions", NULL},

	{0, 0}
};

static struct _frozen no_frozen_modules[] = {
	{0, 0, 0}
};

struct _frozen *PyImport_FrozenModules = no_frozen_modules;

/* '?' cannot name a Windows directory, and import.c no longer searches
   sys.path at all. */
static char module_path[] = "?";
static char no_path[] = "";

char *
Py_GetPath(void)
{
	return module_path;
}

char *
Py_GetPrefix(void)
{
	return no_path;
}

char *
Py_GetExecPrefix(void)
{
	return no_path;
}

char *
Py_GetProgramFullPath(void)
{
	return no_path;
}

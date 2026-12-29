"""Isolated 2.5 import surface for the compiled-in, named client scripts only."""
import sys
import skyhost
import __builtin__


def space(name, package=False, **attributes):
    obj = type(sys)(name)
    obj.__dict__.update(attributes)
    if package:
        obj.__path__ = []
    sys.modules[name] = obj
    if '.' in name:
        parent, member = name.rsplit('.', 1)
        setattr(sys.modules[parent], member, obj)
    return obj


def print_exception():
    kind, reason, tb = sys.exc_info()
    skyhost.log('Traceback (most recent call last):\n')
    while tb:
        fn = tb.tb_frame.f_code
        skyhost.log('  %s:%d in %s\n' % (fn.co_filename, tb.tb_lineno, fn.co_name))
        tb = tb.tb_next
    skyhost.log('%s: %s\n' % (kind.__name__, reason))


class Modules(object):
    def find_module(self, name, path=None):
        if skyhost.contains(name):
            return self
        return None

    def load_module(self, name):
        return skyhost.load(name)


# No directory is ever an import source. Builtins required by the bridge
# are already loaded. Only named modules embedded at build time are visible.
sys.meta_path[:] = [Modules()]
_trusted_import = __builtin__.__import__


def load(name, globals=None, locals=None, fromlist=None, level=-1):
    if name not in sys.modules and not skyhost.contains(name):
        raise ImportError('No offline module: '+str(name))
    return _trusted_import(name, globals, locals, fromlist, level)


# Load only builtin math and the PRNG used to generate seeded vendor stock.
_trusted_import('math')
_trusted_import('_random')
profile = _trusted_import('profile')
__builtin__.open = __builtin__.file = profile.open
__builtin__.eval = profile.literal
del __builtin__.execfile
__builtin__.__import__ = load
sys.stdout = sys.stderr = profile.open('python.log', 'w')
space('traceback', print_exc=print_exception)
space('BigWorld')
space('Math')
space('Pixie')
space('GUI')
space('ResMgr')
Bitcasters = load('Bitcasters')
Bitcasters.__path__ = []
space('Bitcasters.mode', True)
space('Bitcasters.layers', True)
load('compat').boot()

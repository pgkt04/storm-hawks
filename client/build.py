"""Build, test and start the private Win32 compatibility client offline."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from package import leftovers, verify, verify_sources  # noqa: E402
from prepare import APP, BUILD, REPO, require, resources, scripts  # noqa: E402


def build(cmake, refresh):
    cmake = Path(cmake).resolve(strict=True)
    directory = BUILD
    require(APP.resolve() == APP.absolute(), 'redirected client directory')
    for path in (APP/'SkyClient.exe', APP/'SkyGuard.exe', APP.parent/'SkyRace.exe'):
        if path.is_symlink():
            raise ValueError('refusing linked executable')
    verify_sources(HERE/'third_party/cpython')
    scripts()
    data = APP/'data'
    assets = HERE/'assets'

    def stale(outputs, inputs):
        return (not all((data/f).is_file() for f in outputs) or
                min((data/f).stat().st_mtime_ns for f in outputs) < max((assets/f).stat().st_mtime_ns for f in inputs))

    maps = [space+'.'+suffix for space in ('saharr_test_2', 'cave_track')
            for suffix in ('catalog', 'scene', 'light', 'scenery')]
    # Placed human and Wallop scenery uses baked tints even though the pilot
    # uses live dyes. Its DDS cache belongs to the scene, not actors.anim.
    if refresh or not (data/'textures/generated/actors').is_dir() or stale(
            maps, ('world.py', 'mesh.py', 'actors.py', 'terrain.py', 'sections.py', 'scenery.py', 'lighting.py')):
        resources('all')
    elif stale(('actors.txt', 'actors.anim'), ('actors.py', 'mesh.py', 'animation.py', 'sections.py')):
        resources('actors')
    if stale(('artwork.bin',), ('artwork.py',)):
        resources('artwork')
    if stale(('sounds.bank',), ('sounds.py',)):
        resources('sounds')
    subprocess.run([cmake, '-S', HERE, '-B', directory, '-G', 'Visual Studio 17 2022', '-A', 'Win32'], check=True)
    subprocess.run([cmake, '--build', directory, '--config', 'Release', '--parallel', '6'], check=True)
    imports = verify(APP.parent)
    for name in leftovers(APP.parent):
        print('Not part of this build, remove by hand:', APP.parent/name)
    subprocess.run([cmake.with_name('ctest.exe'), '--test-dir', directory, '-C', 'Release',
                    '--output-on-failure', '--no-tests=error'], check=True)
    return imports


def default_cmake():
    installed = shutil.which('cmake')
    if installed or sys.platform != 'win32':
        return installed
    # Visual Studio's CMake component is usually absent from the shell PATH.
    vs = Path(os.environ['ProgramFiles'])/'Microsoft Visual Studio/2022'
    return next(vs.glob('*/Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin/cmake.exe'), None)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--cmake', default=default_cmake())
    parser.add_argument('--refresh', action='store_true', help='regenerate both maps, models and textures')
    parser.add_argument('--play', action='store_true', help='open the isolated game after the runtime probe passes')
    args = parser.parse_args()
    if sys.platform != 'win32' or not args.cmake:
        parser.error('requires Windows with Visual Studio 2022 x86 tools and --cmake PATH')
    build(args.cmake, args.refresh)
    launcher = APP.parent/'SkyRace.exe'
    subprocess.run([launcher, '--probe'], check=True, timeout=30)
    print('Ready:', launcher.relative_to(REPO))
    if args.play:
        subprocess.run([launcher], check=True)

"""Build, test and start the private Win32 compatibility client offline."""
import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from prepare import APP, BASE, REPO, resources, runtime, scripts  # noqa: E402


def build(cmake, refresh):
    cmake = Path(cmake).resolve(strict=True)
    directory = BASE/'build'
    for path in (APP/'SkyClient.exe', APP/'SkyGuard.exe', APP.parent/'SkyRace.exe'):
        if path.is_symlink():
            raise ValueError('refusing linked executable')
    runtime()
    scripts()
    if refresh or not (APP/'data/actors.txt').exists():
        resources('all')
    subprocess.run([cmake, '-S', HERE, '-B', directory, '-G', 'Visual Studio 17 2022', '-A', 'Win32'], check=True)
    subprocess.run([cmake, '--build', directory, '--config', 'Release', '--parallel', '6'], check=True)
    subprocess.run([cmake.with_name('ctest.exe'), '--test-dir', directory, '-C', 'Release',
                    '--output-on-failure', '--no-tests=error'], check=True)
    subprocess.run([APP.parent/'SkyRace.exe', '--probe'], check=True, timeout=30)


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
    print('Ready:', launcher.relative_to(REPO))
    if args.play:
        subprocess.run([launcher], check=True)

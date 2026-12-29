#!/usr/bin/env python3
"""Builds the gamecore as a 64-bit library for Linux, libvpcore64.so, with Clang. It is for programs which bring their own engine
(GamecoreInterface); the game itself is a Windows program and cannot load it. Every .cpp of the gamecore is built, so there is no
list to keep up to date."""
import argparse
import os
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

PROJECT_DIR = Path(__file__).resolve().parent
SOURCE_DIR = 'CvGameCoreDLL_Expansion2'
PCH_H = 'CvGameCoreDLLPCH.h'
PCH_CPP = f'{SOURCE_DIR}/_precompile.cpp'
PLATFORM_DIR = 'LinuxPlatform'  # what the gamecore uses of Windows
INCLUDE_DIRS = [SOURCE_DIR, 'GamecoreInterface', PLATFORM_DIR]
OUTPUT = 'libvpcore64.so'

# The same as in build_vp_clang.py, without those which are for Windows
SHARED_PREDEFS = ['_USRDLL', 'FINAL_RELEASE', 'BUILD_VP_GAMECORE']
PREDEFS = {
    'release': SHARED_PREDEFS + ['STRONG_ASSUMPTIONS', 'NDEBUG', 'VPRELEASE_ERRORMSG'],
    'debug': SHARED_PREDEFS + ['VPDEBUG'],
}
OPTIMIZATION = {'release': ['-O2', '-g1'], 'debug': ['-O0', '-g']}
ARGS = [
    '-std=c++14',
    '-fPIC', '-fvisibility=hidden',
    # The results of a game must be those of the Windows build
    '-ffp-contract=off', '-fno-strict-aliasing',
]
SUPPRESS = [
    'c++11-narrowing', 'enum-constexpr-conversion', 'invalid-offsetof', 'comment', 'unknown-warning-option',
    'tautological-constant-out-of-range-compare',
]


def run(command: list[str], log) -> bool:
    result = subprocess.run(command, cwd=PROJECT_DIR, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    log.write(f'==== {" ".join(command)}\n{result.stdout}')
    if result.returncode != 0:
        print(result.stdout)
    return result.returncode == 0


def main():
    parser = argparse.ArgumentParser(description='Build the gamecore as a 64-bit library for Linux.')
    parser.add_argument('config', nargs='?', default='release', choices=['release', 'debug'])
    parser.add_argument('-j', '--jobs', type=int, default=max(1, (os.cpu_count() or 2) // 2),
                        help='compiles at the same time (default: half the logical processors; each takes up to 1.5 GB)')
    args = parser.parse_args()
    cxx = os.environ.get('CXX', 'clang++')

    build_dir = PROJECT_DIR.joinpath('clang-build', args.config.capitalize() + '-linux64')
    out_dir = PROJECT_DIR.joinpath('clang-output', args.config.capitalize() + '-linux64')
    build_dir.mkdir(parents=True, exist_ok=True)
    out_dir.mkdir(parents=True, exist_ok=True)
    compile_args = [cxx] + ARGS + OPTIMIZATION[args.config]
    compile_args += [f'-D{name}' for name in PREDEFS[args.config]] + [f'-I{path}' for path in INCLUDE_DIRS] + [f'-Wno-{name}' for name in SUPPRESS]
    pch = build_dir.joinpath('gamecore.pch')

    def obj(source: str) -> str:
        path = build_dir.joinpath(source).with_suffix('.o')
        path.parent.mkdir(parents=True, exist_ok=True)
        return str(path)

    sources = [path.relative_to(PROJECT_DIR).as_posix() for path in sorted(PROJECT_DIR.joinpath(SOURCE_DIR).rglob('*.cpp'))]
    sources.remove(PCH_CPP)
    platform = f'{PLATFORM_DIR}/LinuxPlatform.cpp'
    start = time.time()
    with open(build_dir.joinpath('build.log'), 'w') as log:
        if not run(['bash', 'update_commit_id.sh'], log):
            sys.exit(1)
        print('building the precompiled header...')
        if not run(compile_args + ['-x', 'c++-header', f'{SOURCE_DIR}/{PCH_H}', '-o', str(pch)], log):
            sys.exit(1)
        commands = [compile_args + ['-c', platform, '-o', obj(platform)]]
        commands += [compile_args + ['-include-pch', str(pch), '-c', source, '-o', obj(source)] for source in sources]
        print(f'building {len(commands)} files, {args.jobs} at a time...')
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            results = list(pool.map(lambda command: run(command, log), commands))
        if not all(results):
            sys.exit(f'{results.count(False)} files failed, see {build_dir.joinpath("build.log")}')
        print('linking...')
        output = out_dir.joinpath(OUTPUT)
        if not run([cxx, '-shared', '-Wl,-z,defs', '-o', str(output)] + [obj(source) for source in [platform] + sources] + ['-lpthread'], log):
            sys.exit(1)
    print(f'{output} after {time.time() - start:.0f} seconds')


if __name__ == '__main__':
    main()

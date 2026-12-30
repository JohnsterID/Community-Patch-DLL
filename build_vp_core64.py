#!/usr/bin/env python3
"""Builds the gamecore alone as a 64-bit library with Clang: vpcore64.dll on Windows, libvpcore64.so on Linux. It is for programs which
bring their own engine (GameCoreInterface); the game itself is a 32-bit program and cannot load it. Every .cpp of the gamecore is
built, so there is no list to keep up to date. On Windows it needs LLVM in the PATH and the C++ tools of Visual Studio 2022."""
import argparse
import os
import shutil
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
INCLUDE_DIRS = [SOURCE_DIR, 'GameCoreInterface']
IS_WINDOWS = os.name == 'nt'

# The same as in build_vp_clang.py
SHARED_PREDEFS = ['_USRDLL', 'FINAL_RELEASE', 'BUILD_VP_GAMECORE']
if IS_WINDOWS:
    SHARED_PREDEFS += ['WIN32', '_WINDOWS', '_WINDLL', 'EXTERNAL_PAUSING', '_CRT_SECURE_NO_WARNINGS', '_WIN32_WINNT=0x0601', 'WINVER=0x0601']
PREDEFS = {
    'release': SHARED_PREDEFS + ['STRONG_ASSUMPTIONS', 'NDEBUG', 'VPRELEASE_ERRORMSG'],
    'debug': SHARED_PREDEFS + ['VPDEBUG'],
}
# The results of a game must be the same everywhere: no contracted multiplications, no other shortcuts of the compiler
if IS_WINDOWS:
    OPTIMIZATION = {'release': ['/Ox', '/Ob2', '/Zo', '-flto'], 'debug': ['/Od']}
    ARGS = ['-m64', '/std:c++14', '/nologo', '/EHsc', '/MD', '/GS', '/Gy', '/Zc:wchar_t', '/clang:-ffp-contract=off', '/Z7']
else:
    OPTIMIZATION = {'release': ['-O2', '-g1'], 'debug': ['-O0', '-g']}
    ARGS = ['-std=c++14', '-fPIC', '-fvisibility=hidden', '-ffp-contract=off', '-fno-strict-aliasing']
    INCLUDE_DIRS.append(PLATFORM_DIR)
WINDOWS_LIBS = ['winmm.lib', 'user32.lib', 'advapi32.lib', 'shell32.lib', 'ole32.lib', 'oldnames.lib']
SUPPRESS = [
    'c++11-narrowing', 'enum-constexpr-conversion', 'invalid-offsetof', 'comment', 'unknown-warning-option',
    'tautological-constant-out-of-range-compare', 'implicit-exception-spec-mismatch',
]
if IS_WINDOWS:
    SUPPRESS.append('deprecated-declarations')  # the library of Visual Studio 2022 says it of std::tr1


def find_llvm() -> Path:
    """The folder of a 64-bit LLVM: the one in the PATH, or where its installer puts it. A 32-bit linker runs out of memory here."""
    in_path = shutil.which('lld-link')
    for folder in ([Path(in_path).parent] if in_path else []) + [Path(os.environ.get('ProgramW6432', os.environ['ProgramFiles']), 'LLVM', 'bin')]:
        linker = folder.joinpath('lld-link.exe')
        if linker.is_file():
            header = linker.read_bytes()[:4096]
            start = int.from_bytes(header[0x3c:0x40], 'little')
            if header[start + 4:start + 6] == b'\x64\x86':  # IMAGE_FILE_MACHINE_AMD64
                return folder
    sys.exit('A 64-bit LLVM is needed: put its folder bin into the PATH.')


def set_visual_studio_paths():
    """Takes the headers and libraries of Visual Studio for 64 bit, unless this is a command prompt of it already."""
    if os.environ.get('VSCMD_ARG_TGT_ARCH') == 'x64':
        return
    vswhere = Path(os.environ['ProgramFiles(x86)'], 'Microsoft Visual Studio', 'Installer', 'vswhere.exe')
    query = [str(vswhere), '-latest', '-products', '*', '-requires', 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64', '-property', 'installationPath']
    folder = subprocess.run(query, capture_output=True, text=True).stdout.strip() if vswhere.is_file() else ''
    if not folder:
        sys.exit('The C++ tools of Visual Studio 2022 are not installed.')
    vcvars = Path(folder, 'VC', 'Auxiliary', 'Build', 'vcvars64.bat')
    lines = subprocess.run(f'"{vcvars}">NUL && set', shell=True, capture_output=True, text=True).stdout.splitlines()
    os.environ.update(line.split('=', 1) for line in lines if '=' in line)


def run(command: list[str], log) -> bool:
    result = subprocess.run(command, cwd=PROJECT_DIR, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, encoding='utf-8', errors='replace')
    log.write(f'==== {" ".join(command)}\n{result.stdout}')
    if result.returncode != 0:
        print(result.stdout)
    return result.returncode == 0


def main():
    parser = argparse.ArgumentParser(description='Build the gamecore as a 64-bit library for the system this runs on.')
    parser.add_argument('config', nargs='?', default='release', choices=['release', 'debug'])
    parser.add_argument('-j', '--jobs', type=int, default=max(1, (os.cpu_count() or 2) // 2),
                        help='compiles at the same time (default: half the logical processors; each takes up to 1.5 GB)')
    args = parser.parse_args()
    if IS_WINDOWS:
        llvm = find_llvm()
        set_visual_studio_paths()
        os.environ['PATH'] = str(llvm) + os.pathsep + os.environ['PATH']  # before the one which Visual Studio may bring
    cxx = os.environ.get('CXX', 'clang-cl' if IS_WINDOWS else 'clang++')
    system = 'win64' if IS_WINDOWS else 'linux64'

    build_dir = PROJECT_DIR.joinpath('clang-build', f'{args.config.capitalize()}-{system}')
    out_dir = PROJECT_DIR.joinpath('clang-output', f'{args.config.capitalize()}-{system}')
    build_dir.mkdir(parents=True, exist_ok=True)
    out_dir.mkdir(parents=True, exist_ok=True)
    compile_args = [cxx] + ARGS + OPTIMIZATION[args.config]
    compile_args += [f'-D{name}' for name in PREDEFS[args.config]] + [f'-I{path}' for path in INCLUDE_DIRS] + [f'-Wno-{name}' for name in SUPPRESS]
    pch = str(build_dir.joinpath('gamecore.pch'))

    def obj(source: str) -> str:
        path = build_dir.joinpath(source).with_suffix('.obj' if IS_WINDOWS else '.o')
        path.parent.mkdir(parents=True, exist_ok=True)
        return str(path)

    sources = [path.relative_to(PROJECT_DIR).as_posix() for path in sorted(PROJECT_DIR.joinpath(SOURCE_DIR).rglob('*.cpp'))]
    sources.remove(PCH_CPP)
    if IS_WINDOWS:
        output = out_dir.joinpath('vpcore64.dll')
        version = ['cmd', '/c', 'update_commit_id.bat']
        header = compile_args + ['/c', PCH_CPP, f'/Yc{PCH_H}', f'/Fp{pch}', f'/Fo{obj(PCH_CPP)}']
        commands = [compile_args + ['/c', source, f'/Yu{PCH_H}', f'/Fp{pch}', f'/Fo{obj(source)}'] for source in sources]
        link = ['lld-link', '/NOLOGO', '/DLL', '/DEBUG', '/MACHINE:X64', '/DYNAMICBASE', '/NXCOMPAT', f'/OUT:{output}'] + WINDOWS_LIBS
        link += ['/OPT:REF', '/OPT:ICF'] if args.config == 'release' else []
        objects = [obj(source) for source in [PCH_CPP] + sources]
    else:
        output = out_dir.joinpath('libvpcore64.so')
        version = ['bash', 'update_commit_id.sh']
        header = compile_args + ['-x', 'c++-header', f'{SOURCE_DIR}/{PCH_H}', '-o', pch]
        platform = f'{PLATFORM_DIR}/LinuxPlatform.cpp'
        commands = [compile_args + ['-c', platform, '-o', obj(platform)]]
        commands += [compile_args + ['-include-pch', pch, '-c', source, '-o', obj(source)] for source in sources]
        link = [cxx, '-shared', '-Wl,-z,defs', '-o', str(output), '-lpthread']
        objects = [obj(source) for source in [platform] + sources]

    start = time.time()
    with open(build_dir.joinpath('build.log'), 'w', encoding='utf-8') as log:
        if not run(version, log):
            sys.exit(1)
        print('building the precompiled header...')
        if not run(header, log):
            sys.exit(1)
        print(f'building {len(commands)} files, {args.jobs} at a time...')
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            results = list(pool.map(lambda command: run(command, log), commands))
        if not all(results):
            sys.exit(f'{results.count(False)} files failed, see {build_dir.joinpath("build.log")}')
        print('linking...')
        response_file = build_dir.joinpath('objects.rsp')  # a command line of Windows has no room for all of them
        response_file.write_text('\n'.join(f'"{Path(path).as_posix()}"' for path in objects), encoding='utf-8')
        if not run(link + [f'@{response_file}'], log):
            sys.exit(1)
    print(f'{output} after {time.time() - start:.0f} seconds')


if __name__ == '__main__':
    main()

import os
import subprocess
import sys
from enum import Enum
import typing
import time
import tempfile
from pathlib import Path
import argparse
import shutil

class Config(Enum):
    Release = 0
    Debug = 1

PROJECT_DIR = Path().resolve()
VC9_DIR = r'C:\Program Files (x86)\Microsoft Visual Studio 9.0\VC'
SDK_ROOT = r'C:\Program Files (x86)\Microsoft SDKs\Windows'

def find_sdk_version() -> str:
    """SDK 7.0 (what vc9-toolset installs, and CI), else 7.0A (installed with Visual Studio 2010)."""
    if not os.path.isfile(os.path.join(VC9_DIR, 'include', 'yvals.h')):
        sys.exit(f'VC9 (Visual C++ 2008 SP1) not found in {VC9_DIR}. install-vc9.ps1 from '
                 'https://github.com/JohnsterID/vc9-toolset installs it with SDK 7.0, without Visual Studio 2008.')
    for version in ('7.0', '7.0A'):
        if os.path.isfile(os.path.join(SDK_ROOT, f'v{version}', 'Include', 'Windows.h')):
            return version
    sys.exit(f'Windows SDK 7.0 or 7.0A not found in {SDK_ROOT}. install-vc9.ps1 from '
             'https://github.com/JohnsterID/vc9-toolset installs SDK 7.0.')

SDK_VERSION = find_sdk_version()
INCLUDE_PATHS = [
    rf'C:\Program Files (x86)\Microsoft SDKs\Windows\v{SDK_VERSION}\Include',
    rf'C:\Program Files (x86)\Microsoft Visual Studio 9.0\VC\include'
]
LIB_PATHS = [
    rf'C:\Program Files (x86)\Microsoft SDKs\Windows\v{SDK_VERSION}\Lib'
]
BUILD_DIR = {
    Config.Release: 'clang-build\\Release',
    Config.Debug: 'clang-build\\Debug',
}
OUT_DIR = {
    Config.Release: 'clang-output\\Release',
    Config.Debug: 'clang-output\\Debug',
}
LEGACY_LIBS = [
    'CvWorldBuilderMap\\lib\\CvWorldBuilderMapWin32.obj',
    'CvGameCoreDLLUtil\\lib\\CvGameCoreDLLUtilWin32.lib',
    'CvLocalization\\lib\\CvLocalizationWin32.lib',
    'CvGameDatabase\\lib\\CvGameDatabaseWin32.lib',
    'FirePlace\\lib\\FireWorksWin32.obj',
    'FirePlace\\lib\\FLuaWin32.lib',
    'ThirdPartyLibs\\Lua51\\lib\\lua51_Win32.lib',
]
DEFAULT_LIBS = [
    'winmm.lib',
    'kernel32.lib',
    'user32.lib',
    'gdi32.lib',
    'winspool.lib',
    'comdlg32.lib',
    'advapi32.lib',
    'shell32.lib',
    'ole32.lib',
    'oleaut32.lib',
    'uuid.lib',
    'odbc32.lib',
    'odbccp32.lib',
    'psapi.lib',
    'msvcrt.lib',
]
LEGACY_INCLUDE_DIRS = [
    'CvWorldBuilderMap\\include',
    'CvGameCoreDLLUtil\\include',
    'CvLocalization\\include',
    'CvGameDatabase\\include',
    'FirePlace\\include',
    'FirePlace\\include\\FireWorks',
    'ThirdPartyLibs\\Lua51\\include'
]
SHARED_PREDEFS = [
    'WIN32',
    '_WINDOWS',
    '_USRDLL',
    'EXTERNAL_PAUSING',
    'CVGAMECOREDLL_EXPORTS',
    'FINAL_RELEASE',
    '_CRT_SECURE_NO_WARNINGS',
    '_WINDLL',
]
RELEASE_PREDEFS = SHARED_PREDEFS + ['STRONG_ASSUMPTIONS', 'NDEBUG', 'VPRELEASE_ERRORMSG']
DEBUG_PREDEFS = SHARED_PREDEFS + ['VPDEBUG']
PREDEFS = {
    Config.Release: RELEASE_PREDEFS,
    Config.Debug: DEBUG_PREDEFS,
}
CL_SUPPRESS = [
    'invalid-offsetof',
    'tautological-constant-out-of-range-compare',
    'comment',
    # 'enum-constexpr-conversion', # TODO: #9786
    'c++11-narrowing',
]
SOURCE_DIR = 'CvGameCoreDLL_Expansion2'
LEGACY_DIR = 'CvGameCoreDLL_Expansion2\\Legacy'
INTERFACE_DIR = 'GamecoreInterface'

def find_cpps(folder: str, pch_cpp: str) -> list[str]:
    """Every .cpp under the folder, except the one of the precompiled header, which is built separately: there is no list to keep up to date."""
    cpps = [cpp.relative_to(PROJECT_DIR) for cpp in sorted(PROJECT_DIR.joinpath(folder).rglob('*.cpp'))]
    return [str(cpp) for cpp in cpps if cpp != Path(pch_cpp)]

class Dll:
    """What one of the two DLLs is made of."""
    def __init__(self, name: str, cpps: list[str], pch_cpp: str, pch_h: str, predefs: list[str], include_dirs: list[str], libs: list[str], link_args: list[str]):
        self.name = name
        self.cpps = cpps
        self.pch_cpp = pch_cpp
        self.pch_h = pch_h
        self.pch = Path(pch_h).with_suffix('.pch').name
        self.predefs = predefs
        self.include_dirs = include_dirs
        self.libs = libs
        self.link_args = link_args

# What the exe loads. It loads the gamecore, and only it needs the legacy libraries.
BRIDGE_PCH_CPP = 'CvGameCoreDLL_Expansion2\\Legacy\\LegacyPCH.cpp'
BRIDGE = Dll(
    name='CvGameCore_Expansion2',
    cpps=find_cpps(LEGACY_DIR, BRIDGE_PCH_CPP),
    pch_cpp=BRIDGE_PCH_CPP,
    pch_h='LegacyPCH.h',
    predefs=['BUILD_VP_BRIDGE32', 'FXS_IS_DLL'],
    include_dirs=[LEGACY_DIR, 'CvGameCoreDLL_Expansion2\\Legacy\\CvDll', 'CvGameCoreDLL_Expansion2\\Legacy\\Exe', INTERFACE_DIR] + LEGACY_INCLUDE_DIRS,
    libs=LEGACY_LIBS,
    link_args=['/FORCE:MULTIPLE', f'/DEF:"{PROJECT_DIR.joinpath(SOURCE_DIR, "CvGameCoreDLL.def")}"'],
)
GAMECORE_PCH_CPP = 'CvGameCoreDLL_Expansion2\\_precompile.cpp'
GAMECORE = Dll(
    name='VpGamecore32',
    cpps=[cpp for cpp in find_cpps(SOURCE_DIR, GAMECORE_PCH_CPP) if Path(LEGACY_DIR) not in Path(cpp).parents],
    pch_cpp=GAMECORE_PCH_CPP,
    pch_h='CvGameCoreDLLPCH.h',
    predefs=['BUILD_VP_GAMECORE'],
    include_dirs=[SOURCE_DIR, INTERFACE_DIR],
    libs=[],
    link_args=[],
)

class TaskResult:
    commands: typing.Union[str, list[str]]
    returncode: int
    
    def __init__(self, commands: typing.Union[str, list[str]]):
        self.commands = commands
        self.returncode = None

class Task:
    proc: subprocess.Popen
    result: TaskResult
    def __init__(self, commands: typing.Union[str, list[str]], env: typing.Optional[dict[str, str]]=None, shell: bool=False, log:any =None):
        self.proc = subprocess.Popen(commands, stdout=log, stderr=log, env=env, shell=shell)
        self.result = TaskResult(commands)

    def poll(self) -> typing.Optional[TaskResult]:
        if (returncode := self.proc.poll()) != None:
            self.result.returncode = returncode
            return self.result
        else:
            return None

def default_jobs() -> int:
    # One compile per logical CPU. Starting every TU at once (~177 clang processes) can exhaust memory
    # and stall the machine.
    return max(1, os.cpu_count() or 4)

class TaskMan:
    """Runs at most max_jobs processes at a time; the rest wait their turn."""
    def __init__(self, max_jobs: int = 0):
        self.max_jobs = max(1, max_jobs or default_jobs())
        self.queued: list = []
        self.running: list[Task] = []
        self.results: list[TaskResult] = []

    def spawn(self, commands: typing.Union[str, list[str]], env: typing.Optional[dict[str, str]]=None, shell: bool=False, log:any =None):
        self.queued.append((commands, env, shell, log))
        self._fill()

    def _fill(self):
        while self.queued and len(self.running) < self.max_jobs:
            commands, env, shell, log = self.queued.pop(0)
            self.running.append(Task(commands, env=env, shell=shell, log=log))

    def wait(self) -> list[TaskResult]:
        while self.running or self.queued:
            still = []
            for task in self.running:
                result = task.poll()
                if result is not None:
                    self.results.append(result)
                else:
                    still.append(task)
            self.running = still
            self._fill()
            if self.running:
                time.sleep(0.05)
        return self.results

def set_environment(sdk_version: str):
    sdk_path = rf'C:\Program Files (x86)\Microsoft SDKs\Windows\v{sdk_version}'
    vs_path = r'C:\Program Files (x86)\Microsoft Visual Studio 9.0\VC'
    os.environ['INCLUDE'] = f'{sdk_path}\\Include;{vs_path}\\include'
    os.environ['LIB'] = f'{sdk_path}\\Lib;{vs_path}\\lib'
    os.environ['PATH'] = f'{sdk_path}\\Bin;{vs_path}\\bin;' + os.environ['PATH']

def warn_if_32bit_linker(config: Config):
    """The Release build links with LTO, which needs more memory than a 32-bit lld-link.exe can use."""
    linker = shutil.which('lld-link.exe')
    if config != Config.Release or linker is None:
        return
    with open(linker, 'rb') as f:
        header = f.read(4096)
    pe = int.from_bytes(header[0x3c:0x40], 'little')
    if header[pe + 4:pe + 6] == b'\x4c\x01':  # IMAGE_FILE_MACHINE_I386
        print(f'WARNING: {linker} is 32-bit; the Release (LTO) link can run out of memory. '
              'Put a 64-bit LLVM (C:\\Program Files\\LLVM\\bin) first in PATH.')

def print_environment():
    print("INCLUDE:", os.environ.get('INCLUDE', 'Not Set'))
    print("LIB:", os.environ.get('LIB', 'Not Set'))
    print("PATH:", os.environ.get('PATH', 'Not Set'))

def build_cl_config_args(config: Config, dll: Dll) -> list[str]:
    args = ['-m32', '-msse3', '/c', '/MD', '/GS', '/EHsc', '/fp:precise', '/Zc:wchar_t', '/Zi', '/FS']
    if config == Config.Release:
        args.append('/Ox')
        args.append('/Ob2')
        args.append('/Zo')
        args.append('-flto')
    else:
        args.append('/Od')
        args.append('/Oy-')
    for predef in dll.predefs + PREDEFS[config]:
        args.append(f'/D{predef}')
    for include_dir in dll.include_dirs:
        args.append(f'/I"{os.path.join(PROJECT_DIR, include_dir)}"')
    for include_path in INCLUDE_PATHS:
        # /imsvc, not -external:I: that one puts VC9's headers ahead of clang's own
        # vadefs.h, whose va_start fix is what keeps inlined sprintf_s and
        # CvString::format working. Without it the Release DLL crashes on mod load.
        args.append(f'/imsvc"{include_path}"')
    for suppress in CL_SUPPRESS:
        args.append(f'-Wno-{suppress}')
    return args

def build_link_config_args(config: Config, dll: Dll) -> list[str]:
    args = ['/MACHINE:x86', '/DLL', '/DEBUG', '/LTCG', '/DYNAMICBASE', '/NXCOMPAT', '/SUBSYSTEM:WINDOWS', '/MANIFEST:EMBED'] + dll.link_args
    if config == Config.Release:
        args += ['/OPT:REF', '/OPT:ICF']
    return args

def prepare_dirs(build_dir: Path, out_dir: Path):
    build_dir.mkdir(parents=True, exist_ok=True)
    out_dir.mkdir(parents=True, exist_ok=True)
    for cpp in BRIDGE.cpps + GAMECORE.cpps:
        cpp_dir = build_dir.joinpath(Path(cpp).parent)
        cpp_dir.mkdir(parents=True, exist_ok=True)

def build_clang_cpp(cl: str, cl_args: str, build_dir: Path, log: typing.IO):
    print('building clang.cpp...')
    start_time = time.time()
    src = PROJECT_DIR.joinpath('clang.cpp')
    out = build_dir.joinpath('clang.obj')
    command = f'{cl} "{src}" /Fo"{out}" {cl_args}'
    cp = subprocess.run(command, capture_output=True)
    log.write(str.encode(f'==== {src} ====\n'))
    log.write(cp.stdout)
    log.write(cp.stderr)
    log.flush()
    if cp.returncode != 0:
        print('failed to build clang.cpp - see build log')
        sys.exit(1)
    end_time = time.time()
    print(f'clang.cpp build finished after {end_time - start_time} seconds')

def update_commit_id(log: typing.IO):
    print('updating commit id...')
    start_time = time.time()
    cp = subprocess.run('update_commit_id.bat', capture_output=True)
    log.write(str.encode(f'==== update_commit_id.bat ====\n'))
    log.write(cp.stdout)
    log.write(cp.stderr)
    log.flush()
    if cp.returncode != 0:
        print('failed to update commit id - see build log')
        sys.exit(1)
    end_time = time.time()
    print(f'commit id update finished after {end_time - start_time} seconds')

def build_pch(dll: Dll, cl: str, cl_args: str, pch_path: Path, build_dir: Path, log: typing.IO):
    print(f'building precompiled header of {dll.name}...')
    start_time = time.time()
    pch_src = PROJECT_DIR.joinpath(dll.pch_cpp)
    out = build_dir.joinpath(dll.pch_cpp).with_suffix('.obj')
    command = f'{cl} "{pch_src}" /Fo"{out}" /Yc"{dll.pch_h}" /Fp"{pch_path}" {cl_args}'
    cp = subprocess.run(command, capture_output=True)
    log.write(str.encode(f'==== {pch_src} ====\n'))
    log.write(cp.stdout)
    log.write(cp.stderr)
    log.flush()
    if cp.returncode != 0:
        print('failed to build precompiled header - see build log')
        sys.exit(1)
    end_time = time.time()
    print(f'precompiled header build finished after {end_time - start_time} seconds')

def build_cpps(dll: Dll, cl: str, cl_args: str, pch_path: Path, build_dir: Path, log: typing.IO, jobs: int = 0):
    print(f'building cpps of {dll.name}...')
    start_time = time.time()
    build_tasks = TaskMan(jobs)
    print(f'running at most {build_tasks.max_jobs} compiles at a time (--jobs)')
    logs: dict[Path, typing.IO] = {}
    try:
        for cpp in dll.cpps:
            cpp_src = PROJECT_DIR.joinpath(cpp)
            cpp_log = tempfile.TemporaryFile()
            logs[cpp_src] = cpp_log
            out = build_dir.joinpath(cpp).with_suffix('.obj')
            command = f'{cl} "{cpp_src}" /Fo"{out}" /Yu"{dll.pch_h}" /Fp"{pch_path}" {cl_args}'
            build_tasks.spawn(command, log=cpp_log)
        build_results = build_tasks.wait()
        for cpp_src, cpp_log in logs.items():
            cpp_log.seek(0, 0)
            contents = cpp_log.read()
            log.write(str.encode(f'==== {cpp_src} ====\n'))
            log.write(contents)
            del cpp_log
        log.flush()
        failed = 0
        for result in build_results:
            if result.returncode != 0:
                failed += 1
        if failed != 0:
            print(f'{failed} cpp(s) failed to build - see build log')
            sys.exit(1)
        end_time = time.time()
        print(f'cpps build finished after {end_time - start_time} seconds')
    finally:
       del logs

def link_dll(dll: Dll, link: str, link_args: list[str], build_dir: Path, out_dir: Path, log: typing.IO):
    print(f'linking {dll.name}.dll...')
    start_time = time.time()
    out_dir.mkdir(parents=True, exist_ok=True)
    link_response_file_name = build_dir.joinpath(f'{dll.name}.rsp')
    with open(link_response_file_name, 'w') as link_response_file:
        out_dll = out_dir.joinpath(f'{dll.name}.dll')
        out_pdb = out_dir.joinpath(f'{dll.name}.pdb')
        link_response_file.write(f'/OUT:"{out_dll}"\n/PDB:"{out_pdb}"\n')
        link_response_file.write('\n'.join(link_args) + '\n')
        for lib_path in LIB_PATHS:
            link_response_file.write(f'/LIBPATH:"{lib_path}"\n')
        for lib in dll.libs:
            lib_path = PROJECT_DIR.joinpath(lib)
            if not lib_path.exists():
                log.write(f'Warning: Library file "{lib_path}" does not exist.\n'.encode())
            link_response_file.write(f'"{lib_path}"\n')
        for default_lib in DEFAULT_LIBS:
            link_response_file.write(f'{default_lib}\n')
        if dll is BRIDGE:
            link_response_file.write(f'"{build_dir.joinpath("clang.obj")}"\n')
        pch_obj = build_dir.joinpath(dll.pch_cpp).with_suffix('.obj')
        link_response_file.write(f'"{pch_obj}"\n')
        for cpp in dll.cpps:
            cpp_obj = build_dir.joinpath(cpp).with_suffix('.obj')
            if not cpp_obj.exists():
                log.write(f'Warning: Object file "{cpp_obj}" does not exist.\n'.encode())
            link_response_file.write(f'"{cpp_obj}"\n')
    command = f'{link} @"{link_response_file_name}"'
    log.write(f'Linking command: {command}\n'.encode())
    cp = subprocess.run(command, capture_output=True)
    log.write(str.encode(f'==== {dll.name}.dll ====\n'))
    log.write(cp.stdout)
    log.write(cp.stderr)
    log.flush()
    end_time = time.time()
    if cp.returncode != 0:
        print(f'linking {dll.name}.dll failed - see build log')
        log.write(f'Linking failed with return code {cp.returncode}\n'.encode())
        sys.exit(1)
    print(f'linking {dll.name}.dll finished after {end_time - start_time} seconds')

set_environment(SDK_VERSION)
print_environment()

arg_parser = argparse.ArgumentParser(description='Build VP.')
arg_parser.add_argument('--config', type=str, default='debug', choices=['release', 'debug'])
arg_parser.add_argument('-j', '--jobs', type=int, default=default_jobs(), help=f'concurrent compiles (default: {default_jobs()}, one per logical CPU)')
args = arg_parser.parse_args()
config = Config.Release if args.config == 'release' else Config.Debug

cl = 'clang-cl.exe'
link = 'lld-link.exe'
warn_if_32bit_linker(config)
build_dir = PROJECT_DIR.joinpath(BUILD_DIR[config])
out_dir = PROJECT_DIR.joinpath(PROJECT_DIR, OUT_DIR[config])
prepare_dirs(build_dir, out_dir)

log = open(out_dir.joinpath('build.log'), mode='w+b')
try:
    update_commit_id(log)
    build_clang_cpp(cl, ' '.join(build_cl_config_args(config, BRIDGE)), build_dir, log)
    for dll in (BRIDGE, GAMECORE):
        cl_args = ' '.join(build_cl_config_args(config, dll))
        pch_path = build_dir.joinpath(dll.pch)
        build_pch(dll, cl, cl_args, pch_path, build_dir, log)
        build_cpps(dll, cl, cl_args, pch_path, build_dir, log, jobs=args.jobs)
        link_dll(dll, link, build_link_config_args(config, dll), build_dir, out_dir, log)
finally:
    log.close()
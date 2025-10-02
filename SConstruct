#!/usr/bin/env python
import os
import sys

env = SConscript("godot-cpp/SConstruct")

# For reference:
# - CCFLAGS are compilation flags shared between C and C++
# - CFLAGS are for C-specific compilation flags
# - CXXFLAGS are for C++-specific compilation flags
# - CPPFLAGS are for pre-processor flags
# - CPPDEFINES are for pre-processor defines
# - LINKFLAGS are for linking flags

# tweak this if you want to use different folders, or more folders, to store your source code in.
env.Append(CPPPATH=["src", "src/Trees/Pine", "src/Trees"])
sources = Glob("src/*.cpp") + Glob("src/Trees/Pine/*.cpp") + Glob("src/Trees/*.cpp")

if env["platform"] == "macos":
    library = env.SharedLibrary(
        "demo/bin/libgdexample.{}.{}.framework/libgdexample.{}.{}".format(
            env["platform"], env["target"], env["platform"], env["target"]
        ),
        source=sources,
    )
elif env["platform"] == "ios":
    if env["ios_simulator"]:
        library = env.StaticLibrary(
            "demo/bin/libgdexample.{}.{}.simulator.a".format(env["platform"], env["target"]),
            source=sources,
        )
    else:
        library = env.StaticLibrary(
            "demo/bin/libgdexample.{}.{}.a".format(env["platform"], env["target"]),
            source=sources,
        )
else:
    library = env.SharedLibrary(
        "demo/bin/libgdexample{}{}".format(env["suffix"], env["SHLIBSUFFIX"]),
        source=sources,
    )

Default(library)

# needed this for it to build for me
opts = Variables()
opts.Add(PathVariable('target_path', 'The path where the lib is installed.', 'demo/bin/'))
opts.Add(PathVariable('target_name', 'The library name.', 'libgdexample', PathVariable.PathAccept))
opts.Add(EnumVariable('target', 'Compilation target', 'template_debug', ['template_debug', 'template_release']))
opts.Add(EnumVariable('platform', 'Compilation platform', '', ['', 'windows', 'linux', 'macos']))
opts.Add(EnumVariable('arch', 'Platform architecture', '', ['', 'x86_32', 'x86_64', 'arm32', 'arm64']))
opts.Add(BoolVariable('use_llvm', 'Use the LLVM compiler', 'no'))
opts.Add(BoolVariable('use_mingw', 'Use the MinGW compiler instead of MSVC', 'no'))

env = Environment(ENV=os.environ)
opts.Update(env)

if env['platform'] == 'windows' and not env['use_mingw']:
    env.Append(CCFLAGS=['/EHsc'])  # Enable C++ exception handling
    env.Append(CPPDEFINES=['TYPED_METHOD_BIND'])
    env.Append(CCFLAGS=['/O2', '/std:c++17', '/utf-8'])

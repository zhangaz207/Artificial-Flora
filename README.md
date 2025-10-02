# CS-275-Artificial-Flora

## Setup

```sh
# Clone godot-cpp
git submodule update --init

# <platform> can be windows, linux, or macos
# <config> can be debug or release
scons platform=<platform> custom_api_file=./extension_api.json compiledb=true target=template_<config>
```

## Check Formatting

```sh
clang-format --Werror --dry-run src/*.cpp src/*.h
```

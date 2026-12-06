# Riptide

![logo](/assets/logo.png)

Minecraft client in modern C++ with no AI or crabs.

## Building

### Install dependencies

Before building, make sure that the following dependencies are installed on your system:

* A C++26 compiler (recommended: `clang++`)
* CMake version >= 4.4
* Ninja
* Amber version >= 0.6.0-alpha

### Clone the repository

Install `git` if you don't have it and run

```sh
git clone https://github.com/RiptideClient/riptide
```

### Build everything

Go at the root of the repository and run the following command. Change `CMAKE_CXX_COMPILER` if you are not using `clang++`.

```sh
cmake -S . -B build -G Ninja -DCMAKE_CXX_COMPILER=clang++
cmake --build build
```

An executable should be generated at `build/client/riptide_client`.

### Testing

Tests are build with the executable. To run all of them at once, run

```sh
./scripts/test
```
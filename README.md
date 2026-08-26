# Raylib Kickstart
This template repository offers a nice starting point for a simple raylib
project with a plug-and-play cmakelists file that will automatically detect new
source and header files. After creating a new repository based on this one,
you should go to line 28 in [CMakeLists.txt](CMakeLists.txt) and change the
name of the cmake project from RalyibKickstart.

## How To Build
First, ensure you have a C and C++ compiler (clang on Windows, clang or gcc on
Linux), as well as CMake, Ninja Build and Emscripten(for web builds) installed.

Optionally, you can also install raylib locally, but cmake will
install it for you on a per project basis if you don't.

> [!NOTE]
> If you are using an IDE that uses visual studio project files such as
> VSCode, you can generate those project files by creating a folder called
> 'build' inside the project folder, open a terminal inside of the build
> folder, and run: `cmake .. -G "Visual Studio 17 2022"`

Then run `./build.sh` or `start build.bat` from inside the project's root
directory.

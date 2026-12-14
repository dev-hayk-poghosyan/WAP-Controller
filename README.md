                            Quick Start


Before you begin, you will need:
* A recent version of CMake.
* A recent version of Git.
* Visual Studio 2022.


1. Check out this project from Git.
2. Run git-advanced-ignore-on.sh from Git command prompt.
   Read the comments in that file for more details.
3. Open CMake GUI.
4. Browse Build... -> Create a new directory (for building dependencies) and select it.
5. Browse Source... -> Select the 3rdparty/build directory. 
6. Configure -> Select "Visual Studio 16 2019" and generator "x64".
7. Generate.
8. Open Project. The project may open in a later version of Visual Studio.
   You can always start the Visual Studio version you want, navigate to
   the build directory and open the solution file from there.
9. Build the dependencies. There is only one build type and it will build both the
   Debug and Release libraries.
10. Go back to CMake GUI.
11. Browse Build... -> Create a new directory (for RailroadControl itself) and select it.
12. Browse Source... -> Select the top-level directory of this project.
13. Configure. It will fail and ask you to fill in DEPS_BUILD_DIR.
14. Set the DEPS_BUILD_DIR variable to the directory you picked in step 6.
15. Configure. This time it should succeed.
16. Generate.
17. Open Project.


It's recommended to install the Editor Guidelines plugin for Visual Studio (the one from
Paul Harrington not the one from Microsoft DevLabs). In this case, a vertical guide line
at column 100 will apear. Try not to write long lines that would exceed the boundary.

Other recommended plugins to instal are:
* C++ Debugger Visualizers for VS2019: adds visualization of boost types to debugger.
  As of Feb 2020, the official VS2019 version doesn't exist yet. However, an unofficial
  one can be downloaded from here:
  https://github.com/x-santiaga-x/CPPDebuggerVisualizers
* Qt Visual Studio Tools: adds visualizations of Qt types to debugger.

It's also recommended to enable the "View Whitespace" functionality to avoid mixing tabs
with spaces. It can be enabled via Edit -> Advanced -> View Whitespace. We use spaces
rather than tabs and that setting is reflected in the .editorconfig file. Starting from
Visual Studio 2017, .editorconfig files are supported by Visual Studio natively, without
the need to install a plugin.

VS2019 automatically runs static analysis on C++ code, producing lots of warnings (mostly
in 3rdparty libraries) that VS2017 didn't do. For now, the recommended solution is to
disable static analysis globally:
Tools -> Options -> Text Editor -> C/C++ -> Advanced -> Code Analysis ->
Disable C++ Code Analysis Experience


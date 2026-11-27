#============================================================================
# CMakeLists.txt — Build configuration for NaISpectrometer
#
# This file tells CMake how to compile and link the NaI(Tl) gamma-ray
# spectroscopy simulation against the Geant4 toolkit.
#
# Author:  Muhammad Hanan
# Project: Design and Simulation of a NaI(Tl) Gamma-Ray Spectroscopy
#          Detector Using Geant4
# Date:    2026
#============================================================================

#----------------------------------------------------------------------------
# Enforce minimum CMake version.
#
# cmake_minimum_required() must be the FIRST command in any CMakeLists.txt.
# It tells CMake the oldest version that can build this project.
#
# VERSION 3.16: Required by Geant4 11.x for its CMake config files.
# ...3.27:      The range syntax (3.16...3.27) was introduced in CMake 3.12.
#               It means "minimum 3.16, but support policies up to 3.27."
#               This suppresses deprecation warnings on newer CMake versions
#               while remaining backward-compatible with CMake 3.16+.
#----------------------------------------------------------------------------
cmake_minimum_required(VERSION 3.16...3.27)

#----------------------------------------------------------------------------
# Declare the project.
#
# project() sets:
#   PROJECT_NAME         = "NaISpectrometer"
#   PROJECT_SOURCE_DIR   = path to this CMakeLists.txt
#   PROJECT_BINARY_DIR   = path to the build directory
#
# These variables are used later to locate source files and headers.
#----------------------------------------------------------------------------
project(NaISpectrometer)

#----------------------------------------------------------------------------
# Find the Geant4 installation.
#
# find_package() searches for Geant4Config.cmake, which is installed
# alongside Geant4 at ${GEANT4_INSTALL_DIR}/lib/cmake/Geant4/.
#
# REQUIRED: CMake will abort with an error if Geant4 is not found.
#           This prevents cryptic linker errors later.
#
# ui_all:  Request all available User Interface drivers.
#          This enables G4UIExecutive, which provides an interactive
#          command-line and optional Qt GUI for typing Geant4 commands.
#
# vis_all: Request all available Visualization drivers.
#          This enables G4VisExecutive, which provides OpenGL, Qt,
#          and other 3D viewers for inspecting detector geometry.
#
# If Geant4 was installed to a non-standard location (like
# ~/Scientific/geant4/install), you must tell CMake where to find it
# by passing -DGeant4_DIR=<path>/lib/cmake/Geant4 on the cmake command.
#----------------------------------------------------------------------------
find_package(Geant4 REQUIRED ui_all vis_all)

#----------------------------------------------------------------------------
# Set up Geant4 include directories and compile definitions.
#
# Geant4_USE_FILE is a CMake variable set by find_package(Geant4).
# It points to a CMake script (UseGeant4.cmake) that:
#
#   1. Adds all Geant4 header directories to the include path
#      (so you can write #include "G4RunManager.hh" without specifying
#       the full path).
#
#   2. Adds compile definitions needed by Geant4
#      (e.g., G4VIS_USE, G4UI_USE, G4MULTITHREADED).
#
#   3. Sets the C++ standard required by Geant4 (C++17 for Geant4 11.x).
#
# include() executes that script in the current scope.
#----------------------------------------------------------------------------
include(${Geant4_USE_FILE})

#----------------------------------------------------------------------------
# Enforce C++17 standard explicitly.
#
# Even though Geant4_USE_FILE may set this, we explicitly require C++17
# to ensure our own code compiles with modern C++ features:
#   - std::optional, std::string_view
#   - structured bindings (auto [x, y] = ...)
#   - if constexpr
#   - nested namespaces
#
# CMAKE_CXX_STANDARD:          The C++ standard version (17).
# CMAKE_CXX_STANDARD_REQUIRED: Abort if the compiler doesn't support C++17.
# CMAKE_CXX_EXTENSIONS:        OFF disables compiler-specific extensions
#                               (e.g., GNU extensions), ensuring portability.
#----------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#----------------------------------------------------------------------------
# Locate all source and header files for this project.
#
# file(GLOB ...) creates a list of files matching a pattern.
#
# sources: All .cc files in the src/ directory.
#          These contain the implementations of our classes.
#          We use .cc (not .cpp) following the CERN/Geant4 convention.
#
# headers: All .hh files in the include/ directory.
#          These contain class declarations.
#          We use .hh (not .h) following the CERN/Geant4 convention.
#
# Note: GLOB does not automatically detect new files added after
# the initial cmake configuration. If you add a new source file,
# you must re-run cmake (or touch CMakeLists.txt).
#----------------------------------------------------------------------------
file(GLOB sources ${PROJECT_SOURCE_DIR}/src/*.cc)
file(GLOB headers ${PROJECT_SOURCE_DIR}/include/*.hh)

#----------------------------------------------------------------------------
# Create the executable.
#
# add_executable() defines a build target called "NaISpectrometer".
# It will be compiled from:
#   - main.cpp          : The program entry point
#   - ${sources}        : All .cc files from src/
#   - ${headers}        : All .hh files from include/
#----------------------------------------------------------------------------
add_executable(NaISpectrometer main.cpp ${sources} ${headers})

#----------------------------------------------------------------------------
# Add our include/ directory to the compiler search path.
#----------------------------------------------------------------------------
target_include_directories(NaISpectrometer PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

#----------------------------------------------------------------------------
# Link the Geant4 libraries to our executable.
#
# target_link_libraries() tells the linker to resolve Geant4 symbols
# (e.g., G4RunManager, G4Box, G4NistManager) from the Geant4 shared
# libraries (.so files on Linux).
#
# ${Geant4_LIBRARIES} is a CMake list set by find_package(Geant4).
# It contains all Geant4 libraries:
#   - libG4run.so        (RunManager, event loop)
#   - libG4geometry.so   (volumes, solids, navigation)
#   - libG4processes.so  (physics processes)
#   - libG4digits_hits.so (sensitive detectors, hits)
#   - libG4analysis.so   (histograms, ROOT output)
#   - libG4vis*.so       (visualization drivers)
#   - libG4interfaces.so (UI drivers)
#   - ... and many more
#
# Without this line, you would get hundreds of "undefined reference"
# linker errors.
#----------------------------------------------------------------------------
target_link_libraries(NaISpectrometer ${Geant4_LIBRARIES})

#----------------------------------------------------------------------------
# Copy macro files to the build directory.
#
# When you run the executable from the build directory, it needs to find
# the .mac files (init_vis.mac, run.mac, etc.). This command copies all
# macro files from the source tree to the build directory at configure time.
#
# file(GLOB ...) collects all .mac files from the macros/ directory.
# file(COPY ...) copies each one to the build directory.
#
# This means you can run:
#   cd build
#   ./NaISpectrometer init_vis.mac
# without specifying the full path to the macro.
#----------------------------------------------------------------------------
file(GLOB MACRO_FILES ${PROJECT_SOURCE_DIR}/macros/*.mac)
file(COPY ${MACRO_FILES} DESTINATION ${PROJECT_BINARY_DIR})
file(COPY ${PROJECT_SOURCE_DIR}/scripts DESTINATION ${PROJECT_BINARY_DIR})

#----------------------------------------------------------------------------
# Create output directory in the build tree.
#
# The simulation writes ROOT files and CSV files to the output/ directory.
# We create it at configure time so the simulation does not fail at runtime
# with "directory not found" errors.
#----------------------------------------------------------------------------
file(MAKE_DIRECTORY ${PROJECT_BINARY_DIR}/output)

#----------------------------------------------------------------------------
# Install the executable to 'bin' directory under CMAKE_INSTALL_PREFIX.
#
# install() defines what happens when you run "make install".
# The executable is copied to ${CMAKE_INSTALL_PREFIX}/bin/.
#
# This is optional for development but important for deployment.
#----------------------------------------------------------------------------
install(TARGETS NaISpectrometer DESTINATION bin)

# The System Under Test: the program CMake built, in build/bin at the top of the tutorial.
# Build it first: 'cmake --build ../build' in the minesweeper folder
# On Windows, add .exe to the end: .../build/bin/minesweeper.exe
executable:${TEXTTEST_ROOT}/../../../build/bin/minesweeper

# Naming scheme to use for files for stdin,stdout and stderr
filename_convention_scheme:standard

# Expanded name to use for application
full_name:Minesweeper

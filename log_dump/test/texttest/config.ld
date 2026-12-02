# The System Under Test: the program CMake built, in build/bin at the top of the tutorial.
# Build it first: 'cmake --build ../build' in the log_dump folder
# On Windows, add .exe to the end: .../build/bin/log_dump.exe
executable:${TEXTTEST_ROOT}/../../../build/bin/log_dump

# Naming scheme to use for files for stdin,stdout and stderr
filename_convention_scheme:standard

# Expanded name to use for application
full_name:Log Dump

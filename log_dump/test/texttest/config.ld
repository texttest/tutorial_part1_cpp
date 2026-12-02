# The System Under Test: the program CMake built, in build/bin at the top of the tutorial.
# Build it first: 'cmake --build ../build' in the log_dump folder
# On Windows, add .exe to the end: .../build/bin/log_dump.exe
executable:${TEXTTEST_ROOT}/../../../build/bin/log_dump

# Naming scheme to use for files for stdin,stdout and stderr
filename_convention_scheme:standard

# Expanded name to use for application
full_name:Log Dump

# Copy the test's log files into the sandbox, for the program to find through LOG_LOCATION (see environment.ld)
copy_test_path:logs

# Check what's in the archive the program made, using read_dump, from test/read_dump.cpp
[collate_file]
dump:logs.zip
[end]

[collate_script]
dump:${TEXTTEST_ROOT}/../../../build/bin/read_dump
[end]

[run_dependent_text]
dump:{INTERNAL writedir}
[end]

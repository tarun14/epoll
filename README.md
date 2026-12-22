This is epoll multiclient server project.
# The design is RAII based.
# Contains CMakelists.txt to build via cmake.
# Contains googletests for testing of each logical code branch.
# Follows a directory structure.
# Address sanitizer can be enabled during build using below commands. CMakelists.txt does have required build parameters for same. build-asan contains build files.
# clang-tidy can be enabled during build using below commands. build-tidy contains build files.
# .clang-format contains project format related configurations. Below command can be used to format the project files as per config in .clang-format file.

@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
A. Build Commands:
1. cmake -S . -B build //sets up current directory is root and 'build' directory as destination for all build files. 'build' will also contain build configurations as per CMakeLists.txt

2. cmake --build build //will build targets as per CMakeLists.txt

3. ctest --test-dir build --output-on-failure //will run test applications present in 'build' and will print all failures

@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
B. Build Commands with Asan enabled:
1. cmake -S . -B build-asan -DEPOLL1_ENABLE_ASAN=ON //Macro 'DEPOLL1_ENABLE_ASAN is defined to enable asan, this commands sets up build configuration with asan, sets up current directory as source and 'build-asan' as build directory

2. cmake --build build-asan //Build the project as per configuration saved in 'build-asan' directory

3. ctest --test-dir build-asan --output-on-failure

//--test-dir build-asan tells CTest to find the test configuration in that build directory.

//--output-on-failure displays a test’s output if it fails.

@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
C. Build commands with clang-tidy enabled:
1. cmake -S . -B build-tidy -DEPOLL_ENABLE_CLANG_TIDY=ON
2. cmake --build build-tidy

@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
D. clang-format basic commands (run from project root):
1. To preview formatting for a file without changing it:
clang-format --dry-run --Werror src/server.cpp

2. To see exact changes clang-format proposes without changing the file:
clang-format src/server.cpp | diff -u src/server.cpp -

3. To format files in place:
clang-format -i src/*.cpp include/*.hpp tests/*.cpp tests/*.hpp

@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@
E. To run applications:
./multiclientServer
./client1
./client2

Test applications:
./server_test
./client_test

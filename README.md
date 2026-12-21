This is epoll multiclient server project.
# The design is RAII based.
# Contains CMakelists.txt to build via cmake.
# Contains googletests for testing of each logical code branch.
# Follows a directory structure.
# Address sanitizer can be enabled during build using below commands. CMakelists.txt does have required build parameters for same.

Build Commands:
1. cmake -S . -B build-asan -DEPOLL1_ENABLE_ASAN=ON //Macro 'DEPOLL1_ENABLE_ASAN is defined to enable asan, this commands sets up build configuration with asan, sets up current directory as source and 'build-asan' as build directory

2. cmake --build build-asan //Build the project as per configuration saved in 'build-asan' directory

3. ctest --test-dir build-asan --output-on-failure

//--test-dir build-asan tells CTest to find the test configuration in that build directory.

//--output-on-failure displays a test’s output if it fails.

4. To run applications:
./multiclientServer
./client1
./client2

Test applications:
./server_test
./client_test

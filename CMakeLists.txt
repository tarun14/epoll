cmake_minimum_required(VERSION 3.23)

project(epoll)

# GoogleTest requires at least C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(multiclientServer)
target_sources(multiclientServer
  PRIVATE
    ./src/multiclientServer.cpp
    ./src/server.cpp
)


add_executable(client1)
target_sources(client1
  PRIVATE
    ./src/client1.cpp
    ./src/clnt.cpp
)


add_executable(client2)
target_sources(client2
  PRIVATE
    ./src/client2.cpp
    ./src/clnt.cpp
)


include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
#set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(
  server_test
  ./tests/server_test.cpp
  ./src/server.cpp
)

add_executable(
  client_test
  ./tests/client_test.cpp
  ./src/clnt.cpp
)

foreach(target multiclientServer client1 client2 server_test client_test)
  target_include_directories(${target} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
  )
endforeach()

target_link_libraries(server_test PRIVATE GTest::gmock_main)
target_link_libraries(client_test PRIVATE GTest::gmock_main)

option(EPOLL_ENABLE_ASAN "Enable AddressSanitizer" OFF)
option(EPOLL_ENABLE_CLANG_TIDY "Run clang-tidy during builds" OFF)

if(EPOLL_ENABLE_ASAN)
  if(NOT CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    message(FATAL_ERROR "AddressSanitizer requires GCC or Clang")
  endif()

  foreach(target multiclientServer client1 client2 server_test client_test)
    target_compile_options(${target} PRIVATE
      -g
      -O1
      -fsanitize=address
      -fno-omit-frame-pointer
    )
    target_link_options(${target} PRIVATE
      -fsanitize=address
    )
  endforeach()
endif()

if(EPOLL_ENABLE_CLANG_TIDY)
  find_program(CLANG_TIDY_EXE NAMES clang-tidy REQUIRED)

  foreach(target multiclientServer client1 client2 server_test client_test)
    set_property(TARGET ${target} PROPERTY CXX_CLANG_TIDY
      "${CLANG_TIDY_EXE}"
    )
  endforeach()
endif()

include(GoogleTest)

gtest_discover_tests(server_test)
gtest_discover_tests(client_test)

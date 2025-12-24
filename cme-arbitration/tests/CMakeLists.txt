# CMakeLists.txt
cmake_minimum_required(VERSION 3.14)
include(FetchContent)

# Download and configure GoogleTest if not provided by the system
FetchContent_Declare(
	googletest
	GIT_REPOSITORY https://github.com/google/googletest.git
	GIT_TAG release-1.12.1
)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Unit tests for Arbiter class
add_executable(ArbiterTests ArbiterTests.cpp)
target_link_libraries(ArbiterTests PRIVATE cme_core GTest::gtest_main)

# Unit tests for Packet parsing and handling
add_executable(PacketParsingTests PacketParsingTests.cpp)
target_link_libraries(PacketParsingTests PRIVATE cme_core GTest::gtest_main)

# Register tests with CTest
include(GoogleTest)
gtest_discover_tests(ArbiterTests)
gtest_discover_tests(PacketParsingTests)





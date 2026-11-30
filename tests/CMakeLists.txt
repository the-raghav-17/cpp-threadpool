include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.14.0
)

FetchContent_MakeAvailable(googletest)

option(TEST_TYPE "unit | stress | all" "unit")

set(TEST_SOURCES )

if (test_type STREQUAL "unit")

   add_executable(unit_test
		unit_test_threadsafe_queue.cpp
   )

   target_link_libraries(unit_test
	PRIVATE
		threadpool
                GTest::gtest_main
   )

endif()

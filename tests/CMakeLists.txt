include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG        v1.14.0
)

FetchContent_MakeAvailable(googletest)

option(TEST_TYPE "unit | stress | both" "unit")
		 
if (TEST_TYPE STREQUAL "unit" OR TEST_TYPE STREQUAL "both")
   add_executable(unit_test
	unit_test_threadsafe_queue.cpp
   )

   target_link_libraries(unit_test
	PRIVATE
		threadpool
		GTest::gtest_main
   )

endif()

if (TEST_TYPE STREQUAL "stress" OR TEST_TYPE STREQUAL "both")
   add_executable(stress_test
	stress_test_threadsafe_queue.cpp
   )

   target_link_libraries(stress_test
	PRIVATE
		threadpool
		GTest::gtest_main
   )

endif()

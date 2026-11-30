#include <gtest/gtest.h>
#include <queue>
#include <vector>
#include <stdexcept>

#include "threadpool.h"


class Test_class
{
public:
    Test_class(int val):
	m_val{ val }
    {}

    Test_class(const Test_class& other):
	m_val{ other.m_val }
    {}

    Test_class(Test_class&& other):
	m_val{ other.m_val }
    {
	other.m_val = 0;
    }

    int get_val() const {
	return m_val;
    }
    
private:
    int m_val{};
};


TEST(test_queue, test_default_constructor) {
    Rs::Threadsafe_queue<int> threadsafe_queue{};

    EXPECT_EQ(threadsafe_queue.size(), 0);
}


TEST(test_queue, test_copy_constructor) {
    Rs::Threadsafe_queue<int> threadsafe_queue1{};
    std::vector<int> elems_to_push{ 1, 5, 7, 3, 2, 9 };

    for (const auto& elem : elems_to_push) {
	threadsafe_queue1.push(elem);
    }

    Rs::Threadsafe_queue<int> threadsafe_queue2{ threadsafe_queue1 };

    ASSERT_EQ(threadsafe_queue1.size(), elems_to_push.size());
    ASSERT_EQ(threadsafe_queue1.size(), threadsafe_queue2.size());
}


TEST(test_queue, test_move_constructor) {
    Rs::Threadsafe_queue<int> threadsafe_queue1{};
    std::vector<int> elems_to_push{ 1, 5, 7, 3, 2, 9 };

    for (const auto& elem : elems_to_push) {
	threadsafe_queue1.push(elem);
    }

    Rs::Threadsafe_queue<int> threadsafe_queue2{ std::move(threadsafe_queue1) };

    ASSERT_EQ(threadsafe_queue1.size(), 0);
    ASSERT_EQ(threadsafe_queue2.size(), elems_to_push.size());
}


TEST(test_queue, test_copy_operator) {
    Rs::Threadsafe_queue<int> threadsafe_queue1{};
    std::vector<int> elems_to_push_in_queue1{ 1, 5, 7, 3, 2, 9 };

    for (const auto& elem : elems_to_push_in_queue1) {
	threadsafe_queue1.push(elem);
    }

    ASSERT_EQ(threadsafe_queue1.size(), elems_to_push_in_queue1.size());

    Rs::Threadsafe_queue<int> threadsafe_queue2{};
    std::vector<int> elems_to_push_in_queue2{ 100, 200, 300 };

    for (const auto& elem : elems_to_push_in_queue2) {
	threadsafe_queue2.push(elem);
    }

    ASSERT_EQ(threadsafe_queue2.size(), elems_to_push_in_queue2.size());
    
    threadsafe_queue2 = threadsafe_queue1;

    ASSERT_EQ(threadsafe_queue1.size(), elems_to_push_in_queue1.size());
    ASSERT_EQ(threadsafe_queue2.size(), threadsafe_queue1.size());
}


TEST(test_queue, test_move_operator) {
    Rs::Threadsafe_queue<int> threadsafe_queue1{};
    std::vector<int> elems_to_push_in_queue1{ 1, 5, 7, 3, 2, 9 };

    for (const auto& elem : elems_to_push_in_queue1) {
	threadsafe_queue1.push(elem);
    }

    ASSERT_EQ(threadsafe_queue1.size(), elems_to_push_in_queue1.size());

    Rs::Threadsafe_queue<int> threadsafe_queue2{};
    std::vector<int> elems_to_push_in_queue2{ 100, 200, 300 };

    for (const auto& elem : elems_to_push_in_queue2) {
	threadsafe_queue2.push(elem);
    }

    ASSERT_EQ(threadsafe_queue2.size(), elems_to_push_in_queue2.size());
    
    threadsafe_queue2 = std::move(threadsafe_queue1);

    ASSERT_EQ(threadsafe_queue1.size(), 0);
    ASSERT_EQ(threadsafe_queue2.size(), elems_to_push_in_queue1.size());
}


TEST(test_queue, simple_queue_copy_constructor) {
    std::queue<int> simple_queue{};
    std::vector<int> elems_to_push_in_simple_queue{ 1, 4, 5, 6 };

    for (const auto& elem : elems_to_push_in_simple_queue) {
	simple_queue.push(elem);
    }

    ASSERT_EQ(simple_queue.size(), elems_to_push_in_simple_queue.size());

    Rs::Threadsafe_queue<int> threadsafe_queue{ simple_queue };

    ASSERT_EQ(simple_queue.size(), elems_to_push_in_simple_queue.size());
    ASSERT_EQ(threadsafe_queue.size(), simple_queue.size());
}


TEST(test_queue, simple_queue_move_constructor) {
    std::queue<int> simple_queue{};
    std::vector<int> elems_to_push_in_simple_queue{ 1, 4, 5, 6 };

    for (const auto& elem : elems_to_push_in_simple_queue) {
	simple_queue.push(elem);
    }

    ASSERT_EQ(simple_queue.size(), elems_to_push_in_simple_queue.size());

    Rs::Threadsafe_queue<int> threadsafe_queue{ std::move(simple_queue) };

    ASSERT_EQ(simple_queue.size(), 0);
    ASSERT_EQ(threadsafe_queue.size(), elems_to_push_in_simple_queue.size());
}


TEST(test_queue, simple_copy_push) {
    Test_class test_obj{ 100 };

    ASSERT_EQ(test_obj.get_val(), 100);
    
    Rs::Threadsafe_queue<Test_class> queue{};
    queue.push(test_obj);

    EXPECT_EQ(queue.size(), 1);
    EXPECT_EQ(test_obj.get_val(), 100);

    Test_class test_obj2{ 200 };
    ASSERT_EQ(test_obj2.get_val(), 200);
    queue.push(test_obj2);

    EXPECT_EQ(queue.size(), 2);
    EXPECT_EQ(test_obj2.get_val(), 200);
}


TEST(test_queue, initialized_copy_push) {
    std::queue<Test_class> simple_queue{};
    int simple_queue_size{ 20 };
    for (int i = 0; i < simple_queue_size; i++) {
	simple_queue.push(i);
    }

    Rs::Threadsafe_queue<Test_class> threadsafe_queue{ std::move(simple_queue) };

    ASSERT_EQ(threadsafe_queue.size(), simple_queue_size);

    for (int i = 0; i < 10000; i++) {
	Test_class test_obj{ i };
	threadsafe_queue.push(test_obj);

	EXPECT_EQ(threadsafe_queue.size(), simple_queue_size + i + 1);
    }
}


TEST(test_queue, simple_move_push) {
    Test_class test_obj{ 100 };

    ASSERT_EQ(test_obj.get_val(), 100);
    
    Rs::Threadsafe_queue<Test_class> queue{};
    queue.push(std::move(test_obj));

    EXPECT_EQ(queue.size(), 1);
    EXPECT_EQ(test_obj.get_val(), 0);

    Test_class test_obj2{ 200 };
    ASSERT_EQ(test_obj2.get_val(), 200);
    queue.push(std::move(test_obj2));

    EXPECT_EQ(queue.size(), 2);
    EXPECT_EQ(test_obj2.get_val(), 0);
}


TEST(test_queue, initialized_move_push) {
    std::queue<Test_class> simple_queue{};
    int simple_queue_size{ 20 };
    for (int i = 0; i < simple_queue_size; i++) {
	simple_queue.push(i);
    }

    Rs::Threadsafe_queue<Test_class> threadsafe_queue{ std::move(simple_queue) };

    ASSERT_EQ(threadsafe_queue.size(), simple_queue_size);

    for (int i = 0; i < 10000; i++) {
	Test_class test_obj{ i };
	threadsafe_queue.push(std::move(test_obj));

	EXPECT_EQ(threadsafe_queue.size(), simple_queue_size + i + 1);
	EXPECT_EQ(test_obj.get_val(), 0);
    }
}


TEST(test_queue, try_pop_returns_bool) {
    Rs::Threadsafe_queue<int> queue{};

    int val{};
    EXPECT_EQ(queue.try_pop(val), false);

    for (int i = 0; i < 100; i++) {
	queue.push(100);
	EXPECT_EQ(queue.size(), 1);

	int val{};

	EXPECT_EQ(queue.try_pop(val), true);
	EXPECT_EQ(queue.try_pop(val), false);

	EXPECT_EQ(queue.size(), 0);
    }

    for (int i = 0; i < 999; i++) {
	queue.push(i);
	EXPECT_EQ(queue.size(), i + 1);
    }

    for (int i = 0; i < 999; i++) {
	int val{};
	queue.try_pop(val);

	EXPECT_EQ(val, i);
    }

    EXPECT_EQ(queue.try_pop(val), false);
}


TEST(test_queue, try_pop_throws_exception) {
    Rs::Threadsafe_queue<int> queue{};

    int val{};
    EXPECT_THROW(queue.try_pop(), std::runtime_error);

    for (int i = 0; i < 100; i++) {
	queue.push(100);
	EXPECT_EQ(queue.size(), 1);

	int val{};
	EXPECT_NO_THROW(queue.try_pop());
	EXPECT_THROW(queue.try_pop(), std::runtime_error);

	EXPECT_EQ(queue.size(), 0);
    }

    for (int i = 0; i < 999; i++) {
	queue.push(i);
	EXPECT_EQ(queue.size(), i + 1);
    }

    for (int i = 0; i < 999; i++) {
	int val{};
	EXPECT_NO_THROW({
		val = queue.try_pop();	
	});

	EXPECT_EQ(val, i);
    }
    
    EXPECT_THROW(queue.try_pop(), std::runtime_error);
}


TEST(test_queue, wait_and_pop) {
    Rs::Threadsafe_queue<int> queue{};

    for (int i = 0; i < 100; i++) {
	queue.push(100);
	EXPECT_EQ(queue.size(), 1);

	int val{};
	val = queue.wait_and_pop();

	EXPECT_EQ(val, 100);
	EXPECT_EQ(queue.size(), 0);
    }

    for (int i = 0; i < 999; i++) {
	queue.push(i);
	EXPECT_EQ(queue.size(), i + 1);
    }

    for (int i = 0; i < 999; i++) {
	int val{};
	val = queue.try_pop();	

	EXPECT_EQ(val, i);
    }
}


TEST(test_queue, test_empty) {
    Rs::Threadsafe_queue<int> queue{};
    ASSERT_TRUE(queue.empty());

    for (int i = 0; i < 1000; i++) {
	queue.push(i);
	ASSERT_FALSE(queue.empty());
    }

    for (int i = 0; i < 999; i++) {
	queue.try_pop();
	ASSERT_FALSE(queue.empty());
    }

    queue.try_pop();
    ASSERT_TRUE(queue.empty());
}


TEST(test_queue, test_size) {
    Rs::Threadsafe_queue<int> queue{};
    ASSERT_EQ(queue.size(), 0);

    for (int i = 0; i < 1000; i++) {
	queue.push(i);
	ASSERT_EQ(queue.size(), i + 1);
    }

    for (int i = 0; i < 1000; i++) {
	ASSERT_EQ(queue.size(), 1000 - i);
	queue.try_pop();
    }

    ASSERT_EQ(queue.size(), 0);
}

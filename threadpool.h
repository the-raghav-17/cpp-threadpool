/**
 * Copyright: Raghav Sharma (github.com/the-raghav-17)
 * License: GNU GPLv3
 */

/**
 * My own single-header custom threadpool
 */


#include <queue>
#include <mutex>
#include <condition_variable>
#include <stdexcept>
#include <vector>
#include <thread>
#include <future>


/**
 * Namespace for my personal projects
 */
namespace Rs {


/* ============= Threadsafe_queue ============ */
/**
 * Simple wrapper class around Standard Library
 * Queue to make it threadsafe for the purpose
 * of the threadpool
 */

template<typename T>
class Threadsafe_queue
{
public:
    Threadsafe_queue()=default;

    /**
     * Copy constructor and operator
     */
    Threadsafe_queue(const Threadsafe_queue<T>& other):
        m_queue{ other.m_queue }
    {}

    Threadsafe_queue<T>& operator=(const Threadsafe_queue<T>&);

    /**
     * Move constructor and operator
     */
    Threadsafe_queue(Threadsafe_queue<T>&& other):
        m_queue{ std::move(other.m_queue) }
    {}

    Threadsafe_queue<T>& operator=(Threadsafe_queue<T>&&);

    /**
     * Constructors to wrap a simple queue
     */
    Threadsafe_queue(const std::queue<T>& queue) noexcept:
        m_queue{ queue }
    {}

    Threadsafe_queue(std::queue<T>&& queue) noexcept:
        m_queue{ std::move(queue) }
    {}

    /**
     * Copies the value
     */
    void push(const T&) noexcept;

    /**
     * Moves the value
     */
    void push(T&&) noexcept;

    /**
     * Pop the value if it exists and
     * return true. Otherwise return false
     */
    bool try_pop(T&) noexcept;

    /**
     * Pop the value if it exists or
     * throw an instance of runtime_error
     */
    T try_pop();

    /**
     * If queue isn't empty, immediately pop
     * the value and return it. Otherwise, wait
     * for the queue to fill with some value first,
     * and then pop and return it
     */
    T wait_and_pop() noexcept;

    /**
     * Return true if queue is
     * empty. Otherwise false
     */
    bool empty() noexcept;

    /**
     * Return size of the
     * underlying queue
     */
    std::size_t size() noexcept;

private:
    std::queue<T>           m_queue{};
    std::mutex              m_mut{};
    std::condition_variable m_cond{};
};


template<typename T>
Threadsafe_queue<T>&
Threadsafe_queue<T>::operator=(const Threadsafe_queue<T>& other)
{
    std::lock_guard<std::mutex> lock{ m_mut };

    if (&other == this) {
        return *this;
    }

    m_queue = other.m_queue;
    return *this;
}


template<typename T>
Threadsafe_queue<T>&
Threadsafe_queue<T>::operator=(Threadsafe_queue<T>&& other)
{
    std::lock_guard<std::mutex> lock{ m_mut };

    if (&other == this) {
        return *this;
    }

    m_queue = std::move(other.m_queue);
    return *this;
}


template<typename T>
void
Threadsafe_queue<T>::push(const T& value) noexcept
{
    std::lock_guard<std::mutex> lock{ m_mut };
    m_queue.push(value);

    // Notify wait_and_pop();
    m_cond.notify_one();
}


template<typename T>
void
Threadsafe_queue<T>::push(T&& value) noexcept
{
    std::lock_guard<std::mutex> lock{ m_mut };
    m_queue.push(std::move(value));

    // Notify wait_and_pop();
    m_cond.notify_one();
}


template<typename T>
bool
Threadsafe_queue<T>::try_pop(T& value) noexcept
{
    std::lock_guard<std::mutex> lock{ m_mut };

    // If the queue is empty, return false
    if (m_queue.empty()) {
        return false;
    }

    // Otherwise, pop the value and return true
    value = m_queue.front();
    m_queue.pop();
    return true;
}


template<typename T>
T
Threadsafe_queue<T>::try_pop()
{
    std::lock_guard<std::mutex> lock{ m_mut };

    // If queue is empty, throw exception
    if (m_queue.empty()) {
        throw std::runtime_error{ "try_pop(): Queue is empty" };
    }

    // Otherwise, pop the value and return it
    auto value = m_queue.front();
    m_queue.pop();
    return value;
}


template<typename T>
T
Threadsafe_queue<T>::wait_and_pop() noexcept
{
    std::unique_lock lock{ m_mut };

    // Block until the queue has some value
    m_cond.wait(lock, [this]{ return !m_queue.empty(); });

    // Pop the value and return it
    auto value = m_queue.front();
    m_queue.pop();
    return value;
}


template<typename T>
bool
Threadsafe_queue<T>::empty() noexcept
{
    std::lock_guard<std::mutex> lock{ m_mut };
    
    if (m_queue.empty()) {
        return true;
    }
    return false;
}


template<typename T>
std::size_t
Threadsafe_queue<T>::size() noexcept
{
    std::lock_guard<std::mutex> lock{ m_mut };
    return m_queue.size();
}


/* ============= Thread_vector ============ */
/**
 * Simple class to wrap std::vector<std::thread>
 * Provides functions to push the threads and
 * automatically joins the threads on destruction
 */

class Thread_vector
{
public:
    Thread_vector()=default;

    /**
     * Copying not allowed
     */
    Thread_vector(const Thread_vector&)=delete;
    Thread_vector& operator=(const Thread_vector&)=delete;

    /**
     * Move constructor and operator
     */
    Thread_vector(Thread_vector&& vector)=default;
    Thread_vector& operator=(Thread_vector&& vector)=default;

    /**
     * Constructor to wrap a simple vector of threads
     */
    Thread_vector(std::vector<std::thread>&& vector) noexcept:
        m_vector{ std::move(vector) }
    {}

    /**
     * Destructor joins the threads
     */
    ~Thread_vector();

    /**
     * Pushing in the vector is move-only as
     * threads can't be copied
     */
    void push_back(std::thread&& thread) noexcept;

private:
    std::vector<std::thread> m_vector{};
};


Thread_vector::~Thread_vector()
{
    // Join the threads
    for (auto& thread : m_vector) {
        if (thread.joinable()) {
            thread.join();
        }
    }
}


void
Thread_vector::push_back(std::thread&& thread) noexcept
{
    m_vector.push_back(std::move(thread));
}
/* ============= Threadpool  ============ */
/**
 * Class Threadpool creates a pool of threads
 * and accepts callables to be queued and executed
 * by the threads.
 */
class Threadpool
{
public:
    /**
     * Constructor starts the threads and
     * appends them into the Thread_vector
     */
    Threadpool(const int thread_count=m_DEFAULT_THREAD_COUNT);

    /**
     * Add any generic callable into the tasks queue and
     * return a future associated with it
     */
    template<typename F, typename... Args>
    std::future<std::invoke_result_t<F, Args...>>
    add_task(F&& f, Args&&... args);

private:
    static constexpr int               m_DEFAULT_THREAD_COUNT{ 5 };
    int                                m_thread_count{};

    Thread_vector                      m_thread_vector{};
    Threadsafe_queue<Function_wrapper> m_tasks_queue{};

    void worker_thread();
};


Threadpool::Threadpool(const int thread_count):
    m_thread_count{ thread_count }
{
    if (thread_count <= 0) {
	throw std::runtime_error{ "Thread count must be greater than 0" };
    }

    // Create threads and put them into the vector
    for (int i = 0; i < thread_count; i++) {
	std::thread thread{ &Threadpool::worker_thread, this };
	m_thread_vector.push_back(std::move(thread));
    }
}


template<typename F, typename... Args>
std::future<std::invoke_result_t<F, Args...>>
Threadpool::add_task(F&& f, Args&&... args)
{
    using Return_type = std::invoke_result_t<F, Args...>;

    // Abstract away the argument details
    auto func = std::bind(f, args...);

    // Get the future
    std::packaged_task<Return_type()> packaged_task{ func };
    auto future = packaged_task.get_future();

    // Wrap the packaged task and put into queue
    Function_wrapper task{ std::move(packaged_task) };
    m_tasks_queue.push(std::move(task));

    return future;
}


void
Threadpool::worker_thread()
{
    // Dummy implementation; will update
    while (true) {
	Function_wrapper func{};
	if (m_tasks_queue.try_pop(func)) {
	    func();
	} else {
	    std::this_thread::yield();
	}
    }
}


} // namespace Rs

#ifndef CIRCULAR_BUFFER_HPP
#define CIRCULAR_BUFFER_HPP

#include <vector>
#include <mutex>
#include <condition_variable>

template <typename T>
class CircularBuffer {
public:
    explicit CircularBuffer(size_t size) : buffer(size), max_size(size), head(0), tail(0), count(0) {}

    void push(T item) {
        std::unique_lock<std::mutex> lock(mutex);
        cond_var_full.wait(lock, [this]() { return count < max_size; });

        buffer[head] = std::move(item);
        head = (head + 1) % max_size;
        count++;

        lock.unlock();
        cond_var_empty.notify_one(); 
    }

    T pop() {
        std::unique_lock<std::mutex> lock(mutex);
        cond_var_empty.wait(lock, [this]() { return count > 0; });

        T item = std::move(buffer[tail]);
        tail = (tail + 1) % max_size;
        count--;

        lock.unlock();
        cond_var_full.notify_one(); 
        return item;
    }

private:
    std::vector<T> buffer;
    size_t head;
    size_t tail;
    size_t count;
    size_t max_size;
    std::mutex mutex;
    std::condition_variable cond_var_empty;
    std::condition_variable cond_var_full;
};

#endif
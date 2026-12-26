#include <vector>
#include <thread>
#include <iostream>
#include <atomic>
#include <mutex>
#include <random>
using namespace std;

template <typename T>
class BoundedBlockingQueue
{
    deque<T> queue_;
    size_t capacity_;
    mutable mutex m;
    condition_variable cond;

public:
    explicit BoundedBlockingQueue(size_t capacity) : capacity_(capacity) {}
    void push(const T &value)
    {
        {
            unique_lock g(m);
            while (queue_.size() == capacity_)
            {
                cond.wait(g);
            }
            queue_.push_back(value);
        }
        cond.notify_all();
    }
    T pop()
    {

        unique_lock g(m);
        while (queue_.size() == 0)
        {
            cond.wait(g);
        }
        T value = queue_.front();
        queue_.pop_front();
        g.unlock();
        cond.notify_all();
        return value;
    }
};
int main() {}

/**
 * 线程安全队列和原子操作
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <atomic>
#include <vector>
#include <chrono>
#include <memory>

// ============== 线程安全队列 ==============
template<typename T>
class ThreadSafeQueue {
private:
    std::queue<T> queue_;
    mutable std::mutex mutex_;
    std::condition_variable cv_;
    
public:
    void push(T value) {
        {
            std::lock_guard<std::mutex> lock(mutex_);
            queue_.push(std::move(value));
        }
        cv_.notify_one();
    }
    
    T pop() {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [this] { return !queue_.empty(); });
        
        T value = std::move(queue_.front());
        queue_.pop();
        return value;
    }
    
    bool try_pop(T& value, std::chrono::milliseconds timeout) {
        std::unique_lock<std::mutex> lock(mutex_);
        if (!cv_.wait_for(lock, timeout, [this] { return !queue_.empty(); })) {
            return false;
        }
        
        value = std::move(queue_.front());
        queue_.pop();
        return true;
    }
    
    bool empty() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.empty();
    }
    
    size_t size() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.size();
    }
};

void demo_thread_safe_queue() {
    std::cout << "\n=== 线程安全队列 ===" << std::endl;
    
    ThreadSafeQueue<int> queue;
    std::atomic<bool> done{false};
    
    auto producer = [&]() {
        for (int i = 0; i < 10; i++) {
            queue.push(i);
            std::cout << "生产: " << i << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
        done = true;
    };
    
    auto consumer = [&]() {
        while (!done || !queue.empty()) {
            int value;
            if (queue.try_pop(value, std::chrono::milliseconds(100))) {
                std::cout << "消费: " << value << std::endl;
            }
        }
    };
    
    std::thread p(producer);
    std::thread c(consumer);
    
    p.join();
    c.join();
}


// ============== 原子操作 ==============
void demo_atomic() {
    std::cout << "\n=== 原子操作 ===" << std::endl;
    
    std::atomic<int> counter{0};
    
    auto increment = [&]() {
        for (int i = 0; i < 10000; i++) {
            counter.fetch_add(1, std::memory_order_relaxed);
        }
    };
    
    std::vector<std::thread> threads;
    for (int i = 0; i < 10; i++) {
        threads.emplace_back(increment);
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    std::cout << "counter = " << counter << " (期望: 100000)" << std::endl;
}


// ============== CAS (Compare-And-Swap) ==============
void demo_cas() {
    std::cout << "\n=== CAS (compare_exchange) ===" << std::endl;
    
    std::atomic<int> value{0};
    
    auto try_update = [&]() {
        int expected = 0;
        if (value.compare_exchange_strong(expected, 1)) {
            std::cout << "更新成功: 0 -> 1" << std::endl;
        } else {
            std::cout << "更新失败，当前值: " << expected << std::endl;
        }
    };
    
    std::thread t1(try_update);
    std::thread t2(try_update);
    
    t1.join();
    t2.join();
    
    std::cout << "最终值: " << value << std::endl;
}


// ============== 无锁栈 ==============
template<typename T>
class LockFreeStack {
private:
    struct Node {
        T data;
        Node* next;
        Node(T value) : data(std::move(value)), next(nullptr) {}
    };
    
    std::atomic<Node*> head_{nullptr};
    
public:
    void push(T value) {
        Node* new_node = new Node(std::move(value));
        new_node->next = head_.load();
        
        // CAS 更新 head
        while (!head_.compare_exchange_weak(new_node->next, new_node));
    }
    
    bool pop(T& result) {
        Node* old_head = head_.load();
        
        while (old_head && !head_.compare_exchange_weak(old_head, old_head->next)) {
            // CAS 失败，重试
        }
        
        if (old_head) {
            result = std::move(old_head->data);
            // 注意：这里简化了，实际需要延迟删除
            return true;
        }
        return false;
    }
    
    ~LockFreeStack() {
        T dummy;
        while (pop(dummy));
    }
};

void demo_lock_free_stack() {
    std::cout << "\n=== 无锁栈 ===" << std::endl;
    
    LockFreeStack<int> stack;
    
    auto pusher = [&](int id) {
        for (int i = 0; i < 10; i++) {
            stack.push(id * 10 + i);
        }
    };
    
    std::vector<std::thread> threads;
    for (int i = 0; i < 3; i++) {
        threads.emplace_back(pusher, i);
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    int value;
    int count = 0;
    while (stack.pop(value)) {
        std::cout << value << " ";
        count++;
    }
    std::cout << "\n共弹出 " << count << " 个元素" << std::endl;
}


// ============== 内存序 ==============
void demo_memory_order() {
    std::cout << "\n=== 内存序 ===" << std::endl;
    
    std::atomic<bool> ready{false};
    int data = 0;
    
    auto producer = [&]() {
        data = 42;
        ready.store(true, std::memory_order_release);  // release 保证上面的写操作可见
    };
    
    auto consumer = [&]() {
        while (!ready.load(std::memory_order_acquire));  // acquire 保证看到 release 之前的写
        std::cout << "data = " << data << std::endl;  // 保证看到 42
    };
    
    std::thread p(producer);
    std::thread c(consumer);
    
    p.join();
    c.join();
}


int main() {
    demo_thread_safe_queue();
    demo_atomic();
    demo_cas();
    demo_lock_free_stack();
    demo_memory_order();
    return 0;
}
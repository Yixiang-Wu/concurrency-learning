/**
 * 线程同步机制 - condition_variable, semaphore, barrier
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <chrono>
#include <semaphore>
#include <barrier>
#include <latch>
#include <vector>

// ============== condition_variable ==============
std::queue<int> data_queue;
std::mutex queue_mutex;
std::condition_variable queue_cv;

void producer(int id) {
    for (int i = 0; i < 5; i++) {
        {
            std::lock_guard<std::mutex> lock(queue_mutex);
            data_queue.push(i);
            std::cout << "生产者 " << id << " 生产: " << i << std::endl;
        }
        queue_cv.notify_one();  // 通知一个消费者
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void consumer(int id) {
    while (true) {
        int data;
        {
            std::unique_lock<std::mutex> lock(queue_mutex);
            // 等待条件满足（队列非空）
            queue_cv.wait(lock, [] { return !data_queue.empty(); });
            
            data = data_queue.front();
            data_queue.pop();
        }
        
        if (data == -1) break;  // 结束信号
        
        std::cout << "消费者 " << id << " 消费: " << data << std::endl;
    }
}

void demo_condition_variable() {
    std::cout << "\n=== condition_variable (生产者-消费者) ===" << std::endl;
    
    std::thread p1(producer, 1);
    std::thread p2(producer, 2);
    std::thread c1(consumer, 1);
    std::thread c2(consumer, 2);
    
    p1.join();
    p2.join();
    
    // 发送结束信号
    {
        std::lock_guard<std::mutex> lock(queue_mutex);
        data_queue.push(-1);
        data_queue.push(-1);
    }
    queue_cv.notify_all();
    
    c1.join();
    c2.join();
}


// ============== 有界队列 (生产者-消费者完整版) ==============
template<typename T>
class BoundedBlockingQueue {
private:
    std::queue<T> queue_;
    size_t capacity_;
    std::mutex mutex_;
    std::condition_variable not_full_;
    std::condition_variable not_empty_;
    
public:
    BoundedBlockingQueue(size_t capacity) : capacity_(capacity) {}
    
    void put(T item) {
        std::unique_lock<std::mutex> lock(mutex_);
        not_full_.wait(lock, [this] { return queue_.size() < capacity_; });
        
        queue_.push(item);
        std::cout << "放入: " << item << ", 大小: " << queue_.size() << std::endl;
        
        not_empty_.notify_one();
    }
    
    T take() {
        std::unique_lock<std::mutex> lock(mutex_);
        not_empty_.wait(lock, [this] { return !queue_.empty(); });
        
        T item = queue_.front();
        queue_.pop();
        std::cout << "取出: " << item << ", 大小: " << queue_.size() << std::endl;
        
        not_full_.notify_one();
        return item;
    }
};

void demo_bounded_queue() {
    std::cout << "\n=== 有界阻塞队列 ===" << std::endl;
    
    BoundedBlockingQueue<int> queue(3);
    
    std::thread producer([&queue]() {
        for (int i = 0; i < 10; i++) {
            queue.put(i);
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    });
    
    std::thread consumer([&queue]() {
        for (int i = 0; i < 10; i++) {
            queue.take();
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    });
    
    producer.join();
    consumer.join();
}


// ============== Semaphore (C++20) ==============
#if __cplusplus >= 202002L
std::counting_semaphore<3> semaphore(3);  // 最多 3 个并发

void semaphore_task(int id) {
    semaphore.acquire();
    std::cout << "任务 " << id << " 获取信号量" << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::cout << "任务 " << id << " 释放信号量" << std::endl;
    semaphore.release();
}

void demo_semaphore() {
    std::cout << "\n=== Semaphore (C++20) ===" << std::endl;
    
    std::vector<std::thread> threads;
    for (int i = 0; i < 6; i++) {
        threads.emplace_back(semaphore_task, i);
    }
    
    for (auto& t : threads) {
        t.join();
    }
}
#endif


// ============== Latch (C++20) ==============
#if __cplusplus >= 202002L
void demo_latch() {
    std::cout << "\n=== Latch (C++20) ===" << std::endl;
    
    std::latch start_signal(1);  // 启动信号
    std::latch done_signal(3);   // 完成计数
    
    auto worker = [&](int id) {
        start_signal.wait();  // 等待启动信号
        std::cout << "工作线程 " << id << " 开始" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(100 * id));
        std::cout << "工作线程 " << id << " 完成" << std::endl;
        done_signal.count_down();
    };
    
    std::vector<std::thread> threads;
    for (int i = 0; i < 3; i++) {
        threads.emplace_back(worker, i);
    }
    
    std::cout << "主线程发送启动信号" << std::endl;
    start_signal.count_down();  // 启动所有工作线程
    
    done_signal.wait();  // 等待所有工作线程完成
    std::cout << "所有工作线程完成" << std::endl;
    
    for (auto& t : threads) {
        t.join();
    }
}
#endif


// ============== Barrier (C++20) ==============
#if __cplusplus >= 202002L
void demo_barrier() {
    std::cout << "\n=== Barrier (C++20) ===" << std::endl;
    
    auto on_completion = []() noexcept {
        std::cout << "--- 所有线程到达栅栏 ---" << std::endl;
    };
    
    std::barrier sync_point(3, on_completion);
    
    auto worker = [&](int id) {
        for (int phase = 1; phase <= 2; phase++) {
            std::cout << "线程 " << id << " 阶段 " << phase << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100 * id));
            
            sync_point.arrive_and_wait();  // 等待所有线程到达
        }
    };
    
    std::vector<std::thread> threads;
    for (int i = 0; i < 3; i++) {
        threads.emplace_back(worker, i);
    }
    
    for (auto& t : threads) {
        t.join();
    }
}
#endif


int main() {
    demo_condition_variable();
    demo_bounded_queue();
    
#if __cplusplus >= 202002L
    demo_semaphore();
    demo_latch();
    demo_barrier();
#else
    std::cout << "\n=== C++20 特性不可用 ===" << std::endl;
#endif
    
    return 0;
}
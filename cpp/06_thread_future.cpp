/**
 * Future 和 Promise - async, future, promise, packaged_task
 */

#include <iostream>
#include <future>
#include <thread>
#include <vector>
#include <chrono>

// ============== std::async ==============
int slow_task(int x) {
    std::cout << "任务开始, x=" << x << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(2));
    return x * x;
}

void demo_async() {
    std::cout << "\n=== std::async ===" << std::endl;
    
    // async 启动异步任务，返回 future
    std::future<int> future1 = std::async(std::launch::async, slow_task, 10);
    std::future<int> future2 = std::async(std::launch::async, slow_task, 20);
    
    std::cout << "任务已提交，做其他事..." << std::endl;
    
    // get() 阻塞等待结果
    int result1 = future1.get();
    int result2 = future2.get();
    
    std::cout << "结果: " << result1 << ", " << result2 << std::endl;
}


// ============== std::promise ==============
void promise_worker(std::promise<int>& prom) {
    std::this_thread::sleep_for(std::chrono::seconds(1));
    prom.set_value(42);  // 设置结果
}

void demo_promise() {
    std::cout << "\n=== std::promise ===" << std::endl;
    
    std::promise<int> prom;
    std::future<int> future = prom.get_future();  // 获取关联的 future
    
    std::thread t(promise_worker, std::ref(prom));
    
    int result = future.get();  // 等待结果
    std::cout << "结果: " << result << std::endl;
    
    t.join();
}


// ============== promise 异常 ==============
void promise_may_fail(std::promise<int>& prom, bool should_fail) {
    try {
        if (should_fail) {
            throw std::runtime_error("故意失败");
        }
        prom.set_value(100);
    } catch (...) {
        prom.set_exception(std::current_exception());  // 传递异常
    }
}

void demo_promise_exception() {
    std::cout << "\n=== promise 异常 ===" << std::endl;
    
    std::promise<int> prom;
    std::future<int> future = prom.get_future();
    
    std::thread t(promise_may_fail, std::ref(prom), true);
    
    try {
        int result = future.get();
        std::cout << "结果: " << result << std::endl;
    } catch (const std::exception& e) {
        std::cout << "捕获异常: " << e.what() << std::endl;
    }
    
    t.join();
}


// ============== packaged_task ==============
int compute(int x) {
    std::this_thread::sleep_for(std::chrono::seconds(1));
    return x * 2;
}

void demo_packaged_task() {
    std::cout << "\n=== packaged_task ===" << std::endl;
    
    std::packaged_task<int(int)> task(compute);
    std::future<int> future = task.get_future();
    
    // 在新线程中执行
    std::thread t(std::move(task), 21);
    
    int result = future.get();
    std::cout << "结果: " << result << std::endl;
    
    t.join();
}


// ============== 等待策略 ==============
void demo_wait_for() {
    std::cout << "\n=== wait_for ===" << std::endl;
    
    std::future<int> future = std::async(std::launch::async, []() {
        std::this_thread::sleep_for(std::chrono::seconds(3));
        return 42;
    });
    
    while (true) {
        auto status = future.wait_for(std::chrono::milliseconds(500));
        
        if (status == std::future_status::ready) {
            std::cout << "任务完成: " << future.get() << std::endl;
            break;
        } else if (status == std::future_status::timeout) {
            std::cout << "等待中..." << std::endl;
        } else if (status == std::future_status::deferred) {
            std::cout << "任务延迟执行" << std::endl;
            break;
        }
    }
}


// ============== shared_future ==============
void demo_shared_future() {
    std::cout << "\n=== shared_future ===" << std::endl;
    
    std::promise<int> prom;
    std::shared_future<int> sf = prom.get_future().share();
    
    // 多个线程可以共享同一个 future
    auto worker = [sf](int id) {
        int value = sf.get();  // 可以多次调用
        std::cout << "线程 " << id << " 获取: " << value << std::endl;
    };
    
    std::thread t1(worker, 1);
    std::thread t2(worker, 2);
    std::thread t3(worker, 3);
    
    prom.set_value(42);
    
    t1.join();
    t2.join();
    t3.join();
}


int main() {
    demo_async();
    demo_promise();
    demo_promise_exception();
    demo_packaged_task();
    demo_wait_for();
    demo_shared_future();
    return 0;
}
/**
 * 线程基础 - std::thread
 */

#include <iostream>
#include <thread>
#include <vector>
#include <chrono>

// ============== 基本线程 ==============
void worker(std::string name, int seconds) {
    std::cout << "[" << std::this_thread::get_id() << "] 开始 " << name << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(seconds));
    std::cout << "[" << std::this_thread::get_id() << "] 完成 " << name << std::endl;
}

void demo_basic_thread() {
    std::cout << "\n=== 基本线程 ===" << std::endl;
    
    std::thread t1(worker, "任务A", 2);
    std::thread t2(worker, "任务B", 1);
    std::thread t3(worker, "任务C", 3);
    
    t1.join();
    t2.join();
    t3.join();
    
    std::cout << "所有线程完成" << std::endl;
}


// ============== Lambda 线程 ==============
void demo_lambda_thread() {
    std::cout << "\n=== Lambda 线程 ===" << std::endl;
    
    int counter = 0;
    
    std::thread t([&counter]() {
        for (int i = 0; i < 5; i++) {
            counter++;
            std::cout << "计数: " << counter << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
    });
    
    t.join();
    std::cout << "最终计数: " << counter << std::endl;
}


// ============== 线程容器 ==============
void demo_thread_vector() {
    std::cout << "\n=== 线程容器 ===" << std::endl;
    
    std::vector<std::thread> threads;
    
    for (int i = 0; i < 5; i++) {
        threads.emplace_back([i]() {
            std::cout << "线程 " << i << " 运行中" << std::endl;
            std::this_thread::sleep_for(std::chrono::milliseconds(100 * i));
        });
    }
    
    for (auto& t : threads) {
        t.join();
    }
}


// ============== detach ==============
void demo_detach() {
    std::cout << "\n=== detach ===" << std::endl;
    
    std::thread t([]() {
        std::cout << "分离线程开始" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "分离线程结束" << std::endl;
    });
    
    t.detach();  // 分离线程，不再需要 join
    std::cout << "主线程继续..." << std::endl;
    
    std::this_thread::sleep_for(std::chrono::seconds(2));  // 等待分离线程完成
}


// ============== 线程属性 ==============
void demo_thread_hardware() {
    std::cout << "\n=== 线程属性 ===" << std::endl;
    
    std::cout << "硬件并发数: " << std::thread::hardware_concurrency() << std::endl;
    std::cout << "主线程 ID: " << std::this_thread::get_id() << std::endl;
}


int main() {
    demo_basic_thread();
    demo_lambda_thread();
    demo_thread_vector();
    demo_detach();
    demo_thread_hardware();
    return 0;
}
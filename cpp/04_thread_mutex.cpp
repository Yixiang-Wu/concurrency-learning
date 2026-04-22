/**
 * 线程同步机制 - mutex, lock_guard, unique_lock, scoped_lock
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <chrono>

// ============== mutex ==============
int counter = 0;
std::mutex counter_mutex;

void unsafe_increment() {
    for (int i = 0; i < 10000; i++) {
        counter++;  // 不安全！
    }
}

void demo_race_condition() {
    std::cout << "\n=== 竞态条件 ===" << std::endl;
    
    counter = 0;
    std::vector<std::thread> threads;
    
    for (int i = 0; i < 10; i++) {
        threads.emplace_back(unsafe_increment);
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    std::cout << "counter = " << counter << " (期望: 100000)" << std::endl;
}


void safe_increment() {
    for (int i = 0; i < 10000; i++) {
        counter_mutex.lock();
        counter++;
        counter_mutex.unlock();
    }
}

void demo_mutex_basic() {
    std::cout << "\n=== mutex 基本用法 ===" << std::endl;
    
    counter = 0;
    std::vector<std::thread> threads;
    
    for (int i = 0; i < 10; i++) {
        threads.emplace_back(safe_increment);
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    std::cout << "counter = " << counter << " (期望: 100000)" << std::endl;
}


// ============== lock_guard ==============
void lock_guard_increment() {
    for (int i = 0; i < 10000; i++) {
        std::lock_guard<std::mutex> lock(counter_mutex);  // RAII
        counter++;
    }  // 自动解锁
}

void demo_lock_guard() {
    std::cout << "\n=== lock_guard ===" << std::endl;
    
    counter = 0;
    std::vector<std::thread> threads;
    
    for (int i = 0; i < 10; i++) {
        threads.emplace_back(lock_guard_increment);
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    std::cout << "counter = " << counter << " (期望: 100000)" << std::endl;
}


// ============== unique_lock ==============
void demo_unique_lock() {
    std::cout << "\n=== unique_lock ===" << std::endl;
    
    std::mutex mtx;
    
    {
        std::unique_lock<std::mutex> lock(mtx);
        std::cout << "锁已获取" << std::endl;
        
        // 可以手动解锁
        lock.unlock();
        std::cout << "手动解锁" << std::endl;
        
        // 可以重新锁定
        lock.lock();
        
        // 可以转移所有权
        std::unique_lock<std::mutex> lock2 = std::move(lock);
        
    }  // lock2 自动解锁
}


// ============== 死锁 ==============
std::mutex mtx1, mtx2;

void dead_lock_prone(int id) {
    std::lock_guard<std::mutex> lock1(mtx1);
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
    std::lock_guard<std::mutex> lock2(mtx2);  // 可能死锁！
    std::cout << "线程 " << id << " 完成" << std::endl;
}

void demo_deadlock_risk() {
    std::cout << "\n=== 死锁风险 ===" << std::endl;
    std::cout << "（跳过实际死锁演示）" << std::endl;
    // 实际运行可能死锁，所以注释掉
    // std::thread t1(dead_lock_prone, 1);
    // std::thread t2([]() { std::lock_guard<...> lock2(mtx2); ... std::lock_guard<...> lock1(mtx1); });
}


// ============== std::lock (避免死锁) ==============
void safe_double_lock(int id) {
    std::unique_lock<std::mutex> lock1(mtx1, std::defer_lock);
    std::unique_lock<std::mutex> lock2(mtx2, std::defer_lock);
    
    std::lock(lock1, lock2);  // 原子地获取两个锁，避免死锁
    
    std::cout << "线程 " << id << " 安全获取两个锁" << std::endl;
}

void demo_std_lock() {
    std::cout << "\n=== std::lock 避免死锁 ===" << std::endl;
    
    std::thread t1(safe_double_lock, 1);
    std::thread t2(safe_double_lock, 2);
    
    t1.join();
    t2.join();
}


// ============== scoped_lock (C++17) ==============
void scoped_lock_demo(int id) {
    std::scoped_lock lock(mtx1, mtx2);  // 自动获取多个锁，避免死锁
    std::cout << "线程 " << id << " 使用 scoped_lock" << std::endl;
}

void demo_scoped_lock() {
    std::cout << "\n=== scoped_lock (C++17) ===" << std::endl;
    
    std::thread t1(scoped_lock_demo, 1);
    std::thread t2(scoped_lock_demo, 2);
    
    t1.join();
    t2.join();
}


int main() {
    demo_race_condition();
    demo_mutex_basic();
    demo_lock_guard();
    demo_unique_lock();
    demo_deadlock_risk();
    demo_std_lock();
    demo_scoped_lock();
    return 0;
}
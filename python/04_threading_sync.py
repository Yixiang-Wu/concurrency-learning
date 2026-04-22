#!/usr/bin/env python3
"""
线程同步机制 - Lock, RLock, Semaphore, Event, Condition, Barrier
"""

import time
import threading
from collections import deque


# ============== Lock (互斥锁) ==============
class Counter:
    """线程安全的计数器"""
    def __init__(self):
        self._value = 0
        self._lock = threading.Lock()
    
    def increment(self):
        with self._lock:  # 自动获取和释放锁
            self._value += 1
    
    @property
    def value(self):
        with self._lock:
            return self._value


def demo_lock():
    """Lock: 最基本的互斥锁"""
    print("\n=== Lock ===")
    
    counter = Counter()
    
    def increment_many():
        for _ in range(10000):
            counter.increment()
    
    threads = [threading.Thread(target=increment_many) for _ in range(10)]
    for t in threads:
        t.start()
    for t in threads:
        t.join()
    
    print(f"counter = {counter.value} (期望: 100000)")


# ============== RLock (可重入锁) ==============
class RLockDemo:
    """RLock: 同一线程可多次获取锁"""
    def __init__(self):
        self._lock = threading.RLock()
    
    def outer(self):
        with self._lock:
            print("outer 获取锁")
            self.inner()  # 同一线程再次获取锁，Lock 会死锁，RLock 不会
    
    def inner(self):
        with self._lock:
            print("inner 获取锁（重入）")


def demo_rlock():
    """RLock: 可重入锁"""
    print("\n=== RLock ===")
    
    obj = RLockDemo()
    obj.outer()


# ============== Semaphore (信号量) ==============
def demo_semaphore():
    """Semaphore: 限制并发数量"""
    print("\n=== Semaphore ===")
    
    # 限制最多 3 个线程同时访问
    semaphore = threading.Semaphore(3)
    
    def limited_worker(name: str):
        with semaphore:
            print(f"{name} 获取信号量，开始工作")
            time.sleep(1)
            print(f"{name} 释放信号量")
    
    threads = [threading.Thread(target=limited_worker, args=(f"线程{i}",)) for i in range(6)]
    for t in threads:
        t.start()
    for t in threads:
        t.join()


# ============== Event (事件) ==============
def demo_event():
    """Event: 线程间通知"""
    print("\n=== Event ===")
    
    event = threading.Event()
    
    def waiter(name: str):
        print(f"{name} 等待事件...")
        event.wait()  # 阻塞直到事件被设置
        print(f"{name} 收到事件，继续执行")
    
    threads = [threading.Thread(target=waiter, args=(f"等待者{i}",)) for i in range(3)]
    for t in threads:
        t.start()
    
    time.sleep(1)
    print("主线程设置事件")
    event.set()  # 唤醒所有等待的线程
    
    for t in threads:
        t.join()


# ============== Condition (条件变量) ==============
class BoundedBlockingQueue:
    """生产者-消费者队列，使用 Condition"""
    def __init__(self, capacity: int):
        self._queue = deque()
        self._capacity = capacity
        self._condition = threading.Condition()
    
    def put(self, item):
        with self._condition:
            # 队列满时等待
            while len(self._queue) >= self._capacity:
                print("队列满，等待消费者...")
                self._condition.wait()  # 释放锁并等待
            
            self._queue.append(item)
            print(f"生产: {item}, 队列大小: {len(self._queue)}")
            self._condition.notify()  # 通知一个等待的消费者
    
    def get(self):
        with self._condition:
            # 队列空时等待
            while not self._queue:
                print("队列空，等待生产者...")
                self._condition.wait()  # 释放锁并等待
            
            item = self._queue.popleft()
            print(f"消费: {item}, 队列大小: {len(self._queue)}")
            self._condition.notify()  # 通知一个等待的生产者
            return item


def demo_condition():
    """Condition: 生产者-消费者模型"""
    print("\n=== Condition (生产者-消费者) ===")
    
    queue = BoundedBlockingQueue(capacity=3)
    
    def producer():
        for i in range(5):
            time.sleep(0.2)
            queue.put(f"商品-{i}")
    
    def consumer():
        for _ in range(5):
            time.sleep(0.3)
            queue.get()
    
    p = threading.Thread(target=producer)
    c = threading.Thread(target=consumer)
    
    p.start()
    c.start()
    p.join()
    c.join()


# ============== Barrier (栅栏) ==============
def demo_barrier():
    """Barrier: 等待所有线程到达后一起继续"""
    print("\n=== Barrier ===")
    
    # 3 个线程都到达后才继续
    barrier = threading.Barrier(3)
    
    def phase_worker(name: str):
        print(f"{name} 第一阶段")
        time.sleep(0.5 * hash(name) % 3)  # 随机延迟
        barrier.wait()  # 等待其他线程
        print(f"{name} 第二阶段（所有线程都到达后）")
    
    threads = [threading.Thread(target=phase_worker, args=(f"线程{i}",)) for i in range(3)]
    for t in threads:
        t.start()
    for t in threads:
        t.join()


if __name__ == "__main__":
    demo_lock()
    demo_rlock()
    demo_semaphore()
    demo_event()
    demo_condition()
    demo_barrier()
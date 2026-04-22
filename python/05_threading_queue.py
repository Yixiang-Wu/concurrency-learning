#!/usr/bin/env python3
"""
线程安全队列 - Queue, LifoQueue, PriorityQueue
"""

import time
import threading
import queue
from dataclasses import dataclass, field
from typing import Any


# ============== 基本队列 ==============
def demo_basic_queue():
    """FIFO 队列"""
    print("\n=== Queue (FIFO) ===")
    
    q = queue.Queue(maxsize=5)  # 有界队列
    
    def producer():
        for i in range(10):
            q.put(i, block=True, timeout=1)  # 队列满时阻塞
            print(f"生产: {i}")
    
    def consumer():
        for _ in range(10):
            item = q.get(block=True, timeout=2)  # 队列空时阻塞
            print(f"消费: {item}")
            q.task_done()  # 标记任务完成
    
    p = threading.Thread(target=producer)
    c = threading.Thread(target=consumer)
    p.start()
    c.start()
    p.join()
    c.join()
    
    q.join()  # 等待所有任务完成


# ============== LIFO 队列 ==============
def demo_lifo_queue():
    """LIFO 队列（栈）"""
    print("\n=== LifoQueue ===")
    
    q = queue.LifoQueue()
    
    for i in range(3):
        q.put(i)
    
    while not q.empty():
        print(f"取出: {q.get()}")  # 2, 1, 0（后进先出）


# ============== 优先级队列 ==============
@dataclass(order=True)
class PriorityItem:
    """优先级队列元素"""
    priority: int
    data: Any = field(compare=False)


def demo_priority_queue():
    """优先级队列"""
    print("\n=== PriorityQueue ===")
    
    q = queue.PriorityQueue()
    
    q.put(PriorityItem(3, "低优先级"))
    q.put(PriorityItem(1, "高优先级"))
    q.put(PriorityItem(2, "中优先级"))
    
    while not q.empty():
        item = q.get()
        print(f"取出: {item.data} (优先级: {item.priority})")
    # 输出顺序: 高优先级, 中优先级, 低优先级


# ============== 生产者-消费者完整示例 ==============
def producer_consumer_demo():
    """完整的生产者-消费者示例"""
    print("\n=== 生产者-消费者完整示例 ===")
    
    q = queue.Queue()
    stop_event = threading.Event()
    
    def producer(name: str, count: int):
        for i in range(count):
            if stop_event.is_set():
                break
            item = f"{name}-商品{i}"
            q.put(item)
            print(f"[{name}] 生产: {item}")
            time.sleep(0.1)
        print(f"[{name}] 生产完成")
    
    def consumer(name: str):
        while not stop_event.is_set() or not q.empty():
            try:
                item = q.get(timeout=0.5)
                print(f"[{name}] 消费: {item}")
                q.task_done()
            except queue.Empty:
                continue
        print(f"[{name}] 消费完成")
    
    # 启动生产者
    producers = [
        threading.Thread(target=producer, args=(f"P{i}", 5))
        for i in range(2)
    ]
    for t in producers:
        t.start()
    
    # 启动消费者
    consumers = [
        threading.Thread(target=consumer, args=(f"C{i}",))
        for i in range(3)
    ]
    for t in consumers:
        t.start()
    
    # 等待生产者完成
    for t in producers:
        t.join()
    
    # 等待队列清空
    q.join()
    
    # 通知消费者退出
    stop_event.set()
    for t in consumers:
        t.join()
    
    print("所有任务完成")


if __name__ == "__main__":
    demo_basic_queue()
    demo_lifo_queue()
    demo_priority_queue()
    producer_consumer_demo()
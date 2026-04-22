#!/usr/bin/env python3
"""
协程同步机制 - Lock, Event, Condition, Semaphore, Queue
"""

import asyncio


# ============== 异步锁 ==============
class AsyncCounter:
    """线程安全的异步计数器"""
    def __init__(self):
        self._value = 0
        self._lock = asyncio.Lock()
    
    async def increment(self):
        async with self._lock:
            self._value += 1
    
    @property
    def value(self):
        return self._value


async def demo_lock():
    """asyncio.Lock"""
    print("\n=== asyncio.Lock ===")
    
    counter = AsyncCounter()
    
    async def increment_many():
        for _ in range(1000):
            await counter.increment()
    
    await asyncio.gather(*[increment_many() for _ in range(10)])
    print(f"counter = {counter.value} (期望: 10000)")


# ============== 异步事件 ==============
async def demo_event():
    """asyncio.Event"""
    print("\n=== asyncio.Event ===")
    
    event = asyncio.Event()
    
    async def waiter(name: str):
        print(f"{name} 等待事件...")
        await event.wait()  # 阻塞直到事件被设置
        print(f"{name} 收到事件")
    
    # 启动等待者
    tasks = [asyncio.create_task(waiter(f"W{i}")) for i in range(3)]
    
    await asyncio.sleep(1)
    print("设置事件")
    event.set()  # 唤醒所有等待者
    
    await asyncio.gather(*tasks)


# ============== 异步条件变量 ==============
class AsyncBoundedQueue:
    """异步有界队列"""
    def __init__(self, capacity: int):
        self._queue = []
        self._capacity = capacity
        self._condition = asyncio.Condition()
    
    async def put(self, item):
        async with self._condition:
            while len(self._queue) >= self._capacity:
                await self._condition.wait()
            self._queue.append(item)
            print(f"生产: {item}, 队列: {self._queue}")
            self._condition.notify()
    
    async def get(self):
        async with self._condition:
            while not self._queue:
                await self._condition.wait()
            item = self._queue.pop(0)
            print(f"消费: {item}, 队列: {self._queue}")
            self._condition.notify()
            return item


async def demo_condition():
    """asyncio.Condition"""
    print("\n=== asyncio.Condition ===")
    
    queue = AsyncBoundedQueue(3)
    
    async def producer():
        for i in range(5):
            await queue.put(f"商品-{i}")
            await asyncio.sleep(0.1)
    
    async def consumer():
        for _ in range(5):
            await queue.get()
            await asyncio.sleep(0.2)
    
    await asyncio.gather(producer(), consumer())


# ============== 异步信号量 ==============
async def demo_semaphore():
    """asyncio.Semaphore"""
    print("\n=== asyncio.Semaphore ===")
    
    semaphore = asyncio.Semaphore(3)  # 最多 3 个并发
    
    async def limited_task(name: str):
        async with semaphore:
            print(f"{name} 获取信号量")
            await asyncio.sleep(1)
            print(f"{name} 释放信号量")
    
    await asyncio.gather(*[limited_task(f"任务{i}") for i in range(6)])


# ============== 异步队列 ==============
async def demo_queue():
    """asyncio.Queue"""
    print("\n=== asyncio.Queue ===")
    
    queue = asyncio.Queue(maxsize=5)
    
    async def producer():
        for i in range(10):
            await queue.put(i)  # 队列满时阻塞
            print(f"生产: {i}")
            await asyncio.sleep(0.1)
    
    async def consumer():
        for _ in range(10):
            item = await queue.get()  # 队列空时阻塞
            print(f"消费: {item}")
            queue.task_done()
    
    await asyncio.gather(producer(), consumer())
    await queue.join()


# ============== 优先级队列 ==============
async def demo_priority_queue():
    """asyncio.PriorityQueue"""
    print("\n=== asyncio.PriorityQueue ===")
    
    queue = asyncio.PriorityQueue()
    
    # 放入带优先级的元素 (优先级, 值)
    await queue.put((3, "低优先级"))
    await queue.put((1, "高优先级"))
    await queue.put((2, "中优先级"))
    
    while not queue.empty():
        priority, value = await queue.get()
        print(f"取出: {value} (优先级: {priority})")


if __name__ == "__main__":
    asyncio.run(demo_lock())
    asyncio.run(demo_event())
    asyncio.run(demo_condition())
    asyncio.run(demo_semaphore())
    asyncio.run(demo_queue())
    asyncio.run(demo_priority_queue())
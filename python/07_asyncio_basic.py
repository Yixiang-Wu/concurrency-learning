#!/usr/bin/env python3
"""
协程基础 - async/await
"""

import time
import asyncio


# ============== 基本协程 ==============
async def say_hello(name: str, delay: int):
    """异步函数"""
    print(f"开始: {name}")
    await asyncio.sleep(delay)  # 非阻塞等待，让出控制权
    print(f"完成: {name}")
    return f"{name} 的结果"


async def demo_basic():
    """基本协程"""
    print("\n=== 基本协程 ===")
    
    # 顺序执行（非并发）
    result1 = await say_hello("A", 1)
    result2 = await say_hello("B", 1)
    print(f"结果: {result1}, {result2}")
    # 总耗时约 2 秒


# ============== 并发执行 ==============
async def demo_concurrent():
    """并发执行多个协程"""
    print("\n=== 并发执行 ===")
    
    # asyncio.gather: 并发执行，返回结果列表
    results = await asyncio.gather(
        say_hello("A", 2),
        say_hello("B", 1),
        say_hello("C", 3),
    )
    print(f"结果: {results}")
    # 总耗时约 3 秒（取决于最长的）


# ============== asyncio.create_task ==============
async def demo_create_task():
    """创建 Task（后台运行）"""
    print("\n=== create_task ===")
    
    # 创建任务，立即开始执行
    task1 = asyncio.create_task(say_hello("A", 2))
    task2 = asyncio.create_task(say_hello("B", 1))
    
    print("任务已创建，做其他事...")
    await asyncio.sleep(0.5)
    print("其他事做完了")
    
    # 等待任务完成
    await task1
    await task2


# ============== asyncio.wait ==============
async def demo_wait():
    """等待多个任务"""
    print("\n=== asyncio.wait ===")
    
    tasks = [
        asyncio.create_task(say_hello(f"T{i}", i))
        for i in range(1, 4)
    ]
    
    # 等待所有完成
    done, pending = await asyncio.wait(tasks)
    print(f"完成: {len(done)}, 待处理: {len(pending)}")


# ============== 超时 ==============
async def demo_timeout():
    """超时处理"""
    print("\n=== 超时 ===")
    
    try:
        # asyncio.wait_for: 设置超时
        result = await asyncio.wait_for(
            say_hello("慢任务", 5),
            timeout=2
        )
        print(f"结果: {result}")
    except asyncio.TimeoutError:
        print("任务超时")


# ============== 取消任务 ==============
async def demo_cancel():
    """取消任务"""
    print("\n=== 取消任务 ===")
    
    task = asyncio.create_task(say_hello("可取消任务", 5))
    
    await asyncio.sleep(1)
    task.cancel()  # 取消任务
    
    try:
        await task
    except asyncio.CancelledError:
        print("任务被取消")


# ============== 异常处理 ==============
async def may_fail(name: str):
    """可能失败的协程"""
    await asyncio.sleep(1)
    if name == "fail":
        raise ValueError("故意失败")
    return f"{name} 成功"


async def demo_exception():
    """协程异常处理"""
    print("\n=== 异常处理 ===")
    
    try:
        results = await asyncio.gather(
            may_fail("ok"),
            may_fail("fail"),  # 这个会抛异常
            may_fail("ok2"),
            return_exceptions=True  # 不抛异常，返回异常对象
        )
        for r in results:
            if isinstance(r, Exception):
                print(f"异常: {r}")
            else:
                print(f"结果: {r}")
    except ValueError as e:
        print(f"捕获异常: {e}")


# ============== 异步上下文管理器 ==============
class AsyncContext:
    """异步上下文管理器"""
    async def __aenter__(self):
        print("进入异步上下文")
        await asyncio.sleep(0.1)
        return self
    
    async def __aexit__(self, exc_type, exc_val, exc_tb):
        print("退出异步上下文")
        await asyncio.sleep(0.1)


async def demo_async_context():
    """异步上下文管理器"""
    print("\n=== 异步上下文管理器 ===")
    
    async with AsyncContext() as ctx:
        print("在上下文中")
        await asyncio.sleep(0.1)


# ============== 异步迭代器 ==============
class AsyncCounter:
    """异步迭代器"""
    def __init__(self, limit: int):
        self.limit = limit
        self.count = 0
    
    def __aiter__(self):
        return self
    
    async def __anext__(self):
        if self.count >= self.limit:
            raise StopAsyncIteration
        self.count += 1
        await asyncio.sleep(0.1)
        return self.count


async def demo_async_iterator():
    """异步迭代器"""
    print("\n=== 异步迭代器 ===")
    
    async for i in AsyncCounter(3):
        print(f"计数: {i}")


if __name__ == "__main__":
    # 运行协程
    asyncio.run(demo_basic())
    asyncio.run(demo_concurrent())
    asyncio.run(demo_create_task())
    asyncio.run(demo_wait())
    asyncio.run(demo_timeout())
    asyncio.run(demo_cancel())
    asyncio.run(demo_exception())
    asyncio.run(demo_async_context())
    asyncio.run(demo_async_iterator())
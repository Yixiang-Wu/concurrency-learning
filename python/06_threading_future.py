#!/usr/bin/env python3
"""
Future 和异步任务 - concurrent.futures
"""

import time
import threading
from concurrent.futures import Future, ThreadPoolExecutor, ProcessPoolExecutor, as_completed, wait, FIRST_COMPLETED


# ============== Future 基础 ==============
def slow_task(name: str, seconds: int) -> str:
    """模拟耗时任务"""
    print(f"[{threading.current_thread().name}] 开始 {name}")
    time.sleep(seconds)
    return f"{name} 完成"


def demo_future_basic():
    """Future 基本用法"""
    print("\n=== Future 基础 ===")
    
    future = Future()
    
    # 设置结果（通常由执行器设置）
    def set_result():
        time.sleep(1)
        future.set_result("结果值")
    
    threading.Thread(target=set_result, daemon=True).start()
    
    print("等待结果...")
    result = future.result(timeout=2)  # 阻塞等待
    print(f"结果: {result}")


# ============== ThreadPoolExecutor ==============
def demo_thread_pool_executor():
    """线程池执行器"""
    print("\n=== ThreadPoolExecutor ===")
    
    with ThreadPoolExecutor(max_workers=3) as executor:
        # submit 返回 Future
        future1 = executor.submit(slow_task, "任务A", 2)
        future2 = executor.submit(slow_task, "任务B", 1)
        
        # 可以做其他事...
        print("任务已提交")
        
        # 检查状态
        print(f"future1 完成? {future1.done()}")
        
        # 获取结果（阻塞）
        print(f"结果: {future1.result()}")
        print(f"结果: {future2.result()}")


# ============== ProcessPoolExecutor ==============
def cpu_task(n: int) -> int:
    """CPU 密集任务"""
    return sum(i * i for i in range(n))


def demo_process_pool_executor():
    """进程池执行器（绑开 GIL）"""
    print("\n=== ProcessPoolExecutor ===")
    
    with ProcessPoolExecutor(max_workers=4) as executor:
        results = list(executor.map(cpu_task, [100000] * 4))
        print(f"结果: {results}")


# ============== as_completed ==============
def demo_as_completed():
    """按完成顺序获取结果"""
    print("\n=== as_completed ===")
    
    with ThreadPoolExecutor(max_workers=3) as executor:
        futures = {
            executor.submit(slow_task, f"任务{i}", 3 - i): i
            for i in range(3)
        }
        
        # 按完成顺序（不是提交顺序）获取结果
        for future in as_completed(futures):
            task_id = futures[future]
            result = future.result()
            print(f"任务 {task_id} 完成: {result}")


# ============== wait ==============
def demo_wait():
    """等待多个 Future"""
    print("\n=== wait ===")
    
    with ThreadPoolExecutor(max_workers=3) as executor:
        futures = [executor.submit(slow_task, f"任务{i}", i + 1) for i in range(3)]
        
        # 等待所有完成
        done, not_done = wait(futures)
        print(f"完成: {len(done)}, 未完成: {len(not_done)}")
        
        # 等待任意一个完成
        futures2 = [executor.submit(slow_task, f"任务{i}", i + 1) for i in range(3)]
        done, not_done = wait(futures2, return_when=FIRST_COMPLETED)
        print(f"第一个完成: {len(done)}")
        
        # 取消未完成的任务
        for f in not_done:
            f.cancel()


# ============== 回调函数 ==============
def demo_callback():
    """Future 回调"""
    print("\n=== Future 回调 ===")
    
    def on_done(future):
        """任务完成时调用"""
        print(f"回调: {future.result()}")
    
    with ThreadPoolExecutor(max_workers=1) as executor:
        future = executor.submit(slow_task, "回调任务", 1)
        future.add_done_callback(on_done)
        print("回调已注册，继续做其他事...")
        time.sleep(2)


# ============== 超时和异常处理 ==============
def may_fail(should_fail: bool) -> str:
    """可能失败的任务"""
    time.sleep(1)
    if should_fail:
        raise ValueError("故意失败")
    return "成功"


def demo_exception_handling():
    """异常处理"""
    print("\n=== 异常处理 ===")
    
    with ThreadPoolExecutor(max_workers=2) as executor:
        future_success = executor.submit(may_fail, False)
        future_fail = executor.submit(may_fail, True)
        
        # 成功的结果
        print(f"成功: {future_success.result()}")
        
        # 失败的结果
        try:
            future_fail.result()
        except ValueError as e:
            print(f"捕获异常: {e}")


if __name__ == "__main__":
    demo_future_basic()
    demo_thread_pool_executor()
    demo_process_pool_executor()
    demo_as_completed()
    demo_wait()
    demo_callback()
    demo_exception_handling()
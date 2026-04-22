#!/usr/bin/env python3
"""
线程基础 - 创建线程、线程池
"""

import time
import threading
from concurrent.futures import ThreadPoolExecutor, as_completed


def worker(name: str, seconds: int):
    """线程执行的任务"""
    print(f"[{threading.current_thread().name}] 开始 {name}")
    time.sleep(seconds)
    print(f"[{threading.current_thread().name}] 完成 {name}")
    return f"{name} 结果"


def demo_thread():
    """方式1: threading.Thread"""
    print("\n=== threading.Thread ===")
    
    threads = [
        threading.Thread(target=worker, args=(f"任务{i}", i), name=f"Thread-{i}")
        for i in range(1, 4)
    ]
    
    for t in threads:
        t.start()
    
    for t in threads:
        t.join()
    
    print("所有线程完成")


def demo_thread_pool():
    """方式2: ThreadPoolExecutor"""
    print("\n=== ThreadPoolExecutor ===")
    
    with ThreadPoolExecutor(max_workers=3, thread_name_prefix="Pool") as executor:
        # submit: 提交单个任务，返回 Future
        futures = [executor.submit(worker, f"任务{i}", i) for i in range(1, 4)]
        
        # as_completed: 按完成顺序获取结果
        for future in as_completed(futures):
            result = future.result()
            print(f"获取结果: {result}")
    
    # map: 批量提交，按顺序返回结果
    with ThreadPoolExecutor(max_workers=2) as executor:
        results = list(executor.map(lambda x: x * x, range(5)))
        print(f"map 结果: {results}")


# ============== 守护线程 ==============
def daemon_task():
    """守护线程：后台运行，主线程结束时自动终止"""
    for i in range(10):
        print(f"守护线程: {i}")
        time.sleep(0.5)


def demo_daemon():
    """守护线程"""
    print("\n=== 守护线程 ===")
    
    t = threading.Thread(target=daemon_task, daemon=True)  # 设置为守护线程
    t.start()
    
    time.sleep(2)  # 主线程只跑 2 秒
    print("主线程结束，守护线程会被强制终止")


if __name__ == "__main__":
    demo_thread()
    demo_thread_pool()
    demo_daemon()
#!/usr/bin/env python3
"""
进程基础 - 创建进程、进程池
"""

import os
import time
from multiprocessing import Process, Pool, current_process


def worker(name: str, seconds: int):
    """子进程执行的任务"""
    print(f"[{current_process().name}] PID={os.getpid()}, 开始 {name}")
    time.sleep(seconds)
    print(f"[{current_process().name}] PID={os.getpid()}, 完成 {name}")


def demo_fork():
    """方式1: os.fork() - 仅 Linux/macOS"""
    print("\n=== os.fork() ===")
    
    try:
        pid = os.fork()
        
        if pid == 0:
            # 子进程
            print(f"子进程: PID={os.getpid()}, 父PID={os.getppid()}")
            time.sleep(1)
            print("子进程退出")
            os._exit(0)
        else:
            # 父进程
            print(f"父进程: PID={os.getpid()}, 子进程PID={pid}")
            os.wait()  # 等待子进程结束
            print("父进程退出")
    except AttributeError:
        print("os.fork() 在 Windows 上不可用")


def demo_process():
    """方式2: multiprocessing.Process - 跨平台"""
    print("\n=== multiprocessing.Process ===")
    
    processes = [
        Process(target=worker, args=(f"任务{i}", i), name=f"Worker-{i}")
        for i in range(1, 4)
    ]
    
    for p in processes:
        p.start()
    
    for p in processes:
        p.join()
    
    print("所有进程完成")


def cpu_intensive(n: int) -> int:
    """CPU 密集型任务"""
    return sum(i * i for i in range(n))


def demo_pool():
    """方式3: 进程池 - 适合批量任务"""
    print("\n=== multiprocessing.Pool ===")
    
    # map: 阻塞等待所有结果
    with Pool(processes=4) as pool:
        results = pool.map(cpu_intensive, [100000, 200000, 300000, 400000])
        print(f"map 结果: {results}")
    
    # map_async: 非阻塞，返回 AsyncResult
    with Pool(processes=4) as pool:
        async_result = pool.map_async(cpu_intensive, [100000, 200000])
        print("map_async 提交后可以做别的事...")
        print(f"结果: {async_result.get()}")  # 阻塞等待
    
    # apply: 单个任务
    with Pool(processes=2) as pool:
        result = pool.apply(cpu_intensive, args=(50000,))
        print(f"apply 结果: {result}")


if __name__ == "__main__":
    demo_fork()
    demo_process()
    demo_pool()
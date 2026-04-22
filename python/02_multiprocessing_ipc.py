#!/usr/bin/env python3
"""
进程间通信 (IPC) - Pipe, Queue, 共享内存
"""

import time
from multiprocessing import Process, Pipe, Queue, Value, Array, Manager


# ============== 管道 (Pipe) ==============
def pipe_child(conn):
    """子进程：发送消息"""
    conn.send("Hello from child")
    msg = conn.recv()  # 阻塞等待父进程回复
    print(f"子进程收到: {msg}")
    conn.close()


def demo_pipe():
    """管道：双向通信"""
    print("\n=== Pipe ===")
    
    parent_conn, child_conn = Pipe()
    p = Process(target=pipe_child, args=(child_conn,))
    p.start()
    
    msg = parent_conn.recv()  # 阻塞等待子进程消息
    print(f"父进程收到: {msg}")
    
    parent_conn.send("Hello from parent")
    p.join()


# ============== 消息队列 (Queue) ==============
def queue_producer(q: Queue):
    """生产者：往队列放数据"""
    for i in range(5):
        q.put(f"消息-{i}")
        print(f"生产: 消息-{i}")
        time.sleep(0.1)
    q.put(None)  # 发送结束信号


def queue_consumer(q: Queue):
    """消费者：从队列取数据"""
    while True:
        item = q.get()  # 阻塞等待
        if item is None:
            break
        print(f"消费: {item}")


def demo_queue():
    """队列：多生产者/多消费者"""
    print("\n=== Queue ===")
    
    q = Queue(maxsize=10)  # 有界队列，防止生产者过快
    
    producer = Process(target=queue_producer, args=(q,))
    consumer = Process(target=queue_consumer, args=(q,))
    
    producer.start()
    consumer.start()
    
    producer.join()
    consumer.join()


# ============== 共享内存 (Value, Array) ==============
def shared_memory_worker(n: Value, arr: Array):
    """修改共享变量"""
    n.value = 3.14159
    for i in range(len(arr)):
        arr[i] = -arr[i]


def demo_shared_memory():
    """共享内存：Value 和 Array"""
    print("\n=== 共享内存 (Value, Array) ===")
    
    # 'd' = double, 'i' = int, 'c' = char
    num = Value('d', 0.0)           # 共享浮点数
    arr = Array('i', [1, 2, 3, 4, 5])  # 共享数组
    
    p = Process(target=shared_memory_worker, args=(num, arr))
    p.start()
    p.join()
    
    print(f"num = {num.value}")
    print(f"arr = {arr[:]}")


# ============== Manager ==============
def manager_worker(d: dict, l: list):
    """通过 Manager 共享复杂对象"""
    d['key'] = 'value'
    l.append(42)


def demo_manager():
    """Manager：共享 dict, list 等复杂对象"""
    print("\n=== Manager ===")
    
    with Manager() as manager:
        shared_dict = manager.dict()
        shared_list = manager.list()
        
        p = Process(target=manager_worker, args=(shared_dict, shared_list))
        p.start()
        p.join()
        
        print(f"dict = {dict(shared_dict)}")
        print(f"list = {list(shared_list)}")


if __name__ == "__main__":
    demo_pipe()
    demo_queue()
    demo_shared_memory()
    demo_manager()
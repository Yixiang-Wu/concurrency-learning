# 并发与并行学习

## 目录结构

```
concurrency-learning/
├── README.md
├── python/
│   ├── 01_multiprocessing_basic.py    # 进程基础
│   ├── 02_multiprocessing_ipc.py      # 进程间通信
│   ├── 03_threading_basic.py          # 线程基础
│   ├── 04_threading_sync.py           # 线程同步机制
│   ├── 05_threading_queue.py          # 线程安全队列
│   ├── 06_threading_future.py         # Future 和异步任务
│   ├── 07_asyncio_basic.py            # 协程基础
│   └── 08_asyncio_sync.py             # 协程同步机制
└── cpp/
    ├── 01_process_basic.cpp           # 进程基础
    ├── 02_process_ipc.cpp             # 进程间通信
    ├── 03_thread_basic.cpp            # 线程基础
    ├── 04_thread_mutex.cpp            # 互斥锁
    ├── 05_thread_sync.cpp             # 条件变量、信号量、栅栏
    ├── 06_thread_future.cpp           # Future 和 Promise
    └── 07_thread_atomic.cpp           # 原子操作和无锁数据结构
```

## Python 运行

```bash
cd python

# 运行所有示例
python 01_multiprocessing_basic.py
python 02_multiprocessing_ipc.py
python 03_threading_basic.py
python 04_threading_sync.py
python 05_threading_queue.py
python 06_threading_future.py
python 07_asyncio_basic.py
python 08_asyncio_sync.py
```

## C++ 编译

需要 C++17 或 C++20 支持。

```bash
cd cpp

# macOS / Linux (C++17)
g++ -std=c++17 -pthread 01_process_basic.cpp -o 01_process_basic
g++ -std=c++17 -pthread 02_process_ipc.cpp -o 02_process_ipc
g++ -std=c++17 -pthread 03_thread_basic.cpp -o 03_thread_basic
g++ -std=c++17 -pthread 04_thread_mutex.cpp -o 04_thread_mutex
g++ -std=c++17 -pthread 05_thread_sync.cpp -o 05_thread_sync
g++ -std=c++17 -pthread 06_thread_future.cpp -o 06_thread_future
g++ -std=c++17 -pthread 07_thread_atomic.cpp -o 07_thread_atomic

# macOS / Linux (C++20，支持 semaphore/barrier/latch)
g++ -std=c++20 -pthread 05_thread_sync.cpp -o 05_thread_sync

# 运行
./01_process_basic
./02_process_ipc
# ...
```

## 学习路径

1. **进程** → 进程间通信
2. **线程** → 线程同步 → 线程安全队列 → Future
3. **协程** → 协程同步机制

## 同步机制对照表

| 同步机制 | Python | C++ |
|---------|--------|-----|
| 互斥锁 | `threading.Lock` | `std::mutex` |
| 可重入锁 | `threading.RLock` | `std::recursive_mutex` |
| 条件变量 | `threading.Condition` | `std::condition_variable` |
| 信号量 | `threading.Semaphore` | `std::counting_semaphore` (C++20) |
| 事件 | `threading.Event` | `std::condition_variable` + 标志位 |
| 栅栏 | `threading.Barrier` | `std::barrier` (C++20) |
| 队列 | `queue.Queue` | 自定义 `ThreadSafeQueue` |
| Future | `concurrent.futures.Future` | `std::future` |
| Promise | - | `std::promise` |
| 原子操作 | - | `std::atomic` |
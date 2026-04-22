/**
 * 进程间通信 (IPC) - Pipe, FIFO, Shared Memory
 */

#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstring>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>

// ============== 管道 (Pipe) ==============
void demo_pipe() {
    std::cout << "\n=== Pipe ===" << std::endl;
    
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe 失败");
        return;
    }
    
    pid_t pid = fork();
    
    if (pid == 0) {
        // 子进程：写入
        close(fd[0]);  // 关闭读端
        
        const char* msg = "Hello from child";
        write(fd[1], msg, strlen(msg) + 1);
        std::cout << "子进程发送: " << msg << std::endl;
        
        close(fd[1]);
        _exit(0);
    } else {
        // 父进程：读取
        close(fd[1]);  // 关闭写端
        
        char buf[100];
        read(fd[0], buf, sizeof(buf));
        std::cout << "父进程收到: " << buf << std::endl;
        
        close(fd[0]);
        waitpid(pid, nullptr, 0);
    }
}


// ============== 双向通信 ==============
void demo_bidirectional_pipe() {
    std::cout << "\n=== 双向通信（两个管道）===" << std::endl;
    
    int pipe1[2], pipe2[2];  // pipe1: 父->子, pipe2: 子->父
    pipe(pipe1);
    pipe(pipe2);
    
    pid_t pid = fork();
    
    if (pid == 0) {
        // 子进程
        close(pipe1[1]);  // 关闭 pipe1 写端
        close(pipe2[0]);  // 关闭 pipe2 读端
        
        char buf[100];
        read(pipe1[0], buf, sizeof(buf));
        std::cout << "子进程收到: " << buf << std::endl;
        
        const char* reply = "Reply from child";
        write(pipe2[1], reply, strlen(reply) + 1);
        
        close(pipe1[0]);
        close(pipe2[1]);
        _exit(0);
    } else {
        // 父进程
        close(pipe1[0]);
        close(pipe2[1]);
        
        const char* msg = "Hello from parent";
        write(pipe1[1], msg, strlen(msg) + 1);
        
        char buf[100];
        read(pipe2[0], buf, sizeof(buf));
        std::cout << "父进程收到: " << buf << std::endl;
        
        close(pipe1[1]);
        close(pipe2[0]);
        waitpid(pid, nullptr, 0);
    }
}


// ============== 共享内存 ==============
void demo_shared_memory() {
    std::cout << "\n=== 共享内存 ===" << std::endl;
    
    const char* name = "/my_shm";
    const int size = 1024;
    
    // 创建共享内存对象
    int fd = shm_open(name, O_CREAT | O_RDWR, 0666);
    ftruncate(fd, size);
    
    // 映射到进程地址空间
    void* ptr = mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    
    pid_t pid = fork();
    
    if (pid == 0) {
        // 子进程：写入
        const char* msg = "Hello from child via shared memory";
        strcpy((char*)ptr, msg);
        std::cout << "子进程写入共享内存" << std::endl;
        _exit(0);
    } else {
        waitpid(pid, nullptr, 0);
        
        // 父进程：读取
        std::cout << "父进程读取: " << (char*)ptr << std::endl;
        
        // 清理
        munmap(ptr, size);
        shm_unlink(name);
    }
}


// ============== FIFO (命名管道) ==============
void demo_fifo() {
    std::cout << "\n=== FIFO (命名管道) ===" << std::endl;
    
    const char* fifo_path = "/tmp/my_fifo";
    
    // 创建 FIFO
    mkfifo(fifo_path, 0666);
    
    pid_t pid = fork();
    
    if (pid == 0) {
        // 子进程：写入
        int fd = open(fifo_path, O_WRONLY);
        const char* msg = "Hello via FIFO";
        write(fd, msg, strlen(msg) + 1);
        close(fd);
        _exit(0);
    } else {
        // 父进程：读取
        int fd = open(fifo_path, O_RDONLY);
        char buf[100];
        read(fd, buf, sizeof(buf));
        std::cout << "父进程收到: " << buf << std::endl;
        close(fd);
        
        waitpid(pid, nullptr, 0);
        unlink(fifo_path);
    }
}


int main() {
    demo_pipe();
    demo_bidirectional_pipe();
    demo_shared_memory();
    demo_fifo();
    return 0;
}
/**
 * 进程基础 - fork, exec, wait
 */

#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <vector>
#include <chrono>
#include <thread>

// ============== fork ==============
void demo_fork() {
    std::cout << "\n=== fork ===" << std::endl;
    
    pid_t pid = fork();
    
    if (pid == 0) {
        // 子进程
        std::cout << "子进程: PID=" << getpid() << ", 父PID=" << getppid() << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
        std::cout << "子进程退出" << std::endl;
        _exit(0);
    } else if (pid > 0) {
        // 父进程
        std::cout << "父进程: PID=" << getpid() << ", 子进程PID=" << pid << std::endl;
        
        int status;
        waitpid(pid, &status, 0);  // 等待子进程
        std::cout << "子进程结束，状态: " << WEXITSTATUS(status) << std::endl;
    } else {
        perror("fork 失败");
    }
}


// ============== 多个子进程 ==============
void worker(int id) {
    std::cout << "进程 " << id << " 开始, PID=" << getpid() << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(id));
    std::cout << "进程 " << id << " 结束" << std::endl;
}

void demo_multiple_fork() {
    std::cout << "\n=== 多个子进程 ===" << std::endl;
    
    std::vector<pid_t> pids;
    
    for (int i = 1; i <= 3; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            worker(i);
            _exit(0);
        } else {
            pids.push_back(pid);
        }
    }
    
    // 等待所有子进程
    for (pid_t pid : pids) {
        waitpid(pid, nullptr, 0);
    }
    std::cout << "所有子进程结束" << std::endl;
}


// ============== exec ==============
void demo_exec() {
    std::cout << "\n=== exec ===" << std::endl;
    
    pid_t pid = fork();
    
    if (pid == 0) {
        // 子进程执行 ls 命令
        execlp("ls", "ls", "-la", nullptr);
        // 如果 exec 成功，下面的代码不会执行
        perror("exec 失败");
        _exit(1);
    } else {
        waitpid(pid, nullptr, 0);
        std::cout << "子进程执行完毕" << std::endl;
    }
}


int main() {
    demo_fork();
    demo_multiple_fork();
    demo_exec();
    return 0;
}
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    int stack_value = 100;
    int* heap_value = new int(200);

    std::cout << "[before fork]"
              << " pid=" << getpid()
              << " ppid=" << getppid()
              << " stack_addr=" << &stack_value
              << " heap_addr=" << heap_value
              << '\n';

    // 防止尚未输出的缓冲区内容也被复制给子进程
    std::cout << std::flush;

    pid_t ret = fork();

    if (ret == -1) {
        perror("fork");
        delete heap_value;
        return 1;
    }

    if (ret == 0) {
        // TODO 1：打印子进程的 PID、PPID 和 ret
        std::cout << "[after fork1]"
            << " pid=" << getpid()
            << " ppid=" << getppid()
            << " ret=" << ret
            << '\n';
        // TODO 2：把 stack_value 修改为 101
        stack_value = 101;
        // TODO 3：把 *heap_value 修改为 201
        *heap_value  = 101;
        // TODO 4：打印修改后的值以及两个变量的地址
        std::cout << "[after fork1]"
              << " stack_addr=" << &stack_value
              << " heap_addr=" << heap_value
              << '\n';
    } else {
        int status = 0;

        // TODO 5：使用 waitpid 等待 ret 对应的子进程
        // waitpid(...);
        pid_t p = waitpid(ret,&status, 0);
        if(p == -1){
            perror("waitpid");
            delete heap_value;
            return 1;
        }
        // TODO 6：打印父进程的 PID、ret、两个变量的值和地址
        std::cout << "[after fork2]"
              << " pid=" << getpid()
              << " ret=" << ret
              << " stack_addr=" << &stack_value
              << " heap_addr=" << heap_value
              << '\n';
        // TODO 7：如果子进程正常退出，打印其退出码
        if(WIFEXITED(status)){
            std::cout << " exit code:"<< WEXITSTATUS(status)<<"\n";
        }

    }

    delete heap_value;
    return 0;
}
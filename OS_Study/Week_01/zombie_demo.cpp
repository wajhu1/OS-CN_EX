#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    pid_t child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        return 1;
    }

    if (child_pid == 0) {
        std::cout << "[child]"
                  << " pid=" << getpid()
                  << " ppid=" << getppid()
                  << " exiting with code 42"
                  << std::endl;

        return 42;
    }

    std::cout << "[parent]"
              << " pid=" << getpid()
              << " child_pid=" << child_pid
              << std::endl;

    std::cout << "[parent] sleep 20 seconds before waitpid"
              << std::endl;

    // 这20秒内：子进程已经退出，但父进程尚未回收它
    sleep(20);

    int status = 0;

    // TODO 1：调用 waitpid，回收 child_pid
    pid_t waited_pid = 0;
    waited_pid = waitpid(child_pid, &status, 0);
    // TODO 2：检查 waitpid 是否失败
    if(waited_pid == -1){
        perror("waitpid");
        return 0;
    }
    // TODO 3：如果子进程正常退出，打印退出码
    if(WIFEXITED(status)){
        std::cout << "exit code:"<< WEXITSTATUS(status) << std::endl;
    }
    std::cout << "[parent] child has been reaped, sleep 10 seconds"
              << std::endl;

    // 方便我们观察：父进程还在，但子进程已经消失
    sleep(10);

    return 0;
}
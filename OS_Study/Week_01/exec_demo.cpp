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
        std::cout << "[child before exec]"
                  << " pid=" << getpid()
                  << " program=exec_demo"
                  << std::endl;

        // 留出5秒时间观察exec之前的进程
        sleep(5);

        // TODO 1：使用execlp把当前子进程替换成：
        // sleep 20
        execlp("sleep","sleep", "20",static_cast<char*>(nullptr));
        // TODO 2：如果execlp返回，使用perror打印错误
        // 注意：exec成功时绝不会执行到这里
        perror("error");
        _exit(127);
    }

    std::cout << "[parent]"
              << " pid=" << getpid()
              << " child_pid=" << child_pid
              << std::endl;

    int status = 0;

    // TODO 3：使用waitpid等待子进程
    pid_t wait_pid = waitpid(child_pid, &status, 0);
    if(wait_pid == -1){
        perror("waitpid");
        return 1;
    }
    // TODO 4：打印子进程的退出码
    if(WIFEXITED(status)){
        std::cout <<" exit code:"<<WEXITSTATUS(status)<<std::endl;
    }
    return 0;
}
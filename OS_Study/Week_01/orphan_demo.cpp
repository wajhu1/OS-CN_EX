#include <iostream>
#include <unistd.h>

int main()
{
    pid_t child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        return 1;
    }

    if (child_pid == 0) {
        // TODO 1：打印子进程的 PID 和 PPID
        std::cout <<"[first print child] "
                  <<" child pid :"<< getpid()
                  <<" child ppid :"<< getppid()
                  <<std::endl;
        // TODO 2：睡眠5秒
        sleep(30);
        // TODO 3：再次打印 PID 和 PPID
        std::cout <<"[second print child] "
                  <<" child pid :"<< getpid()
                  <<" child ppid :"<< getppid()
                  <<std::endl;
        return 0;
    }

    // TODO 4：打印父进程 PID 和 child_pid
    std::cout <<"[first print parent] "
                <<" parent pid :"<< getpid()
                <<" parent ppid :"<< getppid()
                <<std::endl;
    // TODO 5：父进程睡眠1秒
    sleep(5);
    std::cout << "[parent] exiting without waitpid"
              << std::endl;

    return 0;
}
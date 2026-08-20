#include <iostream>
#include <cstdio>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

int main()
{
    pid_t child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        return 1;
    }

    if (child_pid == 0) {
        std::cout << "[child before redirect]"
                  << " pid=" << getpid()
                  << std::endl;

        // TODO 1：打开ls_output.txt
        int file_fd = open("./redirect_test.txt", O_CREAT | O_TRUNC | O_WRONLY, 0644);

        // TODO 2：检查open是否失败
        if(file_fd == -1){
            perror("open");
            _exit(1);
        }
        std::cout << "[child]"
                  << " opened file_fd="
                  << file_fd
                  << std::endl;

        // TODO 3：使用dup2把标准输出1重定向到file_fd
        if(dup2(file_fd, STDOUT_FILENO) == -1){
            perror("dup2");
            close(file_fd);
            _exit(1);
        }
        // TODO 4：关闭不再需要的file_fd
        close(file_fd);
        // 从这里开始，std::cout也会写入ls_output.txt
        std::cout << "[child after redirect]"
                  << " this line is written to file"
                  << std::endl;

        // TODO 5：exec执行 ls -l
        execlp("ls", "ls", "-l", static_cast<char*>(nullptr));
        perror("execlp");
        _exit(127);
    }

    std::cout << "[parent]"
              << " pid=" << getpid()
              << " child_pid=" << child_pid
              << std::endl;

    int status = 0;

    // TODO 6：waitpid等待子进程，并检查返回值
    pid_t wait_pid = waitpid(child_pid, &status, 0);
    if(wait_pid == -1){
        perror("waitpid");
        return 1;
    }
    // TODO 7：输出子进程退出码
    if(WIFEXITED(status)){
        std::cout << "exit code:" << WEXITSTATUS(status)<<std::endl;
    }
    return 0;
}
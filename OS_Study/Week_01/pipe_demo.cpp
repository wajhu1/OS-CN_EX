#include <iostream>
#include <string>
#include <cstring>
#include <cstdio>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    int pipe_fd[2];

    // TODO 1：调用pipe创建管道，并检查错误
    int rt = pipe(pipe_fd);
    if(rt == -1){
        perror("pipe");
        return 1;
    }
    std::cout << "[before fork]"
              << " read_fd=" << pipe_fd[0]
              << " write_fd=" << pipe_fd[1]
              << std::endl;

    pid_t child_pid = fork();

    if (child_pid == -1) {
        perror("fork");
        close(pipe_fd[0]);
        close(pipe_fd[1]);
        return 1;
    }

    if (child_pid == 0) {
        // 子进程只负责读取，不负责写入

        // TODO 2：关闭子进程不需要的写端
        close(pipe_fd[1]);
        std::string received;
        char buffer[64];

        while (true) {
            // TODO 3：从pipe_fd[0]读取数据
            ssize_t read_size = 0;
            read_size = read(pipe_fd[0], buffer, sizeof(buffer));
            if (read_size > 0) {
                received.append(buffer, read_size);
            } else if (read_size == 0) {
                // 返回0表示所有写端都已关闭，读到了EOF
                break;
            } else {
                perror("read");
                close(pipe_fd[0]);
                _exit(1);
            }
        }

        // TODO 4：关闭读端
        close(pipe_fd[0]);
        std::cout << "[child]"
                  << " pid=" << getpid()
                  << " received=\"" << received << "\""
                  << std::endl;

        _exit(0);
    }

    // 父进程只负责写入，不负责读取

    // TODO 5：关闭父进程不需要的读端
    close(pipe_fd[0]);
    const char message[] = "hello from parent process";

    // TODO 6：使用write把message写入pipe_fd[1]
    ssize_t write_size = 0;
    write_size = write(pipe_fd[1], message, strlen(message));
    if (write_size == -1) {
        perror("write");
        close(pipe_fd[1]);
        waitpid(child_pid, nullptr, 0);
        return 1;
    }

    std::cout << "[parent]"
              << " pid=" << getpid()
              << " wrote_bytes=" << write_size
              << std::endl;

    // TODO 7：关闭写端，让子进程读到EOF
    close(pipe_fd[1]);
    int status = 0;

    // TODO 8：waitpid等待并回收子进程
    pid_t wait_pid = waitpid(child_pid, &status, 0);
    if(wait_pid == -1){
        perror("waitpid");
        return 1;
    }
    if (WIFEXITED(status)) {
        std::cout << "[parent]"
                  << " child_exit_code="
                  << WEXITSTATUS(status)
                  << std::endl;
    }

    return 0;
}
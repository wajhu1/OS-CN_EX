#include <iostream>
#include <cstdio>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    int pipe_fd[2];

    if (pipe(pipe_fd) == -1) {
        perror("pipe");
        return 1;
    }

    // 第一个子进程：生产者 ls -l
    pid_t producer_pid = fork();

    if (producer_pid == -1) {
        perror("fork producer");
        close(pipe_fd[0]);
        close(pipe_fd[1]);
        return 1;
    }

    if (producer_pid == 0) {
        // ls只向管道写，不从管道读

        // TODO 1：关闭管道读端
        close(pipe_fd[0]);
        // TODO 2：将STDOUT_FILENO重定向到管道写端
        if(dup2(pipe_fd[1], STDOUT_FILENO) == -1){
            perror("dup2");
            close(pipe_fd[1]);
            _exit(1);
        }
        // TODO 3：关闭原来的管道写端
        close(pipe_fd[1]);
        // 调试信息使用cerr，避免进入管道
        std::cerr << "[producer]"
                  << " pid=" << getpid()
                  << " executing ls -l"
                  << std::endl;

        // TODO 4：执行 ls -l
        execlp("ls", "ls", "-l", static_cast<char*>(nullptr));
        perror("execlp ls");
        _exit(127);
    }

    // 注意：父进程现在暂时不能关闭管道
    // 因为接下来创建的消费者也需要继承管道

    pid_t consumer_pid = fork();

    if (consumer_pid == -1) {
        perror("fork consumer");

        close(pipe_fd[0]);
        close(pipe_fd[1]);

        waitpid(producer_pid, nullptr, 0);
        return 1;
    }

    if (consumer_pid == 0) {
        // wc只从管道读，不向管道写

        // TODO 5：关闭管道写端
        close(pipe_fd[1]);
        // TODO 6：将STDIN_FILENO重定向到管道读端
        if(dup2(pipe_fd[0], STDIN_FILENO) == -1){
            perror("dup2");
            close(pipe_fd[0]);
            _exit(1);
        }
        // TODO 7：关闭原来的管道读端
        close(pipe_fd[0]);
        std::cerr << "[consumer]"
                  << " pid=" << getpid()
                  << " executing wc -l"
                  << std::endl;

        // TODO 8：执行 wc -l
        execlp("wc", "wc", "-l", static_cast<char*>(nullptr));
        perror("execlp wc");
        _exit(127);
    }

    // 父进程不读也不写
    // TODO 9：关闭父进程中的管道读端和写端
    close(pipe_fd[0]);
    close(pipe_fd[1]);
    std::cout << "[parent]"
              << " pid=" << getpid()
              << " producer_pid=" << producer_pid
              << " consumer_pid=" << consumer_pid
              << std::endl;

    int producer_status = 0;
    int consumer_status = 0;

    // TODO 10：分别waitpid两个子进程
    pid_t produce_waitpid = waitpid(producer_pid, &producer_status, 0);
    pid_t consumer_waitpid = waitpid(consumer_pid, &consumer_status, 0);
    if(produce_waitpid == -1){
        perror("waitpid");
        return 1;
    }
    if(consumer_waitpid == -1){
        perror("waitpid");
        return 1;
    }
    // TODO 11：分别打印两个子进程的退出码
    if(WIFEXITED(producer_status)){
        std::cout << "producer exit code: "<<WEXITSTATUS(producer_status)<<std::endl;
    }
    if(WIFEXITED(consumer_status)){
        std::cout << "consumer exit code: "<<WEXITSTATUS(consumer_status)<<std::endl;
    }
    return 0;
}
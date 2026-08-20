#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdio>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <filesystem>
#include <system_error>

int main()
{
    while (true) {
        std::cout << "mini-shell$ " << std::flush;

        std::string line;

        // TODO 1：使用getline读取整行
        // 如果读取失败，例如Ctrl+D，则退出Shell
        if(!getline(std::cin, line)){
            break;
        }
        // TODO 2：使用istringstream按空白拆分单词
        std::vector<std::string> arguments;
        std::istringstream input(line);
        std::string argument;
        while(input >> argument){
            arguments.push_back(argument);
        }
        // TODO 3：空命令直接进入下一轮
        if(arguments.empty()){
            continue;
        }

        // Mini Shell v3：解析单管道 |
        std::size_t pipe_position = arguments.size();
        bool pipe_syntax_error = false;

        for (std::size_t i = 0; i < arguments.size(); ++i) {
            if (arguments[i] == "|") {
                // TODO 1：
                // 如果之前已经找到过一个|，说明出现多级管道
                // 设置pipe_syntax_error并break
                if(pipe_position != arguments.size()){
                    pipe_syntax_error = true;
                    break;
                }


                // TODO 2：
                // 保存第一次出现|的位置
                pipe_position = i;
            }
        }

        // 找到了管道
        if (!pipe_syntax_error &&
            pipe_position != arguments.size()) {

            // TODO 3：检查|不能位于开头或结尾
            //
            // 无效：
            // | wc -l
            // ls -l |
            if(pipe_position == 0 | pipe_position == arguments.size() - 1){
                continue;
            }

            // TODO 4：检查当前版本不能同时包含>
            //
            // 无效：
            // ls -l | wc -l > count.txt
            for(int i = 0; i < arguments.size() ;++i ){
                if(arguments[i] == ">"){
                    continue;
                }
            }
            // TODO 5：检查两边不能使用exit或cd
            //
            // 无效：
            // cd /tmp | pwd
            // exit | wc
            for(int i = 0;i < arguments.size(); ++i){
                if(arguments[i] == "cd" || arguments[i] == "exit"){
                    continue;
                }
            }
        }


        if (pipe_syntax_error) {
            std::cerr << "mini-shell: invalid or unsupported pipeline"
                    << std::endl;
            continue;
        }




        // TODO 4：如果第一个参数是exit，在父进程中退出循环
        if(arguments[0] == "exit"){
            break;
        }


        // Mini Shell v1：cd内建命令
        if (arguments[0] == "cd") {
            // TODO 1：检查参数数量
            //
            // 当前版本只支持：
            // cd <目录>
            //
            // 如果不是两个参数，输出：
            // mini-shell: usage: cd <directory>
            // 然后continue
            if(arguments.size() != 2){
                std::cout << "mini_shell: usage: cd <directory>"<<std::endl;
                continue;
            }
            // TODO 2：取得arguments[1]中的C风格字符串路径
            const char* directory = nullptr;
            directory = arguments[1].data();

            // TODO 3：调用chdir(directory)
            int chdir_rt = chdir(directory);
            // TODO 4：检查chdir返回值
            // 失败时使用perror("cd")
            if(chdir_rt == -1){
                perror("cd");
            }
            // 不管成功还是失败，都不能继续执行下面的fork
            continue;
        }

        // Mini Shell v2：解析输出重定向 >
        bool redirect_output = false;
        bool redirect_syntax_error = false;

        std::string output_file;

        // arguments.size()表示目前还没有找到>
        std::size_t redirect_position = arguments.size();

        for (std::size_t i = 0; i < arguments.size(); ++i) {
            if (arguments[i] == ">") {
                if (redirect_position != arguments.size()) {
                    // 已经找到过一次，现在出现第二个>
                    redirect_syntax_error = true;
                    break;
                }

                redirect_position = i;
            }
        }

        // 找到了>
        if (!redirect_syntax_error &&
            redirect_position != arguments.size()) {

            // >前面必须有命令
            // >后面必须恰好有一个文件名
            if (redirect_position == 0 ||
                redirect_position + 2 != arguments.size()) {
                redirect_syntax_error = true;
            } else {
                redirect_output = true;

                // 必须在resize之前保存文件名
                output_file = arguments[redirect_position + 1];

                // 删除>和文件名，只保留真正的命令参数
                arguments.resize(redirect_position);
            }
        }

        if (redirect_syntax_error) {
            std::cerr << "mini-shell: invalid output redirection"
                    << std::endl;
            continue;
        }
        // TODO 5：把vector<string>转换为execvp需要的char*数组
        std::vector<char*> argv;
        argv.reserve(arguments.size() + 1);

        for (std::string& argument : arguments) {
            argv.push_back(argument.data());
        }

        argv.push_back(nullptr);
        // TODO 6：fork创建子进程
        pid_t child_pid = 0;
        child_pid = fork();
        // TODO 7：检查fork错误
        if(child_pid < 0){
            perror("fork");
            continue;
        }
        if (child_pid == 0) {
            if(redirect_output){
                int fd = open(output_file.c_str(), O_CREAT | O_WRONLY | O_TRUNC, 0644);
                if(fd == -1){
                    perror("open");
                    _exit(126);
                }

                if(dup2(fd, STDOUT_FILENO) == -1){
                    perror("dup2");
                    close(fd);
                }
                close(fd);
            }
            // TODO 8：使用execvp执行命令
            execvp(argv[0], argv.data());
            // 只有execvp失败才会执行到这里
            perror("execvp");
            _exit(127);
        }

        int status = 0;

        // TODO 9：父进程使用waitpid等待子进程
        pid_t wait_pid = waitpid(child_pid, &status, 0);
        if(wait_pid == -1){
            perror("waitpid");
            return 1;
        }
        // TODO 10：区分正常退出和被信号终止
        if(WIFEXITED(status)){
            int code = WEXITSTATUS(status);
            std::cout << "[shell]"
                      << "child_exit_code: "<<code
                      <<std::endl;
        }else if(WIFSIGNALED(status)){
            std::cout << "[shell]"
                    << " child_killed_by_signal="
                    << WTERMSIG(status)
                    << std::endl;
        }
    }

    std::cout << "\nmini-shell exited\n";
    return 0;
}
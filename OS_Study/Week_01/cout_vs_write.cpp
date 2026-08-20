#include <iostream>
#include <cstdio>
#include <unistd.h>

int main()
{
    std::cout << "[cout] hello from std::cout"
              << std::endl;

    const char message[] = "[write] hello from write\n";

    // TODO 1：
    // 使用write把message写到标准输出。
    //
    // 提示：
    // fd使用STDOUT_FILENO
    // buffer使用message
    // 长度可以使用sizeof(message) - 1
    ssize_t written = 0;
    written = write(STDOUT_FILENO, message, sizeof(message) - 1);
    // TODO 2：
    // 如果write返回-1，使用perror("write")打印错误，
    // 然后return 1
    if(written == -1){
        perror("write");
        return 1;
    }
    // TODO 3：
    // 使用std::cerr打印write实际写入的字节数：
    //
    // [result] written=...
    //
    // 使用cerr是为了不和标准输出混在同一个fd中。
    std::cerr << "[result] written="<<written<<std::endl;
    return 0;
}
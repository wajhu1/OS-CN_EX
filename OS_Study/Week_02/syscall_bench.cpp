#include <cstddef>
#include <fcntl.h>
#include <iostream>
#include <string>
#include <unistd.h>

constexpr std::size_t write_count = 1'000'000;

int main(int argc, char* argv[])
{
    if (argc != 2) {
        std::cerr
            << "usage: " << argv[0]
            << " <single|batch>\n";
        return 1;
    }

    std::string mode = argv[1];

    // /dev/null会接收数据但不真正写入磁盘
    int fd = open("/dev/null", O_WRONLY);

    if (fd == -1) {
        perror("open");
        return 1;
    }

    if (mode == "single") {
        const char byte = 'x';

        // TODO 1：
        // 循环write_count次
        // 每次只写1个字节
        //
        // write(fd, &byte, 1)
        //
        // 检查write是否失败
    } else if (mode == "batch") {
        std::string data(write_count, 'x');

        // TODO 2：
        // 一次write把整个data写入fd
        //
        // 检查返回值是否等于data.size()
    } else {
        std::cerr << "unknown mode\n";
        close(fd);
        return 1;
    }

    // TODO 3：
    // 关闭fd
    close(fd);

    return 0;
}
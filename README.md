# OS-CN_EX

Linux/C++ 系统编程、GDB 调试和计算机网络实验代码。

这个仓库用于记录学习过程中的最小实验：先观察现象，再用 C++ 代码验证进程、文件描述符、信号、调试器和 TCP 报文之间的关系。目录中的代码以练习和演示为主，部分文件保留了 `TODO`，方便继续完善。

## 目录

```text
Program/
├── Computer_Networks/       # TCP/HTTP 回环抓包实验
├── GDB_Study/               # GDB 和调试信息实验
└── OS_Study/
    ├── Week_01/             # 进程、exec、管道、重定向、mini-shell 等
    └── Week_02/             # 信号/异常、观察者模式、系统调用等
```

### OS_Study/Week_01

- `process_basic.cpp`：`fork()` 后父子进程的地址空间和变量观察
- `exec_demo.cpp`：`fork()`、`exec` 和 `waitpid()`
- `orphan_demo.cpp`、`zombie_demo.cpp`：孤儿进程和僵尸进程
- `pipe_demo.cpp`、`pipeline_demo.cpp`：匿名管道和 `ls | wc` 管道
- `redirect_demo.cpp`、`mini_shell.cpp`：标准输出重定向和简易 Shell
- `cout_vs_write.cpp`：C++ 流和 `write()` 的对比
- `intrusive_task_list.cpp`、`task_hash_table.cpp`、`relation_one_to_one.cpp`：内核风格链表、哈希链表和对象布局练习
- `operations_demo.cpp`：函数指针和操作流程

### OS_Study/Week_02

- `exception_demo.cpp`：`SIGFPE`、`SIGSEGV` 和非法指令
- `observer_demo.cpp`：观察者注册、通知和删除
- `syscall_bench.cpp`：逐字节写入与批量写入的系统调用开销对比

### GDB_Study

- `hello_demo.cpp`：命令行参数、断点、单步执行、调用栈、寄存器和信号调试练习

### Computer_Networks

使用本机回环地址进行 TCP/HTTP 抓包，观察三次握手、HTTP 请求/响应和连接关闭。抓包文件属于实验生成物，不纳入 Git 版本库。

## 环境

- Ubuntu/Linux
- `g++`（建议支持 C++17）
- `gdb`
- `tcpdump` 和 Wireshark（网络实验可选）

## 编译和运行

单个实验可以直接编译。调试阶段建议保留符号并关闭优化：

```bash
g++ -std=c++17 -g -O0 \
    OS_Study/Week_01/process_basic.cpp \
    -o /tmp/process_basic

/tmp/process_basic
```

GDB 示例：

```bash
g++ -std=c++17 -g -O0 \
    GDB_Study/hello_demo.cpp \
    -o /tmp/hello_demo

gdb --args /tmp/hello_demo 1 2 57
```

进入 GDB 后可以使用：

```gdb
break main
run
next
info locals
backtrace
continue
```

## TCP/HTTP 抓包示例

终端一启动服务：

```bash
python3 -m http.server 8080 --bind 127.0.0.1
```

终端二抓取回环接口：

```bash
sudo tcpdump -i lo -nn -s0 \
    -w Computer_Networks/day1-http.pcap \
    'tcp port 8080'
```

终端三绕过代理发起请求：

```bash
curl --noproxy '*' --http1.1 http://127.0.0.1:8080/
```

请求完成后回到抓包终端按 `Ctrl+C`，再用 Wireshark 或下面的命令查看：

```bash
tcpdump -nn -A -r Computer_Networks/day1-http.pcap
```

Ubuntu 的回环接口名是 `lo`；macOS 常见的名称是 `lo0`。

## 版本库约定

仓库只保存源码和必要的说明文件。编译生成的可执行文件、抓包文件、日志和实验输出已通过 `.gitignore` 排除。

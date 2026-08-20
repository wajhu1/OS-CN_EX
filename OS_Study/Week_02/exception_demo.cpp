#include <iostream>
#include <string>

void trigger_divide_error(int argc)
{
    // 使用运行时值构造0，降低编译器直接优化掉除法的可能
    volatile int left = argc;
    volatile int right = argc;

    int divisor = left - right;
    volatile int result = 10 / divisor;

    std::cout << result << '\n';
}

void trigger_segmentation_fault()
{
    volatile int* pointer = nullptr;

    // 尝试向虚拟地址0写入数据
    *pointer = 42;
}

void trigger_illegal_instruction()
{
    // GCC/Clang扩展；在你的x86-64环境通常生成ud2非法指令
    __builtin_trap();
}

int main(int argc, char* argv[])
{
    if (argc != 2) {
        std::cerr
            << "usage: " << argv[0]
            << " <fpe|segv|ill>\n";
        return 1;
    }

    std::string mode = argv[1];

    // TODO 1：
    // mode等于"fpe"时调用trigger_divide_error(argc)
    if(mode == "fpe"){
        trigger_divide_error(argc);
    }
    // TODO 2：
    // mode等于"segv"时调用trigger_segmentation_fault()
    if(mode == "segv"){
        trigger_segmentation_fault();
    }
    // TODO 3：
    // mode等于"ill"时调用trigger_illegal_instruction()
    if(mode == "ill"){
        trigger_illegal_instruction();
    }
    // TODO 4：
    // 如果不是以上三种模式，打印unknown mode并返回1
    if(mode != "fpe" || mode != "segv" || mode != "ill"){
        std::cout << "unknown mode "<< std::endl;
        return 1;
    }
    return 0;
}
#include <iostream>
#include <string>

struct Operations {
    bool (*prepare)(void* context);
    bool (*process)(void* context);
    void (*finish)(void* context);
};

// 框架代码：执行顺序固定
int run_job(void* context, const Operations* operations)
{
    // TODO 1：
    // 检查context、operations以及三个函数指针是否为空
    // 如果有任何一个为空，打印：
    //
    // invalid job
    //
    // 返回1
    if(!(context && operations && operations->finish && operations->prepare && operations->process)){
        std::cout << "invaild job"<<std::endl;
        return 1;
    }
    std::cout << "[framework] prepare\n";

    // TODO 2：
    // 调用operations->prepare(context)
    // 如果返回false，打印prepare failed并返回1
    if(!operations->prepare(context)){
        std::cout << "prepare failed" << std::endl;
        return 1;
    }
    std::cout << "[framework] process\n";

    // TODO 3：
    // 调用operations->process(context)
    // 保存它的返回结果
    bool precess_rt = operations->process(context);
    std::cout << "[framework] finish\n";

    // TODO 4：
    // 调用operations->finish(context)
    // 即使process失败，也要执行finish
    operations->finish(context);
    // TODO 5：
    // process成功返回0，失败返回1
    if(!precess_rt){
        return 1;
    }
    return 0;
}

// 文件任务自己的数据
struct FileContext {
    std::string filename;
    bool opened = false;
};

bool prepare_file(void* context)
{
    // TODO 6：
    // 把void*转换成FileContext*
    FileContext* file = nullptr;
    file = static_cast<FileContext*>(context);
    // TODO 7：
    // 输出：
    // opening <文件名>
    //
    // 然后设置opened=true并返回true
    std::cout << "opening <" << file->filename << ">" << std::endl;
    file->opened = true;

    return true;
}

bool process_file(void* context)
{
    // TODO 8：
    // 转换成FileContext*
    // 如果opened为false则返回false
    //
    // 否则输出：
    // processing file <文件名>
    //
    // 返回true
    FileContext* file = static_cast<FileContext*>(context);
    if(file->opened){
        std::cout << "process file <" << file->filename << ">" <<std::endl;
        return true;
    }
    return false;
}

void finish_file(void* context)
{
    // TODO 9：
    // 转换成FileContext*
    // 输出：
    // closing <文件名>
    //
    // 设置opened=false
    FileContext* file = static_cast<FileContext*>(context);

    std::cout << "closing <" << file->filename << ">" <<std::endl;

    file->opened = false;
}

// 网络任务自己的数据
struct NetworkContext {
    int port = 0;
    bool connected = false;
};

// bool prepare_network(void* context)
// {
//     // TODO 10：
//     // 转换成NetworkContext*
//     // 输出：
//     // connecting to port <端口>
//     //
//     // 设置connected=true并返回true
//     return false;
// }

// bool process_network(void* context)
// {
//     // TODO 11：
//     // 转换成NetworkContext*
//     // connected为false时返回false
//     //
//     // 否则输出：
//     // sending data to port <端口>
//     //
//     // 返回true
//     return false;
// }

// void finish_network(void* context)
// {
//     // TODO 12：
//     // 转换成NetworkContext*
//     // 输出：
//     // disconnecting from port <端口>
//     //
//     // 设置connected=false
// }

int main()
{
    FileContext file_context{"report.txt"};

    // TODO 13：
    // 创建文件操作表，依次保存：
    //
    // prepare_file
    // process_file
    // finish_file
    Operations file_operations{};
    file_operations.finish = finish_file;
    file_operations.prepare = prepare_file;
    file_operations.process = process_file;

    //NetworkContext network_context{8080};

    // TODO 14：
    // 创建网络操作表，依次保存：
    //
    // prepare_network
    // process_network
    // finish_network
    //Operations network_operations{};

    std::cout << "run file job:\n";

    // TODO 15：
    // 调用run_job，传入：
    //
    // &file_context
    // &file_operations
    run_job(&file_context, &file_operations);
    //std::cout << "\nrun network job:\n";

    // TODO 16：
    // 调用run_job，传入：
    //
    // &network_context
    // &network_operations

    return 0;
}
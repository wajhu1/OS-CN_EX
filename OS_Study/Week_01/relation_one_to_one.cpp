#include <cstddef>
#include <cstdint>
#include <iostream>
#include <type_traits>

struct ListNode {
    ListNode* previous = nullptr;
    ListNode* next = nullptr;
};

struct Task {
    std::int32_t id = 0;
    ListNode ready_node;
    std::int32_t priority = 0;
};

int main()
{
    static_assert(std::is_standard_layout_v<ListNode>);
    static_assert(std::is_standard_layout_v<Task>);

    Task task;
    task.id = 1001;
    task.priority = 5;

    // TODO 1：
    // 分别打印：
    // 1. Task对象的地址
    // 2. id成员的地址
    // 3. ready_node成员的地址
    // 4. priority成员的地址
    //
    // 推荐格式：
    // task_addr=...
    // id_addr=...
    // ready_node_addr=...
    // priority_addr=...
    std::cout << "task addr: "<<&task
              << "\nid addr: " <<&task.id
              << "\nready_node addr: "<< &task.ready_node
              << "\npriority addr: "<< &task.priority
              <<std::endl;
    // TODO 2：
    // 使用offsetof取得三个成员相对于Task起始地址的偏移量：
    //
    // offsetof(Task, id)
    // offsetof(Task, ready_node)
    // offsetof(Task, priority)
    //
    // 输出：
    // id_offset=...
    // ready_node_offset=...
    // priority_offset=...
    std::size_t id_offset = offsetof(Task, id);
    std::size_t ready_node_offset = offsetof(Task, ready_node);
    std::size_t priority_offset = offsetof(Task, priority);
    std::cout <<"id_offset = "<<id_offset
              <<"\nready_node_offset = "<<ready_node_offset
              <<"\npriority_offset = " << priority_offset
              <<std::endl;
    // TODO 3：
    // 现在假设我们只拿到了ready_node的地址。
    ListNode* node = &task.ready_node;

    // 把成员指针转换成字节指针，才能按字节减去偏移量。
    unsigned char* node_address =
        reinterpret_cast<unsigned char*>(node);

    // TODO 4：
    // 从node_address中减去ready_node的偏移量，
    // 得到Task对象起始位置的字节指针。
    unsigned char* task_address = nullptr;
    task_address = node_address - ready_node_offset;
    // TODO 5：
    // 把task_address转换回Task*
    Task* owner = nullptr;
    owner = reinterpret_cast<Task*>(task_address);
    // TODO 6：
    // 通过owner打印：
    // owner->id
    // owner->priority
    //
    // 预期：
    // owner_id=1001
    // owner_priority=5
    std::cout<< "owner->id: "<<owner->id
             << "\nowner->priority: "<<owner->priority
             <<std::endl;
    // TODO 7：
    // 比较owner和&task是否相等，输出：
    //
    // owner_is_original=true
    //
    // 提示：
    // std::boolalpha可以让bool输出true/false
    bool owner_is_original = false;
    if(owner == &task){
        owner_is_original = true;
    }
    std::cout<< std::boolalpha;
    std::cout<<"owner_is_original: "<<owner_is_original<<std::endl;
    return 0;
}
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

static_assert(std::is_standard_layout_v<Task>);

// 初始化环形双向链表的哨兵节点
void initialize_list(ListNode* head)
{
    // TODO 1：
    // 空链表中，head的previous和next都指向head自己
    head->next = head;
    head->previous = head;
}

// 把node插入到head之前，也就是尾插
void push_back(ListNode* head, ListNode* node)
{
    // 插入前：
    //
    // old_tail <-> head
    //
    // 插入后：
    //
    // old_tail <-> node <-> head

    // TODO 2：
    // 取得当前尾节点：
    ListNode* old_tail = nullptr;
    old_tail = head->previous;

    // TODO 3：
    // 设置node->previous和node->next
    node->previous = old_tail;
    node->next = head;

    // TODO 4：
    // 修改old_tail->next和head->previous
    old_tail->next = node;
    head->previous = node;
}

// 从链表中删除node
void remove_node(ListNode* node)
{
    // 删除前：
    //
    // previous <-> node <-> next
    //
    // 删除后：
    //
    // previous <----------> next

    // TODO 5：
    // 让前一个节点和后一个节点互相连接
    node->next->previous = node->previous;
    node->previous->next = node->next;
    // TODO 6：
    // 删除后，把node自己的previous和next设为nullptr，
    // 方便发现重复删除或误用
    node->next = node->previous = nullptr;
}

// 根据ready_node找回Task
Task* task_from_ready_node(ListNode* node)
{
    // TODO 7：
    // 复用上一个实验：
    //
    // 1. node转换成unsigned char*
    // 2. 减去offsetof(Task, ready_node)
    // 3. 转换成Task*
    Task* task = reinterpret_cast<Task*>(reinterpret_cast<unsigned char*>(node) - offsetof(Task, ready_node));
    return task;
}

void print_tasks(ListNode* head)
{
    std::cout << "task list:\n";

    // TODO 8：
    // 从head->next开始遍历
    // 遇到head时停止
    //
    // 每次通过task_from_ready_node取得Task*
    // 输出：
    //
    // id=... priority=...
    ListNode* temp = nullptr;
    temp = head->next;
    while(temp != head){
        Task* task = nullptr;
        task = task_from_ready_node(temp);
        std::cout<<"task_id: "<< task->id
                 <<"\ntask_priority: "<<task->priority
                 <<std::endl;
        temp = temp->next;
    }
}

int main()
{
    ListNode head;
    initialize_list(&head);

    Task task1{1001, {}, 5};
    Task task2{1002, {}, 8};
    Task task3{1003, {}, 3};

    // TODO 9：
    // 按task1、task2、task3顺序尾插
    push_back(&head, &task1.ready_node);
    push_back(&head, &task2.ready_node);
    push_back(&head, &task3.ready_node);
    print_tasks(&head);

    // TODO 10：
    // 删除task2
    remove_node(&task2.ready_node);
    print_tasks(&head);

    return 0;
}
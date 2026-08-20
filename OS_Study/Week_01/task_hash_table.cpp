#include <cstddef>
#include <cstdint>
#include <iostream>
#include <type_traits>

struct HListNode {
    HListNode* next = nullptr;

    // 指向“那个指向当前节点的指针”
    HListNode** previous_next = nullptr;
};

struct HListHead {
    HListNode* first = nullptr;
};

struct Task {
    std::int32_t id = 0;
    std::int32_t priority = 0;
    HListNode hash_node;
};

static_assert(std::is_standard_layout_v<Task>);

constexpr std::size_t bucket_count = 4;

// 根据hash_node找回所属Task
Task* task_from_hash_node(HListNode* node)
{
    auto* address =
        reinterpret_cast<unsigned char*>(node);

    address -= offsetof(Task, hash_node);

    return reinterpret_cast<Task*>(address);
}

// 根据任务id选择哈希桶
std::size_t bucket_index(std::int32_t id)
{
    // TODO 1：
    // 返回 id % bucket_count
    return id % bucket_count;
}

// 把节点插入链表头部
void add_to_head(HListHead* head, HListNode* node)
{
    // 插入前：
    //
    // head->first -> old_first
    //
    // 插入后：
    //
    // head->first -> node -> old_first

    // TODO 2：
    // node->next指向原来的第一个节点
    node->next = head->first;

    // TODO 3：
    // 如果原来的第一个节点不为空，
    // 修改它的previous_next，使其指向node->next
    if (node->next != nullptr) {
        node->next->previous_next = &node->next;
    }
    // TODO 4：
    // head->first指向node
    head->first = node;
    // TODO 5：
    // node->previous_next指向head->first
    node->previous_next = &head->first;
}

// 从hlist中删除节点
void remove_node(HListNode* node)
{
    // TODO 6：
    // previous_next指向“那个指向当前节点的指针”
    // 因此修改*previous_next，就能让前面的位置跳过当前节点

    // TODO 7：
    // 如果后继节点不为空，
    // 更新后继节点的previous_next
    // 前面的指针跳过node，直接指向node的后继
    *node->previous_next = node->next;

    // 后继节点改为由前面的指针指向
    if (node->next != nullptr) {
        node->next->previous_next = node->previous_next;
    }
    // TODO 8：
    // 把node自己的两个指针设置为nullptr
    node->next = nullptr;
    node->previous_next = nullptr;
}

// 把任务加入哈希表
void insert_task(HListHead* table, Task* task)
{
    // TODO 9：
    // 根据task->id取得桶下标
    std::size_t id = bucket_index(task->id);
    // TODO 10：
    // 将task->hash_node插入对应桶的头部
    add_to_head(&table[id], &task->hash_node);
}

// 根据id查找任务
Task* find_task(HListHead* table, std::int32_t id)
{
    // TODO 11：
    // 根据id取得桶下标
    std::size_t index = bucket_index(id);
    // TODO 12：
    // 从table[index].first开始遍历
    //
    // 每个节点通过task_from_hash_node转换成Task*
    // 找到task->id == id时返回task
    HListNode* cur = table[index].first;
    while(cur != nullptr){
        Task* task = task_from_hash_node(cur);
        if(task->id == id){
            return task;
        }
        cur = cur->next;
    }
    return nullptr;
}

void print_table(HListHead* table)
{
    for (std::size_t index = 0;
         index < bucket_count;
         ++index) {
        std::cout << "bucket[" << index << "]:";

        HListNode* current = table[index].first;

        while (current != nullptr) {
            Task* task = task_from_hash_node(current);

            std::cout << " {id=" << task->id
                      << ", priority=" << task->priority
                      << "}";

            current = current->next;
        }

        std::cout << '\n';
    }
}

int main()
{
    HListHead table[bucket_count];

    Task task1{1, 5, {}};
    Task task2{5, 8, {}};
    Task task3{2, 3, {}};
    Task task4{9, 6, {}};

    // 1、5、9除以4的余数都是1，因此会发生哈希冲突
    insert_task(table, &task1);
    insert_task(table, &task2);
    insert_task(table, &task3);
    insert_task(table, &task4);

    print_table(table);

    Task* found = find_task(table, 5);

    if (found != nullptr) {
        std::cout << "found:"
                  << " id=" << found->id
                  << " priority=" << found->priority
                  << '\n';

        remove_node(&found->hash_node);
    }

    std::cout << "after removing task 5:\n";
    print_table(table);

    return 0;
}
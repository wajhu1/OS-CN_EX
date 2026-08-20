#include <iostream>
#include <string>
#include <vector>

using EventCallback = void (*)(int event, void* context);

struct Observer {
    int id = 0;
    EventCallback callback = nullptr;
    void* context = nullptr;
};

class EventSource {
public:
    void subscribe(const Observer& observer)
    {
        // TODO 1：
        // 把observer加入observers_
        observers_.push_back(observer);
    }

    bool unsubscribe(int observer_id)
    {
        // TODO 2：
        // 遍历observers_
        // 找到id等于observer_id的观察者
        // 使用erase删除并返回true
        //
        // 没找到返回false
        for(auto it = observers_.begin(); it != observers_.end(); ++it){
            if(it->id == observer_id){
                observers_.erase(it);
                return true;
            }
        }
        return false;
    }

    void notify(int event)
    {
        // TODO 3：
        // 遍历所有Observer
        //
        // callback不为空时调用：
        // observer.callback(event, observer.context);
        for(auto &it : observers_){
            if(it.callback != nullptr){
                it.callback(event, it.context);
            }
        }
    }

private:
    std::vector<Observer> observers_;
};

struct Logger {
    std::string name;
};

void log_event(int event, void* context)
{
    // TODO 4：
    // 把context恢复成Logger*
    //
    // 输出：
    // <name> received event <event>
    Logger* log = static_cast<Logger*>(context);
    std::cout << "<" << log->name << ">" << "received event <" << event << ">" <<std::endl;
}

int main()
{
    EventSource source;

    Logger logger1{"logger-1"};
    Logger logger2{"logger-2"};

    Observer observer1{
        1,
        log_event,
        &logger1
    };

    Observer observer2{
        2,
        log_event,
        &logger2
    };

    // TODO 5：注册两个观察者
    source.subscribe(observer1);
    source.subscribe(observer2);
    std::cout << "first notification:\n";

    // TODO 6：通知事件100
    source.notify(100);
    // TODO 7：注销observer1
    source.unsubscribe(observer1.id);
    std::cout << "second notification:\n";

    // TODO 8：通知事件200
    source.notify(200);
    return 0;
}
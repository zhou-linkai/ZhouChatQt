#ifndef SINGLETON_H
#define SINGLETON_H
#include <global.h>

template <typename T>
class Singleton{
protected:
    Singleton() = default;
    Singleton(const Singleton<T>&) = delete;
    Singleton &operator=(const Singleton<T>& other) = delete;
    // 为什么要用静态的成员变量，因为想让所有的单例类都返回的是一个实例，所以要用静态的
    // 如果一个static不初始化，运行时调用GetInstance(),编译的时候不出问题，但是在链接的时候就会出问题
    static std::shared_ptr<T> _instance;
public:
    static std::shared_ptr<T> GetInstance(){
        // 这里只想第一次调用这个函数的时候初始化
        // static s_flag在第一次呗构造的时候内部被标记为false，在第一次呗使用的时候标记为true，被初始化，之后在就不会被初始化了
        static std::once_flag s_flag;
        std::call_once(s_flag, [&](){
            // 这里为什么不用make_shared(T),因为make_shared需要访问类的构造函数，单例类的构造函数时protected的，没法被智能指针访问
            _instance = std::shared_ptr<T>(new T);
        });
        return _instance;
    }

    void PrintAddress(){
        std::cout << "_instance 的原始地址为：" << _instance.get() << std::endl;
    }

    ~Singleton(){
        std::cout << "this is singleton destruct" << std::endl;
    }
};

// 初始化，实例化
template <typename T>
std::shared_ptr<T> Singleton<T>::_instance = nullptr;
#endif // SINGLETON_H

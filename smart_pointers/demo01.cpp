// 2023-12-29 周康

#include<iostream>
#include<memory>

class MyClass
{
public:
    MyClass(int data):data_(data)
    {
        std::cout << "->MyClass(" << data_ << ")被创建\n";
    }

    ~MyClass()
    {
        std::cout << "->MyClass(" << data_ << ")被销毁\n";
    }

    void doSomething()
    {
        std::cout << "->执行操作，数据为：" << data_ << "\n";
    }

private:
    int data_;
};

// std::unique_ptr(独占智能指针)
// "独占所有权"
// 不可复制，不能将一个unique_ptr赋值或拷贝给另一个
// 可移动：可以通过std::move()将所有权转移给另一个unique_ptr

void testUniquePtr()
{
    std::cout << "---测试std::unique_ptr---\n";

    // 使用std::make_unique创建(C++14引入)
    std::unique_ptr<MyClass> ptr1 = std::make_unique<MyClass>(10);
    ptr1->doSomething();

    // std::unique<MyClass> ptr2 = ptr1;   // 禁止拷贝

    // 可以用std::move转移所有权
    std::unique_ptr<MyClass> ptr3 = std::move(ptr1);

    if(!ptr1)
    {
        std::cout << "->ptr1的所有权已转移，现在为空(nullptr)\n";
    }
    ptr3->doSomething();
}

// std:: shared_ptr(共享智能指针)
// 共享所有权：允许多个shared_ptr指向同一个内存对象
// 引用计数机制，当最后一个指向对象的shared_ptr被销毁（引用计数为0）时，内存才会被释放
void testSharedPtr()
{
    std::cout<< "---测试std::shared_ptr---\n";
    std::shared_ptr<MyClass> sp1 = std::make_shared<MyClass>(20);  // 推荐使用make_shared创建，比new安全高效
    std::cout << "->当前引用计数：" << sp1.use_count() << "\n";     // 输出1

    {
        // 在局部作用域创建一个共享指针
        std::shared_ptr<MyClass> sp2 = sp1;    // 发生拷贝，计数增加
        std::cout << "->sp2拷贝后，引用计数：" << sp1.use_count() << "\n";  // 输出2
        sp2->doSomething();
    }   // sp2离开作用域被销毁，计数器-1

    std::cout << "->局部作用域结束后，引用计数：" << sp1.use_count() << "\n"; //输出1

}  // 函数结束，sp1离开作用域，引用计数器降为0，自动销毁MyClass对象

// std::weak_ptr（弱引用智能指针）
// 用来观察shared_ptr，但不会增加引用计数
// 解决循环引用：如果两个对象互相持有对方的shared_ptr，会导致引用计数永远无法归零，weak_ptr用来打破这种死结

int main()
{
    // testUniquePtr();
    // testSharedPtr();

    return 0;
}
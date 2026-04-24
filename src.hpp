
#ifndef SRC_HPP
#define SRC_HPP

#include <stdexcept>
#include <initializer_list>
#include <typeinfo>
#include <vector>
// 以上是你所需要的头文件，如果你想使用其它头文件，请询问助教
// 禁止使用 std::shared_ptr 与 std::any

namespace sjtu {

class control_block_base {
public:
    virtual ~control_block_base() = default;
    virtual const std::type_info& get_type() const = 0;
    
    void add_ref() { ++ref_count; }
    void release() { 
        if (--ref_count == 0) {
            delete this;
        }
    }
    
    int get_ref_count() const { return ref_count; }
    
private:
    int ref_count = 1;
};

template <typename T>
class control_block : public control_block_base {
public:
    explicit control_block(T* ptr) : data(ptr) {}
    
    ~control_block() override {
        delete data;
    }
    
    const std::type_info& get_type() const override {
        return typeid(T);
    }
    
    T* get_data() const { return data; }
    
private:
    T* data;
};

class any_ptr {
private:
    control_block_base* ctrl_block;
    
    template <typename T>
    control_block<T>* get_typed_control_block() const {
        return static_cast<control_block<T>*>(ctrl_block);
    }
    
public:
    /**
     * @brief 默认构造函数，行为应与创建空指针类似
     * 
     */
    any_ptr() : ctrl_block(nullptr) {}

    /**
     * @brief 拷贝构造函数，要求拷贝的层次为浅拷贝，即该对象与被拷贝对象的内容指向同一块内存
     * @note 若将指针作为参数传入，则指针的生命周期由该对象管理
     * @example
     *  any_ptr a = make_any_ptr(1);
     *  any_ptr b = a;
     *  a.unwrap<int> = 2;
     *  std::cout << b << std::endl; // 2
     * @param other
     */
    any_ptr(const any_ptr &other) : ctrl_block(other.ctrl_block) {
        if (ctrl_block) {
            ctrl_block->add_ref();
        }
    }
    
    template <class T> any_ptr(T *ptr) : ctrl_block(nullptr) {
        if (ptr) {
            ctrl_block = new control_block<T>(ptr);
        }
    }

    /**
     * @brief 析构函数，注意若一块内存被多个对象共享，那么只有最后一个析构的对象需要释放内存
     * @example
     *  any_ptr a = make_any_ptr(1);
     *  {
     *    any_ptr b = a;
     *  }
     *  std::cout << a << std::endl; // valid
     * @example
     *  int *p = new int(1);
     *  {
     *    any_ptr a = p;
     *  }
     *  std::cout << *p << std::endl; // invalid
     * 
     */
    ~any_ptr() {
        if (ctrl_block) {
            ctrl_block->release();
        }
    }

    /**
     * @brief 拷贝赋值运算符，要求拷贝的层次为浅拷贝，即该对象与被拷贝对象的内容指向同一块内存
     * @note 应与指针拷贝赋值运算符的语义相近
     * @param other
     * @return any_ptr&
     */
    any_ptr &operator=(const any_ptr &other) {
        if (this != &other) {
            if (ctrl_block) {
                ctrl_block->release();
            }
            ctrl_block = other.ctrl_block;
            if (ctrl_block) {
                ctrl_block->add_ref();
            }
        }
        return *this;
    }
    
    template <class T> any_ptr &operator=(T *ptr) {
        if (ctrl_block) {
            ctrl_block->release();
        }
        if (ptr) {
            ctrl_block = new control_block<T>(ptr);
        } else {
            ctrl_block = nullptr;
        }
        return *this;
    }

    /**
     * @brief 获取该对象指向的值的引用
     * @note 若该对象指向的值不是 T 类型，则抛出异常 std::bad_cast
     * @example
     *  any_ptr a = make_any_ptr(1);
     *  std::cout << a.unwrap<int>() << std::endl; // 1
     * @tparam T
     * @return T&
     */
    template <class T> T &unwrap() {
        if (!ctrl_block) {
            throw std::bad_cast();
        }
        if (ctrl_block->get_type() != typeid(T)) {
            throw std::bad_cast();
        }
        return *get_typed_control_block<T>()->get_data();
    }
    
    // const version of unwrap
    template <class T> const T &unwrap() const {
        if (!ctrl_block) {
            throw std::bad_cast();
        }
        if (ctrl_block->get_type() != typeid(T)) {
            throw std::bad_cast();
        }
        return *get_typed_control_block<T>()->get_data();
    }
};

/**
 * @brief 由指定类型的值构造一个 any_ptr 对象
 * @example
 *  any_ptr a = make_any_ptr(1);
 *  any_ptr v = make_any_ptr<std::vector<int>>(1, 2, 3);
 *  any_ptr m = make_any_ptr<std::map<int, int>>({{1, 2}, {3, 4}});
 * @tparam T
 * @param t
 * @return any_ptr
 */
template <class T> any_ptr make_any_ptr(const T &t) { return any_ptr(new T(t)); }

// Variadic template version for constructor arguments
template <class T, class... Args> any_ptr make_any_ptr(Args&&... args) { 
    return any_ptr(new T(std::forward<Args>(args)...)); 
}

// Special version for std::vector with initializer list
template <class T> any_ptr make_any_ptr(std::initializer_list<T> init) {
    return any_ptr(new std::vector<T>(init));
}

// Special version for containers that take initializer lists
template <class T> any_ptr make_any_ptr(std::initializer_list<typename T::value_type> init) {
    return any_ptr(new T(init));
}

}  // namespace sjtu

#endif

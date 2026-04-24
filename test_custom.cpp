

#include "src.hpp"

#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>

class CustomClass {
public:
    int value;
    std::string name;
    
    CustomClass(int v = 0, const std::string& n = "") : value(v), name(n) {}
    
    void print() const {
        std::cout << "CustomClass(value=" << value << ", name=" << name << ")" << std::endl;
    }
};

int main() {
    std::cout << "=== Testing basic functionality ===" << std::endl;
    
    // Test basic types
    sjtu::any_ptr int_ptr = sjtu::make_any_ptr(42);
    std::cout << "int: " << int_ptr.unwrap<int>() << std::endl;
    
    sjtu::any_ptr str_ptr = sjtu::make_any_ptr(std::string("Hello"));
    std::cout << "string: " << str_ptr.unwrap<std::string>() << std::endl;
    
    // Test copy semantics
    sjtu::any_ptr int_ptr2 = int_ptr;
    int_ptr2.unwrap<int>() = 100;
    std::cout << "After modification via copy: " << int_ptr.unwrap<int>() << std::endl;
    
    // Test assignment
    sjtu::any_ptr ptr3;
    ptr3 = int_ptr;
    std::cout << "After assignment: " << ptr3.unwrap<int>() << std::endl;
    
    std::cout << "\n=== Testing containers ===" << std::endl;
    
    // Test vector
    sjtu::any_ptr vec_ptr = sjtu::make_any_ptr<std::vector<int>>({1, 2, 3, 4, 5});
    auto& vec = vec_ptr.unwrap<std::vector<int>>();
    std::cout << "vector size: " << vec.size() << std::endl;
    for (int x : vec) std::cout << x << " ";
    std::cout << std::endl;
    
    // Test map
    sjtu::any_ptr map_ptr = sjtu::make_any_ptr<std::map<std::string, int>>({{"a", 1}, {"b", 2}});
    auto& map = map_ptr.unwrap<std::map<std::string, int>>();
    std::cout << "map size: " << map.size() << std::endl;
    for (const auto& [k, v] : map) std::cout << k << ":" << v << " ";
    std::cout << std::endl;
    
    std::cout << "\n=== Testing custom class ===" << std::endl;
    
    // Test custom class
    sjtu::any_ptr custom_ptr = sjtu::make_any_ptr<CustomClass>(123, "test");
    custom_ptr.unwrap<CustomClass>().print();
    
    std::cout << "\n=== Testing type safety ===" << std::endl;
    
    // Test type checking
    try {
        int_ptr.unwrap<std::string>();
        std::cout << "ERROR: Should have thrown bad_cast!" << std::endl;
    } catch (const std::bad_cast& e) {
        std::cout << "Correctly caught bad_cast for wrong type" << std::endl;
    }
    
    // Test null pointer
    sjtu::any_ptr null_ptr;
    try {
        null_ptr.unwrap<int>();
        std::cout << "ERROR: Should have thrown bad_cast for null!" << std::endl;
    } catch (const std::bad_cast& e) {
        std::cout << "Correctly caught bad_cast for null pointer" << std::endl;
    }
    
    std::cout << "\n=== Testing destructor behavior ===" << std::endl;
    
    // Test automatic cleanup
    {
        sjtu::any_ptr temp_ptr = sjtu::make_any_ptr<std::string>("temporary");
        std::cout << "Created temporary string: " << temp_ptr.unwrap<std::string>() << std::endl;
    }
    std::cout << "temp_ptr went out of scope, should be cleaned up" << std::endl;
    
    std::cout << "\nAll tests completed successfully!" << std::endl;
    
    return 0;
}


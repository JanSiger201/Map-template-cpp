#include "Employee.h"

Employee::Employee(const std::string& name,
                   const std::string& position,
                   unsigned int age)
    : name(name), position(position), age(age) {}

std::ostream& operator<<(std::ostream& os, const Employee& employee) {
    os << employee.name << ", " << employee.position << ", " << employee.age;
    return os;
}

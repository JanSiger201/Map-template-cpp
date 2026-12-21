#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <iostream>
#include <string>

class Employee {
public:
    std::string name;
    std::string position;
    unsigned int age;

    Employee(const std::string& name = "",
             const std::string& position = "",
             unsigned int age = 0);
};

std::ostream& operator<<(std::ostream& os, const Employee& employee);

#endif

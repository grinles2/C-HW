#include <iostream>
#include <cstring>


class Student {
private:
    char name[60];
    int age;

public:
    Student() {
        name[0] = '\0';
        age = 0;
    }

    explicit Student(const char* studentName, int studentAge) {
        if (studentName != nullptr) {
            strcpy_s(name, sizeof(name), studentName);
        }
        else {
            name[0] = '\0';
        }
        age = (studentAge >= 0) ? studentAge : 0;
    }

    void setName(const char* studentName) {
        if (studentName != nullptr) {
            strcpy_s(name, sizeof(name), studentName);
        }
    }

    const char* getName() const {
        return name;
    }

    void setAge(int studentAge) {
        if (studentAge >= 0) {
            age = studentAge;
        }
    }

    int getAge() const {
        return age;
    }

    void print() const {
        std::cout << "Name: " << name << ", Age: " << age << '\n';
    }
};

class Group {
private:
    char* groupName;
    Student* students;
    int size;

public:
    Group() : groupName(nullptr), students(nullptr), size(0) {
        setGroupName("Unnamed");
    }

    explicit Group(const char* name) : groupName(nullptr), students(nullptr), size(0) {
        setGroupName(name);
    }

    Group(const Group& other) : groupName(nullptr), students(nullptr), size(0) {
        setGroupName(other.groupName);
        if (other.size > 0 && other.students != nullptr) {
            size = other.size;
            students = new Student[size];
            for (int i = 0; i < size; i++) {
                students[i] = other.students[i];
            }
        }
    }

    Group& operator=(const Group& other) {
        if (this == &other) {
            return *this;
        }
        delete[] groupName;
        delete[] students;
        groupName = nullptr;
        students = nullptr;
        size = 0;

        setGroupName(other.groupName);
        if (other.size > 0 && other.students != nullptr) {
            size = other.size;
            students = new Student[size];
            for (int i = 0; i < size; i++) {
                students[i] = other.students[i];
            }
        }
        return *this;
    }

    ~Group() {
        delete[] groupName;
        delete[] students;
    }

    void setGroupName(const char* name) {
        delete[] groupName;
        if (name != nullptr) {
            int len = strlen(name) + 1;
            groupName = new char[len];
            strcpy_s(groupName, len, name);
        }
        else {
            groupName = new char[1];
            groupName[0] = '\0';
        }
    }

    const char* getGroupName() const {
        return groupName;
    }

    int getSize() const {
        return size;
    }

    const Student* getStudents() const {
        return students;
    }

    void addStudent(const Student& s) {
        Student* temp = new Student[size + 1];
        for (int i = 0; i < size; i++) {
            temp[i] = students[i];
        }
        temp[size] = s;
        delete[] students;
        students = temp;
        size++;
    }

    bool removeStudent(int index) {
        if (index < 0 || index >= size) {
            return false;
        }
        if (size == 1) {
            delete[] students;
            students = nullptr;
            size = 0;
            return true;
        }
        Student* temp = new Student[size - 1];
        for (int i = 0, j = 0; i < size; i++) {
            if (i != index) {
                temp[j++] = students[i];
            }
        }
        delete[] students;
        students = temp;
        size--;
        return true;
    }

    void printGroup() const {
        std::cout << "Group: " << (groupName ? groupName : "") << " (Students: " << size << ")\n";
        for (int i = 0; i < size; i++) {
            std::cout << i + 1 << ". ";
            students[i].print();
        }
    }
};

int main() {
    
    Group* group = new Group("Group-1");
    int choice = -1;

    while (choice != 0) {
        std::cout << "\n1. Create new group\n";
        std::cout << "2. Add student\n";
        std::cout << "3. Remove student\n";
        std::cout << "4. Show group info\n";
        std::cout << "0. Exit\n";
        std::cout << "Choice: ";
        std::cin >> choice;

        if (choice == 1) {
            char name[60];
            std::cout << "Enter new group name: ";
            std::cin.ignore();
            std::cin.getline(name, 60);
            delete group;
            group = new Group(name);
            std::cout << "New group created: " << group->getGroupName() << '\n';
        } else if (choice == 2) {
            char studentName[60];
            int age;
            std::cout << "Enter student name: ";
            std::cin.ignore();
            std::cin.getline(studentName, 60);
            std::cout << "Enter student age: ";
            std::cin >> age;
            Student s(studentName, age);
            group->addStudent(s);
            std::cout << "Student added.\n";
        } else if (choice == 3) {
            int index;
            std::cout << "Enter student number to remove (1.." << group->getSize() << "): ";
            std::cin >> index;
            if (group->removeStudent(index - 1)) {
                std::cout << "Student removed.\n";
            } else {
                std::cout << "Invalid index.\n";
            }
        } else if (choice == 4) {
            group->printGroup();
        }
    }

    delete group;
    

    return 0;
}
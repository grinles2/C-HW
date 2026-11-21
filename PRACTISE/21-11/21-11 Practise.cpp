#include <iostream>
#include <cstring>

// 1
class Book {
private:
    char author[60];
    char title[80];
    char publisher[60];
    int year;
    int pages;

public:
    Book() {
        author[0] = '\0';
        title[0] = '\0';
        publisher[0] = '\0';
        year = 0;
        pages = 0;
    }

    explicit Book(const char* bookAuthor, const char* bookTitle, const char* bookPublisher, int bookYear, int bookPages) {
        strcpy_s(author, sizeof(author), bookAuthor);
        strcpy_s(title, sizeof(title), bookTitle);
        strcpy_s(publisher, sizeof(publisher), bookPublisher);
        year = bookYear;
        pages = bookPages;
    }

    void print() const {
		std::cout << "Author: " << author
            << ", Title: " << title
            << ", Publisher: " << publisher
            << ", Year: " << year
            << ", Pages: " << pages << '\n';
    }

    bool hasAuthor(const char* targetAuthor) const {
        return strcmp(author, targetAuthor) == 0;
    }

    bool hasPublisher(const char* targetPublisher) const {
        return strcmp(publisher, targetPublisher) == 0;
    }

    bool isAfterYear(int targetYear) const {
        return year > targetYear;
    }
};

// 2
class Worker {
private:
    char fullName[80];
    char position[50];
    int hireYear;
    double salary;

public:
    Worker() {
        fullName[0] = '\0';
        position[0] = '\0';
        hireYear = 0;
        salary = 0.0;
    }

    explicit Worker(const char* name, const char* pos, int year, double sal) {
        strcpy_s(fullName, sizeof(fullName), name);
        strcpy_s(position, sizeof(position), pos);
        hireYear = year;
        salary = sal;
    }

    void print() const {
        std::cout << "Name: " << fullName
            << ", Position: " << position
            << ", Hire year: " << hireYear
            << ", Salary: " << salary << '\n';
    }

    bool hasExperienceMoreThan(int minYears, int currentYear) const {
        return (currentYear - hireYear) > minYears;
    }

    bool hasSalaryMoreThan(double minSalary) const {
        return salary > minSalary;
    }

    bool hasPosition(const char* targetPosition) const {
        return strcmp(position, targetPosition) == 0;
    }
};

int main() {
    
    // 1
    
    const int bookCount = 3;
    Book books[bookCount] = {
        Book("Shevchenko", "Kobzar", "Osnovy", 1840, 320),
        Book("Ivan", "Bla Bla bla", "ABCDE", 1700, 256),
        Book("Shevchenko", "Parampam", "ABCDE", 2000, 128)
    };

    std::cout << "==========================" << '\n' << "Books by Shevchenko:\n";
    for (int i = 0; i < bookCount; i++) {
        if (books[i].hasAuthor("Shevchenko")) {
            books[i].print();
        }
    }

    std::cout << "==========================" << '\n' << "Books by ABCDE:\n";
    for (int i = 0; i < bookCount; i++) {
        if (books[i].hasPublisher("ABCDE")) {
            books[i].print();
        }
    }

    std::cout << "==========================" << '\n' << "Books after 1850:\n";
    for (int i = 0; i < bookCount; i++) {
        if (books[i].isAfterYear(1850)) {
            books[i].print();
        }
    }
    
   
    // 2
    /*
    const int workerCount = 3;
    const int currentYear = 2026;
    Worker workers[workerCount] = {
        Worker("Yancen Artur", "Developer", 2018, 35000.0),
        Worker("Melnyk Andrey", "Manager", 2023, 28000.0),
        Worker("Holovkovskyi Kyrylo", "Developer", 2009, 98000.0)
    };

    std::cout << "Workers with experience > 5 years:\n";
    for (int i = 0; i < workerCount; i++) {
        if (workers[i].hasExperienceMoreThan(5, currentYear)) {
            workers[i].print();
        }
    }

    std::cout << "Workers with salary > 30000:\n";
    for (int i = 0; i < workerCount; i++) {
        if (workers[i].hasSalaryMoreThan(30000.0)) {
            workers[i].print();
        }
    }

    std::cout << "Workers with position Developer:\n";
    for (int i = 0; i < workerCount; i++) {
        if (workers[i].hasPosition("Developer")) {
            workers[i].print();
        }
    }

    */
    

    return 0;
}
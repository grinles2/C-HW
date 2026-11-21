#include <iostream>
#include <cstring>

class Contact {
private:
    char* fullName;
    char homePhone[25];
    char workPhone[25];
    char mobilePhone[25];
    char info[100];

    void copyName(const char* name) {
        delete[] fullName;
        if (name != nullptr) {
            int len = strlen(name) + 1;
            fullName = new char[len];
            strcpy_s(fullName, len, name);
        }
        else {
            fullName = new char[1];
            fullName[0] = '\0';
        }
    }

public:
    Contact()
        : fullName(nullptr), homePhone(""), workPhone(""), mobilePhone(""), info("") {
        copyName("");
    }

    Contact(const char* name, const char* home, const char* work, const char* mobile, const char* extraInfo)
        : fullName(nullptr) {
        copyName(name);
        strcpy_s(homePhone, sizeof(homePhone), home ? home : "");
        strcpy_s(workPhone, sizeof(workPhone), work ? work : "");
        strcpy_s(mobilePhone, sizeof(mobilePhone), mobile ? mobile : "");
        strcpy_s(info, sizeof(info), extraInfo ? extraInfo : "");
    }

    Contact(const Contact& other)
        : fullName(nullptr) {
        copyName(other.fullName);
        strcpy_s(homePhone, sizeof(homePhone), other.homePhone);
        strcpy_s(workPhone, sizeof(workPhone), other.workPhone);
        strcpy_s(mobilePhone, sizeof(mobilePhone), other.mobilePhone);
        strcpy_s(info, sizeof(info), other.info);
    }

    Contact& operator=(const Contact& other) {
        if (this == &other) {
            return *this;
        }
        copyName(other.fullName);
        strcpy_s(homePhone, sizeof(homePhone), other.homePhone);
        strcpy_s(workPhone, sizeof(workPhone), other.workPhone);
        strcpy_s(mobilePhone, sizeof(mobilePhone), other.mobilePhone);
        strcpy_s(info, sizeof(info), other.info);
        return *this;
    }

    ~Contact() {
        delete[] fullName;
    }

    inline void setFullName(const char* name) {
        copyName(name);
    }

    inline const char* getFullName() const {
        return fullName;
    }

    inline void setHomePhone(const char* phone) {
        strcpy_s(homePhone, sizeof(homePhone), phone ? phone : "");
    }

    inline const char* getHomePhone() const {
        return homePhone;
    }

    inline void setWorkPhone(const char* phone) {
        strcpy_s(workPhone, sizeof(workPhone), phone ? phone : "");
    }

    inline const char* getWorkPhone() const {
        return workPhone;
    }

    inline void setMobilePhone(const char* phone) {
        strcpy_s(mobilePhone, sizeof(mobilePhone), phone ? phone : "");
    }

    inline const char* getMobilePhone() const {
        return mobilePhone;
    }

    inline void setInfo(const char* extraInfo) {
        strcpy_s(info, sizeof(info), extraInfo ? extraInfo : "");
    }

    inline const char* getInfo() const {
        return info;
    }

    void print() const {
        std::cout << "Name: " << (fullName ? fullName : "")
            << " | Home: " << homePhone
            << " | Work: " << workPhone
            << " | Mobile: " << mobilePhone
            << " | Info: " << info << '\n';
    }
};

class PhoneBook {
private:
    Contact* contacts;
    int size;

public:
    PhoneBook() : contacts(nullptr), size(0) {}

    ~PhoneBook() {
        delete[] contacts;
    }

    void addContact(const Contact& c) {
        Contact* temp = new Contact[size + 1];
        for (int i = 0; i < size; i++) {
            temp[i] = contacts[i];
        }
        temp[size] = c;
        delete[] contacts;
        contacts = temp;
        size++;
    }

    bool removeContact(int index) {
        if (index < 0 || index >= size) {
            return false;
        }
        if (size == 1) {
            delete[] contacts;
            contacts = nullptr;
            size = 0;
            return true;
        }
        Contact* temp = new Contact[size - 1];
        for (int i = 0, j = 0; i < size; i++) {
            if (i != index) {
                temp[j++] = contacts[i];
            }
        }
        delete[] contacts;
        contacts = temp;
        size--;
        return true;
    }

    void searchByName(const char* name) const {
        if (!name) return;
        bool found = false;
        for (int i = 0; i < size; i++) {
            if (strcmp(contacts[i].getFullName(), name) == 0) {
                std::cout << i + 1 << ". ";
                contacts[i].print();
                found = true;
            }
        }
        if (!found) {
            std::cout << "Contact not found.\n";
        }
    }

    void showAll() const {
        if (size == 0) {
            std::cout << "Phone book is empty.\n";
            return;
        }
        for (int i = 0; i < size; i++) {
            std::cout << i + 1 << ". ";
            contacts[i].print();
        }
    }

    bool saveToFile(const char* filename) const {
        FILE* f = nullptr;
        fopen_s(&f, filename, "w");
        if (!f) {
            return false;
        }
        fprintf_s(f, "%d\n", size);
        for (int i = 0; i < size; i++) {
            const char* name = contacts[i].getFullName();
            int nameLen = name ? (int)strlen(name) : 0;
            fprintf_s(f, "%d\n", nameLen);
            if (nameLen > 0) {
                fwrite(name, sizeof(char), nameLen, f);
            }
            fprintf_s(f, "\n%s\n%s\n%s\n%s\n",
                contacts[i].getHomePhone(),
                contacts[i].getWorkPhone(),
                contacts[i].getMobilePhone(),
                contacts[i].getInfo());
        }
        fclose(f);
        return true;
    }

    bool loadFromFile(const char* filename) {
        FILE* f = nullptr;
        fopen_s(&f, filename, "r");
        if (!f) {
            return false;
        }
        int newSize = 0;
        if (fscanf_s(f, "%d\n", &newSize) != 1 || newSize < 0) {
            fclose(f);
            return false;
        }

        delete[] contacts;
        contacts = nullptr;
        size = 0;

        if (newSize > 0) {
            contacts = new Contact[newSize];
            size = newSize;
            for (int i = 0; i < size; i++) {
                int nameLen = 0;
                fscanf_s(f, "%d\n", &nameLen);
                char* nameBuf = new char[nameLen + 1];
                if (nameLen > 0) {
                    fread(nameBuf, sizeof(char), nameLen, f);
                }
                nameBuf[nameLen] = '\0';
                fgetc(f);

                char home[25] = "";
                char work[25] = "";
                char mobile[25] = "";
                char info[100] = "";

                fgets(home, sizeof(home), f);
                home[strcspn(home, "\r\n")] = '\0';

                fgets(work, sizeof(work), f);
                work[strcspn(work, "\r\n")] = '\0';

                fgets(mobile, sizeof(mobile), f);
                mobile[strcspn(mobile, "\r\n")] = '\0';

                fgets(info, sizeof(info), f);
                info[strcspn(info, "\r\n")] = '\0';

                contacts[i].setFullName(nameBuf);
                contacts[i].setHomePhone(home);
                contacts[i].setWorkPhone(work);
                contacts[i].setMobilePhone(mobile);
                contacts[i].setInfo(info);

                delete[] nameBuf;
            }
        }

        fclose(f);
        return true;
    }
};

int main() {
    PhoneBook book;
    int choice = -1;

    while (choice != 0) {
        std::cout << "\n1. Add contact\n";
        std::cout << "2. Remove contact\n";
        std::cout << "3. Search by full name\n";
        std::cout << "4. Show all contacts\n";
        std::cout << "5. Save to file\n";
        std::cout << "6. Load from file\n";
        std::cout << "0. Exit\n";
        std::cout << "Choice: ";
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 1) {
            char name[100], home[25], work[25], mobile[25], info[100];
            std::cout << "Full name: ";
            std::cin.getline(name, 100);
            std::cout << "Home phone: ";
            std::cin.getline(home, 25);
            std::cout << "Work phone: ";
            std::cin.getline(work, 25);
            std::cout << "Mobile phone: ";
            std::cin.getline(mobile, 25);
            std::cout << "Additional info: ";
            std::cin.getline(info, 100);

            Contact c(name, home, work, mobile, info);
            book.addContact(c);
            std::cout << "Contact added.\n";
        } else if (choice == 2) {
            int idx;
            std::cout << "Enter contact number to remove: ";
            std::cin >> idx;
            if (book.removeContact(idx - 1)) {
                std::cout << "Contact removed.\n";
            } else {
                std::cout << "Invalid index.\n";
            }
        } else if (choice == 3) {
            char name[100];
            std::cout << "Enter full name to search: ";
            std::cin.getline(name, 100);
            book.searchByName(name);
        } else if (choice == 4) {
            book.showAll();
        } else if (choice == 5) {
            if (book.saveToFile("phonebook.txt")) {
                std::cout << "Saved to phonebook.txt\n";
            } else {
                std::cout << "Failed to save file.\n";
            }
        } else if (choice == 6) {
            if (book.loadFromFile("phonebook.txt")) {
                std::cout << "Loaded from phonebook.txt\n";
            } else {
                std::cout << "Failed to load file.\n";
            }
        }
    }
    

    return 0;
}
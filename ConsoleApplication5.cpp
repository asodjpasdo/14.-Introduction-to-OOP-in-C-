#include <iostream>
#include <cstring>
#include <fstream>

using namespace std;

class Contact {
private:
    char* fullName;
    char homePhone[20];
    char workPhone[20];
    char mobilePhone[20];
    char info[100];

public:
    Contact() {
        fullName = nullptr;
        homePhone[0] = workPhone[0] = mobilePhone[0] = info[0] = '\0';
    }

    Contact(const char* name, const char* home,
        const char* work, const char* mobile, const char* inf)
    {
        fullName = new char[strlen(name) + 1];
        strcpy_s(fullName, strlen(name) + 1, name);

        strcpy_s(homePhone, 20, home);
        strcpy_s(workPhone, 20, work);
        strcpy_s(mobilePhone, 20, mobile);
        strcpy_s(info, 100, inf);
    }

    ~Contact() {
        delete[] fullName;
    }

    inline const char* getName() const {
        return fullName;
    }

    void input() {
        char buffer[100];

        cout << "Fullname: ";
        cin.ignore();
        cin.getline(buffer, 100);

        fullName = new char[strlen(buffer) + 1];
        strcpy_s(fullName, strlen(buffer) + 1, buffer);

        cout << "home phone: ";
        cin.getline(homePhone, 20);

        cout << "work phone: ";
        cin.getline(workPhone, 20);

        cout << "mobile phone: ";
        cin.getline(mobilePhone, 20);

        cout << "info: ";
        cin.getline(info, 100);
    }

    void show() const {
        cout << "\nFullname: " << fullName
            << "\nHome phone: " << homePhone
            << "\nWork phone " << workPhone
            << "\nMobile phone: " << mobilePhone
            << "\ninfo: " << info << endl;
    }

    void save(ofstream& file) {
        file << fullName << endl
            << homePhone << endl
            << workPhone << endl
            << mobilePhone << endl
            << info << endl;
    }

    void load(ifstream& file) {
        char buffer[100];

        file.getline(buffer, 100);
        fullName = new char[strlen(buffer) + 1];
        strcpy_s(fullName, strlen(buffer) + 1, buffer);

        file.getline(homePhone, 20);
        file.getline(workPhone, 20);
        file.getline(mobilePhone, 20);
        file.getline(info, 100);
    }
};

class PhoneBook {
private:
    Contact* contacts;
    int count;
    int capacity;

public:
    PhoneBook(int cap = 100) : count(0), capacity(cap) {
        contacts = new Contact[capacity];
    }

    ~PhoneBook() {
        delete[] contacts;
    }

    void add() {
        if (count >= capacity) return;
        contacts[count].input();
        count++;
    }

    void showAll() const {
        for (int i = 0; i < count; i++)
            contacts[i].show();
    }

    void search(const char* name) const {
        for (int i = 0; i < count; i++) {
            if (strcmp(contacts[i].getName(), name) == 0)
                contacts[i].show();
        }
    }

    void remove(const char* name) {
        for (int i = 0; i < count; i++) {
            if (strcmp(contacts[i].getName(), name) == 0) {
                for (int j = i; j < count - 1; j++)
                    contacts[j] = contacts[j + 1];
                count--;
                return;
            }
        }
    }

    void saveToFile(const char* filename) {
        ofstream file(filename);
        file << count << endl;
        for (int i = 0; i < count; i++)
            contacts[i].save(file);
        file.close();
    }

    void loadFromFile(const char* filename) {
        ifstream file(filename);
        file >> count;
        file.ignore();
        for (int i = 0; i < count; i++)
            contacts[i].load(file);
        file.close();
    }
};

int main() {
    PhoneBook book;
    int choice;
    char name[100];

    do {
        cout << "\n1.add subscriber"
            << "\n2.deletesubscriber"
            << "\n3.find with fullname"
            << "\n4.Show all"
            << "\n5.Save in file"
            << "\n6.load file"
            << "\n0.exit"
            << "\nChoose: ";
        cin >> choice;

        switch (choice) {
        case 1:
            book.add();
            break;
        case 2:
            cout << "Fullname: ";
            cin.ignore();
            cin.getline(name, 100);
            book.remove(name);
            break;
        case 3:
            cout << "Fullname: ";
            cin.ignore();
            cin.getline(name, 100);
            book.search(name);
            break;
        case 4:
            book.showAll();
            break;
        case 5:
            book.saveToFile("phonebook.txt");
            break;
        case 6:
            book.loadFromFile("phonebook.txt");
            break;
        }
    } while (choice != 0);

    return 0;
}

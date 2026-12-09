#include <iostream>
#include <iomanip>
#include <limits>
#include <sstream>
#include <string>

struct Student {
    int id{};
    std::string name;
    std::string department;
    int year{};
    double gpa{};
};

struct Node {
    Student data;
    Node* prev;
    Node* next;
};

class StudentList {
public:
    StudentList() : head_(nullptr), tail_(nullptr), count_(0) {}
    ~StudentList() { clear(); }

    StudentList(const StudentList&) = delete;
    StudentList& operator=(const StudentList&) = delete;

    bool addFirst(const Student& s) {
        if (!canInsert(s)) return false;
        Node* n = createNode(s);
        if (head_ == nullptr) {
            head_ = tail_ = n;
        } else {
            n->next = head_;
            head_->prev = n;
            head_ = n;
        }
        ++count_;
        std::cout << "Student added at the beginning.\n";
        return true;
    }

    bool addLast(const Student& s) {
        if (!canInsert(s)) return false;
        Node* n = createNode(s);
        if (tail_ == nullptr) {
            head_ = tail_ = n;
        } else {
            tail_->next = n;
            n->prev = tail_;
            tail_ = n;
        }
        ++count_;
        std::cout << "Student added at the end.\n";
        return true;
    }

    // Positions are 1-based: 1 means the beginning.
    bool insertAt(int position, const Student& s) {
        if (position < 1 || position > count_ + 1) {
            std::cout << "Rejected: position must be between 1 and "
                      << count_ + 1 << ".\n";
            return false;
        }
        if (position == 1) return addFirst(s);
        if (position == count_ + 1) return addLast(s);
        if (!canInsert(s)) return false;

        Node* before = head_;
        for (int i = 1; i < position - 1; ++i)
            before = before->next;

        Node* after = before->next;
        Node* n = createNode(s);
        n->prev = before;
        n->next = after;
        before->next = n;
        after->prev = n;
        ++count_;
        std::cout << "Student inserted at position " << position << ".\n";
        return true;
    }

    void displayForward() const {
        if (!head_) {
            std::cout << "The list is empty.\n";
            return;
        }
        printHeader();
        for (const Node* cur = head_; cur; cur = cur->next)
            printRecord(cur->data);
    }

    void displayBackward() const {
        if (!tail_) {
            std::cout << "The list is empty.\n";
            return;
        }
        printHeader();
        for (const Node* cur = tail_; cur; cur = cur->prev)
            printRecord(cur->data);
    }

    Node* findById(int id) const {
        for (Node* cur = head_; cur; cur = cur->next)
            if (cur->data.id == id) return cur;
        return nullptr;
    }

    void displaySearchResult(int id) const {
        const Node* found = findById(id);
        if (!found) {
            std::cout << "No student with ID " << id << ".\n";
            return;
        }
        printHeader();
        printRecord(found->data);
    }

    bool updateById(int id, const Student& changes) {
        Node* target = findById(id);
        if (!target) {
            std::cout << "Rejected: no student with ID " << id << ".\n";
            return false;
        }
        Student updated = changes;
        updated.id = id; // Student ID is not changed during an update.
        std::string reason;
        if (!isValid(updated, reason)) {
            std::cout << "Rejected: " << reason << "\n";
            return false;
        }
        target->data = updated;
        std::cout << "Student updated.\n";
        return true;
    }

    bool deleteById(int id) {
        Node* target = findById(id);
        if (!target) {
            std::cout << "Rejected: no student with ID " << id << ".\n";
            return false;
        }
        if (target->prev)
            target->prev->next = target->next;
        else
            head_ = target->next;

        if (target->next)
            target->next->prev = target->prev;
        else
            tail_ = target->prev;

        delete target;
        --count_;
        std::cout << "Student deleted.\n";
        return true;
    }

    int size() const { return count_; }

private:
    Node* head_;
    Node* tail_;
    int count_;

    static bool isBlank(const std::string& value) {
        return value.find_first_not_of(" \\t\n\\r") == std::string::npos;
    }

    static bool isValid(const Student& s, std::string& reason) {
        if (s.id <= 0) {
            reason = "ID must be a positive whole number.";
            return false;
        }
        if (isBlank(s.name)) {
            reason = "Name cannot be empty.";
            return false;
        }
        if (isBlank(s.department)) {
            reason = "Department cannot be empty.";
            return false;
        }
        if (s.year < 1 || s.year > 6) {
            reason = "Year of study must be between 1 and 6.";
            return false;
        }
        if (s.gpa < 0.0 || s.gpa > 4.0) {
            reason = "GPA must be between 0.0 and 4.0.";
            return false;
        }
        return true;
    }

    bool canInsert(const Student& s) const {
        std::string reason;
        if (!isValid(s, reason)) {
            std::cout << "Rejected: " << reason << "\n";
            return false;
        }
        if (findById(s.id)) {
            std::cout << "Rejected: student ID " << s.id
                      << " already exists.\n";
            return false;
        }
        return true;
    }

    static Node* createNode(const Student& s) {
        Node* n = new Node{s, nullptr, nullptr};
        return n;
    }

    static void printHeader() {
        std::cout << std::left << std::setw(10) << "ID"
                  << std::setw(25) << "Name"
                  << std::setw(22) << "Department"
                  << std::setw(10) << "Year"
                  << std::setw(8) << "GPA" << '\n';
        std::cout << std::string(75, '-') << '\n';
    }

    static void printRecord(const Student& s) {
        std::cout << std::left << std::setw(10) << s.id
                  << std::setw(25) << s.name.substr(0, 24)
                  << std::setw(22) << s.department.substr(0, 21)
                  << std::setw(10) << s.year
                  << std::fixed << std::setprecision(2) << s.gpa << '\n';
    }

    void clear() {
        Node* cur = head_;
        while (cur) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        head_ = tail_ = nullptr;
        count_ = 0;
    }
};

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    return line;
}

int readInt(const std::string& prompt) {
    while (true) {
        std::string line = readLine(prompt);
        std::istringstream input(line);
        int value;
        char extra;
        if (input >> value && !(input >> extra)) return value;
        std::cout << "Please enter a valid whole number.\n";
    }
}

double readDouble(const std::string& prompt) {
    while (true) {
        std::string line = readLine(prompt);
        std::istringstream input(line);
        double value;
        char extra;
        if (input >> value && !(input >> extra)) return value;
        std::cout << "Please enter a valid number.\n";
    }
}

Student readRecord(int id) {
    Student s;
    s.id = id;
    s.name = readLine("Full name: ");
    s.department = readLine("Department: ");
    s.year = readInt("Year of study (1-6): ");
    s.gpa = readDouble("GPA (0.0-4.0): ");
    return s;
}

void printMenu() {
    std::cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n"
              << "1. Add student at the beginning\n"
              << "2. Add student at the end\n"
              << "3. Insert student at a position\n"
              << "4. Display students (forward)\n"
              << "5. Display students (backward)\n"
              << "6. Search student by ID\n"
              << "7. Update student\n"
              << "8. Delete student by ID\n"
              << "9. Count students\n"
              << "0. Exit\n";
}

int main() {
    StudentList list;
    while (true) {
        printMenu();
        int choice = readInt("Enter your choice: ");
        switch (choice) {
            case 1: {
                int id = readInt("Student ID: ");
                list.addFirst(readRecord(id));
                break;
            }
            case 2: {
                int id = readInt("Student ID: ");
                list.addLast(readRecord(id));
                break;
            }
            case 3: {
                int position = readInt("Position (1 = beginning): ");
                int id = readInt("Student ID: ");
                list.insertAt(position, readRecord(id));
                break;
            }
            case 4: list.displayForward(); break;
            case 5: list.displayBackward(); break;
            case 6: {
                int id = readInt("Student ID to search: ");
                list.displaySearchResult(id);
                break;
            }
            case 7: {
                int id = readInt("Student ID to update: ");
                if (list.findById(id))
                    list.updateById(id, readRecord(id));
                else
                    std::cout << "No student with ID " << id << ".\n";
                break;
            }
            case 8: {
                int id = readInt("Student ID to delete: ");
                list.deleteById(id);
                break;
            }
            case 9:
                std::cout << "Total students: " << list.size() << '\n';
                break;
            case 0:
                std::cout << "Goodbye.\n";
                return 0;
            default:
                std::cout << "Invalid choice. Please select from the menu.\n";
        }
    }
}

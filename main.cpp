#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

enum Column { ToDo, InProgress, Done };

struct Task {
    int id;
    string title;
    string description;
    Column column;
};

struct Board {
    vector<Task> tasks;
    int nextId = 1;

    void addTask(const string& title, const string& description, Column col) {
        tasks.push_back({nextId++, title, description, col});
    }

    void listColumn(Column col) const {
        cout << "\n--- " 
             << (col == ToDo ? "To Do" : col == InProgress ? "In Progress" : "Done") 
             << " ---\n";
        for (const auto& t : tasks) {
            if (t.column == col)
                cout << "[" << t.id << "] " << t.title << " - " << t.description << "\n";
        }
    }

    void showAll() const {
        listColumn(ToDo);
        listColumn(InProgress);
        listColumn(Done);
    }

    Task* findTask(int id) {
        for (auto &t : tasks) if (t.id == id) return &t;
        return nullptr;
    }

    void moveTask(int id, Column newCol) {
        Task* t = findTask(id);
        if (t) t->column = newCol;
        else cout << "Task not found.\n";
    }

    void removeTask(int id) {
        auto it = remove_if(tasks.begin(), tasks.end(), [id](const Task& t){ return t.id == id; });
        if (it != tasks.end()) {
            tasks.erase(it, tasks.end());
            cout << "Task deleted.\n";
        } else cout << "Task not found.\n";
    }
};

int main() {
    Board board;
    string command;

    cout << "Simple Kanban Board\n";
    while (true) {
        cout << "\nCommand (add/list/move/delete/quit): ";
        cin >> command;

        if (command == "add") {
            cin.ignore();
            string title, desc;
            cout << "Title: ";
            getline(cin, title);
            cout << "Description: ";
            getline(cin, desc);
            board.addTask(title, desc, ToDo);
        }
        else if (command == "list") {
            board.showAll();
        }
        else if (command == "move") {
            int id, col;
            cout << "Task ID: ";
            cin >> id;
            cout << "Move to (0=ToDo, 1=InProgress, 2=Done): ";
            cin >> col;
            if (col >= 0 && col <= 2) board.moveTask(id, static_cast<Column>(col));
            else cout << "Invalid column.\n";
        }
        else if (command == "delete") {
            int id;
            cout << "Task ID: ";
            cin >> id;
            board.removeTask(id);
        }
        else if (command == "quit") {
            break;
        }
        else {
            cout << "Unknown command.\n";
        }
    }

    cout << "Bye!\n";
    return 0;
}

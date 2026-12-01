#include <iostream>
#include <string>
using namespace std;
// MODEL
class Task {
private:
    string title;
    bool done;
public:
    Task() {
        title = "";
        done = false;
    }
    Task(string t) {
        title = t;
        done = false;
    }
    void markDone() {
        done = true;
    }
    string getTitle() const {
        return title;
    }
    bool isDone() const {
        return done;
    }
};
// MODEL
class TodoList {
private:
    Task tasks[10];
    int count;
public:
    TodoList() {
        count = 0;
    }
bool add(string title) {
        if (count >= 10) {
            return false;
        }

        tasks[count] = Task(title);
        count++;
        return true;
    }

    bool markDone(int number) {
        if (number < 1 || number > count) {
            return false;
        }

        tasks[number - 1].markDone();
        return true;
    }

    int getCount() const {
        return count;
    }

    int countDone() const {
        int doneCount = 0;

        for (int i = 0; i < count; i++) {
            if (tasks[i].isDone()) {
                doneCount++;
            }
        }

        return doneCount;
    }

    const Task& getTask(int i) const {
        return tasks[i];
    }
};
// VIEW
class TodoView {
public:
    int showMenu() {
        int choice;
        cout << "\n1.Add 2.Done 3.Show 0.Exit\n";
        cout << "Choice: ";
        cin >> choice;
        return choice;
    }
string askTitle() {
        string title;
        cout << "Task: ";
        getline(cin >> ws, title);
        return title;
    }
int askNumber() {
        int number;
        cout << "Task number: ";
        cin >> number;
        return number;
    }
    void showTasks(const TodoList& list) {
        for (int i = 0; i < list.getCount(); i++) {
            cout << "  " << i + 1 << ". [";

            if (list.getTask(i).isDone()) {
                cout << "x";
            }
            else {
                cout << " ";
            }

            cout << "] " << list.getTask(i).getTitle() << endl;
        }

        cout << "  Done: " << list.countDone()
             << "/" << list.getCount() << endl;
    }
void showMessage(string message) {
        cout << message << endl;
    }
};
// CONTROLLER
class TodoController {
private:
    TodoList& model;
    TodoView& view;
public:
    TodoController(TodoList& m, TodoView& v)
        : model(m), view(v) {
    }
void run() {
        int choice;
        do {
            choice = view.showMenu();
            if (choice == 1) {
                string title = view.askTitle();
                if (model.add(title)) {
                    view.showMessage("Added");
                }
                else {
                    view.showMessage("List is full");
                }
            }
            else if (choice == 2) {
                int number = view.askNumber();
                if (model.markDone(number)) {
                    view.showMessage("Marked as done");
                }
                else {
                    view.showMessage("No such task");
                }
            }
            else if (choice == 3) {
                view.showTasks(model);
            }
            else if (choice != 0) {
                view.showMessage("Invalid choice");
            }

        } while (choice != 0);
    }
};
// MAIN
int main() {
    TodoList model;
    TodoView view;
    TodoController controller(model, view);
    controller.run();
    return 0;
}

/*
Check Your Understanding:
1. TodoList and Task have Composition because
   TodoList owns and stores Task objects.
   TodoController and TodoList have Association
   because the controller uses the existing TodoList object.
2. const guarantees that showTasks cannot modify
   the TodoList. This is right for a View because
   the View only displays information.
3. If the controller stores TodoList model without &,
   it creates a copy. Changes will happen in that copy
   instead of the original TodoList object.
*/

#include <iostream>
#include <string>
using namespace std;
// MODEL
class Gradebook {
private:
    string course;
    string names[10];
    int marks[10];
    int count;
public:
    Gradebook(string c) {
        course = c;
        count = 0;
    }
bool addStudent(string name, int mark) {
        if (count >= 10 || mark < 0 || mark > 100) {
            return false;
        }
        names[count] = name;
        marks[count] = mark;
        count++;
        return true;
    }
string getCourse() const {
        return course;
    }
int getCount() const {
        return count;
    }
string getName(int i) const {
        return names[i];
    }
int getMarks(int i) const {
        return marks[i];
    }
double average() const {
        if (count == 0) {
            return 0;
        }
int total = 0;
for (int i = 0; i < count; i++) {
            total += marks[i];
        }
return (double)total / count;
    }
int topIndex() const {
        if (count == 0) {
            return -1;
        }
int top = 0;
for (int i = 1; i < count; i++) {
            if (marks[i] > marks[top]) {
                top = i;
            }
        }
return top;
    }
};
// VIEW
class ReportView {
public:
    virtual void showReport(const Gradebook& book) = 0;

    virtual ~ReportView() {
    }
};

// VIEW
class TableView : public ReportView {
public:
    void showReport(const Gradebook& book) override {
        cout << "--- " << book.getCourse()
             << " (table) ---" << endl;
        for (int i = 0; i < book.getCount(); i++) {
            cout << "  " << book.getName(i)
                 << " : " << book.getMarks(i) << endl;
        }
    }
};
// VIEW
class ChartView : public ReportView {
public:
    void showReport(const Gradebook& book) override {
        cout << "--- " << book.getCourse()
             << " (chart, * = 10 marks) ---" << endl;

        for (int i = 0; i < book.getCount(); i++) {
            cout << "  " << book.getName(i) << " : ";

            int stars = book.getMarks(i) / 10;

            for (int j = 0; j < stars; j++) {
                cout << "*";
            }
            cout << endl;
        }
    }
};
// VIEW
class SummaryView : public ReportView {
public:
    void showReport(const Gradebook& book) override {
        cout << "--- " << book.getCourse()
             << " (summary) ---" << endl;

        cout << "  Students: " << book.getCount() << endl;

        cout << "  Average : " << book.average() << endl;

        int top = book.topIndex();

        if (top != -1) {
            cout << "  Top      : " << book.getName(top) << endl;
        }
    }
};
// VIEW - EXTRA
class GradeView : public ReportView {
public:
    void showReport(const Gradebook& book) override {
        cout << "--- " << book.getCourse()
             << " (grades) ---" << endl;

        for (int i = 0; i < book.getCount(); i++) {
            int marks = book.getMarks(i);
            char grade;

            if (marks >= 85)
                grade = 'A';
            else if (marks >= 70)
                grade = 'B';
            else if (marks >= 50)
                grade = 'C';
            else
                grade = 'F';

            cout << "  " << book.getName(i)
                 << " : " << grade << endl;
        }
    }
};
// CONTROLLER
class ReportController {
private:
    Gradebook& book;
    ReportView* view;

public:
    ReportController(Gradebook& b) : book(b) {
        view = nullptr;
    }

    void setView(ReportView* v) {
        view = v;
    }

    void show() {
        if (view == nullptr) {
            cout << "No view selected" << endl;
        }
        else {
            view->showReport(book);
        }
    }
};
// MAIN
int main() {
    Gradebook book("OOP");
    book.addStudent("Ali", 78);
    book.addStudent("Sara", 91);
    book.addStudent("Omar", 55);
    book.addStudent("Hina", 66);
    ReportController controller(book);
    ReportView* views[4];
    TableView table;
    ChartView chart;
    SummaryView summary;
    GradeView grade;
    views[0] = &table;
    views[1] = &chart;
    views[2] = &summary;
    views[3] = &grade;
    controller.show();
    for (int i = 0; i < 4; i++) {
        controller.setView(views[i]);
        controller.show();
    }
    return 0;
}
/*
Check Your Understanding:
1. We do not need to change Gradebook or ReportController
   to add GradeView. This shows that MVC allows us to
   add new views without changing the Model or Controller.
2. The line view->showReport(book) uses late binding.
   It needs virtual so the correct derived class function
   runs according to the actual object.
3. The letter-grade rule should live in Gradebook
   because grading is related to student marks and
   academic rules. GradeView should only display reports.
*/

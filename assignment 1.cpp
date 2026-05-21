#include <iostream>
#include <vector>
using namespace std;

class Student {
public:
    string name;
    string reg_number;
    float marks;
    char grade;


    void calculateGrade() {
        if (marks >= 70)
            grade = 'A';
        else if (marks >= 60)
            grade = 'B';
        else if (marks >= 50)
            grade = 'C';
        else if (marks >= 40)
            grade = 'D';
        else
            grade = 'F';
    }


    void inputDetails() {
        cout << "Enter name: ";
        cin >> name;

        cout << "Enter registration number: ";
        cin >> reg_number;

        cout << "Enter marks: ";
        cin >> marks;

        calculateGrade();
    }


    void displayDetails() {
        cout << "Name: " << name << endl;
        cout << "Reg No: " << reg_number << endl;
        cout << "Marks: " << marks << endl;
        cout << "Grade: " << grade << endl;
        cout << "--" << endl;
    }
};

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    vector<Student> students(n);


    for (int i = 0; i < n; i++) {
        cout << "\nStudent " << i + 1 << endl;
        students[i].inputDetails();
    }


    cout << "\n--- Student Records ---\n";
    for (int i = 0; i < n; i++) {
        students[i].displayDetails();
    }


    int topIndex = 0;
    for (int i = 1; i < n; i++) {
        if (students[i].marks > students[topIndex].marks) {
            topIndex = i;
        }
    }

    cout << "\n--- Top Student ---\n";
    students[topIndex].displayDetails();

    return 0;
}

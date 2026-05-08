#include <iostream>
#include <vector>
#include <map>
#include <fstream>
#include <limits>  // For numeric_limits

using namespace std;

class Student {
    string name;
    int rollno;
    int class_no;
    map<string, int> subjects;

public:
    // Constructor
    Student() : name(""), rollno(0), class_no(0) {}

    // Add student details
    void adding_student(int subjects_no) {
        string sub;
        int mark;

        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Flush input buffer
        cout << "Enter name: ";
        getline(cin, name);

        cout << "Enter roll no: ";
        cin >> rollno;

        cout << "Enter class: ";
        cin >> class_no;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Flush newline

        for (int i = 0; i < subjects_no; i++) {
            cout << "Enter subject name: ";
            getline(cin, sub);

            cout << "Enter marks for subject " << sub << ": ";
            cin >> mark;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            subjects[sub] = mark;
        }
    }

    // Display student details
    void display_details() const {
        cout << "Name: " << name << endl;
        cout << "Roll no: " << rollno << endl;
        cout << "Class: " << class_no << endl;

        for (auto &entry : subjects) {
            cout << entry.first << " -> " << entry.second << endl;
        }
        cout << "---------------------------" << endl;
    }

    // Getters
    int getRollNo() const { return rollno; }
    string getName() const { return name; }
    map<string,int> getSubjects() const { return subjects; }

    // Update marks of a subject
    void updateSubjectMark(const string &sub, int mark) {
        if (subjects.count(sub))
            subjects[sub] = mark;
        else
            cout << "Subject not found!" << endl;
    }
};

// Save all students to file
void saveAllToFile(const vector<Student> &sobj) {
    ofstream file("stu_data.txt");
    for (auto &s : sobj) {
        file << "Name: " << s.getName() << endl;
        file << "Roll no: " << s.getRollNo() << endl;

        for (auto &entry : s.getSubjects())
            file << entry.first << " -> " << entry.second << endl;

        file << "---------------------------" << endl;
    }
}

// Display all students
void displayAllStudents(const vector<Student> &sobj) {
    if (sobj.empty()) {
        cout << "No students available!" << endl;
        return;
    }

    for (auto &s : sobj)
        s.display_details();
}

// Search student by roll number
void searchStudent(const vector<Student> &sobj) {
    int user_roll;
    cout << "Enter the roll number to search: ";
    cin >> user_roll;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    bool found = false;
    for (auto &s : sobj) {
        if (s.getRollNo() == user_roll) {
            s.display_details();
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Student with roll number " << user_roll << " not found!" << endl;
}

// Update marks
void updateMarks(vector<Student> &sobj) {
    int roll, mark;
    string sub;

    cout << "Enter student roll no to change: ";
    cin >> roll;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    bool found = false;
    for (auto &s : sobj) {
        if (s.getRollNo() == roll) {
            cout << "Enter subject to update marks: ";
            getline(cin, sub);

            cout << "Enter new marks: ";
            cin >> mark;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            s.updateSubjectMark(sub, mark);
            cout << "Marks updated successfully!" << endl;
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Student with roll number " << roll << " not found!" << endl;
}

// Delete student
void deleteStudent(vector<Student> &sobj) {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string name;
    cout << "Enter the student name you want to delete: ";
    getline(cin, name);

    bool found = false;
    for (auto it = sobj.begin(); it != sobj.end(); ++it) {
        if (it->getName() == name) {
            sobj.erase(it);
            cout << "Student " << name << " deleted successfully!" << endl;
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Student with name \"" << name << "\" not found!" << endl;
}

int main() {
    vector<Student> sobj;

    while (true) {
        int choice;
        cout << "\n1. Add details  2. Display details  3. Search 4. Delete Student 5. Update Marks 6. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                Student s;
                int subject_enrolled;
                cout << "Enter number of subjects enrolled: ";
                cin >> subject_enrolled;

                s.adding_student(subject_enrolled);
                sobj.push_back(s);
                saveAllToFile(sobj); // Save after adding
                break;
            }

            case 2:
                displayAllStudents(sobj);
                break;

            case 3:
                searchStudent(sobj);
                break;

            case 4:
                deleteStudent(sobj);
                saveAllToFile(sobj); // Save after deletion
                break;

            case 5:
                updateMarks(sobj);
                saveAllToFile(sobj); // Save after marks update
                break;

            case 6:
                cout << "Exiting program." << endl;
                return 0;

            default:
                cout << "Invalid choice! Try again." << endl;
        }
    }

    return 0;
}


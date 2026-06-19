#include "Student.h"

Student::Student() {
    rollNo = 0;
    age = 0;
    marks = 0.0;
}

void Student::input() {
    cout << "\nEnter Roll Number: ";
    cin >> rollNo;

    cin.ignore();

    cout << "Enter Name: ";
    cin.getline(name, 50);

    cout << "Enter Age: ";
    cin >> age;

    cout << "Enter Marks: ";
    cin >> marks;
}

void Student::display() const {
    cout << left
         << setw(10) << rollNo
         << setw(25) << name
         << setw(10) << age
         << setw(10) << marks
         << endl;
}

int Student::getRollNo() const {
    return rollNo;
}

void Student::addStudent() {
    Student s;

    ofstream file("../data/students.dat", ios::binary | ios::app);

    if (!file) {
        cout << "Error opening file.\n";
        return;
    }

    s.input();

    file.write(reinterpret_cast<char*>(&s), sizeof(s));

    file.close();

    cout << "\nStudent Added Successfully!\n";
}

void Student::displayAllStudents() {
    Student s;

    ifstream file("../data/students.dat", ios::binary);

    if (!file) {
        cout << "No records found.\n";
        return;
    }

    cout << "\n-----------------------------------------------------\n";
    cout << left
         << setw(10) << "Roll"
         << setw(25) << "Name"
         << setw(10) << "Age"
         << setw(10) << "Marks"
         << endl;

    cout << "-----------------------------------------------------\n";

    while (file.read(reinterpret_cast<char*>(&s), sizeof(s))) {
        s.display();
    }

    file.close();
}

void Student::searchStudent() {
    int roll;
    bool found = false;

    cout << "Enter Roll Number: ";
    cin >> roll;

    Student s;

    ifstream file("../data/students.dat", ios::binary);

    while (file.read(reinterpret_cast<char*>(&s), sizeof(s))) {
        if (s.getRollNo() == roll) {
            cout << "\nStudent Found:\n\n";

            cout << left
                 << setw(10) << "Roll"
                 << setw(25) << "Name"
                 << setw(10) << "Age"
                 << setw(10) << "Marks"
                 << endl;

            s.display();

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "Student Not Found.\n";
}

void Student::updateStudent() {
    int roll;
    bool found = false;

    cout << "Enter Roll Number to Update: ";
    cin >> roll;

    fstream file("../data/students.dat",
                 ios::binary | ios::in | ios::out);

    Student s;

    while (file.read(reinterpret_cast<char*>(&s), sizeof(s))) {

        if (s.getRollNo() == roll) {

            cout << "\nEnter New Details:\n";

            s.input();

            long pos = file.tellg();

            file.seekp(pos - sizeof(s));

            file.write(reinterpret_cast<char*>(&s), sizeof(s));

            found = true;

            cout << "\nRecord Updated Successfully.\n";
            break;
        }
    }

    file.close();

    if (!found)
        cout << "Student Not Found.\n";
}

void Student::deleteStudent() {
    int roll;
    bool found = false;

    cout << "Enter Roll Number to Delete: ";
    cin >> roll;

    ifstream file("../data/students.dat", ios::binary);

    ofstream temp("../data/temp.dat", ios::binary);

    Student s;

    while (file.read(reinterpret_cast<char*>(&s), sizeof(s))) {

        if (s.getRollNo() == roll) {
            found = true;
            continue;
        }

        temp.write(reinterpret_cast<char*>(&s), sizeof(s));
    }

    file.close();
    temp.close();

    remove("../data/students.dat");
    rename("../data/temp.dat",
           "../data/students.dat");

    if (found)
        cout << "\nStudent Deleted Successfully.\n";
    else
        cout << "\nStudent Not Found.\n";
}

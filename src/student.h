#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>

using namespace std;

class Student {
private:
    int rollNo;
    char name[50];
    int age;
    float marks;

public:
    Student();

    void input();
    void display() const;

    int getRollNo() const;

    static void addStudent();
    static void displayAllStudents();
    static void searchStudent();
    static void updateStudent();
    static void deleteStudent();
};

#endif 

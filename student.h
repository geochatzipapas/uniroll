#ifndef STUDENT_H
#define STUDENT_H

#include "person.h"
#include <iostream>
#include <vector>

using namespace std;

// Η Student είναι παιδί της Person και περιγράφει έναν φοιτητή.
class Student : public Person {
private:
    string specialty;           // Ειδικότητα φοιτητή
    vector<string> courses;     // Λίστα με τους κωδικούς μαθημάτων που παρακολουθεί

public:
    // Default constructor.
    Student() : Person() {
        specialty = "";
    }

    // Constructor με αρχικοποίηση όλων των πεδίων.
    Student(string c, string n, string g, string s) : Person(c, n, g) {
        specialty = s;
    }

    // Getter για την ειδικότητα.
    string getSpecialty() {
        return specialty;
    }

    // Getter για τη λίστα μαθημάτων.
    vector<string> getCourses() {
        return courses;
    }

    // Setter για την ειδικότητα.
    void setSpecialty(string s) {
        if (s == "") {
            throw string("Λάθος: κενή ειδικότητα φοιτητή.");
        }
        specialty = s;
    }

    // Προσθήκη μαθήματος στη λίστα του φοιτητή.
    void addCourse(string courseCode) {
        if (courseCode == "") {
            throw string("Λάθος: κενός κωδικός μαθήματος.");
        }

        // Έλεγχος για διπλοεγγραφή.
        for (int i = 0; i < courses.size(); i++) {
            if (courses[i] == courseCode) {
                return;
            }
        }

        courses.push_back(courseCode);
    }

    // Διαγραφή μαθήματος από τη λίστα του φοιτητή.
    void removeCourse(string courseCode) {
        for (int i = 0; i < courses.size(); i++) {
            if (courses[i] == courseCode) {
                for (int j = i; j < courses.size() - 1; j++) {
                    courses[j] = courses[j + 1];
                }
                courses.pop_back();
                return;
            }
        }
    }

    // Εμφάνιση των στοιχείων του φοιτητή.
    void print() {
        cout << "Φοιτητής: " << code << " , " << fullName
             << " , " << gender << " , " << specialty << endl;

        cout << "Μαθήματα: ";
        for (int i = 0; i < courses.size(); i++) {
            cout << courses[i] << " ";
        }
        cout << endl;
    }
};

#endif
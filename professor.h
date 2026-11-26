#ifndef PROFESSOR_H
#define PROFESSOR_H

#include "person.h"
#include <iostream>
#include <vector>

using namespace std;

// Η κλάση Professor είναι παιδί της Person και περιγράφει έναν καθηγητή.
class Professor : public Person {
private:
    string specialty;           // Ειδικότητα καθηγητή
    vector<string> courses;     // Λίστα κωδικών μαθημάτων που διδάσκει

public:
    // Default constructor.
    Professor() : Person() {
        specialty = "";
    }

    // Constructor με αρχικοποίηση.
    Professor(string c, string n, string g, string s) : Person(c, n, g) {
        specialty = s;
    }

    // Getter για ειδικότητα.
    string getSpecialty() {
        return specialty;
    }

    // Getter για λίστα μαθημάτων.
    vector<string> getCourses() {
        return courses;
    }

    // Setter για ειδικότητα.
    void setSpecialty(string s) {
        if (s == "") {
            throw string("Λάθος: κενή ειδικότητα καθηγητή.");
        }
        specialty = s;
    }

    // Προσθήκη μαθήματος στη λίστα διδασκαλίας.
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

    // Διαγραφή μαθήματος από τη λίστα διδασκαλίας.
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

    // Εμφάνιση στοιχείων καθηγητή.
    void print() {
        cout << "Καθηγητής: " << code << " , " << fullName
             << " , " << gender << " , " << specialty << endl;

        cout << "Διδάσκει: ";
        for (int i = 0; i < courses.size(); i++) {
            cout << courses[i] << " ";
        }
        cout << endl;
    }
};

#endif
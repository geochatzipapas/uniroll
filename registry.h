#ifndef REGISTRY_H
#define REGISTRY_H

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>

#include "student.h"
#include "professor.h"
#include "course.h"

using namespace std;

// Η Registry είναι η κλάση "Φοιτητολόγιο".
// Εδώ αποθηκεύονται όλοι οι φοιτητές, οι καθηγητές και τα μαθήματα.
class Registry {
private:
    vector<Student> students;      // Λίστα φοιτητών
    vector<Professor> professors;  // Λίστα καθηγητών
    vector<Course> courses;        // Λίστα μαθημάτων

public:
    // Προσθήκη νέου φοιτητή.
    void addStudent(Student s) {
        for (int i = 0; i < students.size(); i++) {
            if (students[i].getCode() == s.getCode()) {
                throw string("Υπάρχει ήδη φοιτητής με αυτόν τον κωδικό.");
            }
        }

        students.push_back(s);
    }

    // Προσθήκη νέου καθηγητή.
    void addProfessor(Professor p) {
        for (int i = 0; i < professors.size(); i++) {
            if (professors[i].getCode() == p.getCode()) {
                throw string("Υπάρχει ήδη καθηγητής με αυτόν τον κωδικό.");
            }
        }

        professors.push_back(p);
    }

    // Προσθήκη νέου μαθήματος.
    // Πριν την προσθήκη ελέγχουμε ότι υπάρχει ο υπεύθυνος καθηγητής.
    void addCourse(Course c) {
        for (int i = 0; i < courses.size(); i++) {
            if (courses[i].getCode() == c.getCode()) {
                throw string("Υπάρχει ήδη μάθημα με αυτόν τον κωδικό.");
            }
        }

        int found = 0;
        for (int i = 0; i < professors.size(); i++) {
            if (professors[i].getCode() == c.getResponsibleProfessor()) {
                found = 1;
            }
        }

        if (found == 0) {
            throw string("Δεν υπάρχει ο υπεύθυνος καθηγητής.");
        }

        courses.push_back(c);
    }

    // Αναζήτηση φοιτητή με βάση τον κωδικό.
    Student* findStudent(string code) {
        for (int i = 0; i < students.size(); i++) {
            if (students[i].getCode() == code) {
                return &students[i];
            }
        }
        return NULL;
    }

    // Αναζήτηση καθηγητή με βάση τον κωδικό.
    Professor* findProfessor(string code) {
        for (int i = 0; i < professors.size(); i++) {
            if (professors[i].getCode() == code) {
                return &professors[i];
            }
        }
        return NULL;
    }

    // Αναζήτηση μαθήματος με βάση τον κωδικό.
    Course* findCourse(string code) {
        for (int i = 0; i < courses.size(); i++) {
            if (courses[i].getCode() == code) {
                return &courses[i];
            }
        }
        return NULL;
    }

    // Διαγραφή φοιτητή από τη λίστα.
    void deleteStudent(string code) {
        for (int i = 0; i < students.size(); i++) {
            if (students[i].getCode() == code) {
                for (int j = i; j < students.size() - 1; j++) {
                    students[j] = students[j + 1];
                }
                students.pop_back();
                return;
            }
        }

        throw string("Ο φοιτητής δεν βρέθηκε.");
    }

    // Διαγραφή καθηγητή από τη λίστα.
    void deleteProfessor(string code) {
        for (int i = 0; i < professors.size(); i++) {
            if (professors[i].getCode() == code) {
                for (int j = i; j < professors.size() - 1; j++) {
                    professors[j] = professors[j + 1];
                }
                professors.pop_back();
                return;
            }
        }

        throw string("Ο καθηγητής δεν βρέθηκε.");
    }

    // Διαγραφή μαθήματος από τη λίστα.
    void deleteCourse(string code) {
        for (int i = 0; i < courses.size(); i++) {
            if (courses[i].getCode() == code) {
                for (int j = i; j < courses.size() - 1; j++) {
                    courses[j] = courses[j + 1];
                }
                courses.pop_back();
                return;
            }
        }

        throw string("Το μάθημα δεν βρέθηκε.");
    }

    // Εμφάνιση όλων των φοιτητών.
    void printStudents() {
        for (int i = 0; i < students.size(); i++) {
            students[i].print();
        }
    }

    // Εμφάνιση όλων των καθηγητών.
    void printProfessors() {
        for (int i = 0; i < professors.size(); i++) {
            professors[i].print();
        }
    }

    // Εμφάνιση όλων των μαθημάτων.
    void printCourses() {
        for (int i = 0; i < courses.size(); i++) {
            courses[i].print();
        }
    }

    // Προσομοίωση αποστολής email σε όλους τους φοιτητές.
    void sendEmailToStudents() {
        cout << endl;
        cout << "Αποστολή email σε φοιτητές:" << endl;

        for (int i = 0; i < students.size(); i++) {
            cout << "Στάλθηκε email στον φοιτητή: "
                 << students[i].getFullName() << endl;
        }
    }

    // Προσομοίωση αποστολής email σε όλους τους καθηγητές.
    void sendEmailToProfessors() {
        cout << endl;
        cout << "Αποστολή email σε καθηγητές:" << endl;

        for (int i = 0; i < professors.size(); i++) {
            cout << "Στάλθηκε email στον καθηγητή: "
                 << professors[i].getFullName() << endl;
        }
    }

    // Βοηθητική συνάρτηση που ενώνει ένα vector<string> σε ένα string.
    string joinVector(vector<string> v) {
        string result = "";

        for (int i = 0; i < v.size(); i++) {
            result += v[i];
            if (i != v.size() - 1) {
                result += "|";
            }
        }

        return result;
    }

    // Βοηθητική συνάρτηση που χωρίζει ένα string σε κομμάτια.
    vector<string> splitString(string text, char ch) {
        vector<string> parts;
        string temp = "";

        for (int i = 0; i < text.size(); i++) {
            if (text[i] == ch) {
                parts.push_back(temp);
                temp = "";
            } else {
                temp += text[i];
            }
        }

        parts.push_back(temp);
        return parts;
    }

    // Αποθήκευση φοιτητών σε αρχείο CSV.
    void saveStudents(string filename) {
        ofstream file(filename.c_str());

        if (!file) {
            throw string("Δεν άνοιξε το αρχείο students.");
        }

        file << "code,name,gender,specialty,courses" << endl;

        for (int i = 0; i < students.size(); i++) {
            file << students[i].getCode() << ","
                 << students[i].getFullName() << ","
                 << students[i].getGender() << ","
                 << students[i].getSpecialty() << ","
                 << joinVector(students[i].getCourses()) << endl;
        }

        file.close();
    }

    // Αποθήκευση καθηγητών σε αρχείο CSV.
    void saveProfessors(string filename) {
        ofstream file(filename.c_str());

        if (!file) {
            throw string("Δεν άνοιξε το αρχείο professors.");
        }

        file << "code,name,gender,specialty,courses" << endl;

        for (int i = 0; i < professors.size(); i++) {
            file << professors[i].getCode() << ","
                 << professors[i].getFullName() << ","
                 << professors[i].getGender() << ","
                 << professors[i].getSpecialty() << ","
                 << joinVector(professors[i].getCourses()) << endl;
        }

        file.close();
    }

    // Αποθήκευση μαθημάτων σε αρχείο CSV.
    void saveCourses(string filename) {
        ofstream file(filename.c_str());

        if (!file) {
            throw string("Δεν άνοιξε το αρχείο courses.");
        }

        file << "code,description,semester,responsible,professors" << endl;

        for (int i = 0; i < courses.size(); i++) {
            file << courses[i].getCode() << ","
                 << courses[i].getDescription() << ","
                 << courses[i].getSemester() << ","
                 << courses[i].getResponsibleProfessor() << ","
                 << joinVector(courses[i].getProfessors()) << endl;
        }

        file.close();
    }

    // Φόρτωση φοιτητών από αρχείο CSV.
    void loadStudents(string filename) {
        ifstream file(filename.c_str());
        string line;

        if (!file) {
            throw string("Δεν άνοιξε το αρχείο students.");
        }

        students.clear();
        getline(file, line);

        while (getline(file, line)) {
            vector<string> fields = splitString(line, ',');

            if (fields.size() >= 5) {
                Student s(fields[0], fields[1], fields[2], fields[3]);

                vector<string> cs = splitString(fields[4], '|');
                for (int i = 0; i < cs.size(); i++) {
                    if (cs[i] != "") {
                        s.addCourse(cs[i]);
                    }
                }

                students.push_back(s);
            }
        }

        file.close();
    }

    // Φόρτωση καθηγητών από αρχείο CSV.
    void loadProfessors(string filename) {
        ifstream file(filename.c_str());
        string line;

        if (!file) {
            throw string("Δεν άνοιξε το αρχείο professors.");
        }

        professors.clear();
        getline(file, line);

        while (getline(file, line)) {
            vector<string> fields = splitString(line, ',');

            if (fields.size() >= 5) {
                Professor p(fields[0], fields[1], fields[2], fields[3]);

                vector<string> cs = splitString(fields[4], '|');
                for (int i = 0; i < cs.size(); i++) {
                    if (cs[i] != "") {
                        p.addCourse(cs[i]);
                    }
                }

                professors.push_back(p);
            }
        }

        file.close();
    }

    // Φόρτωση μαθημάτων από αρχείο CSV.
    void loadCourses(string filename) {
        ifstream file(filename.c_str());
        string line;

        if (!file) {
            throw string("Δεν άνοιξε το αρχείο courses.");
        }

        courses.clear();
        getline(file, line);

        while (getline(file, line)) {
            vector<string> fields = splitString(line, ',');

            if (fields.size() >= 5) {
                int sem = 0;
                stringstream ss(fields[2]);
                ss >> sem;

                Course c(fields[0], fields[1], sem, fields[3]);

                vector<string> ps = splitString(fields[4], '|');
                for (int i = 0; i < ps.size(); i++) {
                    if (ps[i] != "") {
                        c.addProfessor(ps[i]);
                    }
                }

                courses.push_back(c);
            }
        }

        file.close();
    }
};

#endif
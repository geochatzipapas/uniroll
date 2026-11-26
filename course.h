#ifndef COURSE_H
#define COURSE_H

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Η κλάση Course περιγράφει ένα μάθημα του προγράμματος σπουδών.
class Course {
private:
    string code;                  // Κωδικός μαθήματος
    string description;           // Περιγραφή μαθήματος
    int semester;                 // Εξάμηνο διδασκαλίας
    string responsibleProfessor;  // Κωδικός υπεύθυνου καθηγητή
    vector<string> professors;    // Λίστα καθηγητών που το διδάσκουν

public:
    // Default constructor.
    Course() {
        code = "";
        description = "";
        semester = 0;
        responsibleProfessor = "";
    }

    // Constructor με αρχικοποίηση όλων των πεδίων.
    Course(string c, string d, int s, string r) {
        code = c;
        description = d;
        semester = s;
        responsibleProfessor = r;
    }

    // Getters.
    string getCode() {
        return code;
    }

    string getDescription() {
        return description;
    }

    int getSemester() {
        return semester;
    }

    string getResponsibleProfessor() {
        return responsibleProfessor;
    }

    vector<string> getProfessors() {
        return professors;
    }

    // Setters με βασικό έλεγχο εγκυρότητας.
    void setCode(string c) {
        if (c == "") {
            throw string("Λάθος: κενός κωδικός μαθήματος.");
        }
        code = c;
    }

    void setDescription(string d) {
        if (d == "") {
            throw string("Λάθος: κενή περιγραφή μαθήματος.");
        }
        description = d;
    }

    void setSemester(int s) {
        if (s <= 0) {
            throw string("Λάθος: μη έγκυρο εξάμηνο.");
        }
        semester = s;
    }

    void setResponsibleProfessor(string r) {
        if (r == "") {
            throw string("Λάθος: κενός υπεύθυνος μαθήματος.");
        }
        responsibleProfessor = r;
    }

    // Προσθήκη καθηγητή στη λίστα διδασκόντων.
    void addProfessor(string p) {
        if (p == "") {
            throw string("Λάθος: κενός κωδικός καθηγητή.");
        }

        // Έλεγχος για να μην προστεθεί δεύτερη φορά ο ίδιος καθηγητής.
        for (int i = 0; i < professors.size(); i++) {
            if (professors[i] == p) {
                return;
            }
        }

        professors.push_back(p);
    }

    // Εμφάνιση στοιχείων του μαθήματος.
    void print() {
        cout << "Μάθημα: " << code << " , "
             << description << " , Εξάμηνο: " << semester
             << " , Υπεύθυνος: " << responsibleProfessor << endl;

        cout << "Διδάσκοντες: ";
        for (int i = 0; i < professors.size(); i++) {
            cout << professors[i] << " ";
        }
        cout << endl;
    }
};

#endif
#include <iostream>
#include <string>
#include <sstream>
#include <ncursesw/ncurses.h>
#include "registry.h"

using namespace std;

// ======================================================
// ΒΟΗΘΗΤΙΚΕΣ ΣΥΝΑΡΤΗΣΕΙΣ ΔΙΕΠΑΦΗΣ
// ======================================================

// Η συνάρτηση showTitle καθαρίζει την οθόνη
// και εμφανίζει τον βασικό τίτλο της εφαρμογής.
void showTitle() {
    clear();
    mvprintw(1, 3, "==============================================");
    mvprintw(2, 3, "              ΕΦΑΡΜΟΓΗ ΦΟΙΤΗΤΟΛΟΓΙΟΥ");
    mvprintw(3, 3, "==============================================");
}

// Η showMessage εμφανίζει ένα μικρό παράθυρο με μήνυμα.
// Χρησιμοποιείται για επιβεβαιώσεις, λάθη ή ενημερώσεις.
void showMessage(string msg) {
    int h = 7;   // Ύψος παραθύρου
    int w = 70;  // Πλάτος παραθύρου
    int y = (LINES - h) / 2; // Κεντράρισμα στον άξονα y
    int x = (COLS - w) / 2;  // Κεντράρισμα στον άξονα x

    // Δημιουργούμε νέο παράθυρο
    WINDOW* win = newwin(h, w, y, x);

    // Σχεδιάζουμε πλαίσιο
    box(win, 0, 0);

    // Εμφανίζουμε το μήνυμα
    mvwprintw(win, 2, 2, "%s", msg.c_str());
    mvwprintw(win, 4, 2, "Πατήστε ένα πλήκτρο για συνέχεια...");

    // Ενημέρωση παραθύρου και αναμονή για πλήκτρο
    wrefresh(win);
    wgetch(win);

    // Καταστροφή παραθύρου
    delwin(win);
}

// Η inputBox εμφανίζει ένα μικρό παράθυρο εισαγωγής κειμένου.
// Επιστρέφει το κείμενο που πληκτρολόγησε ο χρήστης.
string inputBox(string label) {
    // Ενεργοποίηση εμφάνισης χαρακτήρων που πληκτρολογούνται
    echo();

    // Εμφάνιση του κέρσορα
    curs_set(1);

    int h = 8;
    int w = 80;
    int y = (LINES - h) / 2;
    int x = (COLS - w) / 2;

    WINDOW* win = newwin(h, w, y, x);
    box(win, 0, 0);

    // Εμφάνιση ετικέτας και συμβόλου εισαγωγής
    mvwprintw(win, 2, 2, "%s", label.c_str());
    mvwprintw(win, 4, 2, "> ");

    // Buffer για την αποθήκευση της εισόδου
    char buffer[256];

    // Διαβάζουμε μέχρι 255 χαρακτήρες
    wgetnstr(win, buffer, 255);

    // Επαναφορά ρυθμίσεων
    noecho();
    curs_set(0);

    delwin(win);

    return string(buffer);
}

// ======================================================
// ΣΥΝΑΡΤΗΣΕΙΣ ΠΡΟΣΘΗΚΗΣ ΔΕΔΟΜΕΝΩΝ
// ======================================================

// Προσθήκη νέου φοιτητή στο φοιτητολόγιο.
void addStudentUI(Registry& r) {
    try {
        // Ζητάμε τα στοιχεία του φοιτητή από τον χρήστη
        string code = inputBox("Δώσε κωδικό φοιτητή:");
        string name = inputBox("Δώσε ονοματεπώνυμο:");
        string gender = inputBox("Δώσε φύλο:");
        string specialty = inputBox("Δώσε ειδικότητα:");

        // Δημιουργούμε αντικείμενο Student
        Student s(code, name, gender, specialty);

        // Το προσθέτουμε στο Registry
        r.addStudent(s);

        showMessage("Ο φοιτητής προστέθηκε επιτυχώς.");
    }
    catch (string msg) {
        // Αν προκύψει λάθος, εμφανίζουμε το μήνυμα σφάλματος
        showMessage(msg);
    }
}

// Προσθήκη νέου καθηγητή στο φοιτητολόγιο.
void addProfessorUI(Registry& r) {
    try {
        string code = inputBox("Δώσε κωδικό καθηγητή:");
        string name = inputBox("Δώσε ονοματεπώνυμο:");
        string gender = inputBox("Δώσε φύλο:");
        string specialty = inputBox("Δώσε ειδικότητα:");

        Professor p(code, name, gender, specialty);
        r.addProfessor(p);

        showMessage("Ο καθηγητής προστέθηκε επιτυχώς.");
    }
    catch (string msg) {
        showMessage(msg);
    }
}

// Προσθήκη νέου μαθήματος στο φοιτητολόγιο.
void addCourseUI(Registry& r) {
    try {
        string code = inputBox("Δώσε κωδικό μαθήματος:");
        string description = inputBox("Δώσε περιγραφή μαθήματος:");
        string semesterText = inputBox("Δώσε εξάμηνο:");
        string responsible = inputBox("Δώσε κωδικό υπεύθυνου καθηγητή:");

        // Μετατροπή του εξαμήνου από string σε int
        stringstream ss(semesterText);
        int semester = 0;
        ss >> semester;

        // Δημιουργία αντικειμένου Course
        Course c(code, description, semester, responsible);

        // Προσθήκη στο Registry
        r.addCourse(c);

        showMessage("Το μάθημα προστέθηκε επιτυχώς.");
    }
    catch (string msg) {
        showMessage(msg);
    }
}

// ======================================================
// ΣΥΝΑΡΤΗΣΕΙΣ ΑΝΑΖΗΤΗΣΗΣ
// ======================================================

// Αναζήτηση φοιτητή με βάση τον κωδικό.
void findStudentUI(Registry& r) {
    string code = inputBox("Δώσε κωδικό φοιτητή:");
    Student* s = r.findStudent(code);

    clear();
    box(stdscr, 0, 0);
    mvprintw(1, 3, "ΑΠΟΤΕΛΕΣΜΑ ΑΝΑΖΗΤΗΣΗΣ ΦΟΙΤΗΤΗ");

    // Αν βρέθηκε ο φοιτητής, εμφανίζουμε τα στοιχεία του
    if (s != NULL) {
        stringstream out;

        out << "Κωδικός: " << s->getCode();
        mvprintw(3, 3, "%s", out.str().c_str());

        out.str("");
        out.clear();
        out << "Ονοματεπώνυμο: " << s->getFullName();
        mvprintw(4, 3, "%s", out.str().c_str());

        out.str("");
        out.clear();
        out << "Φύλο: " << s->getGender();
        mvprintw(5, 3, "%s", out.str().c_str());

        out.str("");
        out.clear();
        out << "Ειδικότητα: " << s->getSpecialty();
        mvprintw(6, 3, "%s", out.str().c_str());
    }
    else {
        mvprintw(3, 3, "Ο φοιτητής δεν βρέθηκε.");
    }

    mvprintw(LINES - 2, 3, "Πατήστε ένα πλήκτρο...");
    refresh();
    getch();
}

// Αναζήτηση καθηγητή με βάση τον κωδικό.
void findProfessorUI(Registry& r) {
    string code = inputBox("Δώσε κωδικό καθηγητή:");
    Professor* p = r.findProfessor(code);

    clear();
    box(stdscr, 0, 0);
    mvprintw(1, 3, "ΑΠΟΤΕΛΕΣΜΑ ΑΝΑΖΗΤΗΣΗΣ ΚΑΘΗΓΗΤΗ");

    if (p != NULL) {
        stringstream out;

        out << "Κωδικός: " << p->getCode();
        mvprintw(3, 3, "%s", out.str().c_str());

        out.str("");
        out.clear();
        out << "Ονοματεπώνυμο: " << p->getFullName();
        mvprintw(4, 3, "%s", out.str().c_str());

        out.str("");
        out.clear();
        out << "Φύλο: " << p->getGender();
        mvprintw(5, 3, "%s", out.str().c_str());

        out.str("");
        out.clear();
        out << "Ειδικότητα: " << p->getSpecialty();
        mvprintw(6, 3, "%s", out.str().c_str());
    }
    else {
        mvprintw(3, 3, "Ο καθηγητής δεν βρέθηκε.");
    }

    mvprintw(LINES - 2, 3, "Πατήστε ένα πλήκτρο...");
    refresh();
    getch();
}

// Αναζήτηση μαθήματος με βάση τον κωδικό.
void findCourseUI(Registry& r) {
    string code = inputBox("Δώσε κωδικό μαθήματος:");
    Course* c = r.findCourse(code);

    clear();
    box(stdscr, 0, 0);
    mvprintw(1, 3, "ΑΠΟΤΕΛΕΣΜΑ ΑΝΑΖΗΤΗΣΗΣ ΜΑΘΗΜΑΤΟΣ");

    if (c != NULL) {
        stringstream out;

        out << "Κωδικός: " << c->getCode();
        mvprintw(3, 3, "%s", out.str().c_str());

        out.str("");
        out.clear();
        out << "Περιγραφή: " << c->getDescription();
        mvprintw(4, 3, "%s", out.str().c_str());

        out.str("");
        out.clear();
        out << "Εξάμηνο: " << c->getSemester();
        mvprintw(5, 3, "%s", out.str().c_str());

        out.str("");
        out.clear();
        out << "Υπεύθυνος: " << c->getResponsibleProfessor();
        mvprintw(6, 3, "%s", out.str().c_str());
    }
    else {
        mvprintw(3, 3, "Το μάθημα δεν βρέθηκε.");
    }

    mvprintw(LINES - 2, 3, "Πατήστε ένα πλήκτρο...");
    refresh();
    getch();
}

// ======================================================
// ΣΥΝΑΡΤΗΣΕΙΣ ΠΡΟΒΟΛΗΣ ΛΙΣΤΩΝ
// ======================================================

// Προβολή όλων των φοιτητών.
// Εδώ βγαίνουμε προσωρινά από το ncurses και τυπώνουμε στο terminal.
void printStudentsUI(Registry& r) {
    endwin();
    cout << endl << "===== ΦΟΙΤΗΤΕΣ =====" << endl;
    r.printStudents();
    cout << endl << "Πάτησε Enter για επιστροφή στο μενού...";
    cin.get();
    refresh();
}

// Προβολή όλων των καθηγητών.
void printProfessorsUI(Registry& r) {
    endwin();
    cout << endl << "===== ΚΑΘΗΓΗΤΕΣ =====" << endl;
    r.printProfessors();
    cout << endl << "Πάτησε Enter για επιστροφή στο μενού...";
    cin.get();
    refresh();
}

// Προβολή όλων των μαθημάτων.
void printCoursesUI(Registry& r) {
    endwin();
    cout << endl << "===== ΜΑΘΗΜΑΤΑ =====" << endl;
    r.printCourses();
    cout << endl << "Πάτησε Enter για επιστροφή στο μενού...";
    cin.get();
    refresh();
}

// ======================================================
// ΣΥΝΑΡΤΗΣΕΙΣ ΔΙΑΓΡΑΦΗΣ
// ======================================================

// Διαγραφή φοιτητή με βάση τον κωδικό.
void deleteStudentUI(Registry& r) {
    try {
        string code = inputBox("Δώσε κωδικό φοιτητή για διαγραφή:");
        r.deleteStudent(code);
        showMessage("Ο φοιτητής διαγράφηκε.");
    }
    catch (string msg) {
        showMessage(msg);
    }
}

// Διαγραφή καθηγητή με βάση τον κωδικό.
void deleteProfessorUI(Registry& r) {
    try {
        string code = inputBox("Δώσε κωδικό καθηγητή για διαγραφή:");
        r.deleteProfessor(code);
        showMessage("Ο καθηγητής διαγράφηκε.");
    }
    catch (string msg) {
        showMessage(msg);
    }
}

// Διαγραφή μαθήματος με βάση τον κωδικό.
void deleteCourseUI(Registry& r) {
    try {
        string code = inputBox("Δώσε κωδικό μαθήματος για διαγραφή:");
        r.deleteCourse(code);
        showMessage("Το μάθημα διαγράφηκε.");
    }
    catch (string msg) {
        showMessage(msg);
    }
}

// ======================================================
// ΣΥΝΑΡΤΗΣΕΙΣ ΑΠΟΘΗΚΕΥΣΗΣ / ΦΟΡΤΩΣΗΣ
// ======================================================

// Αποθήκευση όλων των δεδομένων σε αρχεία CSV.
void saveUI(Registry& r) {
    try {
        r.saveStudents("students.csv");
        r.saveProfessors("professors.csv");
        r.saveCourses("courses.csv");

        showMessage("Τα δεδομένα αποθηκεύτηκαν επιτυχώς σε CSV.");
    }
    catch (string msg) {
        showMessage(msg);
    }
}

// Φόρτωση όλων των δεδομένων από αρχεία CSV.
void loadUI(Registry& r) {
    try {
        // Πρώτα φορτώνουμε καθηγητές,
        // μετά μαθήματα και στο τέλος φοιτητές.
        r.loadProfessors("professors.csv");
        r.loadCourses("courses.csv");
        r.loadStudents("students.csv");

        showMessage("Τα δεδομένα φορτώθηκαν επιτυχώς από CSV.");
    }
    catch (string msg) {
        showMessage(msg);
    }
}

// ======================================================
// MAIN
// ======================================================

int main() {
    // Δημιουργούμε το αντικείμενο Registry.
    // Εκεί θα αποθηκεύονται όλα τα δεδομένα της εφαρμογής.
    Registry r;

    // Αρχικοποίηση της βιβλιοθήκης ncurses.
    initscr();            // Ξεκινά η ncurses
    cbreak();             // Άμεση ανάγνωση χαρακτήρων
    noecho();             // Να μην εμφανίζονται τα πλήκτρα αυτόματα
    keypad(stdscr, TRUE); // Ενεργοποίηση ειδικών πλήκτρων
    curs_set(0);          // Απόκρυψη κέρσορα

    int choice = -1;

    // Κεντρικός βρόχος του μενού.
    // Τερματίζει μόνο όταν ο χρήστης δώσει επιλογή 0.
    while (choice != 0) {
        showTitle();

        // Εμφάνιση επιλογών μενού
        mvprintw(5, 5,  "1. Προσθήκη φοιτητή");
        mvprintw(6, 5,  "2. Προσθήκη καθηγητή");
        mvprintw(7, 5,  "3. Προσθήκη μαθήματος");
        mvprintw(8, 5,  "4. Αναζήτηση φοιτητή");
        mvprintw(9, 5,  "5. Αναζήτηση καθηγητή");
        mvprintw(10, 5, "6. Αναζήτηση μαθήματος");
        mvprintw(11, 5, "7. Διαγραφή φοιτητή");
        mvprintw(12, 5, "8. Διαγραφή καθηγητή");
        mvprintw(13, 5, "9. Διαγραφή μαθήματος");
        mvprintw(14, 5, "10. Αποθήκευση σε CSV");
        mvprintw(15, 5, "11. Φόρτωση από CSV");
        mvprintw(16, 5, "12. Προβολή φοιτητών");
        mvprintw(17, 5, "13. Προβολή καθηγητών");
        mvprintw(18, 5, "14. Προβολή μαθημάτων");
        mvprintw(19, 5, "0. Έξοδος");

        mvprintw(21, 5, "Δώσε επιλογή: ");
        refresh();

        // Διαβάζουμε την επιλογή του χρήστη
        scanw("%d", &choice);

        // Εκτελούμε την αντίστοιχη λειτουργία
        switch (choice) {
            case 1:
                addStudentUI(r);
                break;
            case 2:
                addProfessorUI(r);
                break;
            case 3:
                addCourseUI(r);
                break;
            case 4:
                findStudentUI(r);
                break;
            case 5:
                findProfessorUI(r);
                break;
            case 6:
                findCourseUI(r);
                break;
            case 7:
                deleteStudentUI(r);
                break;
            case 8:
                deleteProfessorUI(r);
                break;
            case 9:
                deleteCourseUI(r);
                break;
            case 10:
                saveUI(r);
                break;
            case 11:
                loadUI(r);
                break;
            case 12:
                printStudentsUI(r);
                break;
            case 13:
                printProfessorsUI(r);
                break;
            case 14:
                printCoursesUI(r);
                break;
            case 0:
                break;
            default:
                showMessage("Μη έγκυρη επιλογή.");
                break;
        }
    }

    // Τερματισμός της ncurses πριν κλείσει το πρόγραμμα.
    endwin();

    return 0;
}
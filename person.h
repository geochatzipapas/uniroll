#ifndef PERSON_H
#define PERSON_H

#include <string>

using namespace std;

// Η Person είναι η βασική αφηρημένη κλάση του συστήματος.
// Από αυτήν θα κληρονομήσουν οι Student και Professor.
class Person {
protected:
    // Τα protected πεδία είναι ορατά από τις παράγωγες κλάσεις.
    string code;      // Κωδικός προσώπου
    string fullName;  // Ονοματεπώνυμο
    string gender;    // Φύλο

public:
    // Default constructor.
    // Δημιουργεί ένα αντικείμενο Person με κενές τιμές.
    Person() {
        code = "";
        fullName = "";
        gender = "";
    }

    // Constructor με αρχικοποίηση όλων των βασικών πεδίων.
    Person(string c, string n, string g) {
        code = c;
        fullName = n;
        gender = g;
    }

    // Virtual destructor για σωστή καταστροφή μέσω δείκτη βάσης.
    virtual ~Person() {}

    // Getter για τον κωδικό.
    string getCode() {
        return code;
    }

    // Getter για το ονοματεπώνυμο.
    string getFullName() {
        return fullName;
    }

    // Getter για το φύλο.
    string getGender() {
        return gender;
    }

    // Setter για τον κωδικό με βασικό έλεγχο.
    void setCode(string c) {
        if (c == "") {
            throw string("Λάθος: κενός κωδικός.");
        }
        code = c;
    }

    // Setter για το ονοματεπώνυμο με βασικό έλεγχο.
    void setFullName(string n) {
        if (n == "") {
            throw string("Λάθος: κενό ονοματεπώνυμο.");
        }
        fullName = n;
    }

    // Setter για το φύλο με βασικό έλεγχο.
    void setGender(string g) {
        if (g == "") {
            throw string("Λάθος: κενό φύλο.");
        }
        gender = g;
    }

    // Καθαρά virtual συνάρτηση.
    // Η Person είναι αφηρημένη κλάση και κάθε παιδί ορίζει μόνο του την εκτύπωση.
    virtual void print() = 0;
};

#endif
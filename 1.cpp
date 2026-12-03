
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <cctype>
#include <limits>
using namespace std;

const int MAX = 100;
const string DUE = "20-11-2026";
class FeeStructure {
public:
    float getFee(int type) {
        if (type == 1) return 100000;
        if (type == 2) return 128000;
        if (type == 3) return 250000;
        return 0;
    }
};

class FeeRecord {
public:
    float amount;
    string method, date;

    void pay(float fee) {
        amount = fee;
        string m[] = {"UPI", "Cash", "Card", "Cheque", "Loan"};
        int ch;

        cout << "\n1.UPI  2.Cash  3.Card  4.Cheque  5.Loan";

        while (true) {
            cout << "\nPayment Method: ";

            if (cin >> ch && ch >= 1 && ch <= 5)
                break;

            cout << "Invalid Choice!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        method = m[ch - 1];

        time_t now = time(0);
        char d[20];
        strftime(d, 20, "%d-%m-%Y", localtime(&now));
        date = d;
    }
};

class Student {
public:
    string roll, name;
    int type;
    bool paid = false;
    FeeRecord p;
    FeeStructure f;

    void add() {
        do {
            cout << "Roll Number: ";
            cin >> roll;

            if (roll.length() != 10 ||
                !isdigit((unsigned char)roll[0]) ||
                !isdigit((unsigned char)roll[1]))
                cout << "Invalid Roll Number!\n";

        } while (roll.length() != 10 ||
                 !isdigit((unsigned char)roll[0]) ||
                 !isdigit((unsigned char)roll[1]));

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Name: ";
        getline(cin, name);

        cout << "1.Day Scholar  2.Bus  3.Hostel\n";

        do {
            cout << "Category: ";
            cin >> type;
        } while (type < 1 || type > 3);

        cout << "Last Date: " << DUE << endl;
    }

    void payment() {
        if (paid) {
            cout << "Fee Already Paid!\n";
            return;
        }

        p.pay(f.getFee(type));
        paid = true;
        cout << "Payment Successful!\n";
    }

    void display() {
    float total = f.getFee(type);
    float paidAmount = paid ? p.amount : 0;

    cout << "\nRoll Number: " << roll;
    cout << "\nName: " << name;
    cout << "\nTotal Fee: Rs." << total;
    cout << "\nPaid Fee: Rs." << paidAmount;
    cout << "\nPending Fee: Rs." << total - paidAmount;
    cout << "\nDue Date: " << DUE;
}

    void defaulter(int days) {
        float fine = days * 10;

        cout << "\nRoll Number: " << roll;
        cout << "\nName: " << name;
        cout << "\nPending Fee: Rs." << f.getFee(type);
        cout << "\nLate Days: " << days;
        cout << "\nFine: Rs." << fine;
        cout << "\nTotal Outstanding: Rs."
             << f.getFee(type) + fine;
        cout << "\n--------------------------\n";
    }
};

int lateDays() {
    tm due = {};
    due.tm_mday = 20;
    due.tm_mon = 10;
    due.tm_year = 126;
    due.tm_hour = 12;

    time_t deadline = mktime(&due);
    time_t now = time(0);
    tm today = *localtime(&now);

    today.tm_hour = 12;
    today.tm_min = today.tm_sec = 0;

    int days = difftime(mktime(&today), deadline) / 86400;

    return days > 0 ? days : 0;
}

int search(Student s[], int n, string r) {
    for (int i = 0; i < n; i++)
        if (s[i].roll == r)
            return i;

    return -1;
}


void save(Student s[], int n) {
    ofstream fees("fees.txt");
    ofstream payments("payments.txt");

    if (!fees || !payments) {
        cout << "\nError opening files!";
        return;
    }

    for (int i = 0; i < n; i++) {
        fees << s[i].roll << "|"
             << s[i].name << "|"
             << s[i].type << "|"
             << s[i].f.getFee(s[i].type) << "|"
             << (s[i].paid ? "Paid" : "Pending") << "|"
             << DUE << endl;

        if (s[i].paid) {
            payments << s[i].roll << "|"
                     << s[i].p.amount << "|"
                     << s[i].p.method << "|"
                     << s[i].p.date << endl;
        }
    }

    fees.close();
    payments.close();

    cout << "\nFiles Saved Successfully!";
}
void saveFeeStructure() {
    ofstream file("fee_structure.txt");

    file << "Day Scholar|100000\n";
    file << "Bus Student|128000\n";
    file << "Hostel Student|250000\n";

    file.close();
}

void load(Student s[], int &n) {
    ifstream a("students.txt");
    ifstream b("payments.txt");

    string roll, name, paidText, method, date;
    int type;

    while (getline(a, roll, '|') &&
           getline(a, name, '|') &&
           a >> type) {

        a.ignore();
        getline(a, paidText);

        if (n >= MAX) break;

        s[n].roll = roll;
        s[n].name = name;
        s[n].type = type;
        s[n].paid = (paidText == "1");
        n++;
    }

    while (getline(b, roll, '|')) {
        int i = search(s, n, roll);

        if (i != -1) {
            string amount;

            getline(b, amount, '|');
            s[i].p.amount = stof(amount);

            getline(b, s[i].p.method, '|');
            getline(b, s[i].p.date);
        }
    }

    a.close();
    b.close();
}

int main() {
 Student s[MAX];
int n = 0, ch, i;
string r;

load(s, n);
cout << n << " Students Loaded Successfully!\n";

    while (true) {
        cout << "\n===== STUDENT FEE MANAGEMENT =====";
        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Add Payment";
        cout << "\n4. Defaulter Report";
        cout << "\n5. Exit";
        cout << "\nEnter Choice: ";

        if (!(cin >> ch)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid Input!\n";
            continue;
        }

        if (ch == 1) {
            if (n >= MAX) {
                cout << "Student Limit Reached!";
                continue;
            }

            s[n].add();

            if (search(s, n, s[n].roll) != -1) {
                cout << "Student Already Exists!";
            } else {
                n++;
                save(s, n);
                cout << "Student Added Successfully!";
            }
        }

        else if (ch == 2) {
            if (n == 0)
                cout << "No Students Found!";
            else
                for (i = 0; i < n; i++)
                    s[i].display();
        }

        else if (ch == 3) {
            cout << "Enter Roll Number: ";
            cin >> r;

            i = search(s, n, r);

            if (i == -1)
                cout << "Student Not Found!";
            else {
                s[i].payment();
                save(s, n);
            }
        }

        else if (ch == 4) {
            bool found = false;
            int days = lateDays();

            if (days == 0)
                cout << "Payment Deadline Not Passed Yet!";
            else {
                for (i = 0; i < n; i++) {
                    if (!s[i].paid) {
                        s[i].defaulter(days);
                        found = true;
                    }
                }

                if (!found)
                    cout << "No Defaulters Found!";
            }
        }

        else if (ch == 5) {
            save(s, n);
            cout << "Data Saved Successfully!";
            cout << "\nExiting Program...";
            break;
        }

        else {
            cout << "Invalid Choice!";
        }
    }

    return 0;
}

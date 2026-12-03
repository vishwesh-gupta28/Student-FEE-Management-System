#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct FeeRecord
{
    int rollNo;
    int instalmentNo;
    float amountPaid;
    string date;
};

int main()
{
    FeeRecord f;

    cout << "Enter Roll Number: ";
    cin >> f.rollNo;

    cout << "Enter Installment Number: ";
    cin >> f.instalmentNo;

    cout << "Enter Amount Paid: ";
    cin >> f.amountPaid;

    cout << "Enter Date (DD-MM-YYYY): ";
    cin >> f.date;

    ofstream fout("fees.txt", ios::app);

    fout << f.rollNo << " "
         << f.instalmentNo << " "
         << f.amountPaid << " "
         << f.date << endl;

    fout.close();

    cout << "\nFee Record Saved Successfully!";

    return 0;
        FeeRecord temp;

    ifstream fin("fees.txt");

    cout << "\n--- ALL FEE RECORDS ---\n";

    while (fin >> temp.rollNo
               >> temp.instalmentNo
               >> temp.amountPaid
               >> temp.date)
    {
        cout << "\nRoll Number: " << temp.rollNo;
        cout << "\nInstallment Number: " << temp.instalmentNo;
        cout << "\nAmount Paid: " << temp.amountPaid;
        cout << "\nDate: " << temp.date << endl;
    }

    fin.close();
}
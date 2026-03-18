#include <iostream>
#include <string>
#include "Account.h"
#include "json.hpp"
#include <fstream>
#include <filesystem>
#include <conio.h>

using namespace std;
using json = nlohmann::json;
using str = std::pmr::string;



int main() {
    while (true) {
        Account A;

        start:
        char st;
        cout << "1.Creat 2.Login Exit(`)\n";
        cin >> st;
        if (st == '1') {
            str name;
            int acn;
            cout << "Enter Name: ";
            cin >> name;
            cout << "Enter Account Number: ";
            cin >> acn;
            A.setAccno(acn);
            A.setName(name);
            A.commit();
            goto start;
        }
        else if (st == '2') {
            while (true) {
                ba:
                int acno;
                cout << "Enter Account Number: ";
                cin >> acno;
                A.read(acno);

                bs:

                cout << "1.Add/Deduct  2.Loan Related  3.Update Profile 4.back\n";
                char ex, a, b, c;
                cin >> ex;
                if (ex == '`') {
                    break;
                }
                if (ex == '1') {
                    b1:
                    cout << "1.Add 2.Deduct 3.Show 4.back\n";
                    cin >> a;
                    if (a == '`') {
                        break;
                    }
                    if (a == '1') {
                        cout << "Enter amount: ";
                        int amount;
                        cin >> amount;
                        A.Credit(amount);
                        A.commit();
                    }
                    else if (a == '2') {
                        cout << "Enter amount: ";
                        int amount;
                        cin >> amount;
                        A.Debit(amount);
                        A.commit();
                    }
                    else if (a == '3') {
                        b13:
                        cout << "1.Account Number 2.Account Name 3.Balance 4.Print All 5.back\n";
                        cin >>b;
                        if (b == '`') {
                            break;
                        }
                        if (b == '1') {
                            cout << A.AccountNumber() << "\n";
                        }
                        else if (b == '2') {
                            cout << A.AccountName() << "\n";
                        }
                        else if (b == '3') {
                            cout << A.AccountBalance() << "\n";
                        }
                        else if (b == '4') {
                            A.PrintHead();
                            A.PrintAll();
                        }
                        else if (b == '5') {
                            goto b1;
                        }
                        else {
                            cout << "Invalid Option!\n";
                            goto b13;
                        }
                    }
                    else if (a == '4') {
                        goto bs;
                    }
                    else {
                        cout << "Invalid Option!\n";
                        goto b1;
                    }
                }
                else if (ex == '2') {
                    b2:
                    cout << "1.Pay 2.Enquiry 3.Apply 4.back\n";
                    cin >> a;
                    if (a == '`') {
                        break;
                    }
                    if (a == '1') {
                        int ret;
                        cout << "Amount to pay: ";
                        cin >> ret;
                        A.LoanReduced(ret);
                        A.commit();

                    }
                    else if (a == '2') {
                        b22:
                        cout << "1.Loan amount 2.Ammount remaining 3.Paid off? 4.Intrust rate 5.Intrust/mont 6.Total Intrust 7.back\n";
                        cin >> b;
                        if (b == '`') {
                            break;
                        }
                        if (b == '1') {
                            cout << A.LoanAmmount() << "\n";
                        }
                        else if (b == '2') {
                            cout << A.Loanpaid() << "\n";
                        }
                        else if (b == '3') {
                            cout << A.LoanClear() << "\n";
                        }
                        else if (b == '4') {
                            cout << A.Loanrate() << "\n";
                        }
                        else if (b == '5') {
                            cout << A.Intrust() << "\n";
                        }
                        else if (b == '6') {
                            cout << A.TotalIntrust() << "\n";
                        }
                        else if (b == '7') {
                            goto b2;
                        }
                        else {
                            cout << "Invalid Option!\n";
                            goto b22;
                        }
                    }
                    else if (a == '3') {
                        int Lam,Ltm,Lr;
                        cout << "Enter Loan Amount: ";
                        cin >> Lam;
                        cout << "Enter Loan time: ";
                        cin >> Ltm;
                        cout << "Enter Loan Rate: ";
                        cin >> Lr;
                        A.setLoan(Lam);
                        A.setLoanTime(Ltm);
                        A.setLoanRate(Lr);
                        A.commit();
                    }
                    else if (a == '4') {
                        goto bs;
                    }
                    else {
                        cout << "Invalid option!\n";
                        goto b2;
                    }

                }
                else if (ex == '3') {
                    str name;
                    cout << "Enter new name: ";
                    cin >> name;
                    A.setName(name);
                }
                else if (a == '4') {
                    goto start;
                }
                else {
                    cout << "Invalid Option!";
                    goto bs;
                }
            }
        }
        else if (st == '`') {
            break;
        }
        else {
            cout << "Invalid Option!\n";
            goto start;
        }
    }
}
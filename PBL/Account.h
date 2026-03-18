#ifndef STUDENTS_H
#define STUDENTS_H

#include <string>
#include <iomanip>
#include <iostream>
#include <fstream>
#include "json.hpp"
using string = std::pmr::string;
using namespace std;
using json = nlohmann::json;
class Account {

private:int Accno;
private:std::pmr::string name;
private:int Balance;
private:int Loan;
private:int LoanTime;
private:int LoanRate;
private:int LoanPaid;
private:bool LoanCleared = false;
public:void setAccno(int x) {
    Accno = x;
}
public:void setName(std::pmr::string x) {
    name = x;
}
public:void setBalance(int x) {
    Balance = x;
}
public:void setLoan(int x) {
    Loan = x;
    LoanPaid = 0;
}
public:void setLoanTime(int x) {
    LoanTime = x;
}
public:void setLoanRate(int x) {
    LoanRate = x;
}
public:int TotalIntrust(){
    return Loan*LoanTime*LoanRate;
}
public:int Intrust() {
    return Loan*LoanRate;
}
public:bool LoanClear() {
    if (LoanPaid == TotalIntrust()) {
        return true;
    }
    else {
        return false;
    }
}
public:int LoanRemaining() {
    return TotalIntrust()-LoanPaid;
}
public:void LoanReduced(int amount) {
    LoanPaid += amount;
}
public:int AccountBalance() {
    return Balance;
}
public:std::pmr::string AccountName() {
    return name;
}
public:int AccountNumber() {
    return Accno;
}
public:int Loanrate() {
    return LoanRate;
}
public:int LoanAmmount() {
    return Loan;
}
public:int Loanpaid() {
    return LoanPaid;
}
public:int Loantime() {
    return LoanTime;
}
public:void Credit(int amount) {
    Balance += amount;
}
public:void Debit(int amount) {
    Balance -= amount;
}
public:void PrintHead() {
    std:: cout << std::left << std::setw(15) << "Account Number" << std::left<< std::setw(15) << "Name" << std::left << std::setw(15) << "Balance" << std::left << std::setw(15) << "Loan Amount" << std::left << std::setw(15) << "Loan Remaining" << std::left << std::setw(15) << "Paid off" << std::left << std::setw(15) << "Loan Rate" << std::left << std::setw(15) << "Paid?";
}
public:void PrintAll() {
    std:: cout << std::left << std::setw(15) << AccountNumber() << std::left << std::setw(15) << AccountName()  << std::left << std::setw(15) << AccountBalance() << std::left << std::setw(15) << LoanAmmount() << std::left << std::setw(15) << LoanRemaining() << std::left << std::setw(15) << Loanpaid() << std::left << std::setw(15) << Loanrate() << std::left << std::setw(15) << LoanClear();
}

public:void commit() {
    json j;
    ofstream in("./Data/"+std::to_string(this->AccountNumber())+".json");
    j["Account number"] = this->AccountNumber();
    j["Name"] = this->AccountName();
    j["Balance"] = this->AccountBalance();
    j["Loan Amount"] = this->LoanAmmount();
    j["Intrest Rate"] = this->Loanrate();
    j["Loan Time"] = this->Loantime();
    in << j.dump(4);
}

public:void read(int acno) {
    ifstream file("./Data/"+std::to_string(acno)+".json");
    json j;
    file >> j;
    setAccno(j["Account number"]);
    setName(j["Name"]);
    setBalance(j["Balance"]);
    setLoan(j["Loan Amount"]);
    setLoanRate(j["Intrest Rate"]);
    setLoanTime(j["Loan Time"]);
}
};
#endif // STUDENTS_H
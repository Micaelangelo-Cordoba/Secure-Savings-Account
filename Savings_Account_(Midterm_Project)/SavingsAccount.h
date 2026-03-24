#ifndef SAVINGSACCOUNT_H
#define SAVINGSACCOUNT_H
#include <iostream>
#include "BaseSavingsAccount.h"
using namespace std;

//The subclass will implement the pure virtual functions of the base class.
//inherits all relevant data members.
class SavingsAccount : public BaseSavingsAccount {
public: 
    //calls the base constructor so the array of usernames can be initialized.
    SavingsAccount()
    : BaseSavingsAccount() {};
   
    bool start() override;
    bool createUsers() const override;



    void updateBalance() override;
    void createBalances() const override;

    //friend non-member function helps change a user's balance
    //from a file after every transaction + interest.

    friend void changeFile(const SavingsAccount& SA);


    int getBalance() const override;
    int makeWithdraw() override;
     int makeDeposit() override;
    int getInterestAccrued() const override;


   

  
    

    int updateTransactions(char Trans, double trans_val) override;
     void createTransactions() override;

   
    //will call updateTransactions() so it can prepare the transactions file for the next
    //logging.
    ~SavingsAccount();

};


#endif
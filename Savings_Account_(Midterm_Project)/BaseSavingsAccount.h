#ifndef BASESAVINGSACCOUNT_H
#define BASESAVINGSACCOUNT_H

#include <iostream>
#include <string>
#include <string_view>
using namespace std;

//A pure Virtual base class that defines the blueprint for the following:
//1: Login Logic
//2: Creation and Updating of Notable files (user info, user Saving account info),
//transaction info.
//3: All relevant transactions/actions to be performed: Withdrawing, Depositing, seeing
//savings account, analyzing interest.

//4: All relevant variables/arrays needed to keep track of important information.

class BaseSavingsAccount {
    
    public:

    //base constructor will initialize the array of usernames.
    explicit BaseSavingsAccount();

    
    virtual bool start() = 0; //Checks if typed usernames and passwords align from a file
    virtual bool createUsers() const = 0; //in start() to create a file
    //that contains all usernames and passwords if it hasnt been made already

    //ensures actual saving account balance of a user is updated from a file
    virtual void updateBalance() = 0;
    virtual void createBalances() const = 0;
    //in updateBalance() to create user Saving Account balance info


    //Below is all relevant functionality the user can access.
    virtual int getBalance() const = 0;
    virtual int makeWithdraw() = 0;
     virtual int makeDeposit() = 0;
    virtual int getInterestAccrued() const = 0;  

   
    //used to log Deposits or Withdraws into a file given transaction type and amount
    virtual int updateTransactions(char Trans, double trans_val) = 0;
    virtual void createTransactions() = 0;
    //creates a Transaction logger for each user if it hasnt been made
   
    
    //Variables will be inherited by the SavingAccount subclass
    protected:

    
    static inline double startingBalance {10000.00}; //Total Savings of a user
    static constexpr const double INTEREST_CONST {0.01}; //Rate of interest at 1% of Tot Savings
    double tot_interest {}; //Soon to be calculated total interest
    string username {}; //The logged username of a registered user
    string password {}; // the password of a registered user 

    string user_list[5]; //an array with all registered users usernames.

};




#endif 
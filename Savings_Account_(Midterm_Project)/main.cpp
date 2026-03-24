#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include "SavingsAccount.h"
using namespace std;

//initialize the whole array with registered usernames.
 BaseSavingsAccount::BaseSavingsAccount() {
    user_list[0] = "admin_test";
    user_list[1] = "dev_user";
    user_list[2] = "guest_account";
    user_list[3] = "m_cordoba";
    user_list[4] = "beta_tester";
}


//Checks if typed usernames and passwords match those found in a file.
//creates a new file from a helper function if it hasnt been made (for registered users)
bool SavingsAccount::start() {

   string username {};
   string password {};
   string curruser {};
   string currpass {};
   string currlines {}; //will hold a single line of the contents of the file.
 
    //Introduces the program with a Login Page.

    cout << setfill('*') << setw(50) << '\n';
    cout << setfill(' ') << setw(32) << right << "SAVINGS ACCOUNT" << endl;
    cout << setfill('*') << setw(50) << '\n' << '\n';
    cout << endl; 

    cout << setfill(' ') << setw(27) << "LOGIN" << endl << endl;


    //try block for file handling.

    try {
        fstream userInfo {"Usernames&Passwords.txt", ios::in | ios::binary};

        if (!userInfo) { //if it cant read from the fstream, it may not exist
        userInfo.close();
        throw 1;  //throws error code
        }
    }

    catch (int error) { //catches error code to call a helper function.
    createUsers();  /*this function creates the username-passwords file
                      ONLY if it doesnt exist currently.*/
    }



    //reopens another filestream that should work after the helper function.
    fstream userInfo {"Usernames&Passwords.txt", ios::in | ios::binary};

    if (!userInfo) { //but if it doesnt, we should terminate the program early.
    cerr << "Critical Error: Could not read file. " << endl;
    return false;
    }


    //track the typed uername and password.

    cout << "USERNAME: ";
    cin >> username;
    cout << "PASSWORD: ";   
    cin >> password;



    //skip titles and subtitles of the file.
    getline(userInfo, currlines);
    getline(userInfo, currlines);


    //Will notify if the typed usernames and password matched registered ones.
    //allows the program to continue.
    bool logSuccess = false;


    //LOOP: continuously read from the entire file.
    while (getline(userInfo, currlines) ) {  //holds an entire line of a file
        stringstream currline(currlines);  //allows for extraction sections of the line 

        currline >> curruser >> currpass; //extracts relevant variables in the file.

        if (curruser == username && currpass == password) { //check if usernames and passwords both match.
        this->username = username;      //if so, assign username and password variables to them
        this->password = password;       //to be used in the programs future.

        logSuccess = true;  //info matches
        break;  //break the loop early if info already matched.
        }

    }


    userInfo.close(); //close the stream

    return logSuccess;     //did passwords match?
}






//Helper function of start() to create a userinfo.txt file if it hasnt been made.
bool SavingsAccount::createUsers() const {


    cout << "createUsers called" << endl;


    //ofstream manually creates a file.
    ofstream createInfo {"Usernames&Passwords.txt"};

    //if the file cant be created at all, leave early.
    if (!createInfo) {
        cerr << "File cant be created. Terminating Program" << endl;
        return false;
    }



    //inserting characters to the file holding all the usernames and passwords.
    createInfo << "        USERINFO          " << endl;
    createInfo << "USERNAME:     PASSWORD:" << endl;
    createInfo << "admin_test    P@ssword123!" << endl;
    createInfo << "dev_user      debug_mode_99" << endl;
    createInfo << "guest_account guest_access_only" << endl;
    createInfo << "m_cordoba     Cpp_Runner_2026" << endl;
    createInfo << "beta_tester   secure_test_456" << endl;
    createInfo.close(); //close the stream.

    return true;
}






/*This function will always run before the Main Menu
in order to update balance of a users account to account for interest
*/
void SavingsAccount::updateBalance() {


    cout << endl << endl;
    string currline {}; //whole parsed line of the file.
    string curruser {}; //username currently found in file
    double currbalance {}; //will be actual balance of user
    //found in file. It will update static variable
    //startingBalance


    try {
        //file stream to read usernames and their associated balances.
        fstream userBalances {"UserBalances.txt", ios::in | ios::binary};
    
        //if file stream cant be opened, throw an exception.
        if (!userBalances) {
            userBalances.close();
            throw 1;
        }
        }


    /*catch exception handler calls another function
    to create new file and insert contents. */
    catch (int error) {
        createBalances();
    }




    //recreate another fstream outside the exception handling scope

    fstream userBalances {"UserBalances.txt", ios::in | ios::binary};


    //if it fails even after createBalances()
    if (!userBalances) {
        cerr << "Critical Error: File cant be accessed" << endl;
        return; // exit early.
    }


    //LOOP: Continuously reads file line by line
    while (getline(userBalances, currline)) { //currline holds line of text

        stringstream info;
        info << currline;
        info >> curruser >> currbalance; //extract relevant variables
        

        if (this->username == curruser) { //if we found the user
            this->startingBalance = currbalance; //the balance right next to the username
            break; //is the actual balance of the account, break the loop early.
        }
    }

    //calculate interest early so we can use it in our interest member function
    //THE INTEREST RATE IS 1% AFTER EVERY PROGRAM LOGIN.
    this->tot_interest = this->startingBalance * INTEREST_CONST;
    this->startingBalance += (this->tot_interest); //add to the current balance.


    //Opens the user balances file to update the user's balance to account for interest.
    changeFile(*this); //friend functions need the actual object to be passed in.
    
}




/*the function that creates a userbalances file if it hasnt
been created. */
void SavingsAccount::createBalances() const {

    //creates txt file to insert base userbalances inside.
    ofstream userbalance {"UserBalances.txt"};


    userbalance << "     USERBALANCES    " << endl;
    userbalance << "USERNAME:       BALANCES:" << endl;

    /*each registered user is going to start with the 
      static variable startingBalance $10000 found in the 
      base class. */

    userbalance << "admin_test     " << startingBalance << endl;
    userbalance << "dev_user       " << startingBalance << endl;
    userbalance << "guest_account  " << startingBalance << endl;
    userbalance << "m_cordoba      " << startingBalance << endl;
    userbalance << "beta_tester    " << startingBalance << endl;
    userbalance.close();
    //close the output stream.
}




//friend function for updating the savings account balance to a file
void changeFile(const SavingsAccount& SA) {


    ifstream fileupdater {"UserBalances.txt"};
    stringstream fileoverride; //will help override the file contents with an updated version
    string currline {}; //parse every line of the old file.
    string curruser {}; //user found in file
    string currbalance {}; //a users old balance.

    //file should already exist, exit early.
    if (!fileupdater) {
        cerr << "Couldnt track file. exiting" << endl;
        return;
    }

    //Used to keep the Title and subtitle of file safe.
    getline(fileupdater, currline);
    fileoverride << currline << '\n';
    getline(fileupdater, currline);
    fileoverride << currline << '\n';


    //read the file continously line by line for saving most of the file contents
    //but overriding it to update a users future balance.
    while(getline(fileupdater, currline)) {

        stringstream newline(currline);
        newline >> curruser >> currbalance;

        if (curruser == SA.username) {
            //override with the new balance.
            fileoverride << left << setw(20) << curruser << SA.startingBalance << '\n';
        }
        else {
            //just used the untouched parsed line.
            fileoverride << currline << '\n';
        }
    }


    fileupdater.close();

    //file stream will be used to override the old version of the file
    ofstream willoverride {"UserBalances.txt", ios::trunc};

    if (!willoverride) {
        cerr << "Couldn't open file to overwrite" << endl;
        return;
    }
    
    //let the stringstream override the old contents.
    willoverride << fileoverride.str();

    willoverride.close();
}





//returns the updated balance in a registered users Savings Account!
int SavingsAccount::getBalance() const {

    int OPTION {}; //variable determines whether to go to the main menu or exit program
    //this variable will be in all the functions available to the user.



    cout << endl << endl;
    cout << "You have $" << startingBalance << " in your savings account" << endl << endl;
    

    cout << "To go back to the main menu, type: 0" << endl;
    cout << "To exit the program, type: 1" << endl;
    cout << ": ";
        
    cin >> OPTION;

    if (OPTION == 0) return 0;
    if (OPTION == 1) return 1; //another if condition in main checks for value 1
        //will cause the program to exit safely.
}



//function for removing money from savings Account.
int SavingsAccount::makeWithdraw() {


    int OPTION {};
    double Withdraw {}; //represents amount to be withdrawn

    cout << "How much money would you like to Withdraw?: $";
    cin >> Withdraw;


    if (Withdraw > this->startingBalance) { //cannot withdraw more than the available balance
        cout << "Insufficient funds" << '\n';
        cout << "To go back to the main menu, type: 0" << endl;
        cout << "To exit the program, type: 1" << endl;
        cout << ": ";
        
        cin >> OPTION;

        if (OPTION == 0) return 0; //provides options for leaving section.
        if (OPTION == 1) return 1;
    }


    if (Withdraw < 0) { //cant perform negative withdrawals
        cout << "Negative entries are not allowed" << '\n';
        cout << "To go back to the main menu, type: 0" << endl;
        cout << "To exit the program, type: 1" << endl;
        cout << ": ";
        
        cin >> OPTION;

        if (OPTION == 0) return 0;
        if (OPTION == 1) return 1;
    }

    this->startingBalance -= Withdraw; //if withdraw is valid, subtract from the balance.

    cout << "Successfully withdrawn $" << Withdraw << " from your Savings Account." << endl << endl;


    //must update the file to account for the Withdrawal
    changeFile(*this);

    
    //Function will log this withdrawal and the amount into a file.
    updateTransactions('W', Withdraw);

        cout << "To go back to the main menu, type: 0" << endl;
        cout << "To exit the program, type: 1" << endl;
        cout << ": ";
        
        cin >> OPTION;

        if (OPTION == 0) return 0;
        if (OPTION == 1) return 1;

}





//Member function for adding money to the Savings Account.
int SavingsAccount::makeDeposit() {

    int OPTION {};
    //the User typed amount of money to Deposit
    double Deposit {};

    cout << "How much money would you like to Deposit?: $";
    cin >> Deposit;

    if (Deposit < 0) {
        cout << "Cant make a negative deposit." << '\n';
        cout << "To go back to the main menu, type: 0" << endl;
        cout << "To exit the program, type: 1" << endl;
        cout << ": ";
        
        cin >> OPTION;

        if (OPTION == 0) return 0;
        if (OPTION == 1) return 1;
    }

    startingBalance += Deposit; //if deposit is valid add to balance.



    cout << endl << endl;
    cout << "Your have deposited: $" << Deposit << endl << endl;

    //friend function updates the startingBalance to the file
    //after deposit.
    changeFile(*this);


    //log the deposit and the value to a file
    updateTransactions('D', Deposit);


    cout << "To go back to the main menu, type: 0" << endl;
    cout << "To exit the program, type: 1" << endl;
    cout << ": ";
        
    cin >> OPTION;

    if (OPTION == 0) return 0;
    if (OPTION == 1) return 1;

}




//prints the total amount of interest accrued in the Savings Account.
int SavingsAccount::getInterestAccrued() const{

    int OPTION {};
    cout << endl << endl;
    cout << "You have accrued $" << this->tot_interest << " in interest on your Savings Account" << endl;
    cout << "The interest rate is 1% of your Savings Account after every visit" << endl;
    cout << endl;
    cout << endl;

    cout << "To go back to the main menu, type: 0" << endl;
    cout << "To exit the program, type: 1" << endl;
    cout << ": ";
        
    cin >> OPTION;

    if (OPTION == 0) return 0;
    if (OPTION == 1) return 1;

}



//Will log every transaction for one user onto their respective files.
int SavingsAccount::updateTransactions(char Trans, double trans_val) {

     int userNum {}; //will be the index of the array that contains the username
    for (int i = 0; i < 5; ++i) {
        if (this->username == user_list[i]){
            userNum = i;
            break;
        }
    }

    //use array to open file dedicated to one persons username
    string user_file {user_list[userNum] + "_TRANSACTIONS.txt"};


    try{
    fstream userTransactions {user_file};

    if (!userTransactions) {
        userTransactions.close();
        throw 1;
    }
    }
    catch (int error) {
    createTransactions(); //Must create a transactions file for the dedicated user
    }


    //open the log file in append mode.
    fstream userTransactions {user_file, ios::out | ios::app};

    if (!userTransactions) {
    cerr << "Critical File error. Exiting" << endl;
    return 1;
    }



    //Deposits input D, Withdraws input W, and Destructor Function types E in the parameter
    //Which will affect the way the transaction file is edited for each one.

    if (Trans == 'D') {
    userTransactions << "DEPOSIT: $" << trans_val << " | " << "NEW BALANCE: $" << this->startingBalance << endl;
    }
    else if (Trans == 'W') {
    userTransactions << "WITHDRAWAL: $" << trans_val << " | " << "NEW BALANCE: $" << this->startingBalance << endl;
    }
    else if (Trans == 'E') {
    userTransactions << endl << "LOGIN: " << endl << endl;
    }
    userTransactions.close();

}


//Destructor calls (Trans == 'E') so the transaction file can be prepared for next log.
SavingsAccount::~SavingsAccount() {
    updateTransactions('E', -1.0);
}





//Creates a Transaction file if one hasnt been made currently.
void SavingsAccount::createTransactions() {

    int userNum {};
    for (int i = 0; i < 5; ++i) {
        if (this->username == user_list[i]){
            userNum = i;
            break;
        }
    }


    //switch statement calls based on an array index, and creates a file
    //that starts with the username inside that array index.
    switch (userNum) {
        case 0: {
            string newuser {user_list[0] + "_TRANSACTIONS.txt"};

            ofstream newfile {newuser};

            newfile << "     " << user_list[0] <<" TRANSACTIONS" << '\n';
            newfile << "LOGIN : " << endl << endl;

            newfile.close();

            break;
        }
        case 1: {

             string newuser {user_list[1] + "_TRANSACTIONS.txt"};

            ofstream newfile {newuser};

            newfile << "     " << user_list[1] <<" TRANSACTIONS" << '\n';
            newfile << "LOGIN 1: " << endl << endl;

            newfile.close();

            break;
        }
        case 2: {

             string newuser {user_list[2] + "_TRANSACTIONS.txt"};

            ofstream newfile {newuser};

            newfile << "     " << user_list[2] <<" TRANSACTIONS" << '\n';
            newfile << "LOGIN 1: " << endl << endl;

            newfile.close();


            break;
        }
        case 3: {

             string newuser {user_list[3] + "_TRANSACTIONS.txt"};

            ofstream newfile {newuser};

            newfile << "     " << user_list[3] <<" TRANSACTIONS" << '\n';
            newfile << "LOGIN: " << endl << endl;

            newfile.close();

            break;
        }
        case 4: {

             string newuser {user_list[4] + "_TRANSACTIONS.txt"};

            ofstream newfile {newuser};

            newfile << "     " << user_list[4] <<" TRANSACTIONS" << '\n';
            newfile << "LOGIN 1: " << endl << endl;

            newfile.close();

            break;
        }
    }
}




int main() {
    
    int OPTION {}; //Main menu selector to let user choose where to go.

    //dynamically allocate A SavingsAccount object.
    SavingsAccount* YourSavings = new SavingsAccount();

    //checks if credentials match to continue the program.
    if(YourSavings->start()) {
        
        YourSavings->updateBalance(); //Update balance to account for interest.


        //Do-while loop below continously opens the main menu until 
        //either a member function exits, or the main menu exits (from a users choice)
        do {
        cout << '\n' << '\n';
        cout << setw(29) << right << "MAIN MENU" << '\n';
        cout << endl << endl;
        cout << left << "To exit the program, type: 0" << endl << endl;
        cout << "To see your Savings Account Balance, type: 1" << endl << endl;
        cout << "To withdraw money from your Savings Account, type: 2" << endl << endl;
        cout << "To deposit money into your Savings Account, type: 3" << endl << endl;
        cout << "To see your interest accrued on your Savings Acount, type: 4" << endl;
        cin >> OPTION;


        //calls specific member function based on user typed value.
        switch (OPTION) {
            case 0: {
                cout << "Exiting Out The Program" << endl;
                delete YourSavings; //safely deallocate object to ensure destructor gets called.
                return 0;
                break;
            }
            case 1: {
                int toExit = YourSavings->getBalance();

                if (toExit == 1) {
                    delete YourSavings;
                    return 0; 
                }

                break;
            }
            case 2: {
                int toExit = YourSavings->makeWithdraw();

                if (toExit == 1) {
                    delete YourSavings;
                    return 0;
                }

                break;
            }
            case 3: {
               int toExit = YourSavings->makeDeposit();

               if (toExit == 1) {
                delete YourSavings;
                return 0;
               }

                break;
            }
            case 4: {
                int toExit = YourSavings->getInterestAccrued();

                if (toExit == 1) {
                    delete YourSavings;
                    return 0;
                }

                break;
            }
        }
    }

    while (true); //the return statements in the switch statements will exit the program.
    }

    else { //escape program early in credentials are wrong.
        cout << "Invalid Credentials. Terminating Program..." << endl;
    }




delete YourSavings; //deallocate safely regardless of credentials.
    return 0; 
}
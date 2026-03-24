# Secure-Savings-Account
A C++ Object-Oriented banking application with file-based data persistence.

## Overview
A console-based banking application built entirely in C++ that simulates a savings account management system. This project demonstrated core software engineering principles, including Object-Oriented Programming, secure file-based data persistence and memory management.

## Core Features
- User Authentication: Implements a login system that reads and validates credentials against a local text file (Usernames&Passwords.txt). Creates the file automatically on the first run if it doesn't exist.
- Data Persistence: Utilizes File I/O using C++ <fstream>, <sstream> to securely store and update user balances (UserBalances.txt)
- Transaction Logging: Dynamically generates dedicated transaction logs for each registered user (e.g., m_cordoba_TRANSACTIONS.txt), recording every login, deposit, and withdrawal event.
- Account Operations: Allows registered users to check their savings-account balance, make deposits, and execute withdrawals, and accrue a simulated 1% interest rate per session.

## Technical Implementation
- Object Oriented Architecture: Designed around an abstract base class called BaseSavingsAccount utilizing pure virtual functions to define a strict blueprint for account logic. The SavingsAccount derived class inherits and implements these behaviors.
-Memory Management: Uses dynamic memory allocation (new SavingsAccount()) for the primary application instance, ensuring proper deallocation (delete) across all execution paths to prevent memory leaks.
-Friend Functions: Uses a non-member friend function (changeFile) to securely parse and overwrite file contents.

## How to Run:
1. Clone the Repository:
   git clone https://github.com/Micaelangelo-Cordoba/Secure-Savings-Account.git

2. Navigate to the project Directory:

   cd Secure-Savings-Account
   
   cd 'Savings_Account_(Midterm_Project)'


4. Compile the source code using g++
   
   g++ -std=c++20 main.cpp -o BankingApp

5. Execute the program:
   ./BankingApp


## Default Test Credentials:
- Username: admin_test
- Password: P@ssword123!

## Planned Improvements:
- Security Enhancement: Replace plaintext password storage with a cryptographic hashing algorithm.
- Scalability: Refactor the hardcoded user arrays into dynamic C++ STL containers (like std::unordered_map) to support infinite user growth.

   

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;


class Account
{
public:
    int accountNumber;
    int pin;
    string name;
    double balance;
    vector<string> transactions;


    Account(int acc, int p, string n, double b)
    {
        accountNumber = acc;
        pin = p;
        name = n;
        balance = b;
    }


    void deposit(double amount)
    {
        balance += amount;

        transactions.push_back(
            "Deposited Rs. " + to_string(amount)
        );

        cout << "Deposit Successful!\n";
    }


    void withdraw(double amount)
    {
        if(amount <= balance)
        {
            balance -= amount;

            transactions.push_back(
                "Withdraw Rs. " + to_string(amount)
            );

            cout << "Please collect your cash.\n";
        }
        else
        {
            cout << "Insufficient Balance!\n";
        }
    }


    void showBalance()
    {
        cout << "\nCurrent Balance: Rs. "
             << balance << endl;
    }


    void showHistory()
    {
        cout << "\n===== Transaction History =====\n";

        for(string t : transactions)
        {
            cout << t << endl;
        }
    }
};



vector<Account> accounts;



void saveData()
{
    ofstream file("accounts.txt");

    for(auto &a : accounts)
    {
        file << a.accountNumber << " "
             << a.pin << " "
             << a.name << " "
             << a.balance << endl;
    }

    file.close();
}



void createAccount()
{
    int acc,pin;
    string name;
    double balance;


    cout << "\nEnter Account Number: ";
    cin >> acc;

    cout << "Enter Name: ";
    cin >> name;

    cout << "Set PIN: ";
    cin >> pin;

    cout << "Enter Initial Deposit: ";
    cin >> balance;


    accounts.push_back(
        Account(acc,pin,name,balance)
    );


    saveData();

    cout << "\nAccount Created Successfully!\n";
}



int login()
{
    int acc,pin;

    cout << "\nEnter Account Number: ";
    cin >> acc;

    cout << "Enter PIN: ";
    cin >> pin;


    for(int i=0;i<accounts.size();i++)
    {
        if(accounts[i].accountNumber==acc &&
           accounts[i].pin==pin)
        {
            return i;
        }
    }


    return -1;
}



void atmMenu(int index)
{
    int choice;
    double amount;


    do
    {
        cout << "\n===== ATM MENU =====\n";
        cout << "1. Check Balance\n";
        cout << "2. Deposit Money\n";
        cout << "3. Withdraw Money\n";
        cout << "4. Transaction History\n";
        cout << "5. Logout\n";


        cout << "Enter Choice: ";
        cin >> choice;



        switch(choice)
        {
            case 1:
                accounts[index].showBalance();
                break;


            case 2:
                cout<<"Enter Amount: ";
                cin>>amount;

                accounts[index].deposit(amount);
                break;


            case 3:
                cout<<"Enter Amount: ";
                cin>>amount;

                accounts[index].withdraw(amount);
                break;


            case 4:
                accounts[index].showHistory();
                break;


            case 5:
                cout<<"Logged Out Successfully\n";
                break;


            default:
                cout<<"Invalid Choice\n";
        }


        saveData();


    }while(choice!=5);

}



int main()
{

    int choice;

    accounts.push_back(
        Account(1001,1234,"Ali",50000)
    );


    do
    {
        cout<<"\n====== ATM SYSTEM ======\n";
        cout<<"1. Create Account\n";
        cout<<"2. Login\n";
        cout<<"3. Exit\n";


        cout<<"Enter Choice: ";
        cin>>choice;



        switch(choice)
        {
            case 1:
                createAccount();
                break;


            case 2:
            {
                int user = login();


                if(user!=-1)
                {
                    cout<<"\nLogin Successful!\n";
                    atmMenu(user);
                }
                else
                {
                    cout<<"\nWrong Account Number or PIN!\n";
                }

                break;
            }


            case 3:
                cout<<"Thank You For Using ATM\n";
                break;


            default:
                cout<<"Invalid Choice\n";
        }


    }while(choice!=3);


    return 0;
}
#pragma once
#include<iostream>
#include<string>
#include"DataLayer.h"
#include"FilesLayer.h"
#include"Login.h"
using namespace std;
using namespace Login;

namespace MainMenu
{
    void ShowDateTime();
    int AccountIndex;
}

using namespace  MainMenu;

namespace CheckTransaction
{

    void PrintTransactionHeader(string title)
    {
        cout << "\n==========================================\n";
        cout << "           " << title << "           ";
        cout << "\n==========================================\n";
    }

    void ShowUserAccounts()
    {

        const StUser& CurrentUser = Users[UserIndex];

        PrintTransactionHeader(" YOUR LINKED ACCOUNTS ");


        cout << " ACCOUNTS IS  [" << CurrentUser.CountAccounts << "] :" << endl;

        for (int i = 0; i < CurrentUser.CountAccounts; i++)
        {
            cout << "  -Account   : " << i + 1 << endl;
            cout << "  - Bank Name   : " << CurrentUser.AccountsList[i].BankName << endl;
            // cout << "  - Card Number : " << CurrentUser.AccountsList[i].CardNumber << endl;

            cout << "------------------------------------------\n";
        }

    }
     string maskPhone(string phone)
     {

         int visibleStart = 3;
         int visibleEnd = 2;
         string masked = "";

         masked += phone.substr(0, visibleStart);
         for (int i = visibleStart; i < (int)phone.length() - visibleEnd; i++)
             masked += "*";
         masked += phone.substr(phone.length() - visibleEnd);

         return masked;
     }

    void PrintSingleTransaction(StTransactions Transaction, int Number)
    {
        cout << "Transaction # " << Number << " #" << endl;
        cout << "  - BankNameForSender   : " << Transaction.BankNameForSender << endl;
        cout << "  - BankNameForReceiver : " << Transaction.BankNameForReceiver << endl;
        cout << "  - From   : " << Transaction.PhoneNumber_From << endl;
        cout << "  - To     : " << Transaction.PhoneNumber_To << endl;
        cout << "  - Amount : " << Transaction.Amount << " EGP" << endl;
        cout << "  - Date   : " << Transaction.Date << endl;
        cout << "------------------------------------------\n";
    }
    //  عرض جميع عمليات الإيداع التي تمت
    void CheckDeposits()
    {
        const StUser& CurrentUser = Users[UserIndex];
        PrintTransactionHeader("DEPOSITS HISTORY");

        // التحقق من وجود عمليات إيداع
        if (CurrentUser.DepositsCount == 0)
        {
            cout << "   No deposits found.\n";
        }
        else
        {
            for (int i = 0; i < CurrentUser.DepositsCount; i++)
            {

                PrintSingleTransaction(CurrentUser.Deposits[i], i + 1);
            }
        }
        cout << "==========================================\n";
    }

    //  عرض جميع عمليات السحب التي تمت
    void CheckWithdrawals()
    {
        const StUser& CurrentUser = Users[UserIndex];
        PrintTransactionHeader("WITHDRAWALS HISTORY");

        // التحقق من وجود عمليات سحب 
        if (CurrentUser.WithdrawalsCount == 0)
        {
            cout << "  No withdrawals found.\n";
        }

        else
        {
            for (int i = 0; i < CurrentUser.WithdrawalsCount; i++)
            {

                PrintSingleTransaction(CurrentUser.Withdrawals[i], i + 1);
            }
        }
        cout << "==========================================\n";
    }

    void CheckSentTransactions()
    {

        const StUser& CurrentUser = Users[UserIndex];
        PrintTransactionHeader("SENT TRANSACTIONS");

        if (CurrentUser.TransactionsCountSending == 0)       // Users[CurrentUserIndex].TransactionsCountFrom = currentUser.TransactionsCountFrom
        {
            cout << "   No sent transactions found.\n";
        }
        else
        {
            for (int i = 0; i < CurrentUser.TransactionsCountSending; i++)
                PrintSingleTransaction(CurrentUser.TransactionsSending[i], i + 1);
        }
        cout << "==========================================\n";
    }

    void CheckReceivedTransactions()
    {
        const StUser& CurrentUser = Users[UserIndex];

        PrintTransactionHeader("RECEIVED TRANSACTIONS");

        if (CurrentUser.TransactionsCountRecieving == 0)        //Users[CurrentUserIndex].TransactionsCountTo = currentUser.TransactionsCountTo
        {
            cout << "   No received transactions found.\n";
        }
        else
        {
            for (int i = 0; i < CurrentUser.TransactionsCountRecieving; i++)
                PrintSingleTransaction(CurrentUser.TransactionsRecieving[i], i + 1);
        }
        cout << "==========================================\n";
    }

    void CheckTransactions()
    {

        PrintTransactionHeader(" TRANSACTIONS ");

        ShowUserAccounts();

        CheckSentTransactions();

        CheckReceivedTransactions();

        CheckDeposits();

        CheckWithdrawals();

    }
}
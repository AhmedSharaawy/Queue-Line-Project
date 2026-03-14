#pragma once

#include <iostream>
#include "clsDate.h"
#include "queue"
#include "stack"

using namespace std;

class clsQueueLine
{
private:

    short _TotalTickets = 0;
    short _ServeTime = 0;
    string _Prefix = "";

    class clsTicket
    {
    private:

        short _Number = 0;
        string _Prefix;
        string _TicketTime;
        short _WaitingClients = 0;
        short _ServeTime = 0;
        short _ExpectedServeTime = 0;

    public:
        clsTicket(string Prefix, short Number, short WaitingClients, short ServeTime)
        {

            _Number = Number;
            _TicketTime = clsDate::GetSystemDateTimeString();
            _Prefix = Prefix;
            _WaitingClients = WaitingClients;
            _ServeTime = ServeTime;
        }

        string Prefix()
        {
            return _Prefix;

        }
        short Number()
        {
            return _Number;
        }

        string FullNumber()
        {
            return _Prefix + to_string(_Number);
        }

        string TicketTime()
        {
            return _TicketTime;
        }

        short WaitingClients()
        {
            return _WaitingClients;
        }

        short ExpectedServeTime()
        {
            return _ServeTime * _WaitingClients;
        }

        void Print()
        {
            cout << "\n\t\t\t  _______________________\n";
            cout << "\n\t\t\t\t    " << FullNumber();
            cout << "\n\n\t\t\t    " << _TicketTime;
            cout << "\n\t\t\t    Wating Clients = " << _WaitingClients;
            cout << "\n\t\t\t      Serve Time In";
            cout << "\n\t\t\t       " << ExpectedServeTime() << " Minutes.";
            cout << "\n\t\t\t  _______________________\n";


        }
    };

public:

    queue <clsTicket> QueueLine;

    clsQueueLine(string Prefix, short ServeTime)
    {
        _Prefix = Prefix;
        _TotalTickets = 0;
        _ServeTime = ServeTime;
    }

    void IssueTicket()
    {
        _TotalTickets++;
        clsTicket Ticket(_Prefix, _TotalTickets, WaitingClients(), _ServeTime);
        QueueLine.push(Ticket);
    }

    int WaitingClients()
    {
        return QueueLine.size();
    }

    bool ServeNextClient()
    {
        if (QueueLine.empty())
        {
            return false;
        }
        else
        {
            QueueLine.pop();
            return true;
        }
    }

    string WhoIsNext()
    {
        if (QueueLine.empty())
            return "No Clients Left.";
        else
            return QueueLine.front().FullNumber();
    }


    short ServedClients()
    {
        return _TotalTickets - WaitingClients();
    }

    void PrintInfo()
    {
        cout << "\n\t\t\t _________________________\n";
        cout << "\n\t\t\t\tQueue Info";
        cout << "\n\t\t\t _________________________\n";
        cout << "\n\t\t\t    Prefix          = " << _Prefix;
        cout << "\n\t\t\t    Total Tickets   = " << _TotalTickets;
        cout << "\n\t\t\t    Served Clients  = " << ServedClients();
        cout << "\n\t\t\t    Wating Clients  = " << WaitingClients(); ;
        cout << "\n\t\t\t _________________________\n";
        cout << "\n";
    }

    void PrintTicketsLineRTL()
    {
        queue <clsTicket> TempQueueLine = QueueLine;
        cout << "\t\t\tTickets : ";
        while (!TempQueueLine.empty())
        {
            cout << TempQueueLine.front().FullNumber() << "<--";
            TempQueueLine.pop();
        }
        cout << "\n\n";
    }

    void PrintTicketsLineLTR()
    {
        queue <clsTicket> TempQueueLine = QueueLine;
        cout << "\t\t\tTickets : ";
        for (int i = TempQueueLine.size() ; i >= 1 ; i-- )
        {
            cout << _Prefix << i << "-->";
            TempQueueLine.pop();
        }
        cout << "\n";
    }

    void PrintAllTickets()
    {
        cout << "\t\t\t================================\n";
        cout << "\t\t\t\tTickets :\n";
        cout << "\t\t\t================================\n";

        queue <clsTicket> TempQueueLine = QueueLine;

        while (!TempQueueLine.empty())
        {
            TempQueueLine.front().Print();
            TempQueueLine.pop();
        }
    }
};


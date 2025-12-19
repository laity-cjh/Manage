#include "teacher.h"

Teacher::Teacher()
{
}

Teacher::Teacher(int id, string name, string password)
{
    mTeacherId = id;
    mName = name;
    mPassword = password;
}

void Teacher::operateMenu()
{
    while (true)
    {
        teacherMenu();
        int select{};
        cin >> select;
        switch (select)
        {
        case 1:
            showAllOrder();
            break;
        case 2:
            vaildOrder();
            break;
        case 0:
            cout << "Welcome to next time!" << endl;
            system("read -p 'Press Enter to continue...' dummy");
            system("clear");
            return;
        default:
            cout << "Wrong input, please try again!" << endl;
            system("read -p 'Press Enter to continue...' dummy");
            system("clear");
            break;
        }
    }
}

void Teacher::showAllOrder()
{
    OrderFile orderFile;
    if (orderFile.mSize == 0)
        cout << "No order yet!" << endl;
    else
    {
        for_each(orderFile.mOrderDate.begin(), orderFile.mOrderDate.end(),
                 [&](pair<const int, map<string, string>> &order)
                 {
                     cout << "OrderDate:" << order.second["Date"]
                          << " Interval:" << (order.second["Interval"] == "1" ? "Morning" : "Afternoon")
                          << " RoomId:" << order.second["RoomId"]
                          << " StudentId:" << order.second["StudentId"]
                          << " StudentName:" << order.second["StudentName"]
                          << " Status:";
                     if (order.second["Status"] == "1")
                         cout << "Auditing" << endl;
                     else if (order.second["Status"] == "2")
                         cout << "Approved" << endl;
                     else if (order.second["Status"] == "-1")
                         cout << "Rejected" << endl;
                     else if (order.second["Status"] == "0")
                         cout << "Cancelled" << endl;
                 });
    }
    system("read -p 'Press Enter to continue...' dummy");
    system("clear");
}

void Teacher::vaildOrder()
{
    OrderFile orderFile;
    int flag{};
    int index{};
    vector<int> orderNums;
    if (orderFile.mSize == 0)
        cout << "No order yet!" << endl;
    else
    {
        for_each(orderFile.mOrderDate.begin(), orderFile.mOrderDate.end(),
                 [&](pair<const int, map<string, string>> &order)
                 {
                     if (order.second["Status"] == "1")
                     {
                         orderNums.push_back(order.first);
                         cout << ++index << ". OrderDate:" << order.second["Date"]
                              << " Interval:" << (order.second["Interval"] == "1" ? "Morning" : "Afternoon")
                              << " RoomId:" << order.second["RoomId"]
                              << " StudentId:" << order.second["StudentId"]
                              << " StudentName:" << order.second["StudentName"]
                              << " Status:" << "Auditing" << endl;
                         flag = 1;
                     }
                 });
        if (flag == 0)
            cout << "No order need to be audited!" << endl;
        else
        {
            while (true)
            {
                cout << "Please input the order number you want to audit, or input -1 to exit: ";
                int orderNum{};
                cin >> orderNum;
                if (orderNum == -1)
                    break;
                else if (orderNum > 0 && orderNum <= orderNums.size())
                {

                    cout << endl
                         << "1. Approve" << endl
                         << "2. Reject" << endl
                         << "Please input your choice: ";
                    int select{};
                    cin >> select;
                    if (select == 1 || select == 2)
                    {
                        orderFile.mOrderDate[orderNums[orderNum - 1]]["Status"] = (select == 1 ? "2" : "-1");
                        orderFile.updateOrder();
                        cout << "Audit successfully!" << endl;
                    }
                    else
                        cout << "Wrong input, please try again!" << endl;
                    break;
                }
                else
                    cout << "Wrong input, please try again!" << endl;
            }
        }
    }
    system("read -p 'Press Enter to continue...' dummy");
    system("clear");
}

void Teacher::teacherMenu()
{
    cout << "-----Welcome to login, " << mName << " teacher-----" << endl
         << "1. Show all order" << endl
         << "2. Approve order" << endl
         << "0. Exit" << endl
         << "-----------------------------------------------" << endl
         << "Please input your choice: ";
}
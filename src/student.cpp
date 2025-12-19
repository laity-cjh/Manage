#include "student.h"

Student::Student() {}

Student::Student(int id, string name, string password)
{
    mStudentId = id;
    mName = name;
    mPassword = password;

    ifstream ifs(COMPUTER_FILE, ios::in);
    if (!ifs.is_open())
    {
        cout << "Open computer file failed!" << endl;
        return;
    }
    ComputerRoom mComputerRoom;
    while (ifs >> mComputerRoom.mComputerRoomId >> mComputerRoom.mMaxCapacity)
        vComputerRoom.push_back(mComputerRoom);
    ifs.close();
}

void Student::operateMenu()
{
    while (true)
    {
        studentMenu();
        int choice = -1;
        cin >> choice;
        switch (choice)
        {
        case 1:
            applyOrder();
            break;
        case 2:
            showMyOrder();
            break;
        case 3:
            showAllOrder();
            break;
        case 4:
            cancelOrder();
            break;
        case 0:
            cout << "Welcome to next time!" << endl;
            system("read -p 'Press Enter to continue...' dummy");
            system("clear");
            return;
        default:
            cout << "Invalid input, please try again!" << endl;
            system("read -p 'Press Enter to continue...' dummy");
            system("clear");
            break;
        }
    }
}

void Student::applyOrder()
{
    int date{};
    int interval{};
    int roomId{};

    while (true)
    {
        cout << endl
             << "The opening time of the computer room is monday to friday!" << endl
             << "1. Monday" << endl
             << "2. Tuesday" << endl
             << "3. Wednesday" << endl
             << "4. Thursday" << endl
             << "5. Friday" << endl
             << "Please enter the time you want to apply for: ";
        cin >> date;
        if (date >= 1 && date <= 5)
            break;
        else
        {
            cout << "Invalid input, please try again!" << endl;
            system("read -p 'Press Enter to continue...' dummy");
        }
    }

    while (true)
    {
        cout << endl
             << "1.Morning" << endl
             << "2.Afternoon" << endl
             << "Please enter the interval you want to apply for: ";
        cin >> interval;
        if (interval == 1 || interval == 2)
            break;
        else
        {
            cout << "Invalid input, please try again!" << endl;
            system("read -p 'Press Enter to continue...' dummy");
        }
    }

    while (true)
    {
        cout << endl;
        for_each(vComputerRoom.begin(), vComputerRoom.end(), [](ComputerRoom &computerRoom)
                 { cout << "RoomId: " << computerRoom.mComputerRoomId
                        << " MaxCapacity: " << computerRoom.mMaxCapacity << endl; });
        cout << "Please enter the room number you want to apply for: ";
        cin >> roomId;
        if (roomId >= 1 && roomId <= 3)
            break;
        else
        {
            cout << "Invalid input, please try again!" << endl;
            system("read -p 'Press Enter to continue...' dummy");
        }
    }

    ofstream ofs(ORDER_FILE, ios::app);
    if (!ofs.is_open())
    {
        cout << "Open order file failed!" << endl;
        return;
    }
    ofs << "Date:" << date
        << " Interval:" << interval
        << " RoomId:" << roomId
        << " StudentId:" << mStudentId
        << " StudentName:" << mName
        << " Status:1" << endl;
    ofs.close();
    cout << "Order successfully applied! Auditing..." << endl;
    system("read -p 'Press Enter to continue...' dummy");
    system("clear");
}

void Student::showMyOrder()
{
    OrderFile orderfile;
    int flag = 0;
    if (orderfile.mOrderDate.empty())
        cout << "No order yet!" << endl;
    else
    {
        for_each(orderfile.mOrderDate.begin(), orderfile.mOrderDate.end(),
                 [&](pair<const int, map<string, string>> &order)
                 {
                     if (order.second["StudentId"] == to_string(mStudentId))
                     {
                         flag = 1;
                         cout << "Order date:" << order.second["Date"]
                              << " Interval:" << (order.second["Interval"] == "1" ? "Morning" : "Afternoon")
                              << " RoomId:" << order.second["RoomId"]
                              << " Status:";
                         if (order.second["Status"] == "1")
                             cout << "Auditing" << endl;
                         else if (order.second["Status"] == "2")
                             cout << "Approved" << endl;
                         else if (order.second["Status"] == "-1")
                             cout << "Rejected" << endl;
                         else if (order.second["Status"] == "0")
                             cout << "Cancelled" << endl;
                     }
                 });
        if (flag == 0)
            cout << "No order yet!" << endl;
    }
    system("read -p 'Press Enter to continue...' dummy");
    system("clear");
}

void Student::showAllOrder()
{
    OrderFile orderfile;
    if (orderfile.mOrderDate.empty())
        cout << "No order yet!" << endl;
    else
    {
        for_each(orderfile.mOrderDate.begin(), orderfile.mOrderDate.end(),
                 [](pair<const int, map<string, string>> &order)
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

void Student::cancelOrder()
{
    OrderFile orderfile;
    vector<int> vOrder;
    int index = 1;
    int flag = 0;
    if (orderfile.mOrderDate.empty())
        cout << "No order yet!" << endl;

    else
    {
        for (int i = 0; i < orderfile.mSize; ++i)
        {
            if (orderfile.mOrderDate[i]["StudentId"] == to_string(mStudentId) &&
                (orderfile.mOrderDate[i]["Status"] == "1" || orderfile.mOrderDate[i]["Status"] == "2"))
            {
                flag = 1;
                vOrder.push_back(i);
                cout << index++ << ". OrderDate:" << orderfile.mOrderDate[i]["Date"]
                     << " Interval:" << (orderfile.mOrderDate[i]["Interval"] == "1" ? "Morning" : "Afternoon")
                     << " RoomId:" << orderfile.mOrderDate[i]["RoomId"]
                     << " Status:";
                if (orderfile.mOrderDate[i]["Status"] == "1")
                    cout << "Auditing" << endl;
                else if (orderfile.mOrderDate[i]["Status"] == "2")
                    cout << "Approved" << endl;
            }
        }
        if (flag == 0)
            cout << "No order that can be cancelled!" << endl;
        else
        {
            while (true)
            {
                cout << "Please enter the order you want to cancel: ";
                int order;
                cin >> order;
                if (order >= 1 && order <= vOrder.size()) 
                {
                    orderfile.mOrderDate[vOrder[order - 1]]["Status"] = "0";
                    orderfile.updateOrder();
                    cout << "Cancel successfully!" << endl;
                    break;
                }
                else
                    cout << "Invalid input, please try again!" << endl; 
            }
        }
    }
    system("read -p 'Press Enter to continue...' dummy");
    system("clear");
}

void Student::studentMenu()
{
    cout << "-----Welcome to login, " << mName << " student-----" << endl
         << "1. Apply for a order" << endl
         << "2. Show my order" << endl
         << "3. Show all order" << endl
         << "4. Cancel order" << endl
         << "0. Exit" << endl
         << "----------------------------------------------" << endl
         << "Please enter your choice: ";
}

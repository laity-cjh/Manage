#include "orderFile.h"

OrderFile::OrderFile()
{
    ifstream ifs(ORDER_FILE, ios::in);
    if (!ifs.is_open())
    {
        cout << "Order file does not exist" << endl;
        return;
    }

        string temp{}, line{}, key{}, value{};
    while (getline(ifs, line))
    {
        map<string, string> mdate;
        stringstream sinLine(line);
        while (sinLine >> temp)
        {
            stringstream sinTemp(temp);
            getline(sinTemp, key, ':');
            getline(sinTemp, value, ':');
            mdate[key] = value;
        }
        mOrderDate[mSize++] = mdate;
    }
}

void OrderFile::updateOrder()
{
    if (mSize == 0)
        return;
    ofstream ofs(ORDER_FILE, ios::trunc);
    for (int i = 0; i < mSize; i++)
    {
        ofs << "Date:" << mOrderDate[i]["Date"]
            << " Interval:" << mOrderDate[i]["Interval"]
            << " RoomId:" << mOrderDate[i]["RoomId"]
            << " StudentId:" << mOrderDate[i]["StudentId"]
            << " StudentName:" << mOrderDate[i]["StudentName"]
            << " Status:" << mOrderDate[i]["Status"] << endl;
    }
    ofs.close();
}
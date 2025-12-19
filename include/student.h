#pragma once

#include <iostream>
using namespace std;
#include <string>
#include <vector>
#include <fstream>
#include <algorithm>
#include "identity.h"
#include "computerRoom.h"
#include "orderFile.h"

class Student : public Identity
{
public:
    Student();
    Student(int id, string name, string password);
    void operateMenu() override;
    void applyOrder();
    void showMyOrder();
    void showAllOrder();
    void cancelOrder();
    void studentMenu();

    int mStudentId{};
    vector<ComputerRoom> vComputerRoom;
};
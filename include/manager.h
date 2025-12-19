#pragma once

#include <iostream>
using namespace std;
#include <string>
#include <vector>
#include <algorithm>
#include "identity.h"
#include "student.h"
#include "teacher.h"
#include "computerRoom.h"

class Manager : public Identity
{
public:
    Manager(string name, string password);
    void operateMenu() override;
    void addPerson();
    void showPerson();
    void showComputer();
    void clearOrder();
    
    void managerMenu();
    void initVector();
    bool checkRepeat(int id, int type);
    void initComputer();

    vector<Student> vStudent;
    vector<Teacher> vTeacher;
    vector<ComputerRoom> vComputerRoom;
};
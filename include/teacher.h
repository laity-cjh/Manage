#pragma once

#include <iostream>
using namespace std;
#include <string>
#include <algorithm>
#include <vector>
#include "identity.h"
#include "orderFile.h"

class Teacher : public Identity
{
public:
    Teacher();
    Teacher(int id, string name, string password);
    void operateMenu() override;
    void showAllOrder();
    void vaildOrder();
    void teacherMenu();
    int mTeacherId;
};
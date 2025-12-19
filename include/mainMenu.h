#pragma once

#include <iostream>
using namespace std;
#include <string>
#include <fstream>
#include "globalFile.h"
#include "identity.h"
#include "student.h"
#include "teacher.h"
#include "manager.h"

class mainMenu
{
public:
    void doWork();
    void showMenu();
    void loginIn(string fileName, int type);
    bool studentVerify(ifstream & ifs, int type, int id, string name, string password, Identity* &person);
    bool teacherVerify(ifstream & ifs, int type, int id, string name, string password, Identity* &person);
    bool managerVerify(ifstream & ifs, int type, string name, string password, Identity* &person);
};
#pragma once
#include <iostream>
using namespace std;
#include "globalFile.h"
#include <fstream>

class Identity
{
public:
    virtual void operateMenu() = 0;

    string mName{};
    string mPassword{};
};
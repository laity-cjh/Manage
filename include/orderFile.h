#pragma once

#include <iostream>
using namespace std;
#include <map>
#include <fstream>
#include <string>
#include <sstream>
#include "globalFile.h"

class OrderFile
{
public:

    OrderFile();
    void updateOrder();

    map<int, map<string, string>> mOrderDate;
    int mSize{};
};

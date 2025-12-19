#include "manager.h"

Manager::Manager(string name, string password)
{
    mName = name;
    mPassword = password;
    initVector();
    initComputer();
}

void Manager::operateMenu()
{
    while (true)
    {
        managerMenu();
        int choice{};
        cin >> choice;
        switch (choice)
        {
        case 1:
            addPerson();
            break;
        case 2:
            showPerson();
            break;
        case 3:
            showComputer();
            break;
        case 4:
            clearOrder();
            break;
        case 0:
            cout << "Welcome to next time!" << endl;
            system("read -p 'Press Enter to continue...' dummy");
            system("clear");
            return;
        default:
            cout << "Invalid input, please try again." << endl;
            system("read -p 'Press Enter to continue...' dummy");
            system("clear");
            break;
        }
    }
}

void Manager::addPerson()
{
    int choice{};
    ofstream ofs;
    string tip;
    while (true)
    {
        cout << endl
             << "1. Student\t2. Teacher" << endl
             << "Please enter the person that you want to add of type: ";
        cin >> choice;
        if (choice == 1)
        {
            ofs.open(STUDENT_FILE, ios::app);
            if (!ofs.is_open())
            {
                cout << "The student file is not exist, please create it first." << endl;
                system("read -p 'Press Enter to continue...' dummy");
                system("clear");
                return;
            }
            tip = "Please enter the student id: ";
            break;
        }
        else if (choice == 2)
        {
            ofs.open(TEACHER_FILE, ios::app);
            if (!ofs.is_open())
            {
                cout << "The teacher file is not exist, please create it first." << endl;
                system("read -p 'Press Enter to continue...' dummy");
                system("clear");
                return;
            }
            tip = "Please enter the teacher id: ";
            break;
        }
        else
        {
            cout << "Invalid input, please try again." << endl;
            system("read -p 'Press Enter to continue...' dummy");
            system("clear");
        }
    }

    int id{};
    while (true)
    {
        cout << endl << tip;
        cin >> id;
        if (!checkRepeat(id, choice))
            break;
        else
        {
            cout << "The id has been used, please try again." << endl;
            system("read -p 'Press Enter to continue...' dummy");
        }
    }

    string name{};
    string password{};
    cout << "Please enter the name: " << endl;
    cin >> name;
    cout << "Please enter the password: " << endl;
    cin >> password;
    ofs << id << " " << name << " " << password << endl;
    ofs.close();
    initVector();
    cout << "Add successfully." << endl;
    system("read -p 'Press Enter to continue...' dummy");
    system("clear");
}

void Manager::showPerson()
{
    cout << "1. Student\t2. Teacher" << endl
         << "Please enter the person that you want to show: ";
    int choice{};
    cin >> choice;
    if (choice == 1)
        for_each(vStudent.begin(), vStudent.end(), [](Student &student)
                 { cout << "Student id: " << student.mStudentId << "\tname: " << student.mName << "\tpassword: " << student.mPassword << endl; });
    else if (choice == 2)
        for_each(vTeacher.begin(), vTeacher.end(), [](Teacher &teacher)
                 { cout << "Teacher id: " << teacher.mTeacherId << "\tname: " << teacher.mName << "\tpassword: " << teacher.mPassword << endl; });
    else
        cout << "Invalid input, please try again." << endl;
    system("read -p 'Press Enter to continue...' dummy");
    system("clear");
}

void Manager::showComputer()
{
    cout << "The information of the all computer room: " << endl;
    for_each(vComputerRoom.begin(), vComputerRoom.end(), [](ComputerRoom &computer)
             { cout << "Computer id: " << computer.mComputerRoomId << "\tmax capacity: " << computer.mMaxCapacity << endl; });
    system("read -p 'Press Enter to continue...' dummy");
    system("clear");
}

void Manager::clearOrder()
{
    ofstream ofs(ORDER_FILE, ios::trunc);
    ofs.close();
    cout << "Clear successfully." << endl;
    system("read -p 'Press Enter to continue...' dummy");
    system("clear");
}

void Manager::managerMenu()
{
    cout << "-----Welcome to login, " << mName << " manager-----" << endl
         << "1. Add new person." << endl
         << "2. Show all person." << endl
         << "3. Show all computer." << endl
         << "4. Clear all order." << endl
         << "0. Exit." << endl
         << "-----------------------------------------------" << endl
         << "Please enter your choice: ";
}

void Manager::initVector()
{
    ifstream ifs;
    ifs.open(STUDENT_FILE, ios::in);
    if (!ifs.is_open())
    {
        cout << "Open file failed." << endl;
        return;
    }
    vStudent.clear();
    Student mStudent;
    while (ifs >> mStudent.mStudentId >> mStudent.mName >> mStudent.mPassword)
        vStudent.push_back(mStudent);
    ifs.close();

    ifs.open(TEACHER_FILE, ios::in);
    if (!ifs.is_open())
    {
        cout << "Open file failed." << endl;
        return;
    }
    vTeacher.clear();
    Teacher mTeacher;
    while (ifs >> mTeacher.mTeacherId >> mTeacher.mName >> mTeacher.mPassword)
        vTeacher.push_back(mTeacher);
    ifs.close();
}

bool Manager::checkRepeat(int id, int type)
{
    if (type == 1)
    {
        for (auto &student : vStudent)
        {
            if (student.mStudentId == id)
            {
                return true;
            }
        }
    }
    else if (type == 2)
    {
        for (auto &teacher : vTeacher)
        {
            if (teacher.mTeacherId == id)
            {
                return true;
            }
        }
    }
    return false;
}

void Manager::initComputer()
{
    ifstream ifs;
    ifs.open(COMPUTER_FILE, ios::in);
    if (!ifs.is_open())
    {
        cout << "Open file failed." << endl;
        return;
    }
    vComputerRoom.clear();
    ComputerRoom mComputer;
    while (ifs >> mComputer.mComputerRoomId >> mComputer.mMaxCapacity)
        vComputerRoom.push_back(mComputer);
    ifs.close();
}
#include "mainMenu.h"

void mainMenu::doWork()
{
    while (true)
    {
        showMenu();
        int choice;
        cin >> choice;
        switch (choice)
        {
        case 1:
            // student
            loginIn(STUDENT_FILE, 1);
            break;
        case 2:
            // teacher
            loginIn(TEACHER_FILE, 2);
            break;
        case 3:
            // admin
            loginIn(MANAGER_FILE, 3);
            break;
        case 0:
            // exit
            cout << "Thank you for using our system, goodbye!" << endl;
            system("read -p 'Press Enter to continue...' dummy");
            exit(0);
            break;
        default:
            cout << "Invalid choice, please try again." << endl;
            system("read -p 'Press Enter to continue...' dummy");
            system("clear");
            break;
        }
    }
}

void mainMenu::showMenu()
{
    cout << "------Welcome to the computer room reservation system------" << endl
         << "Please choose your role:" << endl
         << "1. Student" << endl
         << "2. Teacher" << endl
         << "3. Manager" << endl
         << "0. Exit" << endl
         << "---------------------------------------------------------" << endl
         << "Please enter your choice: ";
}

void mainMenu::loginIn(string fileName, int type)
{
    Identity *person = nullptr;
    ifstream ifs(fileName, ios::in);
    if (!ifs.is_open())
    {
        cout << "File not found!" << endl;
        ifs.close();
        return;
    }

    int id{};
    string name{};
    string password{};

    if (type == 1)
    {
        cout << "Please enter your student ID: " << endl;
        cin >> id;
    }
    else if (type == 2)
    {
        cout << "Please enter your teacher ID: " << endl;
        cin >> id;
    }

    cout << "Please enter your name: " << endl;
    cin >> name;
    cout << "Please enter your password: " << endl;
    cin >> password;

    if (studentVerify(ifs, type, id, name, password, person) || teacherVerify(ifs, type, id, name, password, person) || managerVerify(ifs, type, name, password, person))
    {
        return;
    }

    cout << "Login failed!" << endl;

    system("read -p 'Press Enter to continue...' dummy");
    system("clear");
}

bool mainMenu::studentVerify(ifstream &ifs, int type, int id, string name, string password, Identity *&person)
{
    if (type == 1)
    {

        int fId{};
        string fName{};
        string fPassword{};
        while (ifs >> fId && ifs >> fName && ifs >> fPassword)
        {
            if (id == fId && name == fName && password == fPassword)
            {
                cout << "Login successful!" << endl;
                system("read -p 'Press Enter to continue...' dummy");
                system("clear");
                person = new Student(id, name, password);
                person->operateMenu();

                delete person;
                person = nullptr;
                ifs.close();
                return true;
            }
        }
    }
    return false;
}

bool mainMenu::teacherVerify(ifstream &ifs, int type, int id, string name, string password, Identity *&person)
{
    if (type == 2)
    {
        int fId{};
        string fName{};
        string fPassword{};
        while (ifs >> fId && ifs >> fName && ifs >> fPassword)
        {
            if (id == fId && name == fName && password == fPassword)
            {
                cout << "Login successful!" << endl;
                system("read -p 'Press Enter to continue...' dummy");
                system("clear");
                person = new Teacher(id, name, password);
                person->operateMenu();

                delete person;
                person = nullptr;
                ifs.close();
                return true;
            }
        }
    }
    return false;
}

bool mainMenu::managerVerify(ifstream &ifs, int type, string name, string password, Identity *&person)
{
    if (type == 3)
    {
        string fName{};
        string fPassword{};
        while (ifs >> fName && ifs >> fPassword)
        {
            if (name == fName && password == fPassword)
            {
                cout << "Login successful!" << endl;
                system("read -p 'Press Enter to continue...' dummy");
                system("clear");
                person = new Manager(name, password);
                person->operateMenu();

                delete person;
                person = nullptr;
                ifs.close();
                return true;
            }
        }
    }
    return false;
}
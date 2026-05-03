#include <iostream>
#include <fstream>
#include <string>
using namespace std;
struct read {
    string name, phone, mail, pass, location, taxid;
};
read account[1000000];//the array with new type to return system data
int userCount = 0;
int charityCount = 0;
ifstream file;
void loadData_User() // users data
{
    file.open("users.txt");
    while (getline(file, account[userCount].name, ',') && getline(file, account[userCount].phone, ',') && getline(file, account[userCount].mail, ',') && getline(file, account[userCount].pass, ',') && getline(file, account[userCount].location))
    {
        userCount++;
    }
    file.close();
}
void loadData_Charity() { // charities data
    file.open("charities.txt");
    while (getline(file, account[userCount + charityCount].name, ',') && getline(file, account[userCount + charityCount].phone, ',') && getline(file, account[userCount + charityCount].mail, ',') && getline(file, account[userCount + charityCount].pass, ',') && getline(file, account[userCount + charityCount].location, ',') && getline(file, account[userCount + charityCount].taxid))
    {
        charityCount++;
    }
    file.close();
}
string login(string email, string password)  //function login
{
    // in case of users
    for (int i = 0; i < userCount; i++) {
        if (account[i].mail == email && account[i].pass == password)
            return "user";
    }
    //in case of charities
    for (int i = userCount; i < userCount + charityCount; i++) {
        if (account[i].mail == email && account[i].pass == password)
            return "charity";
    }
    return "not found"; // in the case of failure of the previous cases
}
int main()
{

    loadData_User(); 
    loadData_Charity();
    string email, password;
    cout << "Enter Email: ";
    cin >> email;
    cout << "Enter Password: ";
    cin >> password;
    string role = login(email, password);
    if (role == "user") { // if the function return user
        cout << "Login successful!\n"; 
        cout << "Role: User\n";
    }
    else if (role == "charity") {  // if the function return charity
        cout << "Login successful!\n";
        cout << "Role: Charity\n";
    }
    else { //if the function return not found
        cout << "Email or password is not found\n";
    }
    return 0;
}

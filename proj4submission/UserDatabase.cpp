#include "UserDatabase.h"
#include "User.h"

#include "treemm.h"

#include <string>
#include <vector>

#include <iostream>
#include <fstream>
using namespace std;

UserDatabase::UserDatabase()
{
    
}

UserDatabase::~UserDatabase(){
    for (int i=0;i<userList.size();i++){
        delete userList.at(i);
    }
}

bool UserDatabase::load(const string& filename)
{
    ifstream infile(filename);
    if (!infile){
       // std::cerr<<"ERROR: FI!"<<endl;
        return false;
    }
    
    std::string s;
    std::string name;
    std::string email;
    
    int count=0;
    //User* temp;
    vector<std::string> IDs;
    while (getline(infile,s)){
        if (s.empty()) {
            //when we reach an empty line add the user using the data we just got
            User* temp=new User(name,email,IDs);
            userList.push_back(temp);
            emailMap.insert(email, temp);
            
            count=0;
            name="";
            email="";
            IDs.clear();
            continue;
        }
        //Based on which line we are on, save respective data
        switch (count){
            case 0:
                name=s;
              //  cout<<name<<endl;
                count++;
                break;
            case 1:
                email=s;
                //cout<<email<<endl;
                //check no email or no name?
                if (name.empty()||email.empty()) break;
                //
                count++;
                break;
            case 2:
                count++;
                break;
            default:
                count++;
                IDs.push_back(s);
                
        }
    }
            
    return true;  // Replace this line with correct code.
}

User* UserDatabase::get_user_from_email(const string& email) const
{
   // return nullptr;
    TreeMultimap<std::string,User*>::Iterator i=emailMap.find(email);
    if (!emailMap.find(email).is_valid()) return nullptr;
    return i.get_value();  // Replace this line with correct code.
    
}

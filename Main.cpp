#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <utility>
#include <cmath>
#include <map>
#include <set>
#include <queue>
#include <stack>
#include <numeric>
#include <fstream>
#include <sstream>
using namespace std;
typedef long long ll;
//Rachit11 (Codeforces)

struct Student {
    string name;
    int roll;
    string dept;
    float cgpa;
};

//vector for database
vector<Student> db;
const string DB_FILE = "db.txt";

//function to save data while closing file.
void save() {
    ofstream file(DB_FILE);
    if (!file)
    {
        return;
    }
    for (auto& s : db)
    {
        file << s.name << " " << s.roll << " " << s.dept << " " << s.cgpa << endl;
    }
    file.close();
    cout << "Data saved to db.txt and exited successfully.\n";
    return;
}


//function to load data while opening file.
void load() {
    ifstream file(DB_FILE);
    if (!file)
    {
        return;
    } 
    Student s;
    while (file>>s.name>>s.roll>>s.dept>>s.cgpa)
    {
        db.push_back(s);
    }
    file.close();
}


//functin to import data
void import_Data(){
    string filename;
    cout << "Enter CSV filename (Format: filename.csv): ";
    cin >> filename;
    
    ifstream file(filename);
    if (!file.is_open())
    {
        cout << "Error: Could not open file, Please Check " << filename << endl;
        return;
    }

    string line;
    int count = 0;

    while (getline(file, line))
    {
        stringstream ss(line);
        string segment;
        vector<string> seglist;
        
        while(getline(ss, segment, ','))
        {
            seglist.push_back(segment);
        }

        if(seglist.size() >= 4)
        {
            Student s;
            try
            {
                s.name = seglist[0];
                s.roll = stoi(seglist[1]);
                s.dept = seglist[2];
                s.cgpa = stof(seglist[3]);
                db.push_back(s);
                count++;
            }
            catch (...)
            {
                cout << "Skipping " << line << endl;
            }
        }
    }
    file.close();
    cout << "Successfully imported " << count << " records from CSV.\n";
}


//function to add student in database.
//currently the function is single string input, so possibility of improving in future as and when needed.
void AddStudent() {
    Student s;
    cout << "Enter First Name (No spaces): ";
    cin >> s.name;
    cout << "Enter Roll: ";
    cin >> s.roll;
    cout << "Enter Dept: ";
    cin >> s.dept;
    cout << "Enter CGPA: ";
    cin >> s.cgpa;
    db.push_back(s);
}


//modification function to change everything except roll number.
//works by first finding roll no and then changing data entries.
//if want to change roll no, currently only way is to delete entry and add a new one.
void modify(){
    int target;
    cout << "Enter Roll No to modify: ";
    cin >> target;
    
    bool found = false;
    for(auto& s:db)
    {
        if(s.roll==target)
        {
            cout << "Current Data: " << s.name << " - " << s.dept << " - " << s.cgpa << endl;
            cout << "Enter New First Name (No spaces): "; cin >> s.name;
            cout << "Enter New Dept: "; cin >> s.dept;
            cout << "Enter New CGPA: "; cin >> s.cgpa;
            found = true;
            cout << "Record updated successfully.\n";
            break;
        }
    }
    if(found==false)
    {
        cout << "Student with Roll " << target << " not found.\n";
    }
}

void deleteStudent(){
    int target;
    cout << "Enter Roll No to delete: ";
    cin >> target;

    //can we use lower bound here?
    for (auto it=db.begin();it!=db.end(); it++)
    {
        if (it->roll==target)
        {
            db.erase(it);
            cout << "Record deleted successfully.\n";
            return;
        }
    }
    cout << "Student with Roll " << target << " not found.\n";
}


//function to print students
void display(const vector<Student>& v) {
    cout << "\n Student List" << endl;
    if (v.empty())
    {
        cout << "No records found.\n";
        return;
    }
    for(const auto& s : v)
    {
        cout << "Roll: " << s.roll << " - Name: " << s.name << " - Dept: " << s.dept << " - CGPA: " << s.cgpa << endl;
    }
    cout << "END" << endl;
}


//helper functions to sort students based on roll no and cgpa
bool compareRoll(Student& a,Student& b)
{
    return (a.roll < b.roll);
}
bool compareCGPA(Student& a, Student& b)
{
    return (a.cgpa > b.cgpa); 
}

void sort_students(int type=1){
    int choose;
    cout << "Enter 1 to Sort by Roll Number" << endl;
    cout << "Enter 2 to Sort by CGPA" << endl;
    cin >> choose;
    if (choose==1)
    {
        sort(db.begin(), db.end(), compareRoll);
        cout << "Sorted by Roll Number" << endl;
    }else{
        sort(db.begin(), db.end(), compareCGPA);
        cout << "Sorted by CGPA (High to Low)" << endl;
    }
    display(db);
}


//searching students through the database.
void search(){
    int target;
    cout << "Enter Roll No to search: ";
    cin >> target;
    
    for(auto& s:db)
    {
        if(s.roll==target)
        {
            cout << endl;
            cout <<"Record Found:"<< endl;
            cout << "Name: " << s.name << " \nDept: " << s.dept << " \nCGPA: " << s.cgpa << endl;
            return;
        }
    }
    cout << "Student with Roll " << target << " not found" << endl;
}


//filtering
void filter() {
    string target;
    cout << "Enter Dept to filter: ";
    cin >> target;
    vector<Student> filtered;
    for(const auto& s : db)
    {
        if(s.dept == target)
        {
            filtered.push_back(s);
        }
    }
    display(filtered);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    load();
    
    int choice;
    while(true) {
        cout << "\n1. Add Student\n2. Show All\n3. Sort\n4. Filter Dept\n5. Search\n6. Import CSV\n7. Modify\n8. Delete\n. Exit\nChoice: ";
        cin >> choice;
        
        if(choice == 1) AddStudent();
        else if(choice ==2) display(db);
        else if(choice ==3) sort_students(1);
        else if(choice ==4) filter();
        else if(choice == 5) search();
        else if(choice == 6) import_Data();
        else if(choice ==7) modify();
        else if(choice == 8) deleteStudent();
        else {
            save();
            break;
        }
    }
    return 0;
}
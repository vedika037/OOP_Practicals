#include<iostream>
using namespace std;

class course{
protected:
    int course_id;
    string course_name;
    int course_fees;

public:
    course(int c_id, string c_name, int c_f){
        course_id = c_id;
        course_name = c_name;
        course_fees = c_f;
    }

    void display(){
        cout << "Course enrolled by students are: " << course_name << endl;
    }
};

class student : public course{
protected:
    int roll_no;
    string student_name;
    string course_enroll;

public:
    student(int r_no, string s_n, string c_e, int c_id, string c_name, int c_f)
        : course(c_id, c_name, c_f)   // pass values
    {
        roll_no = r_no;
        student_name = s_n;
        course_enroll = c_e;
    }

    void display(){
        cout << "Roll no: " << roll_no << endl;
        cout << "Student name: " << student_name << endl;
        cout << "Course enrolled: " << course_enroll << endl;
    }
};

int main(){
    student s(10, "Vedika", "C++", 101, "DSA", 5000);
    s.display();
}
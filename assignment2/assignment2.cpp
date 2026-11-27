#include <cstring>
#include <iostream>
using namespace std;

class Student {
private:
  int rollNo;
  char name[50];
  float marks;
  int *attendance; // dynamic member, to show deep copy

public:
  // 1. Default constructor
  Student() {
    rollNo = 0;
    strcpy(name, "Unknown");
    marks = 0.0;
    attendance = new int(0);
    cout << "Default constructor called" << endl;
  }

  // 2. Parameterized constructor
  Student(int r, const char *n, float m) {
    rollNo = r;
    strcpy(name, n);
    marks = m;
    attendance = new int(75);
    cout << "Parameterized constructor called" << endl;
  }

  // 3. Constructor with default arguments
  Student(int r, const char *n) {
    rollNo = r;
    strcpy(name, n);
    marks = 50.0;
    attendance = new int(60);
    cout << "Two-argument constructor called" << endl;
  }

  // 4. Copy constructor (deep copy)
  Student(const Student &s) {
    rollNo = s.rollNo;
    strcpy(name, s.name);
    marks = s.marks;
    attendance = new int(*s.attendance);
    cout << "Copy constructor called" << endl;
  }

  // Member functions
  void setAttendance(int a) { *attendance = a; }

  void display() const {
    cout << "Roll No    : " << rollNo << endl;
    cout << "Name       : " << name << endl;
    cout << "Marks      : " << marks << endl;
    cout << "Attendance : " << *attendance << "%" << endl;
  }

  bool isPass() const { return marks >= 40; }

  // Destructor
  ~Student() {
    delete attendance;
    cout << "Destructor called for " << name << endl;
  }
};

// Constructor with initializer list and default argument
class Rectangle {
private:
  float length, width;
  const int id; // const member must use initializer list

public:
  Rectangle(int i = 1, float l = 1.0, float w = 1.0)
      : id(i), length(l), width(w) {
    cout << "Rectangle constructor (initializer list) called, ID = " << id
         << endl;
  }

  float area() const { return length * width; }
  float perimeter() const { return 2 * (length + width); }

  void display() const {
    cout << "Rectangle " << id << " -> Length: " << length
         << ", Width: " << width << ", Area: " << area()
         << ", Perimeter: " << perimeter() << endl;
  }
};

int main() {
  cout << "===== Student Class =====" << endl;

  cout << "\n--- Default Constructor ---" << endl;
  Student s1;
  s1.display();

  cout << "\n--- Parameterized Constructor ---" << endl;
  Student s2(101, "Sukrut", 87.5);
  s2.display();
  cout << "Result: " << (s2.isPass() ? "Pass" : "Fail") << endl;

  cout << "\n--- Constructor with 2 arguments ---" << endl;
  Student s3(102, "Aarav");
  s3.display();

  cout << "\n--- Copy Constructor ---" << endl;
  Student s4(s2);
  s4.setAttendance(90); // changing copy does not affect original (deep copy)
  cout << "Copy (s4):" << endl;
  s4.display();
  cout << "Original (s2):" << endl;
  s2.display();

  cout << "\n===== Rectangle Class =====" << endl;
  Rectangle r1;              // all defaults
  Rectangle r2(2, 5.0);      // width defaults
  Rectangle r3(3, 5.0, 4.0); // all given
  r1.display();
  r2.display();
  r3.display();

  cout << "\n===== End of Program =====" << endl;
  return 0;
}
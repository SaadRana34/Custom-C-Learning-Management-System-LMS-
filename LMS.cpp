#include <iostream>
#include <string>

using namespace std;

// Forward declarations to handle circular dependencies
class Course;
class Student;
class Teacher;

// ==========================================
// 1. Enums and Helper Classes
// ==========================================
enum GradeEnum { A, B, C, D, F, UNGRADED };

class Grade {
private:
    float marks;
    GradeEnum letterGrade;
public:
    Grade() : marks(0.0), letterGrade(UNGRADED) {}
    void setMarks(float m) {
        marks = m;
        if (m >= 85) letterGrade = A;
        else if (m >= 75) letterGrade = B;
        else if (m >= 65) letterGrade = C;
        else if (m >= 50) letterGrade = D;
        else letterGrade = F;
    }
    float getMarks() const { return marks; }
    GradeEnum getLetterGrade() const { return letterGrade; }
};

// ==========================================
// 2. Base Person Class
// ==========================================
class Person {
protected:
    string name;
    int age;
    string address;
public:
    Person(string n = "", int a = 0, string add = "") : name(n), age(a), address(add) {}
    virtual ~Person() {} // Virtual destructor for safe polymorphic deletion
    
    string getName() const { return name; }
};

// ==========================================
// 3. Derived Classes: Student, Teacher, Admin
// ==========================================
class Student : public Person {
private:
    string roll_no;
    string department;
    Course** enrolled_courses; // Dynamic array of pointers
    int course_count;
    int course_capacity;

public:
    Student(string n = "", int a = 0, string add = "", string roll = "", string dept = "")
        : Person(n, a, add), roll_no(roll), department(dept), course_count(0), course_capacity(2) {
        enrolled_courses = new Course*[course_capacity];
    }

    ~Student() {
        delete[] enrolled_courses; // Free dynamic memory
    }

    string getRollNo() const { return roll_no; }

    // Overloading << operator to display student details
    friend ostream& operator<<(ostream& os, const Student& s) {
        os << "Student Name: " << s.name << " | Roll No: " << s.roll_no << " | Dept: " << s.department;
        return os;
    }

    void addCoursePointer(Course* c); // Defined later
    void removeCoursePointer(Course* c); // Defined later
};

class Teacher : public Person {
private:
    double salary;
    string department;
public:
    Teacher(string n = "", int a = 0, string add = "", double sal = 0.0, string dept = "")
        : Person(n, a, add), salary(sal), department(dept) {}
    
    // Display for teacher
    void displayTeacher() const {
        cout << "Teacher: " << name << " | Dept: " << department << endl;
    }
};

class Admin : public Person {
private:
    double salary;
public:
    Admin(string n = "", int a = 0, string add = "", double sal = 0.0)
        : Person(n, a, add), salary(sal) {}
};

// ==========================================
// 4. Course Class (Handles operator overloading)
// ==========================================
class Course {
private:
    string name;
    string code;
    Teacher* assigned_teacher;
    Student** enrolled_students; // Dynamic array
    int student_count;
    int student_capacity;

public:
    Course(string n = "", string c = "") 
        : name(n), code(c), assigned_teacher(nullptr), student_count(0), student_capacity(2) {
        enrolled_students = new Student*[student_capacity];
    }

    ~Course() {
        delete[] enrolled_students; // Free memory
    }

    string getName() const { return name; }

    void assignTeacher(Teacher* t) { assigned_teacher = t; }

    // Overloading + operator to enroll a student
    Course& operator+(Student* s) {
        // Resize logic if full
        if (student_count == student_capacity) {
            student_capacity *= 2;
            Student** temp = new Student*[student_capacity];
            for (int i = 0; i < student_count; i++) {
                temp[i] = enrolled_students[i];
            }
            delete[] enrolled_students;
            enrolled_students = temp;
        }
        enrolled_students[student_count++] = s;
        s->addCoursePointer(this); // Link student back to course
        cout << s->getName() << " successfully enrolled in " << this->name << ".\n";
        return *this;
    }

    // Overloading - operator to remove a student
    Course& operator-(Student* s) {
        int index = -1;
        for (int i = 0; i < student_count; i++) {
            if (enrolled_students[i] == s) {
                index = i;
                break;
            }
        }
        if (index != -1) {
            // Shift elements left
            for (int i = index; i < student_count - 1; i++) {
                enrolled_students[i] = enrolled_students[i + 1];
            }
            student_count--;
            s->removeCoursePointer(this); // Remove link from student
            cout << s->getName() << " successfully dropped from " << this->name << ".\n";
        } else {
            cout << "Student not found in course.\n";
        }
        return *this;
    }

    void displayEnrolledStudents() const {
        cout << "--- Students enrolled in " << name << " ---\n";
        for (int i = 0; i < student_count; i++) {
            cout << *(enrolled_students[i]) << endl; // Uses overloaded <<
        }
    }
};

// Definitions for Student methods that require Course to be fully defined first
void Student::addCoursePointer(Course* c) {
    if (course_count == course_capacity) {
        course_capacity *= 2;
        Course** temp = new Course*[course_capacity];
        for (int i = 0; i < course_count; i++) {
            temp[i] = enrolled_courses[i];
        }
        delete[] enrolled_courses;
        enrolled_courses = temp;
    }
    enrolled_courses[course_count++] = c;
}

void Student::removeCoursePointer(Course* c) {
    int index = -1;
    for (int i = 0; i < course_count; i++) {
        if (enrolled_courses[i] == c) {
            index = i;
            break;
        }
    }
    if (index != -1) {
        for (int i = index; i < course_count - 1; i++) {
            enrolled_courses[i] = enrolled_courses[i + 1];
        }
        course_count--;
    }
}

// ==========================================
// 5. Recursion (Compulsory Feature)
// ==========================================
// A recursive function to search for a student by Roll Number in a dynamic array
Student* searchStudentRecursively(Student** arr, int size, int index, string targetRoll) {
    // Base case: Reached end of array without finding
    if (index >= size) {
        return nullptr;
    }
    // Base case: Match found
    if (arr[index]->getRollNo() == targetRoll) {
        return arr[index];
    }
    // Recursive call: Check next index
    return searchStudentRecursively(arr, size, index + 1, targetRoll);
}

// ==========================================
// Main Function (Testing the Architecture)
// ==========================================
int main() {
    cout << "\n=== Custom C++ LMS Initialization ===\n\n";

    // 1. Dynamic memory allocation for Students
    int total_students = 3;
    Student** studentDatabase = new Student*[total_students];
    studentDatabase[0] = new Student("Ali", 20, "Hostel 1", "2022532", "Software Eng");
    studentDatabase[1] = new Student("Sara", 21, "Hostel 2", "2022111", "Computer Science");
    studentDatabase[2] = new Student("Ahmed", 19, "Day Scholar", "2022999", "Artificial Intelligence");

    // 2. Create a Teacher and a Course
    Teacher* t1 = new Teacher("Dr. Said Nabi", 45, "Faculty Block", 150000, "FCSE");
    Course oopCourse("Object Oriented Programming", "CS-112");
    oopCourse.assignTeacher(t1);

    // 3. Test Operator Overloading (+) for Enrollment
    cout << "[Testing Operator Overloading '+']\n";
    oopCourse = oopCourse + studentDatabase[0]; // Enrolls Ali
    oopCourse + studentDatabase[1];             // Enrolls Sara (chaining/direct usage)

    cout << "\n[Displaying Students using Overloaded '<<']\n";
    oopCourse.displayEnrolledStudents();

    // 4. Test Operator Overloading (-) for Dropping
    cout << "\n[Testing Operator Overloading '-']\n";
    oopCourse = oopCourse - studentDatabase[0]; // Drops Ali
    oopCourse.displayEnrolledStudents();

    // 5. Test Recursion (Searching)
    cout << "\n[Testing Recursive Search Algorithm]\n";
    string searchRoll = "2022111";
    Student* found = searchStudentRecursively(studentDatabase, total_students, 0, searchRoll);
    
    if (found != nullptr) {
        cout << "Recursion Search Found: " << *found << endl;
    } else {
        cout << "Student with Roll No " << searchRoll << " not found." << endl;
    }

    // 6. Cleanup Memory to avoid leaks
    for (int i = 0; i < total_students; i++) {
        delete studentDatabase[i];
    }
    delete[] studentDatabase;
    delete t1;

    cout << "\nMemory safely deallocated. Exiting.\n";
    return 0;
}

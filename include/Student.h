//////////////////////////////////////////////////////////////////////////////
// Praktikum Informatik 1 MMXXVI
//////////////////////////////////////////////////////////////////////////////

#ifndef STUDENT_H_
#define STUDENT_H_

#include <string>

class Student {
public:
  Student();
  Student(unsigned int studentId, std::string name, std::string birthday,
          std::string address);
  static Student createFromUserInput();

  unsigned int getStudentId() const;
  std::string getName() const;
  std::string getBirthday() const;
  std::string getAddress() const;
  void print() const;

private:
  unsigned int studentId;
  std::string name;
  std::string birthday;
  std::string address;
};

#endif

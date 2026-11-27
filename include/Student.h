//////////////////////////////////////////////////////////////////////////////
// Praktikum Informatik 1 MMXXVI
//////////////////////////////////////////////////////////////////////////////

#ifndef STUDENT_H_
#define STUDENT_H_

#include <ostream>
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
    void setStudentId(unsigned int id);
    void setName(std::string name);
    void setBirthday(std::string birthday);
    void setAddress(std::string address);

  void print() const;

  bool operator<(const Student& other) const {
    return this->studentId < other.studentId;
  }

  bool operator>(const Student& other) const {
    return this->studentId > other.studentId;
  }

  bool operator==(const Student& other) const {
    return this->studentId == other.studentId;
  }

private:
  unsigned int studentId;
  std::string name;
  std::string birthday;
  std::string address;
};

std::ostream& operator<<(std::ostream& os, const Student& obj);

#endif

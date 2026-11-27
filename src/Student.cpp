//////////////////////////////////////////////////////////////////////////////
// Praktikum Informatik 1 MMXXVI
//////////////////////////////////////////////////////////////////////////////

#include "Student.h"
#include <iostream>

/**
 * @brief Konstruktor, der ein neues Student-Objekt mit allen Werten erstellt
 *
 * @param studentId Matrikelnummer
 * @param name Name
 * @param birthday Geburtstag
 * @param address Adresse
 */
Student::Student(unsigned int studentId, std::string name, std::string birthday,
                 std::string address)
    : studentId(studentId), name(name), birthday(birthday), address(address) {}

/**
 * @brief Standardkonstruktor, der ein leeres Student-Objekt erstellt
 */
Student::Student() : studentId(0), name(""), birthday(""), address("") {}

/**
 * @brief Gibt die Matrikelnummer der Studierenden zurueck
 *
 * @return Matrikelnummer
 */
unsigned int Student::getStudentId() const { return studentId; }

/**
 * @brief Gibt den Namen der Studierenden zurueck
 *
 * @return Name
 */
std::string Student::getName() const { return name; }

/**
 * @brief Gibt den Geburtstag der Studierenden zurueck
 *
 * @return Geburtstag
 */
std::string Student::getBirthday() const { return birthday; }

/**
 * @brief Gibt die Adresse der Studierenden zurueck
 *
 * @return Adresse
 */
std::string Student::getAddress() const { return address; }

/**
 * @brief Sets the student id
 *
 * @param id Matrikelnummer of the student
 */
void Student::setStudentId(unsigned int id) {this->studentId = id;}

/**
 * @brief Sets the student's name
 *
 * @param name Student name
 */
void Student::setName(std::string name) {this->name = name;}

/**
 * @brief Sets the student's birthday
 *
 * @param birthday Birthday string
 */
void Student::setBirthday(std::string birthday) {this->birthday = birthday;}

/**
 * @brief Sets the student's address
 *
 * @param address Student's address
 */
void Student::setAddress(std::string address) {this->address = address;}

/**
 * @brief Creates a student based on data collected by the user
 *
 * @return Student
 */
Student Student::createFromUserInput() {
  unsigned int studentId = 0;
  std::string name = "";
  std::string birthday = "";
  std::string address = "";

  std::cout << "Bitte geben Sie die Daten der Studierenden ein.\nName: ";
  getline(std::cin,
          name); // ganze Zeile einlesen inklusive aller Leerzeichen

  std::cout << "Geburtsdatum: ";
  getline(std::cin, birthday);

  std::cout << "Adresse: ";
  getline(std::cin, address);

  std::cout << "Matrikelnummer: ";
  std::cin >> studentId;
  std::cin.ignore(10, '\n');

  return Student(studentId, name, birthday, address);
}

/**
 * @brief Gibt alle Daten der Studierenden in einer Zeile aus
 */
void Student::print() const {
  std::cout << name << ", MatNr. " << studentId << ", geb. am " << birthday
            << ", wohnhaft in " << address << std::endl;
}

std::ostream& operator<<(std::ostream& os, const Student& obj) {
    os << obj.getStudentId() << std::endl << obj.getName() << std::endl << obj.getBirthday() << std::endl << obj.getAddress() << std::endl;
    return os;
}
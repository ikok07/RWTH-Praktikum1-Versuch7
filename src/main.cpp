/**
 * @mainpage
 *
 * Praktikum Informatik 1 MMXXVI <BR>
 * Versuch 5: Dynamische Datenstrukturen
 *
 */

#include <iostream>
#include <string>

#include "Student.h"

int main() {
  std::vector<Student> studentList;
  Student student;

  char choice = ' ';
  std::cout << "Wollen Sie die Liste selbst fuellen? (j)/(n) ";
  std::cin >> choice;
  std::cin.ignore(10, '\n');

  if (choice != 'j') {
    student = Student(34567, "Harro Simoneit", "19.06.1971", "Am Markt 1");
    studentList.push_back(student);
    student = Student(74567, "Vera Schmitt", "23.07.1982", "Gartenstr. 23");
    studentList.push_back(student);
    student = Student(12345, "Siggi Baumeister", "23.04.1983", "Ahornstr.55");
    studentList.push_back(student);
    student = Student(64567, "Paula Peters", "9.01.1981", "Weidenweg 12");
    studentList.push_back(student);
    student =
        Student(23456, "Walter Rodenstock", "15.10.1963", "Wuellnerstr.9");
    studentList.push_back(student);
  }

  do {
    std::cout << "\nMenue:" << std::endl
              << "-----------------------------" << std::endl
              << "(1): Datenelement vorne hinzufügen" << std::endl
              << "(2): Datenelement hinten hinzufuegen" << std::endl
              << "(3): Datenelement vorne entfernen" << std::endl
              << "(4): Datenelement löschen" << std::endl
              << "(5): Datenbank ausgeben" << std::endl
              << "(6): Datenbank in umgekehrter Reihenfolge ausgeben"
              << std::endl
              << "(0): Beenden" << std::endl;
    std::cin >> choice;
    std::cin.ignore(10, '\n');

    switch (choice) {
      // Datenelement vorne hinzufuegen
    case '1': {
      Student student = Student::createFromUserInput();
      studentList.insert(studentList.begin(), student);
      break;
    }
    // Datenelement hinten hinzufuegen
    case '2': {
      Student student = Student::createFromUserInput();
      studentList.push_back(student);
    } break;

    // Datenelement vorne entfernen
    case '3': {
      if (!studentList.empty()) {
        student = studentList.at(0);
        std::cout << "Folgender Eintrag wurde geloescht:" << std::endl;
        student.print();
        studentList.erase(studentList.begin());
      } else {
        std::cout << "Die Liste ist leer!\n";
      }
    } break;
    // Datenelement löschen
    case '4': {
      if (studentList.empty()) {
        std::cout << "Die Liste ist leer!\n";
        break;
      }

      std::string input;
      unsigned int studentId;
      std::cout << "Bitte, geben sie die Matrikelnummer des Studierenden:"
                << std::endl;
      std::cin >> studentId;
      std::cin.ignore(10, '\n');

      auto cursor = studentList.begin();

      bool recordFound = false;
      while (cursor != studentList.end()) {
        if (cursor->getStudentId() == studentId) {
          std::cout << "Folgender Eintrag wurde geloescht:" << std::endl;
          cursor->print();
          studentList.erase(cursor);
          recordFound = true;
          break;
        }
        ++cursor;
      }

      if (!recordFound) {
        std::cout << "Keinen Student mit dieser Matrikelnummer gefunden!"
                  << std::endl;
      }
      break;
    }
    // Datenbank vorwaerts ausgeben
    case '5':
      if (!studentList.empty()) {
        std::cout << "Inhalt der Liste in fortlaufender Reihenfolge:"
                  << std::endl;
        std::for_each(studentList.begin(), studentList.end(), [](Student& student) {
          student.print();
        });
      } else {
        std::cout << "Die Liste ist leer!\n\n";
      }
      break;

    case '6':
      if (!studentList.empty()) {
        std::cout << "Inhalt der Liste in umgekehrter Reihenfolge:"
                  << std::endl;
        std::for_each(studentList.rbegin(), studentList.rend(), [](Student& student) {
          student.print();
        });
      } else {
        std::cout << "Die Liste ist leer!\n\n";
      }
      break;
    case '0':
      std::cout << "Das Programm wird nun beendet";
      break;

    default:
      std::cout << "Falsche Eingabe, bitte nochmal";
      break;
    }
  } while (choice != '0');

  return 0;
}

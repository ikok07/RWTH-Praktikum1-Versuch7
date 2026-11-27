/**
 * @mainpage
 *
 * Praktikum Informatik 1 MMXXVI <BR>
 * Versuch 5: Dynamische Datenstrukturen
 *
 */

#include <fstream>
#include <iostream>
#include <set>
#include <string>

#include "Student.h"

typedef std::vector<Student> StudentList;

/**
 * @brief Opens a file with the specified open flags
 *
 * @param message Message to display before requiring user input
 * @param flags File open flags
 * @return File stream
 */
static std::fstream openFile(const std::string& message, const std::ios_base::openmode flags = std::ios::in) {
  std::fstream file;

  do {
    std::string inputFile;
    std::cout << message << std::endl;
    std::getline(std::cin, inputFile);

    file = std::fstream(inputFile, flags);
    if (!file) {
      std::cout << "Die Datei konnte nicht gefunden werden!" << std::endl;
    }
  } while (!file);

  return file;
}

/**
 * @brief Prints the list in the desired order
 *
 * @param studentList Students list
 * @param reversed Whether it should print the list in reverse order
 */
static void printList(const StudentList& studentList, bool reversed = false) {
  if (!studentList.empty()) {
    auto print = [](const Student& student) {
      student.print();
    };

    std::cout << "Inhalt der Liste in fortlaufender Reihenfolge:"
              << std::endl;
    if (reversed) {
      std::for_each(studentList.rbegin(), studentList.rend(), print);
    } else {
      std::for_each(studentList.begin(), studentList.end(), print);
    }
  } else {
    std::cout << "Die Liste ist leer!\n\n";
  }
}

int main() {
  std::vector<Student> studentList;
  Student student;

  // char choice = ' ';
  // std::cout << "Wollen Sie die Liste selbst fuellen? (j)/(n) ";
  // std::cin >> choice;
  // std::cin.ignore(10, '\n');
  //
  // if (choice != 'j') {
  //   student = Student(34567, "Harro Simoneit", "19.06.1971", "Am Markt 1");
  //   studentList.push_back(student);
  //   student = Student(74567, "Vera Schmitt", "23.07.1982", "Gartenstr. 23");
  //   studentList.push_back(student);
  //   student = Student(12345, "Siggi Baumeister", "23.04.1983", "Ahornstr.55");
  //   studentList.push_back(student);
  //   student = Student(64567, "Paula Peters", "9.01.1981", "Weidenweg 12");
  //   studentList.push_back(student);
  //   student =
  //       Student(23456, "Walter Rodenstock", "15.10.1963", "Wuellnerstr.9");
  //   studentList.push_back(student);
  // }

  char choice;
  do {
    std::cout << "\nMenue:" << std::endl
              << "-----------------------------" << std::endl
              << "(1): Datenelement vorne hinzufügen" << std::endl
              << "(2): Datenelement hinten hinzufuegen" << std::endl
              << "(3): Datenelement vorne entfernen" << std::endl
              << "(4): Datenelement löschen" << std::endl
              << "(5): Datenbank ausgeben" << std::endl
              << "(6): Datenbank in umgekehrter Reihenfolge ausgeben" << std::endl
              << "(7): Daten aus einer Datei einlesen" << std::endl
              << "(8): Daten in eine Datei sichern" << std::endl
              << "(9): Datenbank nach Matrikelnummer sortieren" << std::endl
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

      auto found = std::find_if(studentList.begin(), studentList.end(), [studentId](const Student& student) {
        return student.getStudentId() == studentId;
      });

      if (found != studentList.end()) {
        std::cout << "Folgender Eintrag wurde geloescht:" << std::endl;
        found->print();
        studentList.erase(found);
      } else {
        std::cout << "Keinen Student mit dieser Matrikelnummer gefunden!"
                  << std::endl;
      }

      break;
    }
    // Datenbank vorwaerts ausgeben
    case '5':
      printList(studentList);
      break;

    case '6':
      printList(studentList, true);
      break;
    case '7': {
      std::fstream file = openFile("Bitte geben Sie den vollständigen Pfad zur Datei an, von der die Liste gefüllt werden soll.");

      // Temporary vector before modifying the main studentList
      std::vector<Student> temp;

      bool invalidFile = false;

      // Used when the eof is not reached but an empty line is read
      bool endOfContent = false;

      int studentsCount = 0;
      while (!file.eof() && !invalidFile && !endOfContent) {
          Student newStudent;
          for (int i = 0; i < 4; i++) {
            // Read all fields of student

            if (file.eof()) {
              // The file had an incomplete student
              invalidFile = true;
            }

            std::string input;
            getline(file, input);
            if (input.empty()) {
              if (i == 0) {
                // A trailing new line
                endOfContent = true;
                break;
              }
              std::cout << "Die Datei ist falsch formatiert!" << std::endl;
              invalidFile = true;
              break;
            }

            if (i == 0) {
              // Matrikelnummer
              int numberInput = std::atol(input.c_str());
              if (numberInput == 0) {
                std::cout << "Die Matrikelnummer (" << input << ") ist falsch!" << std::endl;
                invalidFile = true;
                break;
              }
              newStudent.setStudentId(numberInput);
            } else if (i == 1) {
              // Name
              newStudent.setName(input);
            } else if (i == 2) {
              newStudent.setBirthday(input);
            } else {
              newStudent.setAddress(input);
            }
          }

          if (!invalidFile && !endOfContent) {
            temp.push_back(newStudent);
            studentsCount++;
          }
        }

        file.close();

        do {
          std::cout << "Sollen die Daten zu den bereits verfügbaren Rekorden hinzugefügt werden (gefiltert nach Matrikelnummer) oder sollen sie diese ersetzen? (h/e)" << std::endl;
          std::cin >> choice;
          std::cin.ignore(10, '\n');
        } while (choice != 'h' && choice != 'e');

        if (choice == 'e') {
          // Clear previous records and move the new ones to the main vector
          studentList = std::move(temp);
        } else {
          std::set<Student> unique_students(std::make_move_iterator(temp.begin()), std::make_move_iterator(temp.end()));
          unique_students.insert(std::make_move_iterator(studentList.begin()), std::make_move_iterator(studentList.end()));
          studentList.clear();
          studentList.insert(studentList.end(), std::make_move_iterator(unique_students.begin()), std::make_move_iterator(unique_students.end()));
        }

        std::cout << studentsCount << " Rekorden wurden hinzugefügt" << std::endl;
        break;
      }
    case '8': {
      std::fstream file = openFile("Bitte geben Sie den vollständigen Pfad zur Datei an, wo die Daten gesichert werden sollen.", std::ios::out);

      for (auto& it : studentList) {
          file << it;
      }

      file.close();
      std::cout << studentList.size() << " Rekorden wurden in die gewählte Datei gespeichert." << std::endl;
      break;
    }
      case '9': {
        std::sort(studentList.begin(), studentList.end(), [](const Student& a, const Student& b) {
          return a.getStudentId() < b.getStudentId();
        });
        std::cout << "Datenbank wurde sortiert!" << std::endl;
        printList(studentList);
      }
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

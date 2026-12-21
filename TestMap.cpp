#include "Book.h"
#include "Employee.h"
#include "Map.h"
#include <iostream>

typedef unsigned int ID;
typedef Map<ID, Employee> Database;
typedef Map<std::string, Book> Library;

using namespace std;

void addEmployees(Database& database);
void modifyEmployees(Database& database);
void testEmployeeEdgeCases(Database& database);
void testLibraryDatabase();

int main() {
    Database database;
    addEmployees(database);

    Database newDatabase = database;
    newDatabase.add(830505432, Employee("Ewa Nowak", "charwoman", 43));
    modifyEmployees(newDatabase);

    cout << "Original database:" << endl << database << endl;
    cout << "Modified database:" << endl << newDatabase << endl;

    database = newDatabase;

    cout << "Database after the assignment:" << endl << database << endl;

    testEmployeeEdgeCases(database);
    testLibraryDatabase();

    return 0;
}

void addEmployees(Database& database) {
    database.add(761028073, Employee("Jan Kowalski", "salesman", 28));
    database.add(510212881, Employee("Adam Nowak", "storekeeper", 54));
    database.add(730505129, Employee("Anna Zaradna", "secretary", 32));
}

void modifyEmployees(Database& database) {
    Employee* employeePtr;

    employeePtr = database.find(510212881);
    if (employeePtr != nullptr) {
        employeePtr->position = "salesman";
    }

    employeePtr = database.find(761028073);
    if (employeePtr != nullptr) {
        employeePtr->age = 29;
    }
}

void testEmployeeEdgeCases(Database& database) {
    cout << "--- Employee Database Edge Cases ---" << endl;

    bool inserted = database.add(761028073, Employee("Duplicate Person", "manager", 40));
    cout << "Adding duplicate key 761028073 result: " << boolalpha << inserted << endl;

    ID missingId = 999999999;
    Employee* missingPtr = database.find(missingId);
    if (missingPtr == nullptr) {
        cout << "Employee with ID " << missingId << " not found (nullptr returned safely)." << endl;
    }
    cout << endl;
}

void testLibraryDatabase() {
    cout << "--- Library Database Test ---" << endl;

    Library library;
    library.add("The Witcher: The Last Wish", Book("Andrzej Sapkowski", "Fantasy", 288, BookStatus::OnBookshelf));
    library.add("Dune", Book("Frank Herbert", "Sci-Fi", 412, BookStatus::OnBookshelf));
    library.add("Clean Code", Book("Robert C. Martin", "Programming", 464, BookStatus::Borrowed));

    bool duplicateAdded = library.add("Dune", Book("Other Author", "Drama", 100, BookStatus::Borrowed));
    cout << "Adding duplicate book 'Dune' result: " << boolalpha << duplicateAdded << endl;

    Book* dunePtr = library.find("Dune");
    if (dunePtr != nullptr) {
        dunePtr->status = BookStatus::Borrowed;
    }

    Book* unknownBook = library.find("Non-Existent Title");
    if (unknownBook == nullptr) {
        cout << "Book 'Non-Existent Title' not found in the library." << endl;
    }

    cout << "\nCurrent library state:" << endl << library << endl;
}

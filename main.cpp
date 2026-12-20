
#include <iostream>
#include <limits>
#include "ui.h"
using namespace std;

// Module function declarations
int runModule1();
int runModule2();
int runModule3();
int runModule4();
int runModule5();
void runModule6();
void runModule7();
void runModule8();

int main() {

    int choice = -1;

    do {

        cout << "\n";
        cout << UI::BOLD << "  CAMPUSCONNECT\n\n" << UI::RESET;

        cout << UI::CYAN << "  [1] " << UI::RESET
             << "Student & Resource Directory\n";

        cout << UI::CYAN << "  [2] " << UI::RESET
             << "Login & Fast Access System\n";

        cout << UI::CYAN << "  [3] " << UI::RESET
             << "Department & Course Hierarchy\n";

        cout << UI::CYAN << "  [4] " << UI::RESET
             << "Library Book Recommendation\n";

        cout << UI::CYAN << "  [5] " << UI::RESET
             << "Notice Board Priority System\n";

        cout << UI::CYAN << "  [6] " << UI::RESET
             << "Campus Navigation\n";

        cout << UI::CYAN << "  [7] " << UI::RESET
             << "Senior-Junior Mentorship Network\n";

        cout << UI::CYAN << "  [8] " << UI::RESET
             << "Smart Lost & Found System\n";

        cout << UI::RED << "  [0] " << UI::RESET
             << "Exit CampusConnect\n";

        UI::line();

        cout << "\nEnter your choice: ";

        if (!(cin >> choice)) {

            cin.clear();

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            UI::error("Please enter a valid number.");

            UI::pause();

            continue;
        }

        switch (choice) {

            case 1:
                runModule1();
                break;

            case 2:
                runModule2();
                break;

            case 3:
                runModule3();
                break;

            case 4:
                runModule4();
                break;

            case 5:
                runModule5();
                break;

            case 6:
                runModule6();
                break;

            case 7:
                runModule7();
                break;

            case 8:
                runModule8();
                break;

            case 0:
                cout << "\n";
                UI::success("Thank you for using CampusConnect!");
                cout << "Goodbye!\n";
                break;

            default:
                UI::error("Invalid choice. Please select an available option.");
                UI::pause();
        }

    } while (choice != 0);

    return 0;
}

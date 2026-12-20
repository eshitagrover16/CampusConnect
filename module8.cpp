
#include <iostream>
#include <string>
#include <queue>
using namespace std;

struct Item {
    int id;
    string name, location, status;
    Item* next;
};

Item* head = NULL;

queue<int> claimQueue;

int nextID = 101;


// Add a new item
void addItem(string status) {
    Item* newItem = new Item;

    newItem->id = nextID++;

    cout << "Enter item name: ";
    cin.ignore();
    getline(cin, newItem->name);

    cout << "Enter location: ";
    getline(cin, newItem->location);

    newItem->status = status;
    newItem->next = NULL;

    if (head == NULL)
        head = newItem;
    else {
        Item* temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newItem;
    }

    cout << "\nItem added successfully!";
    cout << "\nYour Item ID is: " << newItem->id << endl;
}


// Display all items
void displayItems() {
    if (head == NULL) {
        cout << "\nNo items available!\n";
        return;
    }

    Item* temp = head;

    cout << "\n===== LOST & FOUND ITEMS =====\n";

    while (temp != NULL) {
        cout << "\nID: " << temp->id;
        cout << "\nName: " << temp->name;
        cout << "\nLocation: " << temp->location;
        cout << "\nStatus: " << temp->status << endl;

        temp = temp->next;
    }
}


// Search item by ID
void searchItem() {
    int id;

    cout << "Enter Item ID: ";
    cin >> id;

    Item* temp = head;

    while (temp != NULL) {
        if (temp->id == id) {
            cout << "\nItem Found!";
            cout << "\nName: " << temp->name;
            cout << "\nLocation: " << temp->location;
            cout << "\nStatus: " << temp->status << endl;
            return;
        }

        temp = temp->next;
    }

    cout << "\nItem not found!\n";
}


// Submit claim request
void claimItem() {
    int id;

    cout << "Enter Item ID to claim: ";
    cin >> id;

    Item* temp = head;

    while (temp != NULL) {
        if (temp->id == id && temp->status == "Found") {
            claimQueue.push(id);
            cout << "\nClaim request added to queue!\n";
            return;
        }

        temp = temp->next;
    }

    cout << "\nItem not found or unavailable!\n";
}


// Process claim request
void processClaim() {
    if (claimQueue.empty()) {
        cout << "\nNo pending requests!\n";
        return;
    }

    int id = claimQueue.front();
    claimQueue.pop();

    Item* temp = head;

    while (temp != NULL) {
        if (temp->id == id && temp->status == "Found") {
            temp->status = "Claimed";
            cout << "\nClaim approved for Item ID: " << id << endl;
            return;
        }

        temp = temp->next;
    }

    cout << "\nItem is no longer available!\n";
}


// Sort items alphabetically by name
void sortItems() {
    if (head == NULL) {
        cout << "\nNo items available!\n";
        return;
    }

    for (Item* i = head; i != NULL; i = i->next) {
        for (Item* j = i->next; j != NULL; j = j->next) {
            if (i->name > j->name) {
                swap(i->id, j->id);
                swap(i->name, j->name);
                swap(i->location, j->location);
                swap(i->status, j->status);
            }
        }
    }

    cout << "\nItems sorted alphabetically!\n";
    displayItems();
}


// Module 8
void runModule8() {
    int choice;

    do {
        cout << "\n================================\n";
        cout << "   SMART LOST & FOUND SYSTEM\n";
        cout << "================================\n";

        cout << "1. Report Lost Item\n";
        cout << "2. Report Found Item\n";
        cout << "3. Display All Items\n";
        cout << "4. Search Item by ID\n";
        cout << "5. Submit Claim Request\n";
        cout << "6. Process Claim Request\n";
        cout << "7. Sort Items by Name\n";
        cout << "0. Back to Main Menu\n";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addItem("Lost"); break;
            case 2: addItem("Found"); break;
            case 3: displayItems(); break;
            case 4: searchItem(); break;
            case 5: claimItem(); break;
            case 6: processClaim(); break;
            case 7: sortItems(); break;
            case 0: cout << "Returning to Main Menu...\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}

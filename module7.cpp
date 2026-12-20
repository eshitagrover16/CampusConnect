
#include <iostream>
#include <queue>
#include <string>
using namespace std;

const int mentorN = 7;

string mentorStudents[mentorN] = {
    "Aarav", "Eshita", "Rahul", "Priya",
    "Karan", "Ananya", "Rohan"
};

int mentorGraph[mentorN][mentorN] = {};
int mentorParent[mentorN] = {-1, -1, -1, -1, -1, -1, -1};

struct MentorRequest {
    int junior, senior;
};

queue<MentorRequest> mentorRequests;

struct MentorHistory {
    string details;
    MentorHistory* next;
};

MentorHistory* mentorHead = NULL;
MentorHistory* mentorTail = NULL;


// Display students
void mentorDisplayStudents() {
    cout << "\n===== STUDENT LIST =====\n";
    for (int i = 0; i < mentorN; i++)
        cout << i << ". " << mentorStudents[i] << endl;
}


// Add history using Linked List
void addMentorHistory(string msg) {
    MentorHistory* node = new MentorHistory{msg, NULL};

    if (mentorHead == NULL)
        mentorHead = mentorTail = node;
    else {
        mentorTail->next = node;
        mentorTail = node;
    }
}


// Add mentorship
void addMentorship(int senior, int junior) {
    if (senior < 0 || senior >= mentorN ||
        junior < 0 || junior >= mentorN || senior == junior) {
        cout << "Invalid selection!\n";
        return;
    }

    if (mentorParent[junior] != -1) {
        cout << "Junior already has a mentor!\n";
        return;
    }

    int temp = senior;

    while (temp != -1) {
        if (temp == junior) {
            cout << "Cycle not allowed!\n";
            return;
        }
        temp = mentorParent[temp];
    }

    mentorGraph[senior][junior] = 1;
    mentorGraph[junior][senior] = 1;
    mentorParent[junior] = senior;

    cout << "\n" << mentorStudents[senior]
         << " is mentoring " << mentorStudents[junior] << endl;

    addMentorHistory(mentorStudents[senior] +
                     " is mentoring " + mentorStudents[junior]);
}


// Send request using Queue
void sendMentorRequest() {
    int junior, senior;

    mentorDisplayStudents();

    cout << "\nEnter junior number: ";
    cin >> junior;
    cout << "Enter mentor number: ";
    cin >> senior;

    if (junior < 0 || junior >= mentorN ||
        senior < 0 || senior >= mentorN || junior == senior) {
        cout << "Invalid selection!\n";
        return;
    }

    mentorRequests.push({junior, senior});
    cout << "Request added successfully!\n";
}


// Process request
void processMentorRequest() {
    if (mentorRequests.empty()) {
        cout << "No pending requests!\n";
        return;
    }

    MentorRequest r = mentorRequests.front();
    mentorRequests.pop();

    cout << "\nJunior: " << mentorStudents[r.junior];
    cout << "\nMentor: " << mentorStudents[r.senior];

    int ch;
    cout << "\n1. Accept\n2. Reject\nChoice: ";
    cin >> ch;

    if (ch == 1)
        addMentorship(r.senior, r.junior);
    else if (ch == 2) {
        cout << "Request rejected!\n";
        addMentorHistory("Request rejected: " +
                         mentorStudents[r.junior]);
    }
    else {
        cout << "Invalid choice! Request returned to queue.\n";
        mentorRequests.push(r);
    }
}


// Display mentorship tree using Recursion
void displayMentorTree(int node, int level) {
    for (int i = 0; i < level; i++)
        cout << "   ";

    cout << "|-- " << mentorStudents[node] << endl;

    for (int i = 0; i < mentorN; i++)
        if (mentorParent[i] == node)
            displayMentorTree(i, level + 1);
}


// Show hierarchy
void showMentorshipTree() {
    cout << "\n===== MENTORSHIP HIERARCHY =====\n";

    for (int i = 0; i < mentorN; i++)
        if (mentorParent[i] == -1)
            displayMentorTree(i, 0);
}


// Find connection using BFS
void findConnection() {
    int start, dest;

    mentorDisplayStudents();

    cout << "\nEnter starting student: ";
    cin >> start;
    cout << "Enter destination student: ";
    cin >> dest;

    if (start < 0 || start >= mentorN ||
        dest < 0 || dest >= mentorN) {
        cout << "Invalid selection!\n";
        return;
    }

    bool visited[mentorN] = {};
    int parent[mentorN];

    for (int i = 0; i < mentorN; i++)
        parent[i] = -1;

    queue<int> q;
    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v = 0; v < mentorN; v++) {
            if (mentorGraph[u][v] && !visited[v]) {
                visited[v] = true;
                parent[v] = u;
                q.push(v);
            }
        }
    }

    if (!visited[dest]) {
        cout << "No connection found!\n";
        return;
    }

    int path[mentorN], count = 0;

    for (int v = dest; v != -1; v = parent[v])
        path[count++] = v;

    cout << "\nConnection: ";

    for (int i = count - 1; i >= 0; i--) {
        cout << mentorStudents[path[i]];
        if (i > 0) cout << " -> ";
    }

    cout << endl;
}


// Display history
void showMentorHistory() {
    if (mentorHead == NULL) {
        cout << "No history available!\n";
        return;
    }

    MentorHistory* temp = mentorHead;

    cout << "\n===== MENTORSHIP HISTORY =====\n";

    while (temp != NULL) {
        cout << "-> " << temp->details << endl;
        temp = temp->next;
    }
}


// Main Module 7
void runModule7() {
    int choice;

    do {
        cout << "\n====================================\n";
        cout << "   SENIOR-JUNIOR MENTORSHIP NETWORK\n";
        cout << "====================================\n";

        cout << "1. Display Students\n";
        cout << "2. Add Mentorship Relationship\n";
        cout << "3. Send Mentor Request\n";
        cout << "4. Process Mentor Request\n";
        cout << "5. Display Mentorship Hierarchy\n";
        cout << "6. Find Student Connection (BFS)\n";
        cout << "7. View Mentorship History\n";
        cout << "0. Back to Main Menu\n";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: mentorDisplayStudents(); break;

            case 2: {
                int senior, junior;
                mentorDisplayStudents();
                cout << "Enter senior number: ";
                cin >> senior;
                cout << "Enter junior number: ";
                cin >> junior;
                addMentorship(senior, junior);
                break;
            }

            case 3: sendMentorRequest(); break;
            case 4: processMentorRequest(); break;
            case 5: showMentorshipTree(); break;
            case 6: findConnection(); break;
            case 7: showMentorHistory(); break;
            case 0: cout << "Returning to Main Menu...\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 0);
}

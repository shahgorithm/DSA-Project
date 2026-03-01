#include <iostream>
#include <string>
#include <conio.h>
using namespace std;

#define GREEN "\033[1;32m"
#define RED "\033[1;31m"
#define RESET "\033[0m"

string hashPassword(string pass) {
    string hash = "";
    for (int i = 0; i < pass.length(); i++) {
        hash += char(pass[i] + 3);
    }
    return hash;
}

string getPassword() {
    string password = "";
    char ch;

    while (true) {
        ch = getch();
        if (ch == 13) break;
        else if (ch == 8 && !password.empty()) {
            password.erase(password.length() - 1);
            cout << "\b \b";
        }
        else {
            password.push_back(ch);
            cout << "*";
        }
    }
    cout << endl;
    return password;
}

struct User {
    string username;
    string passwordHash;
};

User users[10];
int userCount = 0;

bool login(string uname, string pass) {
    string hashed = hashPassword(pass);
    for (int i = 0; i < userCount; i++) {
        if (users[i].username == uname && users[i].passwordHash == hashed)
            return true;
    }
    return false;
}

int top = -1;
string answerStack[20];

void push(string ans) {
    if (top < 19)
        answerStack[++top] = ans;
}

int front = 0, rear = -1;
string playerQueue[10];

void enqueue(string name) {
    if (rear < 9)
        playerQueue[++rear] = name;
}

struct Node {
    string name;
    int score;
    Node* next;
};

Node* head = NULL;

void addScore(string name, int score) {
    Node* newNode = new Node();
    newNode->name = name;
    newNode->score = score;
    newNode->next = head;
    head = newNode;
}

void displayScores() {
    Node* temp = head;
    cout << "\n--- Player Scores ---\n";
    while (temp != NULL) {
        cout << temp->name << " : " << temp->score << endl;
        temp = temp->next;
    }
}

string gkQ[3] = {"Capital of Pakistan?", "Largest planet?", "National animal?"};
string gkA[3] = {"Islamabad", "Jupiter", "Tiger"};

string sciQ[3] = {"Formula of water?", "Speed of light?", "Breathing gas?"};
string sciA[3] = {"H2O", "300000 km/s", "Oxygen"};

string csQ[3] = {"DSA full form?", "LIFO structure?", "FIFO structure?"};
string csA[3] = {"Data Structures and Algorithms", "Stack", "Queue"};

void searchQuestion(string key) {
    cout << "\n--- Search Results ---\n";
    for (int i = 0; i < 3; i++) {
        if (gkQ[i].find(key) != string::npos)
            cout << gkQ[i] << endl;
        if (sciQ[i].find(key) != string::npos)
            cout << sciQ[i] << endl;
        if (csQ[i].find(key) != string::npos)
            cout << csQ[i] << endl;
    }
}

void startQuiz(string username) {
    int choice, score = 0;
    string ans;

    cout << "\n1. GK\n2. Science\n3. CS\n";
    cout << "Choice: ";
    cin >> choice;
    cin.ignore();

    enqueue(username);

    for (int i = 0; i < 3; i++) {
        string q, correct;
        if (choice == 1) { q = gkQ[i]; correct = gkA[i]; }
        else if (choice == 2) { q = sciQ[i]; correct = sciA[i]; }
        else { q = csQ[i]; correct = csA[i]; }

        cout << "\n" << q << "\nAnswer: ";
        getline(cin, ans);
        push(ans);

        if (ans == correct) {
            cout << GREEN << "Correct Answer!\n" << RESET;
            score++;
        } else {
            cout << RED << "Wrong! Correct Answer: " << correct << "\n" << RESET;
        }
    }

    addScore(username, score);
    cout << "\nFinal Score: " << score << "/3\n";
}

int main() {
    int choice;
    string uname, pass, key;

    do {
        cout << "\n===== QUIZ MENU =====\n";
        cout << "1. Register\n2. Login\n3. Search Question\n4. Scores\n5. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Username: ";
            cin >> users[userCount].username;
            cout << "Password: ";
            pass = getPassword();
            users[userCount].passwordHash = hashPassword(pass);
            userCount++;
            cout << "Registered Successfully!\n";
            break;

        case 2:
            cout << "Username: ";
            cin >> uname;
            cout << "Password: ";
            pass = getPassword();
            if (login(uname, pass)) {
                cout << "Login Success!\n";
                startQuiz(uname);
            } else {
                cout << RED << "Invalid Login!\n" << RESET;
            }
            break;

        case 3:
            cout << "Enter keyword: ";
            cin >> key;
            searchQuestion(key);
            break;

        case 4:
            displayScores();
            break;

        case 5:
            cout << "Goodbye!\n";
        }
    } while (choice != 5);

    return 0;
}



#include <iostream>
#include <string>
#include <limits>

using namespace std;

struct Player {
    string name;
    int level;
};

struct Node {
    Player data;
    Node* next;
};

class MatchmakingSystem {
private:
    Node* front;
    Node* rear;
    int count;

public:
    MatchmakingSystem() {
        front = nullptr;
        rear = nullptr;
        count = 0;
    }

    bool isEmpty() {
        return front == nullptr;
    }

    void enqueue(string n, int l) {
        Node* newNode = new Node();
        newNode->data.name = n;
        newNode->data.level = l;
        newNode->next = nullptr;

        if (isEmpty()) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        count++;
        cout << "\nPlayer " << n << " added to queue." << endl;
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty!" << endl;
            return;
        }

        Node* temp = front;
        front = front->next;

        if (front == nullptr) {
            rear = nullptr;
        }

        delete temp;
        count--;
    }

    void showQueue() {
        if (isEmpty()) {
            cout << "\nQueue is empty!" << endl;
            return;
        }

        Node* curr = front;
        cout << "\n--- WAITING PLAYERS ---\n";
        while (curr != nullptr) {
            cout << "Name: " << curr->data.name << " | Level: " << curr->data.level << endl;
            curr = curr->next;
        }
        cout << "-----------------------\n";
    }

    void startMatch() {
        if (count < 2) {
            cout << "\nNot enough players! Need at least 2.\n";
            return;
        }

        cout << "\n>>> MATCH STARTED <<<\n";
        for (int i = 1; i <= 2; i++) {
            cout << "Player " << i << ": " << front->data.name << " (Lvl " << front->data.level << ")" << endl;
            dequeue();
        }
        cout << "======================\n";
    }

    ~MatchmakingSystem() {
        while (!isEmpty()) {
            dequeue();
        }
    }
};

int main() {
    MatchmakingSystem mms;
    int choice;
    int p_level;
    string p_name;

    do {
        cout << "\n--- MATCHMAKING MENU ---\n";
        cout << "1. Add Player\n";
        cout << "2. Show Queue\n";
        cout << "3. Start Match\n";
        cout << "4. Exit\n";
        cout << "Selection: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid input! Please enter a number.\n";
            continue;
        }

        if (choice == 1) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Player Name: ";
            getline(cin, p_name);
            cout << "Player Level: ";
            cin >> p_level;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nInvalid level input!\n";
            } else {
                mms.enqueue(p_name, p_level);
            }
        }
        else if (choice == 2) {
            mms.showQueue();
        }
        else if (choice == 3) {
            mms.startMatch();
        }
        else if (choice == 4) {
            cout << "\nExiting program...\n";
        }
        else {
            cout << "\nInvalid selection!\n";
        }

    } while (choice != 4);

    return 0;
}

#include <iostream>
using namespace std;


class Node {
public:
    int value;
    Node* prev;
    Node* next;

    Node(int value) {
        this->value = value;
        prev = nullptr;
        next = nullptr;
    }
};

void makeList(Node*& head, Node*& tail) {
    head, tail = nullptr;

    int value;
    cin >> value;

    if (!value) {
        return;
    }
    head = new Node(value);
    Node* cur = head;
    cin >> value;

    while (value) {
        Node* temp = new Node(value);
        temp->prev = cur;
        cur->next = temp;
        cur = cur->next;
        cin >> value;
    }
    tail = cur;
}


Node* deleteByValue(Node* head, int key) {
    if (!head) return nullptr;
    Node* cur = head;

    while (cur && cur->value != key) {
        cur = cur->next;
    }

    if (!cur) {
        cout << "Key not found" << endl;
        return nullptr;
    }

    if (!cur->prev) {
        head = cur->next;
        if (head) head->prev = nullptr;
    }

    else if (!cur->next) {
        cur->prev->next = nullptr;
    }
    else {
        cur->prev->next = cur->next;
        cur->next->prev = cur->prev;
    }
    delete cur;
    return head;
}

void inputAfter(Node*& head, int key, int newvalue) {
    Node* cur = head;
    while (cur) {
        if (cur->value == key) {
            Node* newNode = new Node(newvalue);
            newNode->next = cur->next;
            newNode->prev = cur;

            if (cur->next) cur->next->prev = newNode;

            cur->next = newNode;
            return;

        }
        cur = cur->next;
    }
    cout << "Element with key not found" << endl;
}

void inputBefore(Node*& head, int key, int newvalue) {
    Node* cur = head;
    while (cur) {
        if (cur->value == key) {
            Node* newNode = new Node(newvalue);
            newNode->next = cur;
            newNode->prev = cur->prev;

            if (cur->prev) cur->prev->next = newNode;
            else head = newNode;

            cur->prev = newNode;
            return;
        }
        cur = cur->next;
    }
    cout << "Element with key not found" << endl;
}

void printListFromHead(Node* head) {
    Node* cur = head;
    while (cur != nullptr) {

        cout << cur->value << " ";
        cur = cur->next;
    }
}

bool Symetry(Node* head, Node* tail) {
    Node* curL = head;
    Node* curR = tail;
    while (curL != curR && curR->next != curL) {
        if (curL->value != curR->value) return false;
        curL = curL->next;
        curR = curR->prev;
}
    return true;
}



int main()
{
    Node* head = new Node(0);
    Node* tail = new Node(0);

    cout << "Enter number, or 0 to stop: " ;
    makeList(head, tail);

    cout <<"\n" << "Your list: " ;
    printListFromHead(head);
    cout << endl;

    if (Symetry(head, tail)) {
        cout << "List is symmetric" << endl;
    }
    else {
        cout << "List is not symmetric" << endl;
    }

    inputAfter(head, 2 , 10);
    cout << "List after insert :" << endl;
    printListFromHead(head);
    cout << endl;

    inputBefore(head, 2 , 20);
    cout << "List before insert :" << endl;
    printListFromHead(head);
    cout << endl;

    return 0;

}
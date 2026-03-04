#include <iostream>
#include <malloc.h>
using namespace std;

struct Node {
    int info;
    Node *next, *prev;
};

Node *head, *tail;

void createList();
void insertNode(int nodebaru, int position);
void deleteNode(int nodebaru);
void displayForward();
void displayBackward();
bool isListEmpty();

int main() {
    int menu, nodebaru, position;

    createList();
    
    do {
        cout << "\nMenu:\n";
        cout << "1. Input\n";
        cout << "2. Hapus Node\n";
        cout << "3. Display Nodes\n";
        cout << "4. Keluar Program\n";
        cout << "Pilih Menu: ";
        cin >> menu;

        switch (menu) {
            case 1:
                cout << "Masukkan nilai: ";
                cin >> nodebaru;
                cout << "Pilih posisi untuk sisipkan (1: Depan, 2: Tengah, 3: Akhir): ";
                cin >> position;
                insertNode(nodebaru, position);
                break;

            case 2:
                cout << "Masukkan nilai node untuk dihapus: ";
                cin >> nodebaru;
                deleteNode(nodebaru);
                break;

            case 3:
                int displayMenu;
                cout << "Pilih cara tampilan (1: Maju, 2: Mundur): ";
                cin >> displayMenu;
                if (displayMenu == 1) {
                    displayForward();
                } else if (displayMenu == 2) {
                    displayBackward();
                } else {
                    cout << "Pilihan tidak valid.\n";
                }
                break;

            case 4:
                cout << "Keluar program.\n";
                break;

            default:
                cout << "Pilihan tidak valid. Coba lagi.\n";
        }
    } while (menu != 4);

    return 0;
}

void createList() {
    head = nullptr;
    tail = nullptr;
}

bool isListEmpty() {
    return (head == nullptr);
}

void insertNode(int nodebaru, int position) {
    Node *newNode = new Node;
    newNode->info = nodebaru;
    newNode->next = nullptr;
    newNode->prev = nullptr;

    if (isListEmpty()) {
        head = tail = newNode;
    } else if (position == 1) {  
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    } else if (position == 2) {   
        Node *bantu = head;
        while (bantu->next != nullptr && bantu->next->info < nodebaru) {
            bantu = bantu->next;
        }
        newNode->next = bantu->next;
        if (bantu->next != nullptr) {
            bantu->next->prev = newNode;
        } else {
            tail = newNode;   
        }
        newNode->prev = bantu;
        bantu->next = newNode;
    } else {   
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
}

void deleteNode(int nodebaru) {
    if (isListEmpty()) {
        cout << "List kosong, tidak ada node untuk dihapus.\n";
        return;
    }

    Node *bantu = head;
    while (bantu != nullptr && bantu->info != nodebaru) {
        bantu = bantu->next;
    }

    if (bantu == nullptr) {
        cout << "Node tidak ditemukan.\n";
        return;
    }

    if (bantu == head) {   
        head = head->next;
        if (head != nullptr) {
            head->prev = nullptr;
        } else {
            tail = nullptr;   
        }
    } else if (bantu == tail) {   
        tail = tail->prev;
        tail->next = nullptr;
    } else {  
        bantu->prev->next = bantu->next;
        bantu->next->prev = bantu->prev;
    }
    delete bantu;
}

void displayForward() {
    Node *bantu = head;
    cout << "Baca Maju: ";
    while (bantu != nullptr) {
        cout << bantu->info << " ";
        bantu = bantu->next;
    }
    cout << endl;
}

void displayBackward() {
    Node *bantu = tail;
    cout << "Baca Mundur: ";
    while (bantu != nullptr) {
        cout << bantu->info << " ";
        bantu = bantu->prev;
    }
    cout << endl;
}
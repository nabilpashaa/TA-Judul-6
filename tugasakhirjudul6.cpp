#include <iostream>
using namespace std;

const int SIZE = 10;

struct Node {
    int memberID;     //key
    int poin;         //value
    Node* next;
};

void initTable(Node* table[]) {
    for (int i = 0; i < SIZE; i++) {
        table[i] = nullptr;
    }
}

int hashFunction(int memberID) {
    return (memberID % SIZE + SIZE) % SIZE;
}

void tambahPelanggan(Node* table[], int memberID, int poin) {
    int index = hashFunction(memberID);
    Node* cur = table[index];
    while (cur != nullptr) {
        if (cur->memberID == memberID) {
            cur->poin = poin;
            return;
        }
        cur = cur->next;
    }
    Node* baru = new Node;
    baru->memberID = memberID;
    baru->poin = poin;
    baru->next = table[index];
    table[index] = baru;
}

Node* cariPelanggan(Node* table[], int memberID) {
    int index = hashFunction(memberID);
    Node* cur = table[index];
    while (cur != nullptr) {
        if (cur->memberID == memberID)
            return cur;
        
            cur = cur->next;
    }
    return nullptr;
}

void hapusPelanggan(Node* table[], int memberID) {
    int index = hashFunction(memberID);
    Node* cur = table[index];
    Node* prev = nullptr;
    while (cur != nullptr) {
        if (cur->memberID == memberID) {
            if (prev == nullptr)
                table[index] = cur->next;
            else
                prev->next = cur->next;
            delete cur;
            
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}

void tampilkanData(Node* table[]) {
    cout << "\nDaftar Pelanggan (Hash Table):\n";
    for (int i = 0; i < SIZE; i++) {
        cout << "Slot " << i << ": ";
        Node* tmp = table[i];
        while (tmp != nullptr) {
            cout << "[MemberID: " << tmp->memberID << ", Poin: " << tmp->poin << "] -> ";
            tmp = tmp->next;
        }
        cout << "NULL\n";
    }
}

int main() {
    Node* table[SIZE];
    initTable(table);

    tambahPelanggan(table, 101, 50);
    tambahPelanggan(table, 111, 120);
    tambahPelanggan(table, 202, 75);
    tambahPelanggan(table, 312, 200);

    tampilkanData(table);

    Node* hasil = cariPelanggan(table, 111);
    if (hasil != nullptr) {
        cout << "\nPelanggan dengan MemberID 111 memiliki poin: " << hasil->poin << endl;
    } else {
        cout << "\nPelanggan dengan MemberID 111 tidak ditemukan.\n";
    }
    
    hapusPelanggan(table, 111);
    cout << "\nSetelah menghapus pelanggan MemberID 111:\n";
    tampilkanData(table);

    return 0;
}
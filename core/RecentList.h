#ifndef CORE_RECENT_LIST_H
#define CORE_RECENT_LIST_H

#include "Models.h"
#include <string>

// Thanh vien 4: Danh sach "vua duoc kham" (RecentList)
// Cau truc: Danh sach lien ket doi (Doubly Linked List) + Bang bam noi bo (Separate Chaining)
// - Gioi han toi da `capacity` benh nhan (mac dinh 50).
// - recordVisited(Patient*): O(1) ky vong nho tra cuu nhanh theo maBN + cat/noi con tro DLL.
// - getRecent(int k): O(min(k, size)) duyet tu dau (moi nhat) ve sau.

class RecentList {
private:
    struct Node {
        Patient* data;
        Node* prev;
        Node* next;

        explicit Node(Patient* p) : data(p), prev(nullptr), next(nullptr) {}
    };

    struct HashEntry {
        std::string key;
        Node* node;
        HashEntry* next;

        HashEntry(const std::string& k, Node* n, HashEntry* nxt = nullptr)
            : key(k), node(n), next(nxt) {
        }
    };

    static const int BUCKET_COUNT = 131; // So nguyen to > 2 * 50 de he so tai < 0.4

    Node* head;
    Node* tail;
    int currentSize;
    int maxCapacity;
    HashEntry* buckets[BUCKET_COUNT];

    int hashKey(const std::string& key) const {
        unsigned long long h = 0;
        for (unsigned char c : key) {
            h = (h * 31ULL + c) % static_cast<unsigned long long>(BUCKET_COUNT);
        }
        return static_cast<int>(h);
    }

    Node* findNode(const std::string& maBN) const {
        int idx = hashKey(maBN);
        HashEntry* cur = buckets[idx];
        while (cur != nullptr) {
            if (cur->key == maBN) {
                return cur->node;
            }
            cur = cur->next;
        }
        return nullptr;
    }

    void putIndex(const std::string& maBN, Node* node) {
        int idx = hashKey(maBN);
        buckets[idx] = new HashEntry(maBN, node, buckets[idx]);
    }

    void removeIndex(const std::string& maBN) {
        int idx = hashKey(maBN);
        HashEntry* cur = buckets[idx];
        HashEntry* prev = nullptr;
        while (cur != nullptr) {
            if (cur->key == maBN) {
                if (prev == nullptr) {
                    buckets[idx] = cur->next;
                }
                else {
                    prev->next = cur->next;
                }
                delete cur;
                return;
            }
            prev = cur;
            cur = cur->next;
        }
    }

    void detachNode(Node* node) {
        if (node == nullptr) return;
        if (node->prev != nullptr) {
            node->prev->next = node->next;
        }
        else {
            head = node->next;
        }
        if (node->next != nullptr) {
            node->next->prev = node->prev;
        }
        else {
            tail = node->prev;
        }
        node->prev = nullptr;
        node->next = nullptr;
    }

    void pushFront(Node* node) {
        node->prev = nullptr;
        node->next = head;
        if (head != nullptr) {
            head->prev = node;
        }
        else {
            tail = node;
        }
        head = node;
    }

    void popBack() {
        if (tail == nullptr) return;
        Node* last = tail;
        detachNode(last);
        if (last->data != nullptr) {
            removeIndex(last->data->maBN);
        }
        delete last;
        currentSize--;
    }

public:
    explicit RecentList(int capacity = 50)
        : head(nullptr), tail(nullptr), currentSize(0), maxCapacity(capacity > 0 ? capacity : 50) {
        for (int i = 0; i < BUCKET_COUNT; ++i) {
            buckets[i] = nullptr;
        }
    }

    // Khong cho phep sao chep mac dinh de tranh loi double-free con tro
    RecentList(const RecentList&) = delete;
    RecentList& operator=(const RecentList&) = delete;

    ~RecentList() {
        clear();
    }

    void clear() {
        Node* cur = head;
        while (cur != nullptr) {
            Node* nxt = cur->next;
            delete cur;
            cur = nxt;
        }
        head = nullptr;
        tail = nullptr;
        currentSize = 0;

        for (int i = 0; i < BUCKET_COUNT; ++i) {
            HashEntry* e = buckets[i];
            while (e != nullptr) {
                HashEntry* nxt = e->next;
                delete e;
                e = nxt;
            }
            buckets[i] = nullptr;
        }
    }

    // Ghi nhan benh nhan vua duoc kham:
    // - Neu da ton tai: rut node khoi vi tri cu va day len dau (khong trung lap).
    // - Neu chua co: tao node moi chen len dau; neu vuot maxCapacity thi loai bo nguoi cuoi.
    void recordVisited(Patient* p) {
        if (p == nullptr) return;

        Node* existing = findNode(p->maBN);
        if (existing != nullptr) {
            existing->data = p; // Cap nhat con tro moi nhat neu can
            if (existing != head) {
                detachNode(existing);
                pushFront(existing);
            }
            return;
        }

        if (currentSize >= maxCapacity) {
            popBack();
        }

        Node* newNode = new Node(p);
        pushFront(newNode);
        putIndex(p->maBN, newNode);
        currentSize++;
    }

    // Lay toi da k benh nhan vua duoc kham (tu moi nhat den cu hon)
    // Ghi ket qua vao mang outBuffer[] (toi da bufferCapacity phan tu), tra ve so luong thuc te
    int getRecent(int k, Patient* outBuffer[], int bufferCapacity) const {
        if (k <= 0 || bufferCapacity <= 0 || outBuffer == nullptr || head == nullptr) {
            return 0;
        }

        int limit = (k < bufferCapacity) ? k : bufferCapacity;
        int count = 0;
        Node* cur = head;
        while (cur != nullptr && count < limit) {
            outBuffer[count++] = cur->data;
            cur = cur->next;
        }
        return count;
    }

    int size() const { return currentSize; }
    int capacity() const { return maxCapacity; }
    bool isEmpty() const { return currentSize == 0; }
};

#endif // CORE_RECENT_LIST_H

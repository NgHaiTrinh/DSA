#ifndef TRIAGE_QUEUE_H
#define TRIAGE_QUEUE_H

#include "Models.h"

// Hang doi uu tien cap cuu cai dat bang Max-Heap (danh chi so mang tu 1)
// Phan tu co do uu tien cao nhat luon nam o vi tri goc (chi so 1)
struct TriageQueue
{
    Patient **heapArr; // Mang con tro toi cac benh nhan dang cho kham
    int size;          // So benh nhan hien co trong hang doi
    int capacity;      // Suc chua toi da hien tai cua mang

    // Khoi tao hang doi rong
    TriageQueue(int initialCapacity = 100)
    {
        capacity = (initialCapacity > 0) ? initialCapacity : 100;
        size = 0;
        heapArr = new Patient *[capacity + 1];
        for (int i = 0; i <= capacity; i++)
        {
            heapArr[i] = nullptr;
        }
    }

    // Giai phong mang bo nho cua heap (khong delete tung Patient* o day de tranh xoa nham)
    ~TriageQueue()
    {
        delete[] heapArr;
    }

    // Kiem tra hang doi co rong hay khong
    bool isEmpty() const
    {
        return size == 0;
    }

    // Lay so luong benh nhan dang cho trong hang doi
    int getSize() const
    {
        return size;
    }

    // Quy tac so sanh 3 tang:
    // Tra ve true neu benh nhan a uu tien cao hon benh nhan b
    bool isHigherPriority(const Patient *a, const Patient *b) const
    {
        // Tang 1: Uu tien benh nhan di xet nghiem quay lai (isPriority == true)
        if (a->isPriority != b->isPriority)
        {
            return a->isPriority > b->isPriority;
        }
        // Tang 2: Muc do khan cap cao hon (1..5) se duoc goi truoc
        if (a->mucDoKhanCap != b->mucDoKhanCap)
        {
            return a->mucDoKhanCap > b->mucDoKhanCap;
        }
        // Tang 3: Cung muc khan cap thi ai dang ky som hon (thoiDiemDangKy nho hon) di truoc
        return a->thoiDiemDangKy < b->thoiDiemDangKy;
    }

    // Mo rong mang khi day
    void resize(int newCapacity)
    {
        Patient **newArr = new Patient *[newCapacity + 1];
        for (int i = 0; i <= newCapacity; i++)
        {
            newArr[i] = nullptr;
        }
        for (int i = 1; i <= size; i++)
        {
            newArr[i] = heapArr[i];
        }
        delete[] heapArr;
        heapArr = newArr;
        capacity = newCapacity;
    }

    // Doi cho 2 phan tu tai vi tri i va j, dong thoi cap nhat heapIndex cho dung
    void swapNodes(int i, int j)
    {
        Patient *temp = heapArr[i];
        heapArr[i] = heapArr[j];
        heapArr[j] = temp;

        if (heapArr[i] != nullptr)
        {
            heapArr[i]->heapIndex = i;
        }
        if (heapArr[j] != nullptr)
        {
            heapArr[j]->heapIndex = j;
        }
    }

    // Day phan tu o vi tri idx len tren neu uu tien cao hon cha
    void heapifyUp(int idx)
    {
        while (idx > 1)
        {
            int parent = idx / 2;
            if (isHigherPriority(heapArr[idx], heapArr[parent]))
            {
                swapNodes(idx, parent);
                idx = parent;
            }
            else
            {
                break;
            }
        }
    }

    // Day phan tu o vi tri idx xuong duoi neu uu tien thap hon con
    void heapifyDown(int idx)
    {
        while (idx * 2 <= size)
        {
            int left = idx * 2;
            int right = left + 1;
            int bestChild = left;

            // Chon con co do uu tien cao hon trong 2 con
            if (right <= size && isHigherPriority(heapArr[right], heapArr[left]))
            {
                bestChild = right;
            }

            // Neu con uu tien cao hon nut hien tai thi doi cho
            if (isHigherPriority(heapArr[bestChild], heapArr[idx]))
            {
                swapNodes(idx, bestChild);
                idx = bestChild;
            }
            else
            {
                break;
            }
        }
    }

    // Them benh nhan vao hang doi uu tien
    bool add(Patient *p)
    {
        if (p == nullptr)
            return false;

        // Neu benh nhan da o san trong heap thi cap nhat lai vi tri thay vi chen trung
        if (p->heapIndex >= 1 && p->heapIndex <= size && heapArr[p->heapIndex] == p)
        {
            heapifyUp(p->heapIndex);
            heapifyDown(p->heapIndex);
            return true;
        }

        if (size >= capacity)
        {
            resize(capacity * 2);
        }

        size++;
        heapArr[size] = p;
        p->heapIndex = size;
        heapifyUp(size);
        return true;
    }

    // Xem benh nhan co do uu tien cao nhat (khong lay ra khoi hang doi)
    Patient *peek() const
    {
        if (isEmpty())
            return nullptr;
        return heapArr[1];
    }

    // Lay va xoa benh nhan co do uu tien cao nhat o dinh heap
    Patient *poll()
    {
        if (isEmpty())
            return nullptr;

        Patient *topPatient = heapArr[1];
        topPatient->heapIndex = -1;

        if (size == 1)
        {
            heapArr[1] = nullptr;
            size = 0;
            return topPatient;
        }

        // Dua phan tu cuoi cung len goc roi heapifyDown
        heapArr[1] = heapArr[size];
        heapArr[1]->heapIndex = 1;
        heapArr[size] = nullptr;
        size--;

        heapifyDown(1);
        return topPatient;
    }

    // Xoa mot benh nhan bat ky dang nam trong heap (dung khi huy luot)
    bool removeAt(Patient *p)
    {
        if (p == nullptr || isEmpty())
            return false;

        int idx = p->heapIndex;
        if (idx < 1 || idx > size || heapArr[idx] != p)
        {
            return false;
        }

        p->heapIndex = -1;

        // Neu la phan tu cuoi cung thi chi can xoa
        if (idx == size)
        {
            heapArr[size] = nullptr;
            size--;
            return true;
        }

        // Thay vi tri idx bang phan tu cuoi cung
        heapArr[idx] = heapArr[size];
        heapArr[idx]->heapIndex = idx;
        heapArr[size] = nullptr;
        size--;

        // Sau khi thay bang phan tu cuoi, co the can di len hoac di xuong
        if (idx > 1 && isHigherPriority(heapArr[idx], heapArr[idx / 2]))
        {
            heapifyUp(idx);
        }
        else
        {
            heapifyDown(idx);
        }

        return true;
    }

    // Cap nhat muc do khan cap (1..5) cho benh nhan p va can lai vi tri trong heap
    bool updatePriority(Patient *p, int newLevel)
    // Kiem tra con tro rong hoac muc do khan cap nam ngoai vung hop le 1..5
    {
        if (p == nullptr || newLevel < 1 || newLevel > 5)
        {
            return false;
        }

        // Lay vi tri hien tai cua benh nhan trong mang heap
        int idx = p->heapIndex;

        // Chi cap nhat khi benh nhan thuc su dang nam dung vi tri trong heap
        if (idx < 1 || idx > size || heapArr[idx] != p)
        {
            return false;
        }
        // Luu muc cu de biet can day len hay day xuong
        int oldLevel = p->mucDoKhanCap;
        p->mucDoKhanCap = newLevel;

        // Muc moi cao hon muc cu -> day len tren; thap hon -> day xuong duoi
        if (newLevel > oldLevel)
        {
            heapifyUp(idx);
        }
        else if (newLevel < oldLevel)
        {
            heapifyDown(idx);
        }

        return true;
    }
};

#endif
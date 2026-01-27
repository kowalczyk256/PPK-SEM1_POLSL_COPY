//Paweł Kowalczyk © 2025

#include <iostream>
#include <memory>
#include <vector>

namespace RawList {
    struct ListElem {
        int val;
        ListElem* next{};
    };
    struct List
    {
        ListElem* head{};
    };

    void Add(List& L, int val) {
        ListElem* newElem = new ListElem{ val, L.head };
        L.head = newElem;
    }

    void Print(const List& L) {
        ListElem* current = L.head;
        while (current != nullptr) {
            std::cout << current->val << " ";
            current = current->next;
        }
        std::cout << std::endl;
    }

    void RemoveAll(List& L) {
        while (L.head != nullptr) {
            ListElem* temp = L.head;
            L.head = L.head->next;
            delete temp;
        }
    }

    void AddBackRecursiveHelper(ListElem*& node, int val) {
        if (node == nullptr) {
            node = new ListElem{ val, nullptr };
        }
        else {
            AddBackRecursiveHelper(node->next, val);
        }
    }

    void AddBackIterative(List& L, int val) {
        ListElem** ptr = &L.head;
        while (*ptr != nullptr) {
            ptr = &((*ptr)->next);
        }
        *ptr = new ListElem{ val, nullptr };
    }

    void AddBack(List& L, int val) {
        AddBackIterative(L, val);
    }

    void PrintBackwardRecursiveHelper(ListElem* node) {
        if (node == nullptr) return;
        PrintBackwardRecursiveHelper(node->next);
        std::cout << node->val << " ";
    }

    void PrintBackwardIterative(const List& L) {
        std::vector<int> buffer;
        ListElem* current = L.head;
        while (current) {
            buffer.push_back(current->val);
            current = current->next;
        }
        for (auto it = buffer.rbegin(); it != buffer.rend(); ++it) {
            std::cout << *it << " ";
        }
    }

    void PrintBackward(const List& L) {
        PrintBackwardRecursiveHelper(L.head);
        std::cout << std::endl;
    }
}

namespace UniquePtrList {
    struct ListElem {
        int val{};
        std::unique_ptr<ListElem> next;
    };

    struct List {
        std::unique_ptr<ListElem> head;
    };

    void Add(List& L, int val) {
        auto newElem = std::make_unique<ListElem>();
        newElem->val = val;
        newElem->next = std::move(L.head);
        L.head = std::move(newElem);
    }

    void Print(const List& L) {
        const ListElem* current = L.head.get();
        while (current != nullptr) {
            std::cout << current->val << " ";
            current = current->next.get();
        }
        std::cout << std::endl;
    }

    void RemoveAll(List& L) {
        while (L.head) {
            L.head = std::move(L.head->next);
        }
    }

    void AddBackRecursiveHelper(std::unique_ptr<ListElem>& node, int val) {
        if (!node) {
            node = std::make_unique<ListElem>();
            node->val = val;
        }
        else {
            AddBackRecursiveHelper(node->next, val);
        }
    }

    void AddBackIterative(List& L, int val) {
        auto* ptr = &L.head;
        while (*ptr) {
            ptr = &((*ptr)->next);
        }
        *ptr = std::make_unique<ListElem>();
        (*ptr)->val = val;
    }

    void AddBack(List& L, int val) {
        AddBackIterative(L, val);
    }

    void PrintBackwardRecursiveHelper(const std::unique_ptr<ListElem>& node) {
        if (!node) return;
        PrintBackwardRecursiveHelper(node->next);
        std::cout << node->val << " ";
    }

    void PrintBackwardIterative(const List& L) {
        std::vector<int> buffer;
        const ListElem* current = L.head.get();
        while (current) {
            buffer.push_back(current->val);
            current = current->next.get();
        }
        for (auto it = buffer.rbegin(); it != buffer.rend(); ++it) {
            std::cout << *it << " ";
        }
    }

    void PrintBackward(const List& L) {
        PrintBackwardRecursiveHelper(L.head);
        std::cout << std::endl;
    }
}

int main() {
    {
        using namespace RawList;
        List L;
        Add(L, 3);
        Add(L, 2);
        Add(L, 1);
        AddBack(L, 4);

        Print(L);
        PrintBackward(L);
        RemoveAll(L);
        Print(L);
    }

    {
        using namespace UniquePtrList;
        List L;
        Add(L, 3);
        Add(L, 2);
        Add(L, 1);
        AddBack(L, 4);

        Print(L);
        PrintBackward(L);
        RemoveAll(L);
        Print(L);
    }

    return 0;
}
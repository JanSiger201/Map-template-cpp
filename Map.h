#ifndef MAP_H
#define MAP_H

#include <iostream>

template <typename Key, typename Value>
class Map {
private:
    struct Node {
        Key key;
        Value value;
        Node* next;

        Node(const Key& k, const Value& v, Node* n = nullptr)
            : key(k), value(v), next(n) {}
    };

    Node* head;

    void clear() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void copyFrom(const Map& other) {
        if (other.head == nullptr) {
            head = nullptr;
            return;
        }
        head = new Node(other.head->key, other.head->value);
        Node* currentDest = head;
        Node* currentSrc = other.head->next;

        while (currentSrc != nullptr) {
            currentDest->next = new Node(currentSrc->key, currentSrc->value);
            currentDest = currentDest->next;
            currentSrc = currentSrc->next;
        }
    }

public:
    Map() : head(nullptr) {}

    Map(const Map& other) : head(nullptr) {
        copyFrom(other);
    }

    Map& operator=(const Map& other) {
        if (this != &other) {
            clear();
            copyFrom(other);
        }
        return *this;
    }

    ~Map() {
        clear();
    }

    bool add(const Key& key, const Value& value) {
        if (find(key) != nullptr) {
            return false;
        }
        head = new Node(key, value, head);
        return true;
    }

    Value* find(const Key& key) {
        Node* current = head;
        while (current != nullptr) {
            if (current->key == key) {
                return &(current->value);
            }
            current = current->next;
        }
        return nullptr;
    }

    const Value* find(const Key& key) const {
        Node* current = head;
        while (current != nullptr) {
            if (current->key == key) {
                return &(current->value);
            }
            current = current->next;
        }
        return nullptr;
    }

    friend std::ostream& operator<<(std::ostream& os, const Map<Key, Value>& map) {
        Node* current = map.head;
        if (current == nullptr) {
            os << "(empty)";
            return os;
        }
        while (current != nullptr) {
            os << current->key << " -> " << current->value;
            if (current->next != nullptr) {
                os << '\n';
            }
            current = current->next;
        }
        return os;
    }
};

#endif

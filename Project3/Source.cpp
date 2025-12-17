#include <iostream>

using namespace std;

struct Node
{
    int key;
    int value;
    Node* next;
};

class HashTable
{
private:
    static const int SIZE = 10;   
    Node* table[SIZE];

    int hashFunction(int key)
    {
        return key % SIZE;
    }

public:
    HashTable()
    {
        for (int i = 0; i < SIZE; i++)
        {
            table[i] = nullptr;
        }
    }

    void insert(int key, int value)
    {
        int index = hashFunction(key);

        Node* newNode = new Node;
        newNode->key = key;
        newNode->value = value;
        newNode->next = table[index];

        table[index] = newNode;
    }

    bool find(int key, int& value)
    {
        int index = hashFunction(key);
        Node* current = table[index];

        while (current != nullptr)
        {
            if (current->key == key)
            {
                value = current->value;
                return true;
            }
            current = current->next;
        }

        return false;
    }

    void remove(int key)
    {
        int index = hashFunction(key);
        Node* current = table[index];
        Node* prev = nullptr;

        while (current != nullptr)
        {
            if (current->key == key)
            {
                if (prev == nullptr)
                {
                    table[index] = current->next;
                }
                else
                {
                    prev->next = current->next;
                }

                delete current;
                return;
            }

            prev = current;
            current = current->next;
        }
    }

    void print()
    {
        for (int i = 0; i < SIZE; i++)
        {
            cout << i << ": ";
            Node* current = table[i];

            while (current != nullptr)
            {
                cout << "[" << current->key << " -> " << current->value << "] ";
                current = current->next;
            }

            cout << endl;
        }
    }

    ~HashTable()
    {
        for (int i = 0; i < SIZE; i++)
        {
            Node* current = table[i];
            while (current != nullptr)
            {
                Node* temp = current;
                current = current->next;
                delete temp;
            }
        }
    }
};

int main()
{
    HashTable ht;

    ht.insert(1, 100);
    ht.insert(11, 200); 
    ht.insert(2, 300);

    ht.print();

    int value;
    if (ht.find(11, value))
    {
        cout << "Найден ключ 11, значение = " << value << endl;
    }

    ht.remove(1);
    cout << "\nПосле удаления ключа 1:\n";
    ht.print();

    return 0;
}

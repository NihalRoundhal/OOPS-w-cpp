#include <iostream>
#include <stdexcept>
using namespace std;

template <class T>
class DynamicArray {
    T *arr;
    int capacity, count;

public:
    DynamicArray(int size) {
        if (size <= 0)
            throw invalid_argument("Invalid capacity!");

        capacity = size;
        count = 0;
        arr = new T[capacity];
    }

    void insert(T value) {
        if (count == capacity)
            throw overflow_error("Array is full!");

        arr[count++] = value;
    }

    void remove(int index) {
        if (index < 0 || index >= count)
            throw out_of_range("Invalid index!");

        for (int i = index; i < count - 1; i++)
            arr[i] = arr[i + 1];

        count--;
    }

    T get(int index) {
        if (index < 0 || index >= count)
            throw out_of_range("Invalid index!");

        return arr[index];
    }

    int size() {
        return count;
    }

    void display() {
        for (int i = 0; i < count; i++)
            cout << arr[i] << " ";

        cout << endl;
    }

    ~DynamicArray() {
        delete[] arr;
    }
};

int main() {
    try {
        DynamicArray<int> a(5);

        a.insert(10);
        a.insert(20);
        a.insert(30);
        a.insert(40);

        cout << "Array elements: ";
        a.display();

        cout << "Element at index 2: " << a.get(2) << endl;

        a.remove(1);

        cout << "After deletion: ";
        a.display();

        cout << "Array size: " << a.size() << endl;

        cout << "Accessing invalid index: " << a.get(10) << endl;
    }
    catch (const exception &e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}

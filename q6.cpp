#include <iostream>
using namespace std;

class PriorityQueue {
    int* arr;
    int capacity;
    int size;
    
    int parent(int i) { return (i - 1) / 2; }
    int left(int i) { return 2 * i + 1; }
    int right(int i) { return 2 * i + 2; }
    
    void heapifyUp(int i) {
        while (i != 0 && arr[parent(i)] < arr[i]) {
            int temp = arr[i];
            arr[i] = arr[parent(i)];
            arr[parent(i)] = temp;
            i = parent(i);
        }
    }
    
    void heapifyDown(int i) {
        int largest = i;
        int l = left(i);
        int r = right(i);
        
        if (l < size && arr[l] > arr[largest])
            largest = l;
        if (r < size && arr[r] > arr[largest])
            largest = r;
        
        if (largest != i) {
            int temp = arr[i];
            arr[i] = arr[largest];
            arr[largest] = temp;
            heapifyDown(largest);
        }
    }
    
public:
    PriorityQueue(int cap) {
        capacity = cap;
        size = 0;
        arr = new int[capacity];
    }
    
    void insert(int key) {
        if (size == capacity) {
            cout << "Overflow" << endl;
            return;
        }
        size++;
        int i = size - 1;
        arr[i] = key;
        heapifyUp(i);
    }
    
    int extractMax() {
        if (size <= 0)
            return -1;
        if (size == 1) {
            size--;
            return arr[0];
        }
        
        int root = arr[0];
        arr[0] = arr[size - 1];
        size--;
        heapifyDown(0);
        return root;
    }
    
    int getMax() {
        if (size > 0)
            return arr[0];
        return -1;
    }
    
    bool isEmpty() {
        return size == 0;
    }
};

int main() {
    PriorityQueue pq(10);
    
    pq.insert(10);
    pq.insert(30);
    pq.insert(20);
    pq.insert(5);
    pq.insert(50);
    
    cout << "Max element: " << pq.getMax() << endl;
    cout << "Extracted: " << pq.extractMax() << endl;
    cout << "Max element: " << pq.getMax() << endl;
    
    return 0;
}
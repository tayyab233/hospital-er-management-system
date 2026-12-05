// ============================================================
// CASE STUDY 1: Hospital Emergency Room System
// Topics: Stack, Queue (Linear, Circular, Priority),
//         Bubble Sort, Selection Sort, Insertion Sort,
//         Infix to Postfix + Expression Evaluation
// ============================================================
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

// ------------------------------------------------------------
// 1. LINEAR QUEUE (Problem 1: calling patients in order)
//    Array-based. Shows the "wasted space" weakness.
// ------------------------------------------------------------
class LinearQueue {
    static const int SIZE = 5;
    string arr[SIZE];
    int front, rear;
public:
    LinearQueue() : front(0), rear(-1) {}

    bool isFull()  const { return rear == SIZE - 1; }
    bool isEmpty() const { return front > rear; }

    void enqueue(const string& patient) {
        if (isFull()) { cout << "  [LinearQueue] FULL (even if slots at start are free!)\n"; return; }
        arr[++rear] = patient;
        cout << "  Enqueued: " << patient << "\n";
    }

    string dequeue() {
        if (isEmpty()) { cout << "  [LinearQueue] EMPTY\n"; return ""; }
        string p = arr[front++];
        cout << "  Called (dequeued): " << p << "\n";
        return p;
    }

    void display() const {
        cout << "  Queue: ";
        if (isEmpty()) { cout << "(empty)\n"; return; }
        for (int i = front; i <= rear; i++) cout << arr[i] << " ";
        cout << "  [front=" << front << ", rear=" << rear << "]\n";
    }
};

// ------------------------------------------------------------
// 2. CIRCULAR QUEUE (Problem 2: 5-place waiting screen)
//    Formula: rear = (rear + 1) % size
// ------------------------------------------------------------
class CircularQueue {
    static const int SIZE = 5;
    string arr[SIZE];
    int front, rear, count;
public:
    CircularQueue() : front(0), rear(-1), count(0) {}

    bool isFull()  const { return count == SIZE; }
    bool isEmpty() const { return count == 0; }

    void enqueue(const string& patient) {
        if (isFull()) { cout << "  [CircularQueue] FULL\n"; return; }
        rear = (rear + 1) % SIZE;          // <-- the key formula
        arr[rear] = patient;
        count++;
        cout << "  Enqueued: " << patient << " at slot " << rear << "\n";
    }

    string dequeue() {
        if (isEmpty()) { cout << "  [CircularQueue] EMPTY\n"; return ""; }
        string p = arr[front];
        front = (front + 1) % SIZE;
        count--;
        cout << "  Called: " << p << "\n";
        return p;
    }

    void display() const {
        cout << "  Screen (front->rear): ";
        if (isEmpty()) { cout << "(empty)\n"; return; }
        int i = front;
        for (int k = 0; k < count; k++) {
            cout << arr[i] << " ";
            i = (i + 1) % SIZE;
        }
        cout << "  [front=" << front << ", rear=" << rear << ", count=" << count << "]\n";
    }
};

// ------------------------------------------------------------
// 3. PRIORITY QUEUE (Problem 3: serious patients first)
//    Min-heap on priority number (1 = most urgent).
//    Ties broken by arrival order (FIFO).
// ------------------------------------------------------------
struct Patient {
    string name;
    int priority;      // 1 = most urgent
    int arrivalOrder;  // tie-breaker
};

class PriorityQueue {
    vector<Patient> heap;
    int counter;

    bool higherPriority(const Patient& a, const Patient& b) const {
        if (a.priority != b.priority) return a.priority < b.priority; // smaller = more urgent
        return a.arrivalOrder < b.arrivalOrder;                       // earlier arrival first
    }

    void siftUp(int i) {
        while (i > 0) {
            int parent = (i - 1) / 2;
            if (higherPriority(heap[i], heap[parent])) {
                swap(heap[i], heap[parent]);
                i = parent;
            } else break;
        }
    }

    void siftDown(int i) {
        int n = heap.size();
        while (true) {
            int best = i, l = 2*i+1, r = 2*i+2;
            if (l < n && higherPriority(heap[l], heap[best])) best = l;
            if (r < n && higherPriority(heap[r], heap[best])) best = r;
            if (best == i) break;
            swap(heap[i], heap[best]);
            i = best;
        }
    }

public:
    PriorityQueue() : counter(0) {}

    void enqueue(const string& name, int priority) {
        heap.push_back({name, priority, counter++});
        siftUp(heap.size() - 1);
        cout << "  Registered: " << name << " (priority " << priority << ")\n";
    }

    Patient dequeue() {
        if (heap.empty()) { cout << "  [PriorityQueue] EMPTY\n"; return {"", -1, -1}; }
        Patient top = heap[0];
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) siftDown(0);
        cout << "  Served: " << top.name << " (priority " << top.priority << ")\n";
        return top;
    }

    bool isEmpty() const { return heap.empty(); }
};

// ------------------------------------------------------------
// 4. STACK (Problem 4: Undo button)
//    Array-based stack with push/pop/peek/isEmpty/isFull.
// ------------------------------------------------------------
class ActionStack {
    static const int CAP = 10;   // "undo the last 10 actions only"
    string data[CAP];
    int top;
public:
    ActionStack() : top(-1) {}

    bool isEmpty() const { return top == -1; }
    bool isFull()  const { return top == CAP - 1; }

    void push(const string& action) {
        if (isFull()) { cout << "  [Stack] FULL (cannot push)\n"; return; }
        data[++top] = action;
        cout << "  Pushed: " << action << "\n";
    }

    string pop() {
        if (isEmpty()) { cout << "  [Stack] EMPTY (nothing to undo)\n"; return ""; }
        string a = data[top--];
        cout << "  Undo (popped): " << a << "\n";
        return a;
    }

    string peek() const { return isEmpty() ? "" : data[top]; }

    void display() const {
        cout << "  Stack (bottom->top): ";
        if (isEmpty()) { cout << "(empty)\n"; return; }
        for (int i = 0; i <= top; i++) cout << data[i] << " ";
        cout << "\n";
    }
};

// ------------------------------------------------------------
// 5. INFIX -> POSTFIX + EVALUATION (Problem 5: bill)
//    Supports + - * / and integer operands.
// ------------------------------------------------------------
class ExpressionEvaluator {
    static int precedence(char op) {
        if (op == '+' || op == '-') return 1;
        if (op == '*' || op == '/') return 2;
        return 0;
    }

public:
    // Convert infix (single-char operators, multi-digit numbers) to postfix
    static string infixToPostfix(const string& infix) {
        vector<char> opStack;
        string output;
        for (size_t i = 0; i < infix.size(); ) {
            char c = infix[i];
            if (isspace(c)) { i++; continue; }

            // multi-digit number
            if (isdigit(c)) {
                while (i < infix.size() && isdigit(infix[i])) output += infix[i++];
                output += ' ';
                continue;
            }

            if (c == '(') { opStack.push_back(c); }
            else if (c == ')') {
                while (!opStack.empty() && opStack.back() != '(') {
                    output += opStack.back(); output += ' ';
                    opStack.pop_back();
                }
                if (!opStack.empty()) opStack.pop_back(); // remove '('
            }
            else { // operator
                while (!opStack.empty() && opStack.back() != '(' &&
                       precedence(opStack.back()) >= precedence(c)) {
                    output += opStack.back(); output += ' ';
                    opStack.pop_back();
                }
                opStack.push_back(c);
            }
            i++;
        }
        while (!opStack.empty()) { output += opStack.back(); output += ' '; opStack.pop_back(); }
        return output;
    }

    // Evaluate a postfix expression (numbers separated by spaces)
    static int evaluatePostfix(const string& postfix) {
        vector<int> valStack;
        size_t i = 0;
        while (i < postfix.size()) {
            if (isspace(postfix[i])) { i++; continue; }

            if (isdigit(postfix[i])) {
                int num = 0;
                while (i < postfix.size() && isdigit(postfix[i])) num = num*10 + (postfix[i++]-'0');
                valStack.push_back(num);
            } else {
                char op = postfix[i++];
                int b = valStack.back(); valStack.pop_back();
                int a = valStack.back(); valStack.pop_back();
                int r = 0;
                if (op == '+') r = a + b;
                else if (op == '-') r = a - b;
                else if (op == '*') r = a * b;
                else if (op == '/') r = a / b;
                valStack.push_back(r);
            }
        }
        return valStack.back();
    }
};

// ------------------------------------------------------------
// 6. SORTING (Problem 6: daily report)
// ------------------------------------------------------------
class Sorters {
public:
    static void bubbleSort(vector<int>& a) {
        int n = a.size();
        for (int i = 0; i < n-1; i++) {
            bool swapped = false;
            for (int j = 0; j < n-1-i; j++) {
                if (a[j] > a[j+1]) { swap(a[j], a[j+1]); swapped = true; }
            }
            if (!swapped) break;
        }
    }

    static void selectionSort(vector<int>& a) {
        int n = a.size();
        for (int i = 0; i < n-1; i++) {
            int minIdx = i;
            for (int j = i+1; j < n; j++)
                if (a[j] < a[minIdx]) minIdx = j;
            swap(a[i], a[minIdx]);
        }
    }

    static void insertionSort(vector<int>& a) {
        int n = a.size();
        for (int i = 1; i < n; i++) {
            int key = a[i], j = i - 1;
            while (j >= 0 && a[j] > key) { a[j+1] = a[j]; j--; }
            a[j+1] = key;
        }
    }

    static void print(const vector<int>& a) {
        for (int x : a) cout << x << " ";
        cout << "\n";
    }
};

// ------------------------------------------------------------
// DEMO
// ------------------------------------------------------------
int main() {
    cout << "===== CASE STUDY 1: HOSPITAL ER SYSTEM =====\n\n";

    // Problem 1: Linear Queue
    cout << "--- Problem 1: Linear Queue (FIFO) ---\n";
    LinearQueue lq;
    lq.enqueue("Ali"); lq.enqueue("Sara"); lq.enqueue("Bilal");
    lq.display();
    lq.dequeue(); lq.dequeue(); lq.dequeue();
    lq.display();
    cout << "\n";

    // Problem 2: Circular Queue
    cout << "--- Problem 2: Circular Queue (5-place screen) ---\n";
    CircularQueue cq;
    for (int i = 0; i < 5; i++) cq.enqueue("P" + to_string(i));
    cq.display();
    cq.dequeue(); cq.dequeue();
    cq.enqueue("New");
    cq.display();
    cout << "\n";

    // Problem 3: Priority Queue
    cout << "--- Problem 3: Priority Queue (urgent first) ---\n";
    PriorityQueue pq;
    pq.enqueue("Sara", 3);
    pq.enqueue("Ahmed", 1);
    pq.enqueue("Bilal", 2);
    pq.enqueue("Zoya", 3);
    while (!pq.isEmpty()) pq.dequeue();
    cout << "\n";

    // Problem 4: Stack (Undo)
    cout << "--- Problem 4: Stack Undo ---\n";
    ActionStack st;
    st.push("Name=Ali");
    st.push("Age=45");
    st.push("Disease=Fever");
    st.display();
    st.pop();
    st.pop();
    st.display();
    cout << "\n";

    // Problem 5: Infix -> Postfix -> Evaluate
    cout << "--- Problem 5: Bill Calculation ---\n";
    string infix = "500 + 200 * 3";
    string postfix = ExpressionEvaluator::infixToPostfix(infix);
    cout << "  Infix  : " << infix << "\n";
    cout << "  Postfix: " << postfix << "\n";
    cout << "  Bill   : $" << ExpressionEvaluator::evaluatePostfix(postfix) << "\n";
    cout << "  (Test: 100 + 50 * 2 -> "
         << ExpressionEvaluator::evaluatePostfix(
                ExpressionEvaluator::infixToPostfix("100 + 50 * 2")) << ")\n\n";

    // Problem 6: Sorting
    cout << "--- Problem 6: Sorting waiting times ---\n";
    vector<int> base = {30, 10, 25, 5, 15};

    vector<int> a = base; Sorters::bubbleSort(a);
    cout << "  Bubble    : "; Sorters::print(a);

    a = base; Sorters::selectionSort(a);
    cout << "  Selection : "; Sorters::print(a);

    a = {5, 10, 15, 25, 30};
    a.push_back(20); Sorters::insertionSort(a);
    cout << "  Insertion (new patient 20): "; Sorters::print(a);

    return 0;
}

#include <iostream>
#include <chrono>
#include <cctype>
using namespace std;

const int MAX = 1000;

// SZOVEG TISZTITASA
int cleanWord(char input[], char output[]) {
    int j = 0;

    for (int i = 0; input[i] != '\0'; i++) {
        unsigned char c = input[i];

        if (isalnum(c)) {
            output[j] = tolower(c);
            j++;
        }
    }

    output[j] = '\0';
    return j;
}

// A: STATIKUS VEREM
struct StaticStack {
    char data[MAX];
    int top = -1;

    void push(char c) {
        data[++top] = c;
    }

    char pop() {
        return data[top--];
    }
};

// DINAMIKUS SOR
struct QueueNode {
    char data;
    QueueNode* next;
};

struct DynamicQueue {
    QueueNode* front = nullptr;
    QueueNode* rear = nullptr;

    void enqueue(char c) {
        QueueNode* n = new QueueNode{c, nullptr};

        if (rear == nullptr) {
            front = rear = n;
        } else {
            rear->next = n;
            rear = n;
        }
    }

    char dequeue() {
        QueueNode* temp = front;
        char c = temp->data;

        front = front->next;

        if (front == nullptr)
            rear = nullptr;

        delete temp;
        return c;
    }
};

// B: DINAMIKUS VEREM
struct StackNode {
    char data;
    StackNode* next;
};

struct DynamicStack {
    StackNode* top = nullptr;

    void push(char c) {
        top = new StackNode{c, top};
    }

    char pop() {
        StackNode* temp = top;
        char c = temp->data;

        top = top->next;
        delete temp;

        return c;
    }

    void clear() {
        while (top != nullptr)
            pop();
    }
};

// STATIKUS SOR
struct StaticQueue {
    char data[MAX];
    int front = 0;
    int rear = 0;
    int count = 0;

    void enqueue(char c) {
        data[rear] = c;
        rear = (rear + 1) % MAX;
        count++;
    }

    char dequeue() {
        char c = data[front];
        front = (front + 1) % MAX;
        count--;
        return c;
    }
};

// A VALTOZAT
bool methodA(char word[], int n) {
    StaticStack s;
    DynamicQueue q;

    for (int i = 0; i < n; i++) {
        s.push(word[i]);
        q.enqueue(word[i]);
    }

    bool result = true;

    for (int i = 0; i < n; i++) {
        if (s.pop() != q.dequeue())
            result = false;
    }

    return result;
}

// B VALTOZAT
bool methodB(char word[], int n) {
    DynamicStack s;
    StaticQueue q;

    for (int i = 0; i < n; i++) {
        s.push(word[i]);
        q.enqueue(word[i]);
    }

    bool result = true;

    for (int i = 0; i < n; i++) {
        if (s.pop() != q.dequeue())
            result = false;
    }

    s.clear();
    return result;
}

// EXTRA: DUPLAN LANCOLT MATRIX
struct MatrixNode {
    char data;
    MatrixNode* left = nullptr;
    MatrixNode* right = nullptr;
    MatrixNode* up = nullptr;
    MatrixNode* down = nullptr;
};

bool matrixPalindrome(char word[], int n) {
    if (n < 9)
        return false;

    MatrixNode* m[3][3] = {};

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            m[i][j] = new MatrixNode;
            m[i][j]->data = word[i * 3 + j];
        }
    }

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (j > 0) m[i][j]->left = m[i][j-1];
            if (j < 2) m[i][j]->right = m[i][j+1];
            if (i > 0) m[i][j]->up = m[i-1][j];
            if (i < 2) m[i][j]->down = m[i+1][j];
        }
    }

    bool result = true;

    // Sorok ellenorzese
    for (int i = 0; i < 3; i++) {
        if (m[i][0]->data != m[i][2]->data)
            result = false;
    }

    // Oszlopok ellenorzese
    for (int j = 0; j < 3; j++) {
        if (m[0][j]->data != m[2][j]->data)
            result = false;
    }

    // Memoria felszabaditasa
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            delete m[i][j];
        }
    }

    return result;
}

int main() {
    char input[MAX];
    char word[MAX];

    cout << "Adj meg egy szot: ";
    cin.getline(input, MAX);

    int n = cleanWord(input, word);

    if (n == 0) {
        cout << "Ures bemenet!" << endl;
        return 0;
    }

    auto start = chrono::high_resolution_clock::now();
    bool a = methodA(word, n);
    auto end = chrono::high_resolution_clock::now();

    double timeA = chrono::duration<double, milli>(end-start).count();

    start = chrono::high_resolution_clock::now();
    bool b = methodB(word, n);
    end = chrono::high_resolution_clock::now();

    double timeB = chrono::duration<double, milli>(end-start).count();

    start = chrono::high_resolution_clock::now();
    bool extra = matrixPalindrome(word, n);
    end = chrono::high_resolution_clock::now();

    double timeExtra = chrono::duration<double, milli>(end-start).count();

    cout << "\nA) Statikus verem + Dinamikus sor: "
         << (a ? "Palindrom" : "Nem palindrom")
         << " | Ido: " << timeA << " ms" << endl;

    cout << "B) Dinamikus verem + Statikus sor: "
         << (b ? "Palindrom" : "Nem palindrom")
         << " | Ido: " << timeB << " ms" << endl;

    cout << "Extra (3x3 matrix): "
         << (extra ? "Palindrom" : "Nem palindrom")
         << " | Ido: " << timeExtra << " ms" << endl;

    return 0;
}

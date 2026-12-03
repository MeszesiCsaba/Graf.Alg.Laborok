
import time
import string

MAX = 1000

# SZOVEG TISZTITASA
def clean_word(text):
    result = ""

    for c in text:
        if c.isalnum():
            result += c.lower()

    return result


# A: STATIKUS VEREM
class StaticStack:
    def __init__(self):
        self.data = [None] * MAX
        self.top = -1

    def push(self, c):
        self.top += 1
        self.data[self.top] = c

    def pop(self):
        c = self.data[self.top]
        self.top -= 1
        return c


# DINAMIKUS SOR
class QueueNode:
    def __init__(self, data):
        self.data = data
        self.next = None


class DynamicQueue:
    def __init__(self):
        self.front = None
        self.rear = None

    def enqueue(self, c):
        node = QueueNode(c)

        if self.rear is None:
            self.front = node
            self.rear = node
        else:
            self.rear.next = node
            self.rear = node

    def dequeue(self):
        temp = self.front
        c = temp.data

        self.front = self.front.next

        if self.front is None:
            self.rear = None

        return c


# B: DINAMIKUS VEREM
class DynamicStack:
    def __init__(self):
        self.top = None

    def push(self, c):
        node = QueueNode(c)
        node.next = self.top
        self.top = node

    def pop(self):
        temp = self.top
        c = temp.data
        self.top = self.top.next
        return c


# STATIKUS SOR
class StaticQueue:
    def __init__(self):
        self.data = [None] * MAX
        self.front = 0
        self.rear = 0
        self.count = 0

    def enqueue(self, c):
        self.data[self.rear] = c
        self.rear = (self.rear + 1) % MAX
        self.count += 1

    def dequeue(self):
        c = self.data[self.front]
        self.front = (self.front + 1) % MAX
        self.count -= 1
        return c


# A VALTOZAT
def method_a(word):
    stack = StaticStack()
    queue = DynamicQueue()

    for c in word:
        stack.push(c)
        queue.enqueue(c)

    result = True

    for i in range(len(word)):
        if stack.pop() != queue.dequeue():
            result = False

    return result


# B VALTOZAT
def method_b(word):
    stack = DynamicStack()
    queue = StaticQueue()

    for c in word:
        stack.push(c)
        queue.enqueue(c)

    result = True

    for i in range(len(word)):
        if stack.pop() != queue.dequeue():
            result = False

    return result


# EXTRA: DUPLAN LANCOLT MATRIX
class MatrixNode:
    def __init__(self, data):
        self.data = data
        self.left = None
        self.right = None
        self.up = None
        self.down = None


def matrix_palindrome(word):
    if len(word) < 9:
        return None

    matrix = []

    # 3x3 matrix letrehozasa
    for i in range(3):
        row = []

        for j in range(3):
            row.append(MatrixNode(word[i * 3 + j]))

        matrix.append(row)

    # Kapcsolatok kialakitasa
    for i in range(3):
        for j in range(3):
            if j > 0:
                matrix[i][j].left = matrix[i][j-1]

            if j < 2:
                matrix[i][j].right = matrix[i][j+1]

            if i > 0:
                matrix[i][j].up = matrix[i-1][j]

            if i < 2:
                matrix[i][j].down = matrix[i+1][j]

    result = True

    # Sorok ellenorzese
    for i in range(3):
        if matrix[i][0].data != matrix[i][2].data:
            result = False

    # Oszlopok ellenorzese
    for j in range(3):
        if matrix[0][j].data != matrix[2][j].data:
            result = False

    return result


# FO PROGRAM
text = input("Adj meg egy szot: ")
word = clean_word(text)

if len(word) == 0:
    print("Ures bemenet!")

elif len(word) > MAX:
    print("Tul hosszu a bemenet!")

else:
    # A valtozat merese
    start = time.perf_counter()
    a = method_a(word)
    end = time.perf_counter()
    time_a = (end - start) * 1000

    # B valtozat merese
    start = time.perf_counter()
    b = method_b(word)
    end = time.perf_counter()
    time_b = (end - start) * 1000

    # Extra merese
    start = time.perf_counter()
    extra = matrix_palindrome(word)
    end = time.perf_counter()
    time_extra = (end - start) * 1000

    print("\nA) Statikus verem + Dinamikus sor:",
          "Palindrom" if a else "Nem palindrom",
          "| Ido:", round(time_a, 5), "ms")

    print("B) Dinamikus verem + Statikus sor:",
          "Palindrom" if b else "Nem palindrom",
          "| Ido:", round(time_b, 5), "ms")

    if extra is None:
        print("Extra (3x3 matrix): Legalabb 9 karakter szukseges")
    else:
        print("Extra (3x3 matrix):",
              "Palindrom" if extra else "Nem palindrom",
              "| Ido:", round(time_extra, 5), "ms")

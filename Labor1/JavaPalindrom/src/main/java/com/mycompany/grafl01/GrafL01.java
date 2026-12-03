package com.mycompany.grafl01;

import java.util.Scanner;

public class GrafL01 {

    // STATIKUS VEREM
    static final int MAX = 1000;

    static class Stack {
        char[] data = new char[MAX];
        int top = -1;

        void push(char c) {
            if (top < MAX - 1) {
                top++;
                data[top] = c;
            }
        }

        char pop() {
            char c = data[top];
            top--;
            return c;
        }
    }

    // DINAMIKUS SOR
    static class Node {
        char data;
        Node next;

        Node(char data) {
            this.data = data;
            this.next = null;
        }
    }

    static class Queue {
        Node front = null;
        Node rear = null;

        void enqueue(char c) {
            Node newNode = new Node(c);

            if (rear == null) {
                front = newNode;
                rear = newNode;
            } else {
                rear.next = newNode;
                rear = newNode;
            }
        }

        char dequeue() {
            Node temp = front;
            char c = temp.data;

            front = front.next;

            if (front == null) {
                rear = null;
            }

            return c;
        }
    }

    // FO PROGRAM
    public static void main(String[] args) {

        Scanner scanner = new Scanner(System.in);

        System.out.print("Adj meg egy szot: ");
        String word = scanner.nextLine();

        if (word.length() > MAX) {
            System.out.println("Tul hosszu a szo!");
            scanner.close();
            return;
        }

        Stack stack = new Stack();
        Queue queue = new Queue();

        // IDOMERES KEZDETE
        long start = System.nanoTime();

        // Karakterek betoltese
        for (int i = 0; i < word.length(); i++) {
            stack.push(word.charAt(i));
            queue.enqueue(word.charAt(i));
        }

        boolean palindrome = true;

        // Karakterek osszehasonlitasa
        for (int i = 0; i < word.length(); i++) {

            char a = stack.pop();
            char b = queue.dequeue();

            if (a != b) {
                palindrome = false;
            }
        }

        // IDOMERES VEGE
        long end = System.nanoTime();

        double duration = (end - start) / 1_000_000.0;

        // EREDMENY
        if (palindrome) {
            System.out.println("Palindrom!");
        } else {
            System.out.println("Nem palindrom!");
        }

        System.out.println("Futasi ido: " + duration + " ms");

        scanner.close();
    }
}

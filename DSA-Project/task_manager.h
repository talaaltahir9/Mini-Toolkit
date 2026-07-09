#ifndef TASK_MANAGER_H
#define TASK_MANAGER_H

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <utility>
#include <limits>
using namespace std;

// Task class
class Task {
public:
    int id;
    string description;
    int priority;
    bool completed;
    Task(int id, const string& description, int priority)
        : id(id), description(description), priority(priority), completed(false) {}
};

// LinkedList class for managing tasks
class LinkedList {
private:
    struct Node {
        Task task;
        Node* next;
        Node(const Task& task) : task(task), next(nullptr) {}
    };
    Node* head;

public:
    LinkedList() : head(nullptr) {}
    ~LinkedList() { clear(); }
    void add(const Task& task);
    void remove(int id);
    void markCompleted(int id);
    Task* find(int id) const;
    void print() const;
private:
    void clear();
};

// Stack class for undo functionality
class Stack {
private:
    vector<pair<Task, string>> tasks;
public:
    void push(const Task& task, const string& action);
    pair<Task, string> pop();
    bool isEmpty() const;
};

// Queue class for first-come, first-served tasks
class Queue {
private:
    queue<Task> tasks;
public:
    void enqueue(const Task& task);
    Task dequeue();
    bool isEmpty() const;
};

// Binary Search Tree (BST) for efficient task search
class BST {
private:
    struct Node {
        Task task;
        Node* left;
        Node* right;
        Node(const Task& task) : task(task), left(nullptr), right(nullptr) {}
    };
    Node* root;
    Node* minValueNode(Node* node);
    Node* removeHelper(Node* curr, int id);
    Task* searchHelper(Node* curr, int id) const;
    void insertHelper(Node*& curr, const Task& task); // Add this declaration
    void clear(Node* curr);

public:
    BST() : root(nullptr) {}
    ~BST() { clear(); }
    void insert(const Task& task);
    void remove(int id);
    Task* search(int id) const;
    void clear();
};


// TaskManager class for managing tasks
class TaskManager {
private:
    LinkedList tasks;
    BST taskSearchTree;
    Stack undoStack;

public:
    void addTask(const string& description, int priority);
    void removeTask(int id);
    void markCompleted(int id);
    void undo();
    void printTasks() const;
    Task* findTask(int id) const;
    void startTaskOrganizer();  // Entry point for task organizer
};

#endif // TASK_MANAGER_H

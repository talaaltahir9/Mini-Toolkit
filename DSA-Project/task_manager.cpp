#include "task_manager.h"
#include<windows.h>
#undef max
// Implementation of LinkedList methods
void LinkedList::add(const Task& task) {
    Node* new_node = new Node(task);
    if (head == nullptr) {
        head = new_node;
    }
    else {
        Node* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = new_node;
    }
}

void LinkedList::remove(int id) {
    if (head == nullptr) {
        cout << "Task with ID " << id << " not found ( list is empty )." << endl;
    }
    Node* current = head;
    Node* prev = nullptr;
    while (current != nullptr && current->task.id != id) {
        prev = current;
        current = current->next;
    }
    if (current == nullptr) return; // Task not found
    if (prev == nullptr) {
        head = current->next; // Remove head
    }
    else {
        prev->next = current->next;
    }
    delete current;
}

void LinkedList::markCompleted(int id) {
    Node* current = head;
    while (current != nullptr && current->task.id != id) {
        current = current->next;
    }
    if (current != nullptr) {
        current->task.completed = true;
    }
}

Task* LinkedList::find(int id) const {
    Node* current = head;
    while (current != nullptr && current->task.id != id) {
        current = current->next;
    }
    return current != nullptr ? &current->task : nullptr;
}

void LinkedList::print() const {
    if (head == NULL)
    {
        MessageBoxA(NULL, "No Tasks to print!", "Error", MB_OK);
    }

    else
    {
        cout << "Tasks :- \n\n";
        Node* current = head;
        while (current != nullptr) {
            cout << "ID: " << current->task.id
                << ", Description: " << current->task.description
                << ", Priority: " << current->task.priority
                << ", Completed: " << (current->task.completed ? "Yes" : "No") << endl << endl;
            current = current->next;
        }
    }
    
}




void LinkedList::clear() {

    Node* current = head;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head = nullptr;
}


// Implementation of Stack methods
void Stack::push(const Task& task, const string& action) {
    tasks.push_back(make_pair(task, action));
}

pair<Task, string> Stack::pop() {
    if (isEmpty()) {
        throw runtime_error("Stack underflow");
    }
    auto top = tasks.back();
    tasks.pop_back();
    return top;
}

bool Stack::isEmpty() const {
    return tasks.empty();
}

// Implementation of Queue methods
void Queue::enqueue(const Task& task) {
    tasks.push(task);
}

Task Queue::dequeue() {
    if (isEmpty()) {
        throw runtime_error("Queue underflow");
    }
    Task front = tasks.front();
    tasks.pop();
    return front;
}

bool Queue::isEmpty() const {
    return tasks.empty();
}

// Implementation of BST methods
void BST::insert(const Task& task) {
    insertHelper(root, task);
}

void BST::insertHelper(Node*& curr, const Task& task) {
    if (curr == nullptr) {
        curr = new Node(task);
        return;
    }
    if (task.id < curr->task.id) {
        insertHelper(curr->left, task);
    }
    else {
        insertHelper(curr->right, task);
    }
}


void BST::remove(int id) {
    root = removeHelper(root, id);
}

BST::Node* BST::removeHelper(Node* curr, int id) {
    if (curr == nullptr) return curr;
    if (id < curr->task.id) {
        curr->left = removeHelper(curr->left, id);
    }
    else if (id > curr->task.id) {
        curr->right = removeHelper(curr->right, id);
    }
    else {
        if (curr->left == nullptr) {
            Node* temp = curr->right;
            delete curr;
            return temp;
        }
        else if (curr->right == nullptr) {
            Node* temp = curr->left;
            delete curr;
            return temp;
        }
        Node* temp = minValueNode(curr->right);
        curr->task = temp->task;
        curr->right = removeHelper(curr->right, temp->task.id);
    }
    return curr;
}

BST::Node* BST::minValueNode(Node* node) {
    Node* current = node;
    while (current && current->left != nullptr)
        current = current->left;
    return current;
}

Task* BST::search(int id) const {
    return searchHelper(root, id);
}

Task* BST::searchHelper(Node* curr, int id) const {
    if (curr == nullptr) return nullptr;
    if (id == curr->task.id) {
        return &curr->task;
    }
    else if (id < curr->task.id) {
        return searchHelper(curr->left, id);
    }
    else {
        return searchHelper(curr->right, id);
    }
}

void BST::clear(Node* curr) {
    if (curr == nullptr) return;
    clear(curr->left);
    clear(curr->right);
    delete curr;
}

void BST::clear() {
    clear(root);
    root = nullptr;
}

// Implementation of TaskManager methods
void TaskManager::addTask(const string& description, int priority) {
    if (description.empty()) {
        MessageBoxA(NULL, "Task description cannot be empty!", "Error", MB_OK);
        return;
    }

    if (cin.fail() || priority <= 0) {
        // Clear the input stream and discard the invalid input
        cin.clear(); // Clear the error flag on cin
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
        MessageBoxA(NULL, "Priority must be a positive integer!", "Error", MB_OK);
        return;
    }

    static int nextId = 1; // Generate unique IDs
    Task newTask(nextId++, description, priority);
    tasks.add(newTask);
    taskSearchTree.insert(newTask);
    undoStack.push(newTask, "add");
    MessageBoxA(NULL, "Task Added Successfully!", "Confirmation", MB_OK);
}



void TaskManager::removeTask(int id) {
    Task* task = tasks.find(id);
    if (task != nullptr) {
        Task taskcopy = *task;
        tasks.remove(id);
        taskSearchTree.remove(id);
        undoStack.push(taskcopy, "remove");
        MessageBoxA(NULL, "Task Removed Successfully!", "Confirmation", MB_OK);
    }
    else {
        MessageBoxA(NULL, "Invalid Task ID!", "Error", MB_OK);

    }
}

void TaskManager::markCompleted(int id) {
    Task* task = tasks.find(id);
    if (task != nullptr) {
        task->completed = true;
        taskSearchTree.search(id)->completed = true;
        undoStack.push(*task, "complete");
        MessageBoxA(NULL, "Task marked as completed", "Success", MB_OK);

    }
    else {
        MessageBoxA(NULL, "Invalid Task ID!", "Error", MB_OK);
    }
}

void TaskManager::undo() {
    if (undoStack.isEmpty()) {
        MessageBoxA(NULL, "No more acrtion to undo!", "Error", MB_OK);

        return;
    }
    try {
        pair<Task, string> undoneTaskAction = undoStack.pop();
        MessageBoxA(NULL, "Action Undone!", "Success", MB_OK);

        
    }
    catch (const runtime_error& e) {
        cout << "Error: " << e.what() << endl;
    }
}


void TaskManager::printTasks() const {
    system("cls");
    tasks.print();
}

Task* TaskManager::findTask(int id) const {
    return taskSearchTree.search(id);
}

void TaskManager::startTaskOrganizer() {
    system("cls");
    int choice;
    do {
        system("color FD");
        cout << "\n\n\n";
        Sleep(50);
        cout << "\t\t\t\t     ================= Task Organizer ================" << endl;
        Sleep(50);
        cout << "\n\n";
        Sleep(50);
        cout << "\t\t  [TASK ORGANIZER MENU]" << endl;
        Sleep(50);
        cout << "\n\n";
        Sleep(50);
        cout << "\t\t |  OPTION    |        DESCRIPTION                  |\n";
        Sleep(50);
        cout << "\t\t ----------------------------------------------------\n";
        Sleep(50);
        cout << "\t\t |    1       |        Add Task                      |\n";
        Sleep(50);
        cout << "\t\t |    2       |        Remove Task                   |\n";
        Sleep(50);
        cout << "\t\t |    3       |        Mark Task Completed           |\n";
        Sleep(50);
        cout << "\t\t |    4       |        Undo                          |\n";
        Sleep(50);
        cout << "\t\t |    5       |        Print Tasks                   |\n";
        Sleep(50);
        cout << "\t\t |    6       |        Find Task                     |\n";
        Sleep(50);
        cout << "\t\t |    0       |        Exit                          |\n";
        Sleep(50);
        cout << "\n";
        cout << "\t\t Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            string description;
            int priority;
            cout << "Enter task description: ";
            cin.ignore();
            getline(cin, description);
            cout << "Enter priority (higher value = higher priority): ";
            cin >> priority;
            addTask(description, priority);
            system("cls");
            break;
        }
        case 2: {
            int id;
            cout << "Enter task ID to remove: ";
            cin >> id;
            removeTask(id);
            system("cls");
            break;
        }
        case 3: {
            int id;
            cout << "Enter task ID to mark completed: ";
            cin >> id;
            markCompleted(id);
            system("cls");
            break;
        }
        case 4:
            undo();
            system("cls");
            break;
        case 5:
            printTasks();
            break;
        case 6: {
            int id;
            cout << "Enter task ID to find: ";
            cin >> id;
            Task* task = findTask(id);
            if (task != nullptr) {
                Sleep(50);
                cout << endl << "ID: " << task->id
                    << ", Description: " << task->description
                    << ", Priority: " << task->priority
                    << ", Completed: " << (task->completed ? "Yes" : "No") << endl << endl;
                system("pause");
                system("cls");
            }
            else {
                MessageBoxA(NULL, "Task Not Found!", "Fail", MB_OK);
                system("cls");
            }
            break;
        }
        case 0:
            cout << "Exiting Task Organizer..." << endl;
            system("pause");
            break;
        default:
            cout << "Invalid choice! Try again.\n";
            system("pause");
            system("cls");
        }
    } while (choice != 0);
}


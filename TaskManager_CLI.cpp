// TaskManager_CLI 
// Compile g++ TaskManager_CLI.cpp -o taskmgr 


#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>
#include <limits>
#include <cctype>

using namespace std;

// Removing whitespace characters like tabs,spaces,newlines.
static inline string ltrim(const string &s){
    size_t start = s.find_first_not_of(" \t\n\r");
    return (start == string::npos) ? string("") : s.substr(start);
}

static inline string rtrim(const string &s){
    size_t end = s.find_last_not_of(" \t\n\r");
    return (end == string::npos) ? string("") : s.substr(0, end+1);
}

static inline string trim(const string &s){
    return rtrim(ltrim(s));
}


// ------Task Class------

class Task{

    private:
    // Data
    int id;
    string title;
    string dueDate;
    int priority;
    bool completed;

    public:
    
    Task() : id(0), title(""), dueDate(""), priority(3), completed(false) {}

    Task(int id, const string& title, const string& dueDate, int priority, bool completed) {
        this->id = id;
        this->title = title;
        this->dueDate = dueDate;
        this->priority = priority;
        this->completed = completed;
    }

    // Preferred camelCase accessor used across the codebase
    int getId() const { return id; }
    // keep original name as alias for compatibility
    int getID() const { return getId(); }
    string getTitle() const { return title; }
    string getDueDate() const { return dueDate; }
    int getPriority() const { return priority; }
    bool isCompleted() const { return completed; }


    void markComplete() { completed = true; }


    // Prints the task details (Display Functions)

    void display() const{
        cout << left
             << setw(5) << id
             << setw(30) <<
                (title.size()> 28
                 ? title.substr(0,27) + "..."
                 : title)
            << setw(12) << dueDate
            << setw(10) <<
                (priority == 1 ? "High" : (priority == 2 ? "Med" : "Low"))
            << setw(12) << (completed ? "Yes" : "No")
            << "\n";
    }



 // CSV serialization: id,title,dueDate,priority,completed
    string serialize() const {
        
        string safeTitle = title;
        for (char &c : safeTitle) if (c == ',') c = ';';
        return to_string(id) + "," + safeTitle + "," + dueDate + "," + to_string(priority) + "," + (completed?"1":"0");
    }

    static Task deserialize(const string& line) {
        vector<string> parts;
        string cur;
        stringstream ss(line);
        while (getline(ss, cur, ',')) parts.push_back(cur);

        int id = 0; string title = ""; string due = ""; int pr = 3; bool comp=false;
        if (parts.size() >= 5){
            try { id = stoi(trim(parts[0])); } catch(...) { id = 0; }
            title = trim(parts[1]);
            due = trim(parts[2]);
            try { pr = stoi(trim(parts[3])); } catch(...) { pr = 3; }
            comp = (trim(parts[4]) == "1");
        }
        return Task(id, title, due, pr, comp);
    }
};


// ---------- TaskManager class ----------
class TaskManager {
private:
    vector<Task> tasks;
    int nextId = 1;
    const string dataFile = "tasks.csv";

    void updateNextId(){
        int mx = 0;
        for (const auto &t : tasks) if (t.getId() > mx) mx = t.getId();
        nextId = mx + 1;
    }

public:
    TaskManager(){ loadFromFile(); }

    void loadFromFile(){
        tasks.clear();
        ifstream fin(dataFile);
        if (!fin) return; // no file yet
        string line;
        while (getline(fin, line)){
            line = trim(line);
            if (line.empty()) continue;
            Task t = Task::deserialize(line);
            if (t.getId() > 0) tasks.push_back(t);
        }
        fin.close();
        updateNextId();
    }

    void saveToFile() const{
        ofstream fout(dataFile, ios::trunc);
        for (const auto &t : tasks) fout << t.serialize() << "\n";
        fout.close();
    }

    void addTask(){
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string title, due;
        int pr;
        cout << "Enter title: "; getline(cin, title);
        cout << "Enter due date (YYYY-MM-DD): "; getline(cin, due);
        cout << "Enter priority (1=High,2=Med,3=Low): ";
        while (!(cin >> pr) || pr < 1 || pr > 3) {
            cout << "Invalid priority. Enter 1, 2, or 3: ";
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        Task t(nextId++, trim(title), trim(due), pr, false);
        tasks.push_back(t);
        cout << "\n✅ Task added successfully! (ID=" << t.getId() << ")\n";
    }

    void viewAll() const{
        if (tasks.empty()) { cout << "No tasks found.\n"; return; }
        cout << left << setw(5) << "ID" << setw(30) << "Title" << setw(12) << "Due Date" << setw(10) << "Priority" << setw(12) << "Completed" << "\n";
        cout << string(70, '-') << "\n";
        for (const auto &t : tasks) t.display();
    }

    void markTaskComplete(){
        cout << "Enter Task ID to mark complete: "; int id; if (!(cin >> id)) { cout << "Invalid input\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); return; }
        bool found=false;
        for (auto &t : tasks){
            if (t.getId() == id){
                if (t.isCompleted()) cout << "Task already completed.\n";
                else { t.markComplete(); cout << "Marked complete.\n"; }
                found=true; break;
            }
        }
        if (!found) cout << "Task ID not found.\n";
    }

    void deleteTask(){
        cout << "Enter Task ID to delete: "; int id; if (!(cin >> id)) { cout << "Invalid input\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); return; }
        auto it = remove_if(tasks.begin(), tasks.end(), [id](const Task &t){ return t.getId() == id; });
        if (it != tasks.end()){ tasks.erase(it, tasks.end()); cout << "Task deleted.\n"; }
        else cout << "Task ID not found.\n";
    }

    void filterByCategory() const{
        // Treat 'category' as keyword inside title
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter keyword to search in title: "; string kw; getline(cin, kw);
        kw = trim(kw);
        vector<Task> res;
        for (const auto &t : tasks){
            string title = t.getTitle();
            string titleLow = title; string kwLow = kw;
            transform(titleLow.begin(), titleLow.end(), titleLow.begin(), ::tolower);
            transform(kwLow.begin(), kwLow.end(), kwLow.begin(), ::tolower);
            if (!kwLow.empty() && titleLow.find(kwLow) != string::npos) res.push_back(t);
        }
        if (res.empty()) { cout << "No matching tasks.\n"; return; }
        cout << "Matching tasks:\n";
        cout << left << setw(5) << "ID" << setw(30) << "Title" << setw(12) << "Due Date" << setw(10) << "Priority" << setw(12) << "Completed" << "\n";
        cout << string(70, '-') << "\n";
        for (const auto &t : res) t.display();
    }

    void viewSummary() const{
        int completedCount = 0;
        for (const auto &t : tasks){ if (t.isCompleted()) completedCount++; }
        cout << "Total tasks: " << tasks.size() << "\n";
        cout << "Completed tasks: " << completedCount << "\n";
    }

    void sortByPriority(){
        sort(const_cast<vector<Task>&>(tasks).begin(), const_cast<vector<Task>&>(tasks).end(), [](const Task &a, const Task &b){
            if (a.getPriority() != b.getPriority()) return a.getPriority() < b.getPriority();
            return a.getDueDate() < b.getDueDate();
        });
        cout << "Tasks sorted by priority (High->Low)\n";
    }
};


// ---------- Main menu ----------
int main(){
    TaskManager mgr;
    while (true){
        cout << "\n====== TASK MANAGER ======\n";
        cout << "1. Add Task\n2. View All Tasks\n3. Mark Complete\n4. Delete Task\n5. Search Tasks (keyword)\n6. View Summary\n7. Sort by Priority\n8. Save & Exit" << endl;
        cout << "Enter your choice: ";
        int ch; if (!(cin >> ch)) { cout << "Invalid input. Please enter a number.\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); continue; }
        switch (ch){
            case 1: mgr.addTask(); break;
            case 2: mgr.viewAll(); break;
            case 3: mgr.markTaskComplete(); break;
            case 4: mgr.deleteTask(); break;
            case 5: mgr.filterByCategory(); break;
            case 6: mgr.viewSummary(); break;
            case 7: mgr.sortByPriority(); break;
            case 8: mgr.saveToFile(); cout << "Saved. Exiting...\n"; return 0;
            default: cout << "Invalid choice. Try again.\n";
        }
    }
    return 0;
}
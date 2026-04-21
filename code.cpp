#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <set>

using namespace std;

struct Student {
    string name;
    char gender;
    int scores[9];
    int avg_score;
    int current_rank;

    void calculate_avg() {
        int sum = 0;
        for (int i = 0; i < 9; ++i) {
            sum += scores[i];
        }
        avg_score = sum / 9;
    }
};

vector<Student> all_students;
unordered_map<string, int> name_to_index;

struct Comparator {
    bool operator()(int i, int j) const {
        if (i == j) return false;
        const Student& a = all_students[i];
        const Student& b = all_students[j];
        if (a.avg_score != b.avg_score) return a.avg_score > b.avg_score;
        for (int k = 0; k < 9; ++k) {
            if (a.scores[k] != b.scores[k]) return a.scores[k] > b.scores[k];
        }
        return a.name < b.name;
    }
};

set<int, Comparator> pending_ranking_set;
vector<int> current_ranking;
bool started = false;
bool dirty = false;

void add_student() {
    string name;
    char gender;
    int class_id;
    int scores[9];
    cin >> name >> gender >> class_id;
    for (int i = 0; i < 9; ++i) cin >> scores[i];

    if (started) {
        cout << "[Error]Cannot add student now.\n";
        return;
    }
    if (name_to_index.find(name) != name_to_index.end()) {
        cout << "[Error]Add failed.\n";
        return;
    }

    int index = all_students.size();
    all_students.emplace_back();
    Student& s = all_students.back();
    s.name = name;
    s.gender = gender;
    for (int i = 0; i < 9; ++i) s.scores[i] = scores[i];
    s.calculate_avg();
    s.current_rank = -1;
    name_to_index[name] = index;
}

void flush_ranking() {
    if (!dirty && !current_ranking.empty()) return;
    int r = 1;
    for (int idx : pending_ranking_set) {
        current_ranking[r - 1] = idx;
        all_students[idx].current_rank = r;
        r++;
    }
    dirty = false;
}

void start_statistics() {
    started = true;
    current_ranking.resize(all_students.size());
    for (int i = 0; i < (int)all_students.size(); ++i) {
        pending_ranking_set.insert(i);
    }
    dirty = true;
    flush_ranking();
}

void update_score() {
    string name;
    int code, score;
    cin >> name >> code >> score;

    auto it = name_to_index.find(name);
    if (it == name_to_index.end()) {
        cout << "[Error]Update failed.\n";
        return;
    }

    int index = it->second;
    pending_ranking_set.erase(index);
    all_students[index].scores[code] = score;
    all_students[index].calculate_avg();
    pending_ranking_set.insert(index);
    dirty = true;
}

void print_list() {
    for (int i = 0; i < (int)current_ranking.size(); ++i) {
        int idx = current_ranking[i];
        const Student& s = all_students[idx];
        cout << i + 1 << " " << s.name << " " << (s.gender == 'M' ? "male" : "female") << " " << s.avg_score << "\n";
    }
}

void query_student() {
    string name;
    cin >> name;
    auto it = name_to_index.find(name);
    if (it == name_to_index.end()) {
        cout << "[Error]Query failed.\n";
        return;
    }
    int index = it->second;
    if (all_students[index].current_rank == -1) {
        cout << "[Error]Query failed.\n";
        return;
    }
    cout << "STUDENT " << name << " NOW AT RANKING " << all_students[index].current_rank << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    all_students.reserve(10001);
    name_to_index.reserve(10001);

    string cmd;
    while (cin >> cmd) {
        if (cmd == "ADD") {
            add_student();
        } else if (cmd == "START") {
            start_statistics();
        } else if (cmd == "UPDATE") {
            update_score();
        } else if (cmd == "FLUSH") {
            flush_ranking();
        } else if (cmd == "PRINTLIST") {
            print_list();
        } else if (cmd == "QUERY") {
            query_student();
        } else if (cmd == "END") {
            break;
        }
    }
    return 0;
}
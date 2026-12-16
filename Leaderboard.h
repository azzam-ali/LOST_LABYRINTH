#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

// ---------------------------------------------------------------
//  Leaderboard.h : best scores, kept in a text file and ordered
//  with MERGE SORT  -  O(n log n) time, O(n) extra space, stable
//  (equal scores keep their old order).
//  File: one entry per line ->  score escaped kills rooms name
// ---------------------------------------------------------------

struct ScoreEntry {
    int score;
    int escaped;        // 1 = got out, 0 = died
    int kills;
    int rooms;
    string name;
    ScoreEntry() { score = 0; escaped = 0; kills = 0; rooms = 0; }
};

class Leaderboard {
    static const int MAX = 100;          // only the best 100 are kept
    ScoreEntry entries[MAX + 1];         // +1 = room for a new score before trimming
    ScoreEntry temp[MAX + 1];            // work space for the merge
    int count;

    // join the sorted halves [lo..mid] and [mid+1..hi], highest score first
    void merge(int lo, int mid, int hi) {
        int i = lo, j = mid + 1, k = lo;
        while (i <= mid && j <= hi) {
            if (entries[i].score >= entries[j].score) temp[k++] = entries[i++];
            else temp[k++] = entries[j++];
        }
        while (i <= mid) temp[k++] = entries[i++];
        while (j <= hi) temp[k++] = entries[j++];
        for (k = lo; k <= hi; k++) entries[k] = temp[k];
    }

    void mergeSort(int lo, int hi) {
        if (lo >= hi) return;
        int mid = lo + (hi - lo) / 2;
        mergeSort(lo, mid);
        mergeSort(mid + 1, hi);
        merge(lo, mid, hi);
    }

    // put at the end, unsorted. If the array fills up, keep only the best 100
    void append(const ScoreEntry& e) {
        entries[count++] = e;
        if (count > MAX) { mergeSort(0, count - 1); count = MAX; }
    }

public:
    Leaderboard() { count = 0; }

    // sorts the new entry into place; anything past the best 100 is dropped
    void add(const ScoreEntry& e) {
        entries[count++] = e;
        mergeSort(0, count - 1);
        if (count > MAX) count = MAX;
    }

    // a missing file just means nobody has played yet. Bad lines are skipped.
    void load(const char* file) {
        count = 0;
        ifstream in(file);
        string line;
        while (getline(in, line)) {
            istringstream row(line);
            ScoreEntry e;
            if (!(row >> e.score >> e.escaped >> e.kills >> e.rooms)) continue;
            getline(row >> ws, e.name);
            if (!e.name.empty() && e.name[e.name.size() - 1] == '\r')
                e.name.erase(e.name.size() - 1);
            if (!e.name.empty()) append(e);
        }
        mergeSort(0, count - 1);        // one sort after reading everything
    }

    bool save(const char* file) {
        ofstream out(file);
        for (int i = 0; i < count; i++)
            out << entries[i].score << " " << entries[i].escaped << " "
                << entries[i].kills << " " << entries[i].rooms << " " << entries[i].name << "\n";
        out.flush();
        return out.good();
    }

    void display(int top = 10) {
        cout << "\n================ LEADERBOARD ================\n";
        if (count == 0) cout << "  No scores yet. Be the first to escape!\n";
        else cout << "  #   Name                  Score   Kills  Rooms  Result\n";
        for (int i = 0; i < count && i < top; i++) {
            cout << "  ";
            cell(to_string(i + 1), 4);
            cell(entries[i].name, 22);
            cell(to_string(entries[i].score), 8);
            cell(to_string(entries[i].kills), 7);
            cell(to_string(entries[i].rooms), 7);
            cout << (entries[i].escaped ? "Escaped" : "Fell") << "\n";
        }
        cout << "=============================================\n";
    }

private:
    // prints text padded with spaces to a fixed width
    void cell(const string& text, int width) {
        cout << text;
        for (int i = (int)text.size(); i < width; i++) cout << ' ';
    }
};

#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

struct Point { int x, y; };

struct USV {
    int id;
    Point pos;
    double battery;
    bool busy;
};

struct Task {
    int id;
    Point target;
    bool assigned;
};

int dist(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void assignTasks(vector<USV>& usvs, vector<Task>& tasks) {
    for (auto& task : tasks) {
        if (task.assigned) continue;

        int best_usv = -1;
        int min_dist = 1e9;

        for (auto& usv : usvs) {
            if (usv.busy || usv.battery < 20) continue;

            int d = dist(usv.pos, task.target);
            if (d < min_dist) {
                min_dist = d;
                best_usv = usv.id;
            }
        }

        if (best_usv != -1) {
            task.assigned = true;
            usvs[best_usv].busy = true;
            cout << "Task " << task.id << " assigned to USV " << best_usv << endl;
        }
    }
}

vector<Point> aStar(Point start, Point goal) {
    vector<Point> path;
    int x = start.x, y = start.y;

    while (x != goal.x || y != goal.y) {
        if (x < goal.x) x++;
        else if (x > goal.x) x--;

        if (y < goal.y) y++;
        else if (y > goal.y) y--;

        path.push_back({x, y});
    }
    return path;
}

int main() {
    vector<USV> usvs = {
        {0, {0,0}, 100, false},
        {1, {5,5}, 80, false},
        {2, {10,10}, 60, false}
    };

    vector<Task> tasks = {
        {0, {2,2}, false},
        {1, {6,6}, false},
        {2, {9,9}, false}
    };

    assignTasks(usvs, tasks);

    auto path = aStar(usvs[0].pos, tasks[0].target);
    cout << "Path for USV 0: ";
    for (auto& p : path) {
        cout << "(" << p.x << "," << p.y << ") ";
    }
    cout << endl;

    return 0;
}

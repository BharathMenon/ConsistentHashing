#include <bits/stdc++.h>
using namespace std;
struct Node {
    string id;
    int weight;

    Node(string i, int w) {
        id = i;
        weight = w;
    }
};

struct Request {
    string id;

    Request(string i) {
        id = i;
    }
};
class ConsistentHashing {
private:
    int pointMultiplier;

    // hash ring: hash value to node id
    map<long long, string> ring;

    // node id to all its virtual points (for removal)
    unordered_map<string, vector<long long>> nodePoints;

    //FNV-1a Hash Function
    long long hashFunc(string s) {
    const long long FNV_OFFSET = 1469598103934665603LL;
    const long long FNV_PRIME  = 1099511628211LL;

    long long hash = FNV_OFFSET;
    for (char c : s) {
        hash ^= c;
        hash *= FNV_PRIME;
    }
    return hash;
}

public:
    ConsistentHashing(int pm) {
        if (pm <= 0) throw invalid_argument("pointMultiplier must be > 0");
        pointMultiplier = pm;
    }

    void addNode(Node node) {
        vector<long long> points;

        for (int i = 0; i < pointMultiplier; i++) {
            for (int j = 0; j < node.weight; j++) {
                string key = node.id + "_" + to_string(i) + "_" + to_string(j);
                long long h = hashFunc(key);

                ring[h] = node.id;     // virtual node to real node
                points.push_back(h);  // remember this 
            }
        }

        nodePoints[node.id] = points;
    }

    void removeNode(Node node) {
        if (nodePoints.count(node.id) == 0) return;

        for (long long h : nodePoints[node.id]) {
            ring.erase(h);
        }
        nodePoints.erase(node.id);
    }

    string getAssignedNode(Request req) {
        if (ring.empty()) return "NO_NODE";

        long long key = hashFunc(req.id);

        // find first hash > key
        auto it = ring.upper_bound(key);

        // wrap around
        if (it == ring.end()) {
            it = ring.begin();
        }

        return it->second; // node id
    }
};

int main() {
    ConsistentHashing ch(2000);

    Node A("A", 20);
    Node B("B", 50);  // higher weight means more traffic
    Node C("C",20);
    Node D("D",30);
    Node E("E",40);
    ch.addNode(A);
    ch.addNode(B);
    ch.addNode(C);
    ch.addNode(D);
    ch.addNode(E);
    unordered_map<string,int> count;

    for (int i = 0; i < 100000; i++) {
    Request r("req_" + to_string(i));
    string n = ch.getAssignedNode(r);
    count[n]++;
    }

    for (auto &p : count) {
    cout << p.first << " -> " << p.second << endl;
    }


    cout << "\nRemoving B...\n";
    ch.removeNode(B);
    unordered_map<string,int> count2;
    for (int i = 0; i < 100000; i++) {
    Request r("req_" + to_string(i));
    string n = ch.getAssignedNode(r);
    count2[n]++;
    }

    for (auto &p : count2) {
    cout << p.first << " -> " << p.second << endl;
    }
    // for (auto &r : requests) {
    //     cout << r.id << " -> " << ch.getAssignedNode(r) << endl;
    // }
}

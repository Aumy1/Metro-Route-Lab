#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <limits>
#include <map>
#include <queue>
#include <stdexcept>
#include <string>
#include <vector>

struct Edge { std::string to; int minutes; };
struct Route { int minutes; std::vector<std::string> stops; };

class Network {
    std::map<std::string, std::vector<Edge>> graph;
public:
    void connect(const std::string& a, const std::string& b, int minutes) {
        if (minutes <= 0) throw std::invalid_argument("Travel time must be positive");
        graph[a].push_back({b, minutes});
        graph[b].push_back({a, minutes});
    }
    Route shortest(const std::string& start, const std::string& goal) const {
        if (!graph.count(start) || !graph.count(goal)) return {-1, {}};
        using Entry = std::pair<int, std::string>;
        std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> queue;
        std::map<std::string, int> distance;
        std::map<std::string, std::string> previous;
        for (const auto& item : graph) distance[item.first] = std::numeric_limits<int>::max();
        distance[start] = 0;
        queue.push({0, start});
        while (!queue.empty()) {
            auto [cost, current] = queue.top(); queue.pop();
            if (cost != distance[current]) continue;
            if (current == goal) break;
            for (const auto& edge : graph.at(current)) {
                if (cost > std::numeric_limits<int>::max() - edge.minutes) continue;
                int candidate = cost + edge.minutes;
                if (candidate < distance[edge.to]) {
                    distance[edge.to] = candidate;
                    previous[edge.to] = current;
                    queue.push({candidate, edge.to});
                }
            }
        }
        if (distance[goal] == std::numeric_limits<int>::max()) return {-1, {}};
        std::vector<std::string> path;
        for (std::string node = goal;; node = previous.at(node)) {
            path.push_back(node);
            if (node == start) break;
        }
        std::reverse(path.begin(), path.end());
        return {distance[goal], path};
    }
    void list() const { for (const auto& item : graph) std::cout << "  " << item.first << '\n'; }
};

Network demo() {
    Network net;
    net.connect("Old Port", "Central", 5);
    net.connect("Central", "University", 4);
    net.connect("University", "Mountain", 6);
    net.connect("Central", "Market", 3);
    net.connect("Market", "Mountain", 5);
    net.connect("Old Port", "Riverside", 7);
    net.connect("Riverside", "Mountain", 11);
    return net;
}

int main(int argc, char** argv) {
    Network net = demo();
    if (argc == 2 && std::string(argv[1]) == "--test") {
        assert(net.shortest("Old Port", "Mountain").minutes == 13);
        assert((net.shortest("Old Port", "Mountain").stops == std::vector<std::string>{"Old Port", "Central", "Market", "Mountain"}));
        assert(net.shortest("Mountain", "Old Port").minutes == 13);
        assert(net.shortest("Central", "Central").minutes == 0);
        assert(net.shortest("Unknown", "Central").minutes == -1);
        net.connect("Island A", "Island B", 2);
        assert(net.shortest("Island A", "Central").minutes == -1);
        try { net.connect("X", "Y", 0); assert(false); } catch (const std::invalid_argument&) {}
        std::cout << "All route tests passed.\n";
        return 0;
    }
    std::string from, to;
    if (argc == 3) { from = argv[1]; to = argv[2]; }
    else if (argc == 1) {
        std::cout << "METRO ROUTE LAB | fictional transit network\nAvailable stations:\n";
        net.list();
        std::cout << "Origin: "; if (!std::getline(std::cin, from)) return 1;
        std::cout << "Destination: "; if (!std::getline(std::cin, to)) return 1;
    } else { std::cerr << "Usage: metro [\"origin\" \"destination\" | --test]\n"; return 1; }
    Route route = net.shortest(from, to);
    if (route.minutes < 0) { std::cerr << "No route found. Check station names.\n"; return 1; }
    std::cout << "Fastest route: " << route.minutes << " minutes\n";
    for (std::size_t i = 0; i < route.stops.size(); ++i) {
        if (i) std::cout << " -> ";
        std::cout << route.stops[i];
    }
    std::cout << '\n';
}

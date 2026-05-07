#include "GenreGraph.h"
#include <queue>
#include <unordered_map>

void GenreGraph::addGenre(const std::string &g) {
    if (!adj.count(g)) adj[g] = {};
}

void GenreGraph::addEdge(const std::string &g1, const std::string &g2) {
    addGenre(g1);
    addGenre(g2);
    adj[g1].push_back(g2);
    adj[g2].push_back(g1);
}

std::vector<std::string> GenreGraph::getRelatedGenresBFS(const std::string &start, int maxDepth) const {
    std::vector<std::string> result;
    if (!adj.count(start)) return result;

    std::unordered_map<std::string, int> dist;
    std::queue<std::string> q;

    q.push(start);
    dist[start] = 0;

    while (!q.empty()) {
        std::string cur = q.front();
        q.pop();

        int d = dist[cur];
        if (d > 0) result.push_back(cur);
        if (d == maxDepth) continue;

        for (const auto &nbr : adj.at(cur)) {
            if (!dist.count(nbr)) {
                dist[nbr] = d + 1;
                q.push(nbr);
            }
        }
    }
    return result;
}

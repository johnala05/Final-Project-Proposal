#ifndef GENREGRAPH_H
#define GENREGRAPH_H

#include <unordered_map>
#include <vector>
#include <string>

class GenreGraph {
private:
    std::unordered_map<std::string, std::vector<std::string>> adj;

public:
    void addGenre(const std::string &g);
    void addEdge(const std::string &g1, const std::string &g2);
    std::vector<std::string> getRelatedGenresBFS(const std::string &start, int maxDepth) const;
};

#endif

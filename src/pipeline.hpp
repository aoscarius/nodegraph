#pragma once
#include "node.hpp"
#include <unordered_map>
#include <string>
#include <vector>
#include <memory>

class Pipeline {
public:
    void addNode(const std::string& name, std::shared_ptr<Node> node);
    void link(const std::string& from, size_t outIndex, const std::string& to, size_t inIndex);
    void setEntry(const std::string& name);
    void run(const cv::Mat& input);
    std::shared_ptr<Node> getNode(const std::string& name);
    std::vector<std::shared_ptr<Node>> getAllNodes() const;
    std::string exportGraphDOT() const;
    void clear();

private:
    std::unordered_map<std::string, std::shared_ptr<Node>> nodes;
    std::shared_ptr<Node> entry = nullptr;
};

#include "pipeline.hpp"
#include <sstream>
#include <iostream>

void Pipeline::addNode(const std::string& name, std::shared_ptr<Node> node) {
    nodes[name] = node;
}

void Pipeline::link(const std::string& from, size_t outIndex, const std::string& to, size_t inIndex) {
    if (nodes.count(from) && nodes.count(to)) {
        nodes[from]->linkTo(outIndex, nodes[to], inIndex);
    }
}

void Pipeline::setEntry(const std::string& name) {
    if (nodes.count(name)) {
        entry = nodes[name];
    }
}

void Pipeline::run(const cv::Mat& input) {
    if (!entry) {
        std::cerr << "Nodo iniziale non definito." << std::endl;
        return;
    }
    entry->clearInputs();
    entry->addInput(input, 0);
    entry->execute();
}

std::shared_ptr<Node> Pipeline::getNode(const std::string& name) {
    return nodes.count(name) ? nodes[name] : nullptr;
}

std::vector<std::shared_ptr<Node>> Pipeline::getAllNodes() const {
    std::vector<std::shared_ptr<Node>> result;
    for (const auto& [name, node] : nodes) {
        result.push_back(node);
    }
    return result;
}

std::string Pipeline::exportGraphDOT() const {
    std::ostringstream oss;
    oss << "digraph Pipeline {\n";
    for (const auto& [name, node] : nodes) {
        for (const auto& [target, inputIndex] : node->getLinks()) {
            oss << "  \"" << node->getName() << "\" -> \"" << target->getName()
                << "\" [label=\"input " << inputIndex << "\"];\n";
        }
    }
    oss << "}\n";
    return oss.str();
}

void Pipeline::clear() {
    nodes.clear();
    entry = nullptr;
}

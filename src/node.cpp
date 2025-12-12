#include "node.hpp"

Node::Node(const std::string& name, Callback cb) : name(name), callback(cb) {}

void Node::addInput(const cv::Mat& input, size_t index) {
    if (index >= inputs.size()) inputs.resize(index + 1);
    inputs[index] = input;
}

void Node::clearInputs() {
    inputs.clear();
}

void Node::linkTo(size_t outputIndex, std::shared_ptr<Node> dest, size_t inputIndex) {
    if (outputIndex >= outputs.size()) outputs.resize(outputIndex + 1);
    outputs[outputIndex].emplace_back(dest, inputIndex);
}

void Node::execute() {
    if (!callback) return;
    cv::Mat result = callback(inputs);
    if (result.empty()) return;

    if (outputs.empty()) return;

    for (auto& [next, inputIndex] : outputs[0]) {
        next->addInput(result, inputIndex);
    }
    for (auto& [next, inputIndex] : outputs[0]) {
        next->execute();
    }
}

std::string Node::getName() const {
    return name;
}

std::vector<std::pair<std::shared_ptr<Node>, size_t>> Node::getLinks() const {
    if (outputs.empty()) return {};
    return outputs[0];
}

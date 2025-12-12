#pragma once
#include <opencv2/opencv.hpp>
#include <functional>
#include <vector>
#include <string>
#include <memory>

class Node {
public:
    using Callback = std::function<cv::Mat(const std::vector<cv::Mat>&)>;

    Node(const std::string& name, Callback cb);

    void addInput(const cv::Mat& input, size_t index);
    const std::vector<cv::Mat>& getInputs() const {
        return inputs;
    }
    void clearInputs();
    void linkTo(size_t outputIndex, std::shared_ptr<Node> dest, size_t inputIndex);
    void execute();

    std::string getName() const;
    std::vector<std::pair<std::shared_ptr<Node>, size_t>> getLinks() const;

protected:
    std::string name;
    Callback callback;
    std::vector<cv::Mat> inputs;
    std::vector<std::vector<std::pair<std::shared_ptr<Node>, size_t>>> outputs;
};

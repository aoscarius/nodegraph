#include "pipeline.hpp"
#include "nodes/BlurNode.hpp"
#include "nodes/EdgeNode.hpp"
#include "nodes/ThresholdNode.hpp"
#include "nodes/ShowNode.hpp"
#include <opencv2/opencv.hpp>
#include <iostream>

int main(int argc, char** argv) {
    // Check for input image argument
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <image_path>" << std::endl;
        exit(1);
    }

    // Load input image
    cv::Mat input = cv::imread(argv[1]);
    if (input.empty()) {
        std::cerr << "[Error] Could not load image" << std::endl;
        return -1;
    }

    // Create pipeline
    Pipeline pipeline;

    // Define parameters
    cv::Mat thresholdVal = (cv::Mat_<double>(1, 1) << 100);

    // Create nodes
    auto blurNode = std::make_shared<BlurNode>();
    auto edgeNode = std::make_shared<EdgeNode>();
    auto threshNode = std::make_shared<ThresholdNode>();
    auto showNode = std::make_shared<ShowNode>();

    // Add nodes to pipeline
    pipeline.addNode("blur", blurNode);
    pipeline.addNode("edge", edgeNode);
    pipeline.addNode("threshold", threshNode);
    pipeline.addNode("show", showNode);

    // Link nodes together
    pipeline.link("blur", 0, "edge", 0);
    pipeline.link("edge", 0, "threshold", 0);
    pipeline.link("threshold", 0, "show", 0);

    // Set threshold value input
    threshNode->addInput(thresholdVal, 1);

    // Set entry node and run
    pipeline.setEntry("blur");
    pipeline.run(input);

    // Export graph visualization
    std::string dotOutput = pipeline.exportGraphDOT();
    std::cout << "[Pipeline Graph]\n" << dotOutput << std::endl;

    return 0;
}
# NodeGraph - Modular Image Processing Pipeline

A C++ application for building complex image processing pipelines using a node-based visual paradigm. Connect specialized processing nodes in a directed acyclic graph (DAG) to compose sophisticated image transformations.

## Features

- **Modular Node Architecture**: Blur, Edge Detection, Threshold, Convolution, Invert, and Display nodes
- **Node-Based Pipeline Construction**: Compose pipelines by connecting nodes together
- **Multiple Image Formats**: Support for standard image formats via OpenCV (JPG, PNG, BMP, TIFF, etc.)
- **Graph Visualization**: Export pipelines as `.dot` files for visualization with Graphviz
- **Topological Execution**: Automatic correct processing order based on graph structure

## Requirements

- **C++17** or later
- **OpenCV 4.0+** (with development headers)
- **GCC/G++** compiler
- **Make** build system
- **pkg-config** package manager

### System Installation

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install build-essential
sudo apt-get install libopencv-dev opencv-data
sudo apt-get install pkg-config
```

**macOS:**
```bash
brew install opencv
brew install pkg-config
```

**Fedora/RHEL:**
```bash
sudo dnf install gcc-c++ make
sudo dnf install opencv-devel
sudo dnf install pkg-config gdb
```

## Quick Start

### Build the Project
```bash
make
```

### Run with an Image
```bash
./pipeline /path/to/image.jpg
```

### Build and Run Together
```bash
make run ARGS="/path/to/image.jpg"
```

### Clean Build Artifacts
```bash
make clean
```

### Debug Build
```bash
make debug
```

## Usage

### Basic Pipeline Execution
```bash
./pipeline image.jpg
```

## Project Structure

```
nodegraph/
├── Makefile                    # Build configuration
├── README.md                   # This file
├── src/
│   ├── main.cpp                # Application entry point
│   ├── pipeline.cpp            # Pipeline graph management
│   ├── pipeline.hpp            # Pipeline header
│   ├── node.cpp                # Base node implementation
│   ├── node.hpp                # Base node interface
│   └── nodes/                  # Processing node implementations
│       ├── BlurNode.hpp        # Gaussian blur filter
│       ├── ConvolutionNode.hpp # Custom convolution kernel
│       ├── EdgeNode.hpp        # Canny edge detection
│       ├── InvertNode.hpp      # Color inversion
│       ├── ThresholdNode.hpp   # Binary thresholding
│       └── ShowNode.hpp        # Image display output
├── build/                      # Compiled object files
└── .gitignore                  # Git ignore rules
```

## Node Reference

### BlurNode
Applies Gaussian blur to reduce image noise and smooth details.

**Parameters:**
- `kernel_size` - Blur kernel size (odd number, default: 5)
- `sigma` - Standard deviation for Gaussian kernel (default: 1.0)

**Input:** Image matrix  
**Output:** Blurred image matrix

### EdgeNode
Detects edges using the Canny edge detection algorithm.

**Parameters:**
- `threshold1` - Lower threshold value (default: 50)
- `threshold2` - Upper threshold value (default: 150)
- `kernel_size` - Sobel kernel size (default: 3)

**Input:** Image matrix  
**Output:** Binary edge map

### ThresholdNode
Converts grayscale images to binary using a threshold value.

**Parameters:**
- `threshold_value` - Threshold level (0-255, default: 127)
- `max_value` - Maximum value for pixels above threshold (default: 255)

**Input:** Grayscale image  
**Output:** Binary image

### ConvolutionNode
Applies a custom convolution kernel to an image.

**Parameters:**
- `kernel` - Convolution kernel matrix
- `divisor` - Normalization divisor (default: 1)

**Input:** Image matrix, kernel matrix  
**Output:** Convolved image

### InvertNode
Inverts image colors (255 - pixel_value).

**Parameters:** None

**Input:** Image matrix  
**Output:** Inverted image matrix

### ShowNode
Displays the final processed image in an OpenCV window.

**Parameters:**
- `window_name` - Display window title (default: "Result")

**Input:** Image matrix  
**Output:** Visual display window

## Build Configuration

### Compiler Flags
```makefile
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
DEBUG_FLAGS = -g -O0 -DDEBUG
```

### Optimization Levels
- **Release (default):** `-O2` - Balanced speed and debugging
- **Debug:** `-O0 -g` - No optimization, full debug symbols

### OpenCV Detection
The build system automatically detects OpenCV via `pkg-config`:
```bash
pkg-config --cflags --libs opencv4
```

If this fails, manually install:
```bash
sudo apt-get install libopencv-dev
```

## Architecture

### Node Graph Model
```
[Input Image] → [Node 1] → [Node 2] → [Node N] → [Output]
```

**Key Concepts:**
1. **Directed Acyclic Graph (DAG):** No cycles allowed in the pipeline
2. **Topological Sort:** Ensures correct execution order
3. **Node Inputs/Outputs:** Each node has input and output ports

### Execution Flow
1. Create nodes (Blur, Edge, Threshold, etc.)
2. Connect nodes with edges
3. Validate DAG (detect cycles)
4. Perform topological sort
5. Execute nodes in correct order
6. Return final result

### DOT Graph Visualization
Visualize with Graphviz:
```bash
# Install Graphviz
sudo apt-get install graphviz

# Generate PNG from DOT file
dot -Tpng pipeline.dot -o pipeline.png

# Or generate PDF
dot -Tpdf pipeline.dot -o pipeline.pdf
```

## Troubleshooting

### OpenCV Not Found During Build

**Error:** `pkg-config: command not found`

**Solution:**
```bash
sudo apt-get install pkg-config libopencv-dev
export PKG_CONFIG_PATH=/usr/lib/pkgconfig:$PKG_CONFIG_PATH
make clean
make
```

### Compilation Errors

**Error:** `error: 'optional' is not a member of 'std'`  
**Solution:** Ensure C++17: `g++ --version` should show GCC 7.0+

**Error:** `cannot find -lopencv_core`  
**Solution:** 
```bash
dpkg -l | grep opencv
sudo apt-get install --reinstall libopencv-dev
```

### Runtime Issues

**Error:** `cannot open image file`  
**Solution:** 
- Check file path: `ls -la /path/to/image.jpg`
- Verify permissions: `chmod 644 image.jpg`
- Supported formats: JPG, PNG, BMP, TIFF

**Error:** `Segmentation fault`  
**Solution:** Run with GDB to get stack trace:
```bash
gdb ./pipeline
(gdb) run image.jpg
(gdb) bt
```

**Error:** Out of memory  
**Solution:** 
- Use smaller images for testing
- Check available RAM: `free -h`
- Optimize node parameters

## Performance Tips

1. **Reduce image size** - Resize input images before processing
2. **Limit kernel sizes** - Large blur kernels are computationally expensive
3. **Order operations** - Place blur before edge detection for better performance
4. **Release mode** - Build without DEBUG flag for ~10x performance improvement

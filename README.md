# Parse Tree Visualizer - Compiler Design Project

An interactive parse tree visualization tool built with C++, Dear ImGui, and Vulkan. This application tokenizes and parses source code, then renders the resulting parse tree in a beautiful, interactive canvas where you can drag nodes, customize colors, and explore the structure of your code.

![Parse Tree Visualization](./screenshots/demo.jpg)
*Visualized Parse Tree*

## 🌟 Features

- **Interactive Parse Tree Visualization**: View the hierarchical structure of parsed code with draggable nodes
- **Modern UI Design**: Beautiful cyan/purple gradient theme with filled nodes and smooth animations
- **Customizable Colors**: Adjust node and text colors to your preference
- **Real-time Parsing**: Parse code from `code.txt` and instantly visualize the result
- **Interactive Canvas**: 
  - Drag nodes to rearrange the tree layout
  - Pan the canvas with right-click drag
  - Toggle grid overlay for better spatial awareness
- **Professional Rendering**: Gradient-filled nodes with glow effects and smooth connection lines

## 🎯 What It Does

This tool demonstrates the compilation process by:
1. **Tokenizing** source code using regex patterns for operators, keywords, datatypes, and identifiers
2. **Parsing** the tokens into an Abstract Syntax Tree (AST)
3. **Visualizing** the parse tree structure in an interactive, graphical format

Perfect for understanding compiler design concepts, debugging parsers, or educational demonstrations.

## 🚀 Getting Started

### Prerequisites

- [Visual Studio 2022](https://visualstudio.com) (Community Edition or higher)
- [Vulkan SDK](https://vulkan.lunarg.com/sdk/home#windows) (version 1.3.x or later recommended)
- Windows OS (macOS and Linux support planned)

### Installation

1. **Clone the repository**
   ```bash
   git clone <your-repo-url>
   cd Compiler_Design
   ```

2. **Run the setup script**
   ```bash
   scripts\Setup.bat
   ```
   This generates Visual Studio 2022 solution and project files.

3. **Open the solution**
   - Open `WalnutApp.sln` in Visual Studio 2022
   - Set `WalnutApp` as the startup project (if not already)

4. **Build and run**
   - Press `F5` or click "Start Debugging"
   - The application will compile and launch

### First Run

1. Create or modify `code.txt` in the `WalnutApp` directory with sample code
2. Click the **"Parse & Visualize"** button
3. Explore the generated parse tree!

## 📖 Usage Guide

### Parsing Code

1. Edit `WalnutApp/code.txt` with the code you want to parse
2. Click **"Parse & Visualize"** in the application
3. The parse tree will be generated and displayed on the canvas

### Interacting with the Visualization

| Action | Control |
|--------|---------|
| Drag nodes | Left-click and drag on any node |
| Pan canvas | Right-click and drag on the canvas |
| Toggle grid | Use the "Show Grid" checkbox in the left panel |
| Customize colors | Use the color pickers for "Node Color" and "Text Color" |

### Customization

The left panel provides several customization options:
- **Node Color**: Change the fill color of parse tree nodes
- **Text Color**: Adjust the color of token labels
- **Show Grid**: Toggle the background grid for better alignment

## 🛠️ Technology Stack

- **Language**: C++17
- **UI Framework**: [Dear ImGui](https://github.com/ocornut/imgui) - Immediate mode GUI
- **Graphics API**: Vulkan - Modern, cross-platform graphics
- **Window Management**: [GLFW](https://github.com/glfw/glfw)
- **Mathematics**: [GLM](https://github.com/g-truc/glm) - OpenGL Mathematics
- **Image Loading**: [stb_image](https://github.com/nothings/stb)
- **Framework**: Custom Walnut application framework

## 📁 Project Structure

```
Compiler_Design/
├── WalnutApp/          # Main application code
│   └── src/
│       ├── WalnutApp.cpp   # Main UI and visualization logic
│       └── source.h        # Tokenizer and parser definitions
├── Walnut/             # Application framework
├── vendor/             # Third-party dependencies
├── scripts/            # Build scripts
└── README.md           # This file
```

## 🎨 Visual Design

The application features a modern, professional design:
- **Dark theme** with blue-gray canvas background
- **Gradient-filled nodes** with cyan color scheme
- **Glow effects** on nodes for depth and visual appeal
- **Smooth connection lines** between parent and child nodes
- **Centered text** for better readability

## 🔧 Customization & Extension

### Adding New Language Features

To support additional language constructs:
1. Update the token patterns in `source.h`
2. Modify the parser rules to handle new syntax
3. The visualization will automatically adapt to the new parse tree structure

### Changing Visual Style

Edit `WalnutApp.cpp` to customize:
- Default colors (lines 86-87)
- Node radius (line 12)
- Connection line thickness (line 224)
- Background colors (line 166)

## 📝 License

This project includes components under various licenses:
- Walnut Framework: [LICENSE.txt](LICENSE.txt)
- Dear ImGui: MIT License
- GLFW: zlib/libpng license
- GLM: MIT License

## 🙏 Acknowledgments

- Built on top of the [Walnut](https://github.com/TheCherno/Walnut) application framework
- Uses [Dear ImGui](https://github.com/ocornut/imgui) for the user interface
- Inspired by compiler design principles and visualization techniques

## 📧 Contact

For questions, suggestions, or contributions, feel free to open an issue or reach out!

---

**Note**: This is an educational project demonstrating compiler design concepts through interactive visualization.

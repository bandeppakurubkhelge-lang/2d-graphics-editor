# 2D ASCII Graphics Editor in C

A lightweight, terminal-based vector graphics editor written in C. It uses a 2D character array canvas to draw geometric shapes (`*` characters on a `_` background).

The application is menu-driven and implements vector-like capabilities (re-rendering a canvas dynamically from a list of shape objects), allowing users to add, delete, and modify shapes on the canvas.

## Features

- **Draw Shapes**:
  - **Line**: Using Bresenham's line algorithm for smooth drawing across all angles.
  - **Rectangle**: Outlines custom height/width perimeters.
  - **Circle**: Using the Midpoint Circle Algorithm for symmetric perimeters.
  - **Triangle**: Drawn by linking three custom vertices.
- **Dynamic Manipulation**:
  - Add objects to the list.
  - Delete active objects by index (canvas re-renders immediately).
  - Modify existing objects by updating their coordinates/sizes.
- **Robust Coordinate System**:
  - Features coordinate headers (0-49 columns, 0-19 rows) printed alongside the canvas for easy coordinate calculation.
  - Clipping support: Shapes placed partially or fully outside the bounds will not crash the application; only the sections within the boundary are plotted.
- **Safe CLI Parser**:
  - Robust integer and point parse logic ensures the menu does not fall into infinite loops or break if letters are entered by mistake.

---

## File Structure

- [editor.h](editor.h): Header file declaring structures, constants (`HEIGHT`, `WIDTH`, `MAX_SHAPES`), and shape algorithms.
- [editor.c](editor.c): Code implementing Bresenham's line/circle drawing, shape drawing wrappers, and canvas rendering.
- [main.c](main.c): Interactive terminal console menu loop and input validations.
- [.gitignore](.gitignore): Version control configuration to ignore binary/build artifacts.

---

## How to Compile & Run

### 1. Prerequisite: Install a C Compiler (MinGW GCC)
If you don't have GCC installed on Windows:
1. Download **MinGW-w64** (e.g., via MSYS2 from [msys2.org](https://www.msys2.org/) or direct MinGW setup).
2. Add the path to your `bin` folder (usually `C:\msys64\ucrt64\bin` or `C:\MinGW\bin`) to your system's **Path Environment Variable**.
3. Open a new terminal and type `gcc --version` to verify.

### 2. Compilation
Compile all source files together using your shell (CMD, PowerShell, or Git Bash):
```bash
gcc main.c editor.c -o graphics_editor.exe
```

### 3. Run the Editor
```bash
.\graphics_editor.exe
```

---

## How to Submit to GitHub

Follow these steps to create your repository and upload your project for submission:

### Step 1: Install Git (If not already installed)
- Download and install Git from [git-scm.com](https://git-scm.com/).
- Run Git Bash or open a new CMD/PowerShell session.

### Step 2: Configure Git
Set up your identifier (only needed once):
```bash
git config --global user.name "Your Name"
git config --global user.email "your.email@example.com"
```

### Step 3: Initialize Repository and Commit Code
Navigate to your project folder (`C:\Users\Tarun P Jevaragi\OneDrive\Desktop\C mini project`) and run:
```bash
# Initialize a local Git repository
git init

# Add all files to the staging area
git add .

# Create your first commit
git commit -m "Initial commit: 2D Graphics Editor base project"
```

### Step 4: Link and Push to GitHub
1. Go to [github.com](https://github.com/) and log in.
2. Click **New** to create a new repository.
   - Name it (e.g., `2d-ascii-graphics-editor`).
   - Leave it **Public** (or as requested by your instructor).
   - **Do NOT** initialize it with a README, `.gitignore`, or License (we have already created them!).
   - Click **Create Repository**.
3. Copy the URL of your new repository (it should end in `.git`).
4. Run the following commands to link and upload your code:
```bash
# Set your primary branch to 'main'
git branch -M main

# Link your local repository to the GitHub repository
git remote add origin <PASTE_YOUR_GITHUB_REPOSITORY_URL_HERE>

# Push the code
git push -u origin main
```

### Step 5: Daily Push (Mandatory Rubric)
When you make changes to your project, push them to GitHub using:
```bash
git add .
git commit -m "Describe what changes you made (e.g., fixed circle edge logic)"
git push
```

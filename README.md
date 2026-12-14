# Articulus C++ Assignment

## Candidate

**VEER REDDY SATTI**

## Project overview

This project contains two separate Windows applications for the required assignment problems:

- **Problem 1 - Circle Rasterization**
- **Problem 2 - Best-Fit Circle**

There is also a separate optional extra-credit application that fits an ellipse.

## Development environment

- **Operating system:** Windows
- **IDE/toolchain:** Visual Studio 2022 with the C++ desktop workload
- **Platform:** Win32 (32-bit)
- **Visual Studio toolset:** v143

## Required dependencies

- FreeGLUT for Win32, installed through vcpkg.
- Windows SDK OpenGL and GLU headers and libraries.

The projects expect FreeGLUT under `%LOCALAPPDATA%\vcpkg\installed\x86-windows`. After a successful build, each project copies its FreeGLUT runtime DLL next to the executable. Problem 1 uses its local `glut.h` compatibility wrapper. Problem 2 and the ellipse app share the Canvas framework from Problem 1.

## Build instructions

Open PowerShell in the folder that contains `Articulus_Cpp_Assignment`. Build each solution separately:

```powershell
$msbuild = 'C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\MSBuild\Current\Bin\MSBuild.exe'
& $msbuild '.\Articulus_Cpp_Assignment\Problem1_CircleRasterization\Project.sln' /m /p:Configuration=Debug /p:Platform=Win32 /v:minimal
& $msbuild '.\Articulus_Cpp_Assignment\Problem2_BestFitCircle\Project.sln' /m /p:Configuration=Debug /p:Platform=Win32 /v:minimal
& $msbuild '.\Articulus_Cpp_Assignment\Extra_Credit\BestFitEllipse.sln' /m /p:Configuration=Debug /p:Platform=Win32 /v:minimal
```

The last command builds the optional ellipse application. Close an app before rebuilding it, because Windows may lock its executable and FreeGLUT DLL while it is running.

## Run instructions

Run each app from the same PowerShell window after building it:

```powershell
& '.\Articulus_Cpp_Assignment\Problem1_CircleRasterization\Debug\Project.exe'
& '.\Articulus_Cpp_Assignment\Problem2_BestFitCircle\Debug\Project.exe'
& '.\Articulus_Cpp_Assignment\Extra_Credit\Debug\BestFitEllipse.exe'
```

Run one command at a time. The ellipse app is optional.

## Problem 1 controls

- Hold the left mouse button and drag to draw a circle. The mouse-down position is its center.
- Release the button to finish the circle and select nearby grid points.
- The window shows the live radius while dragging and the original, inner, and outer radii after release.
- Start another drag to clear the previous result.
- Press **Esc** to exit.

## Problem 2 controls

- Click near a grid point to select or deselect it.
- Press **G** to fit and display a circle using the selected points.
- Press **C** to clear the selection and fitted circle.
- Press **Esc** to exit.

Fit errors, such as selecting too few distinct points, are printed to the console.

## Algorithms

### Problem 1: Circle rasterization

The app compares each grid point's distance from the circle edge. Points close to the edge are grouped into angular sections, and it keeps no more than one point from each section. This creates a dotted circle outline. The inner and outer radii are the distances to the nearest and farthest selected points from the circle's center.

### Problem 2: Best-fit circle

The app checks the selected points, then shifts and scales them to make the calculation more stable. It solves a least-squares circle equation and converts the result back to the window's coordinates. It rejects inputs that cannot produce a reliable circle, such as too few distinct or nearly straight-line points.

### Optional extra credit: Best-fit ellipse

The separate ellipse app uses selected points to calculate and draw a rotated ellipse. Press **E** to fit the ellipse and **C** to clear the points and result.

## Known limitations

- These projects target Windows and the Win32 platform; they are not set up for macOS or Linux.
- FreeGLUT must be installed in the expected vcpkg location for the project settings to find it.
- Problem 1 uses a fixed 20 by 20 grid. If no grid points are close enough to the drawn circle, it has no inner or outer radius to display.
- The circle fit can be affected by outlier points. Nearly collinear points do not produce a reliable circle and are rejected.
- The ellipse fitter is optional and is kept separate from the required circle-fitting app.

For more detail, see [the algorithm explanation](Documentation/Algorithm_Explanation.md) and [the testing report](Documentation/Testing_Report.md).

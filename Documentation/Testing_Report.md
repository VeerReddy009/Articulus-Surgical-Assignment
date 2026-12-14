# Testing report

This report records the checks completed so far and the checks that still need to be done by running the applications.

## Checks already recorded

| Check | Result |
|---|---|
| Win32 Debug builds for the required apps and the ellipse app | Pass |
| Geometry test program, including grid, circle, and ellipse cases | Pass |

## Manual test report

The passed results below are limited to behavior visible in the screenshots. Other cases remain untested.

| Test ID | Test | Expected result | Observed result | Status |
|---|---|---|---|---|
| P1-01 | Start Problem 1 | A 20 by 20 grid of gray points appears. | The initial-grid screenshot shows the grid. | Pass |
| P1-02 | Draw a circle | The circle and selected points near its edge appear after release. | The screenshot shows the circle and blue selected points. | Pass |
| P1-03 | Check circle measurements | The original, inner, and outer radii are shown in pixels. | The screenshot shows 125.8 px, 110.3 px, and 147.4 px. | Pass |
| P1-04 | Draw another circle | The previous selection and result are cleared. | Not run. | Not run |
| P1-05 | Try a zero-radius or empty result | The app stays open and handles missing selected points safely. | Not run. | Not run |
| P2-01 | Start Problem 2 | A 20 by 20 grid of gray points appears. | The initial-grid screenshot shows the grid. | Pass |
| P2-02 | Select points and press **G** | The selected points and fitted circle appear. | The screenshot shows selected points and a red fitted circle. | Pass |
| P2-03 | Try too few or straight-line points | The app reports that it cannot fit a circle. | Not run. | Not run |
| P2-04 | Press **C** | The selected points and fitted circle are cleared. | Not run. | Not run |
| EC-01 | Fit an ellipse with **E** | A fitted ellipse appears around the selected points. | The screenshot shows selected points and a red ellipse. | Pass |
| EC-02 | Try too few or straight-line points | The app reports that it cannot fit an ellipse. | Not run. | Not run |
| UI-01 | Resize each window | The grid stays centered and selections remain visible. | Not run. | Not run |
| UI-02 | Press **Esc** | The application exits. | Not run. | Not run |

## Screenshots

The following screenshots were captured from the running applications:

### Problem 1: Circle rasterization

![Problem 1 initial grid](<Screenshots/initial grid-problem 1.png>)

![Problem 1 circle rasterization with radius measurements](<Screenshots/Circle rasterization.png>)

### Problem 2: Best-fit circle

![Problem 2 initial grid](<Screenshots/initial grid - problem 2.png>)

![Problem 2 selected points](<Screenshots/Selected points.png>)

![Problem 2 best-fit circle](<Screenshots/Best-fit circle.png>)

### Extra credit: Best-fit ellipse

![Extra-credit fitted ellipse](<Screenshots/ellipse.png>)

The PDF files beside this report are still empty; the Markdown files are the current editable documentation.

## Running the checks

Build each solution as **Win32 Debug** before testing it. The [README](../README.md) has the build commands and explains how to start each application. Keep the apps separate and close one before rebuilding it.

# Algorithm explanation

This document explains how the required circle programs work and how the optional ellipse program fits its shape. The descriptions follow the current implementation.

## Shared grid and coordinates

### Grid generation

The program creates 20 rows and 20 columns, for 400 points in total. The points are stored in row-major order: it fills one row from left to right, then moves to the next row.

The grid has a 24-pixel margin. The program chooses one spacing that fits both the window's width and height, then centers the grid. When the window is resized, it recalculates the point positions while keeping their selected or unselected state.

### Coordinate mapping

The mouse and drawing code use the same coordinate system: `(0, 0)` is the top-left corner, `x` increases to the right, and `y` increases downward. The OpenGL projection is set up to match this convention, so mouse positions can be used directly as drawing positions without flipping the `y` value.

## Problem 1: Circle rasterization

### Circle center and radius

When the left mouse button is pressed, the program stores that mouse position as the circle's center and clears the previous result. While the mouse is dragged, it updates the radius using the straight-line distance from the center to the current mouse position:

`radius = sqrt((mouseX - centerX)^2 + (mouseY - centerY)^2)`

The circle is finalized when the button is released. The preview and final radius are measured in pixels.

### Selecting grid points near the circle

For each grid point, the program calculates its distance from the circle's center. Its radial error is the difference between that distance and the circle's radius:

`radial error = abs(distance from center - radius)`

A point can be selected when its radial error is no more than `0.72` times the grid spacing. To spread selected points around the outline, the program divides the circle into angular sections. It uses between 12 and 72 sections, based on the circle's circumference and grid spacing. In each section, it keeps the eligible point with the smallest radial error. This favors points closest to the drawn circle and avoids selecting many points in one small area.

For a zero-radius circle, the program instead finds the single nearest grid point and selects it only if it is within the same distance tolerance.

### Inner and outer circles

After selecting the points, the program measures each selected point's distance from the original center. The smallest distance becomes the inner radius; the largest becomes the outer radius. It draws circles using those two radii and shows the values in the window.

If no grid point is close enough to the circle, there are no inner or outer radii to calculate. The program reports that they are unavailable and does not draw those bounds.

## Problem 2: Best-fit circle

### Selecting points

Clicking near a grid point toggles it between selected and unselected. The program chooses the nearest point only if the click is within `0.45` of one grid spacing. Press **G** to fit a circle to the selected points. Press **C** to clear the selection and result.

### Least-squares circle equation

The fitter first rejects non-finite coordinates and removes exact duplicates. It needs at least three distinct points.

To improve numerical stability, it finds the average `x` and `y` values, shifts the points so their center is near `(0, 0)`, and scales them to a manageable range. In the equations below, `x` and `y` are these normalized coordinates.

A circle can be written as:

`x^2 + y^2 + A*x + B*y + C = 0`

For each point `(x_i, y_i)`, the fitter uses the residual:

`A*x_i + B*y_i + C = -(x_i^2 + y_i^2)`

It chooses `A`, `B`, and `C` to minimize the sum of the squared residuals across all selected points. This is the algebraic least-squares fit.

The normal equations for those three unknowns are:

```text
| sum(x^2)   sum(x*y)   sum(x) |   | A |   | -sum(x*(x^2+y^2)) |
| sum(x*y)   sum(y^2)   sum(y) | * | B | = | -sum(y*(x^2+y^2)) |
| sum(x)     sum(y)     n      |   | C |   | -sum(x^2+y^2)     |
```

Here, each sum includes all selected points and `n` is the number of distinct points.

After solving, the circle center and radius in normalized coordinates are:

```text
center = (-A/2, -B/2)
radius^2 = (A^2 + B^2)/4 - C
```

The fitter scales and shifts the center and radius back to the original window coordinates.

### Solving with Gaussian elimination

The normal equations form a 3-by-3 linear system. The program solves it with Gaussian elimination and partial pivoting:

1. In each column, find the row with the largest absolute value in that column and move it into the pivot position.
2. Divide the pivot row by its pivot.
3. Use that row to eliminate the other entries in the column.
4. Read `A`, `B`, and `C` from the resulting system.

Choosing the largest available pivot helps avoid unstable division by a very small number. The program rejects a pivot that is too small compared with the matrix scale.

### Invalid input and errors

The fitter reports an error instead of returning a circle when:

- Any coordinate is not finite.
- Fewer than three distinct points remain after duplicates are removed.
- The normal-equation system is singular or too close to singular, as can happen with collinear or nearly collinear points.
- The calculated radius is non-finite or is not positive.
- The final center or radius is outside the valid numeric range.

The fit is an algebraic least-squares fit, so outlier points can affect the result.

## Extra credit: Best-fit ellipse

The optional ellipse program is separate from the required circle-fitting app. It requires at least five distinct, finite points. As with the circle fit, it shifts the points to their average position and scales them before solving.

It fits the conic equation:

`A*x^2 + B*x*y + C*y^2 + D*x + E*y + 1 = 0`

The five unknown coefficients are found by least squares. This produces a 5-by-5 normal-equation system, which is solved with Gaussian elimination and partial pivoting. The program then checks that the fitted conic represents a real, non-degenerate ellipse. The quadratic part determines the ellipse's axis directions and radii; the program converts its center and radii back to window coordinates.

At least five distinct points are required, but more well-spread points around the full shape usually give a more stable result. Invalid or degenerate fits are reported instead of drawn. The renderer draws the ellipse as a 96-segment outline.

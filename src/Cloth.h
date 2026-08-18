#pragma once

#include <vector>

#include "raylib.h"
#include "Config.h"

// A point mass in the Verlet scheme. We never store velocity explicitly —
// it's implicit in (position - previous), which is what makes Verlet so
// cheap and stable for this kind of constraint-based simulation.
struct Point {
    Vector2 position{};
    Vector2 previous{};
    bool    pinned = false;
};

// A distance constraint between two points, i.e. one "thread" of the cloth.
struct Constraint {
    int   a = 0;
    int   b = 0;
    float restLength = 0.0f;
    bool  active = true;
};

class Cloth {
public:
    Cloth();

    void Reset();
    void Update(float dt);
    void Draw() const;

    // Click-and-drag: grabs the nearest point within MouseGrabRadius and
    // pins it to the cursor until released.
    void BeginDrag(Vector2 mousePos);
    void UpdateDrag(Vector2 mousePos);
    void EndDrag();
    bool IsDragging() const { return draggedIndex_ != -1; }

    // Right-click-and-drag: deactivates any constraint whose midpoint falls
    // within MouseCutRadius of the cursor, i.e. tears the fabric.
    void TearAt(Vector2 mousePos, float radius);

    void ToggleWind() { windEnabled_ = !windEnabled_; }
    bool WindEnabled() const { return windEnabled_; }

    int ActiveConstraintCount() const;
    int TotalConstraintCount() const { return static_cast<int>(constraints_.size()); }

private:
    int Index(int col, int row) const { return row * Config::ClothCols + col; }

    void Integrate(float dt);
    void SatisfyConstraints();
    bool IsFixed(int index) const;

    std::vector<Point>      points_;
    std::vector<Constraint> constraints_;

    int   draggedIndex_ = -1;
    bool  windEnabled_  = false;
    float time_         = 0.0f;
};

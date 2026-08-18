#include "Cloth.h"

#include <cmath>
#include <raymath.h>

Cloth::Cloth() { Reset(); }

void Cloth::Reset() {
    points_.clear();
    constraints_.clear();
    draggedIndex_ = -1;
    time_ = 0.0f;

    points_.reserve(Config::ClothCols * Config::ClothRows);

    for (int row = 0; row < Config::ClothRows; ++row) {
        for (int col = 0; col < Config::ClothCols; ++col) {
            Point p;
            p.position = {Config::StartX + col * Config::Spacing,
                           Config::StartY + row * Config::Spacing};
            p.previous = p.position;
            // Pin the whole top edge so the cloth hangs like a curtain.
            p.pinned = (row == 0);
            points_.push_back(p);
        }
    }

    auto addConstraint = [&](int a, int b) {
        float rest = Vector2Distance(points_[a].position, points_[b].position);
        constraints_.push_back({a, b, rest, true});
    };

    for (int row = 0; row < Config::ClothRows; ++row) {
        for (int col = 0; col < Config::ClothCols; ++col) {
            int i = Index(col, row);
            if (col + 1 < Config::ClothCols) addConstraint(i, Index(col + 1, row));
            if (row + 1 < Config::ClothRows) addConstraint(i, Index(col, row + 1));
        }
    }
}

bool Cloth::IsFixed(int index) const {
    return points_[index].pinned || index == draggedIndex_;
}

void Cloth::Integrate(float dt) {
    const float dt2 = dt * dt;
    const float windX = windEnabled_ ? std::sin(time_ * 1.6f) * Config::WindStrength
                                      : 0.0f;

    for (int i = 0; i < static_cast<int>(points_.size()); ++i) {
        if (IsFixed(i)) continue;
        Point& p = points_[i];

        Vector2 velocity = Vector2Subtract(p.position, p.previous);
        velocity = Vector2Scale(velocity, Config::Damping);

        // A touch of per-point phase offset keeps the wind from moving the
        // whole sheet as one rigid slab.
        float localWind = windX * (0.6f + 0.4f * std::sin(i * 12.9898f));

        Vector2 acceleration = {localWind, Config::Gravity};
        Vector2 accelTerm = Vector2Scale(acceleration, dt2);

        Vector2 newPos = Vector2Add(Vector2Add(p.position, velocity), accelTerm);
        p.previous = p.position;
        p.position = newPos;
    }
}

void Cloth::SatisfyConstraints() {
    for (Constraint& c : constraints_) {
        if (!c.active) continue;

        Point& a = points_[c.a];
        Point& b = points_[c.b];

        Vector2 delta = Vector2Subtract(b.position, a.position);
        float dist = Vector2Length(delta);
        if (dist < 0.0001f) continue;

        // Fabric doesn't stretch forever - past a threshold the thread snaps
        // instead of being dragged along, which is what makes tearing look
        // physical rather than like the mesh is just glitching.
        if (dist > c.restLength * Config::TearStretchMultiplier) {
            c.active = false;
            continue;
        }

        float diff = (dist - c.restLength) / dist;
        Vector2 correction = Vector2Scale(delta, 0.5f * diff);

        bool aFixed = IsFixed(c.a);
        bool bFixed = IsFixed(c.b);

        if (!aFixed) a.position = Vector2Add(a.position, correction);
        if (!bFixed) b.position = Vector2Subtract(b.position, correction);
    }
}

void Cloth::Update(float dt) {
    time_ += dt;
    Integrate(dt);
    for (int i = 0; i < Config::ConstraintIterations; ++i) {
        SatisfyConstraints();
    }
}

void Cloth::BeginDrag(Vector2 mousePos) {
    float bestDist = Config::MouseGrabRadius;
    int best = -1;
    for (int i = 0; i < static_cast<int>(points_.size()); ++i) {
        float d = Vector2Distance(points_[i].position, mousePos);
        if (d < bestDist) {
            bestDist = d;
            best = i;
        }
    }
    draggedIndex_ = best;
}

void Cloth::UpdateDrag(Vector2 mousePos) {
    if (draggedIndex_ == -1) return;
    Point& p = points_[draggedIndex_];
    p.position = mousePos;
    p.previous = mousePos;  // zero velocity while held
}

void Cloth::EndDrag() { draggedIndex_ = -1; }

void Cloth::TearAt(Vector2 mousePos, float radius) {
    for (Constraint& c : constraints_) {
        if (!c.active) continue;
        Vector2 mid = Vector2Lerp(points_[c.a].position, points_[c.b].position, 0.5f);
        if (Vector2Distance(mid, mousePos) < radius) {
            c.active = false;
        }
    }
}

int Cloth::ActiveConstraintCount() const {
    int count = 0;
    for (const Constraint& c : constraints_) count += c.active ? 1 : 0;
    return count;
}

void Cloth::Draw() const {
    for (const Constraint& c : constraints_) {
        if (!c.active) continue;

        Vector2 pa = points_[c.a].position;
        Vector2 pb = points_[c.b].position;

        // Colour each thread by how stretched it currently is, so you can
        // see stress building up right before something tears.
        float dist = Vector2Distance(pa, pb);
        float stretch = dist / c.restLength;  // 1.0 = resting length
        float t = std::min(std::max((stretch - 1.0f) / (Config::TearStretchMultiplier - 1.0f), 0.0f), 1.0f);

        Color color = {
            static_cast<unsigned char>(220 + t * 35),
            static_cast<unsigned char>(220 - t * 180),
            static_cast<unsigned char>(230 - t * 200),
            255,
        };

        DrawLineV(pa, pb, color);
    }

    for (const Point& p : points_) {
        if (p.pinned) DrawCircleV(p.position, 4.0f, ORANGE);
    }
}
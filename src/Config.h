#pragma once

// All the knobs you'd want to turn while tuning "feel" live here, so the
// simulation logic never has to be hunted through for a magic number.
namespace Config {

// -- Window / loop --------------------------------------------------------
constexpr int   ScreenWidth  = 1280;
constexpr int   ScreenHeight = 800;
constexpr int   TargetFPS    = 60;
constexpr float SubStepDt    = 1.0f / 120.0f; // fixed physics timestep

// -- Cloth geometry ---------------------------------------------------------
constexpr int   ClothCols = 45;
constexpr int   ClothRows = 30;
constexpr float Spacing   = 16.0f;
constexpr float StartX    = 300.0f;
constexpr float StartY    = 60.0f;

// -- Physics ----------------------------------------------------------------
constexpr float Gravity               = 1000.0f; // px / s^2
constexpr float Damping               = 0.995f;  // velocity retained per step (air drag)
constexpr int   ConstraintIterations  = 6;        // relaxation passes per physics step
constexpr float TearStretchMultiplier = 2.4f;     // snap a link past this * restLength
constexpr float WindStrength          = 260.0f;

// -- Interaction --------------------------------------------------------
constexpr float MouseGrabRadius = 22.0f;
constexpr float MouseCutRadius  = 16.0f;

}  // namespace Config
